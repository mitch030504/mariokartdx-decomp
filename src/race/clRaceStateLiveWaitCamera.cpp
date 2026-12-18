// ---------------------------------------------------------------------------
// clRaceStateLiveWaitCamera.cpp - the LiveWait camera path.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// 0x00751270 UpdateCamera     called by Init while +0x40C is set
// 0x00751880 UpdateCameraPose called by Update while +0x40C is set
//
// Both are x87/matrix heavy. Every guest call and every global is kept; vector
// steps are written as named operations. Where the lift only shows a
// floating-point shuffle whose vector identity is not established the text
// says so instead of inventing one. Stack temporaries carry the lift's
// [esp+0xNN] slot in a comment when the role is unclear.
// ---------------------------------------------------------------------------
#include "clRaceStateCommon.h"
#include "clRaceManager.h"
#include "mkdx/math/vec3.h"
#include "mkdx/math/math.h"
namespace mkdx {
namespace {

float Dot3(const float *a, const float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

// Calls guest vtable slot 7 (vtable +0x1C) of `object` with one stack argument.
void *CallCameraSlot7(void *object, void *arg)
{
    void **vtable = *reinterpret_cast<void ***>(object);
    typedef void *(*SlotFn)(void *, void *);
    return reinterpret_cast<SlotFn>(vtable[0x1C / 4])(object, arg);
}

// Matrix source for the camera blend: scene camera node -> +0x04 -> +0x08
// -> +0x108 -> [0], then vtable slot 7 with `arg`.
void *CameraMatrixSource(void *cameraNode, void *arg)
{
    void *step1 = *reinterpret_cast<void **>(static_cast<char *>(cameraNode) + 0x04);
    void *step2 = *reinterpret_cast<void **>(static_cast<char *>(step1) + 0x08);
    void *cell = *reinterpret_cast<void **>(static_cast<char *>(step2) + 0x108);
    void *receiver = *reinterpret_cast<void **>(cell);
    if (receiver == nullptr)
        return nullptr;
    return CallCameraSlot7(receiver, arg);
}

} // namespace
// 0x00751270 - rebuild the LiveWait camera from the scene camera objects.
//
// Flow: hand the loader the camera selection for this frame and let the app
// camera manager consume it; snapshot the camera state into the two embedded
// blocks; read the race scene and its two camera matrices; blend their
// translations into +0x38C; copy the camera position/target into +0x368..0x37C;
// derive a yaw angle from the direction, build a rotation, transform it,
// interpolate the camera parameters through 0x0061F490, apply the +0x3B8
// scale and the matrix override, then write the pose back into subobj_1C0 and
// publish it to the loader.
// @lift 00751270
// @this edi
// @class clRaceStateLiveWait
// @branches 12
// @indirect 3
// @extra 0x1C0,0x36C,0x370,0x374,0x378,0x37C,0x38C,0x3A8,0x3B4,0x3B8,0x3BC,0x3CC
// @delegated 0x1C,0x20,0x24,0x28,0x2C,0x1CC,0x1D0,0x1D4
void clRaceStateLiveWait::UpdateCamera()
{
    // The __security_cookie (g_gsCookie, 0x00A57ABC) prologue check is a
    // compiler artifact; the epilogue check is kept at the end of the body.
    AppCameraLoaderView *loader =
        reinterpret_cast<AppCameraLoaderView *>(g_attractLoader); // 0x00EAF4B0

    // Camera selection for this frame: the live camera by default, the
    // pending +0xD40 camera while it is active (lift 00751291..007512D2).
    loader->field_EEC = 7;                                     // +0xEEC
    loader->pendingCamera = &loader->camera_B98;               // +0xEE8
    if (loader->field_EFC == 7 &&                              // +0xEFC
        0.0f < loader->field_EF0)                              // +0xEF0
        loader->pendingCamera = &loader->camera_D40;
    AppCameraManagerUpdate(loader);                           // 0x008324F0

    // Snapshot the camera state into the two embedded parameter blocks.
    CameraEffectStateCopy(&subobj_018, loader);               // 0x00405160
    CameraEffectStateCopy(&subobj_1C0, &subobj_018);          // 0x00405160

    // Race scene through the racer list's vtable slot 8 (vtable +0x20).
    clRaceSceneCamFull *scene = reinterpret_cast<clRaceSceneCamFull *>(
        g_racerList->Slot8());                                // 0x00EAEE90
    void *cameraNode = scene->node_D0;                         // +0x0D0

    // Two camera matrices from the scene, keyed by +0x18C and +0x194.
    void *cameraMatrixA = nullptr;                             // lift [esp+0x38]
    void *cameraMatrixB = nullptr;                             // lift [esp+0x24]
    if (cameraNode != nullptr && scene->field_C3C == 5) {
        cameraMatrixA = CameraMatrixSource(cameraNode,
            *reinterpret_cast<void **>(reinterpret_cast<char *>(scene) + 0x18C));
        cameraMatrixB = CameraMatrixSource(cameraNode,
            *reinterpret_cast<void **>(reinterpret_cast<char *>(scene) + 0x194));
    }

    // Palette matrix reached through scene+0xD0 -> +0x04 -> +0x08.
    CameraChainNode *chain = reinterpret_cast<CameraChainNode *>(cameraNode);
    void *paletteObject = *reinterpret_cast<void **>(
        static_cast<char *>(chain->field_04) + 0x08);
    float *palette = reinterpret_cast<float *>(paletteObject);  // matrix at +0xC4

    Mat4 matA;                                                // lift [esp+0x60]
    Mat4 matB;                                                // lift [esp+0xA0]
    Mat4Mul(&matA, reinterpret_cast<Mat4 *>(palette + 0xC4 / 4),
            reinterpret_cast<Mat4 *>(cameraMatrixA));          // 0x004188E0
    Mat4Mul(&matB, reinterpret_cast<Mat4 *>(palette + 0xC4 / 4),
            reinterpret_cast<Mat4 *>(cameraMatrixB));          // 0x004188E0

    // Camera offset: (0, 0, 7.0f) transformed by matA and accumulated into
    // matA's translation row only in view mode 2 (lift 007513D2..00751445).
    Vec3f offset;                                             // lift [esp+0x10]
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = kOffsetZ;
    if (g_cameraMode == 2) {                                   // 0x00EB8F98
        Vec3f transformed;                                    // lift [esp+0x28]
        Mat4MulVec4(&transformed, &matA, &offset);             // 0x00837CA0
        matA.m[12] += transformed.x;
        matA.m[13] += transformed.y;
        matA.m[14] += transformed.z;
    }

    // +0x38C = 0.5 * (+0x38C) + matB.m[11..13] (lift 0075144C..007514AF).
    Vec3f blend;                                              // lift [esp+0x10]
    SubVec3(&blend, reinterpret_cast<Vec3f *>(matB.m + 12), reinterpret_cast<Vec3f *>(matA.m + 12));                 // 0x00410140: b - a
    ScaleVec3(&blend, reinterpret_cast<Vec3f *>(&field_38C), kHalf); // 0x0040F960
    Vec3f sum;                                                // lift [esp+0x28]
    AddVec3(&sum, &blend, reinterpret_cast<Vec3f *>(matB.m + 11)); // 0x0040F9C0
    reinterpret_cast<Vec3f *>(&field_38C)[0] = sum;            // +0x38C..+0x394

    // Camera position/target from the first parameter block.
    field_368 = subobj_018.position[0];                        // +0x368
    field_36C = subobj_018.position[1];                        // +0x36C
    field_370 = subobj_018.position[2];                        // +0x370
    field_374 = subobj_018.target[0];                          // +0x374
    field_378 = subobj_018.target[1];                          // +0x378
    field_37C = subobj_018.target[2];                          // +0x37C

    // Direction = target - position (SubVec3 is b - a).
    Vec3f direction;                                          // lift [esp+0x28]
    SubVec3(&direction, reinterpret_cast<Vec3f *>(&field_368),
            reinterpret_cast<Vec3f *>(&field_374));            // 0x00410140

    // Up vector: scene +0x618 and +0x620 with the camera target's y.
    Vec3f up;                                                 // lift [esp+0x10]
    up.x = *reinterpret_cast<float *>(reinterpret_cast<char *>(scene) + 0x618);
    up.y = field_378;
    up.z = *reinterpret_cast<float *>(reinterpret_cast<char *>(scene) + 0x620);
    Vec3f targetToUp;                                         // lift [esp+0x50]
    SubVec3(&targetToUp, &up, reinterpret_cast<Vec3f *>(&field_374));

    // --- lengths and normalisation (lift 00751528..0075160E) ---------------
    // First length: sqrt(dot(targetToUp,targetToUp) + dy^2) via 0x00410120.
    float dy = field_36C - field_378;
    float lengthA = SqrtF(Dot3(&targetToUp.x, &targetToUp.x) + dy * dy);
    // Second length: sqrt(dot(direction,direction)) via 0x008F1C06.
    float lengthB = SqrtImpl(Dot3(&direction.x, &direction.x));
    float ratio = lengthA / lengthB;

    // direction := ratio * (target - position) + target (lift 007515C2..0075160E).
    Vec3f scaledDir;                                          // lift [esp+0x14]
    SubVec3(&scaledDir, reinterpret_cast<Vec3f *>(&field_374),
            reinterpret_cast<Vec3f *>(&field_368));
    Vec3f normalised;                                         // lift [esp+0x28]
    ScaleVec3(&normalised, &scaledDir, ratio);                 // 0x0040F960
    Vec3f adjusted;                                           // lift [esp+0x28]
    AddVec3(&adjusted, &normalised, reinterpret_cast<Vec3f *>(&field_374)); // 0x0040F9C0
    field_398 = adjusted.x;                                   // +0x398
    field_39C = adjusted.y;                                   // +0x39C
    field_3A0 = adjusted.z;                                   // +0x3A0

    // --- yaw and distance scale (lift 00751615..00751671) -----------------
    Vec3f toCamera;                                           // lift [esp+0x44]
    SubVec3(&toCamera, reinterpret_cast<Vec3f *>(&subobj_018.position),
            reinterpret_cast<Vec3f *>(&field_38C));            // 0x00410140
    float cameraDistance = static_cast<float>(kSpan) / SqrtF(Dot3(&toCamera.x, &toCamera.x)); // 0x00410120
    field_3B8 = 2.0f - cameraDistance;                         // +0x3B8

    // Interpolate the camera parameters owned by [0xEAEF44] (t = 0) into a
    // 16-float matrix at [esp+0x60].
    float cameraParams[16];                                   // lift [esp+0x60]
    CameraParamLerp(cameraParams, g_raceGlobalEF44, 0.0f);    // 0x0061F490

    // Scale the first three components by +0x3B8; the w component is 1.0 or
    // -1.0 when +0x3BF is set (lift 00751682..007516BB).
    cameraParams[0] *= field_3B8;
    cameraParams[1] *= field_3B8;
    cameraParams[2] *= field_3B8;
    float w = 1.0f;                                           // lift [esp+0x24]
    if (flag_3BF != 0)                                       // +0x3BF
        w = kMinusOne;

    // Pose vector: w scaled into x, y/z copied (lift 007516BB..00751701).
    Vec3f pose;                                              // lift [esp+0x10]
    pose.x = w * cameraParams[0];
    pose.y = cameraParams[1];
    pose.z = cameraParams[2];
    float *matrixOverride = reinterpret_cast<float *>(matrix_override_ptr); // +0x3C8
    if (matrixOverride == nullptr)
        matrixOverride = &field_3CC;                          // +0x3CC
    Vec3f poseOut;                                           // lift [esp+0x40]
    TransformVec3Wrapper(&poseOut, &pose, matrixOverride);     // 0x00849D50

    // Build a 4x4 from the interpolated parameters: diagonal 1, translation =
    // transformed pose. Elements [3], [7], [11] are not written - the lift
    // reuses matA's stack slots, so they still hold matA's values.
    float transform[16];                                     // lift [esp+0x60]
    transform[0] = 1.0f;
    transform[1] = 0.0f;
    transform[2] = 0.0f;
    transform[4] = 0.0f;
    transform[5] = 1.0f;
    transform[6] = 0.0f;
    transform[8] = 0.0f;
    transform[9] = 0.0f;
    transform[10] = 1.0f;
    transform[12] = poseOut.x;                                // lift [esp+0x90]
    transform[13] = poseOut.y;                                // lift [esp+0x94]
    transform[14] = poseOut.z;                                // lift [esp+0x98]
    transform[15] = 1.0f;

    // Yaw of the camera offset: helper_00832450 writes {x, y, z} of
    // (subobj_018.position - +0x38C) at [esp+0x44]; the angle is atan2 with
    // the vector's x below z on the x87 stack (lift 0075177E..007517B0).
    float staleSlot20 = 0.0f;                                 // lift [esp+0x20] never written
    float rotationInput[3];                                  // lift [esp+0x44]
    helper_00832450(rotationInput, subobj_018.position);      // 0x00832450
    float angle = Atan2Impl(rotationInput[0], rotationInput[2]); // 0x008F1BDC (_CIatan2)
    Mat4 rotation;                                           // lift [esp+0x38]
    Mat4RotY(&rotation, angle);                               // 0x00838050
    Mat4MulInPlace(&rotation.m[0], transform);                     // 0x005E3EB0

    // subobj_1C0.position = subobj_018.position + transform translation
    // (lift 00751C1B..00751C92).
    subobj_1C0.position[0] = subobj_018.position[0] + transform[12];
    subobj_1C0.position[1] = subobj_018.position[1] + transform[13];
    subobj_1C0.position[2] = subobj_018.position[2] + transform[14];
    // subobj_1C0.target = { [esp+0x20], [esp+0x24], [esp+0x28] }.
    // [esp+0x24] holds rotationInput[2] and [esp+0x28] the +0x3B8 value;
    // [esp+0x20] is never written in this function, so the origin of its
    // value is not established. It is modelled as 0 (staleSlot20).
    subobj_1C0.target[0] = staleSlot20;                        // +0x1CC  NOT ESTABLISHED
    subobj_1C0.target[1] = rotationInput[2];                   // +0x1D0
    subobj_1C0.target[2] = field_3B8;                          // +0x1D4

    // Publish the pose back to the loader's live camera and re-arm the
    // +0x3B4 timer with 35.0 (lift 00751CA1..00751CA8).
    CameraEffectStateCopy(&loader->camera_B98, &subobj_1C0);   // 0x00405160
    field_3B4 = kHeight;                                       // +0x3B4 = 0x00A17A90 (35.0f)
    field_3A8 = kLiveWaitInitValue;                            // +0x3A8 = 0x0098BE38 (5.0f)

    // Release the loader's pending camera when the start latch is set
    // (lift 00751CB0..00751D07).
    if (flag_3BC != 0 && loader->field_EEC != 0) {
        loader->field_EEC = 0;
        loader->pendingCamera = loader;
        if (loader->field_EFC == 0 && 0.0f < loader->field_EF0)
            loader->pendingCamera = &loader->camera_D40;
        if (loader->field_F00 != 0)
            loader->pendingCamera = &loader->camera_9F0;
    }
    SecurityCheckCookie(g_gsCookie);                          // 0x008C68A1
}
// 0x00751880 - advance the LiveWait camera pose by deltaTime.
//
// Only runs while the start latch +0x3BC is clear. +0x3B4 is a countdown;
// while it is positive the pose is left alone. Otherwise the pose is
// recomputed from [0xEAEF44] (camera parameters), the interpolated camera
// position, and the loader's pending camera selection, and +0x374/+0x38C/
// +0x3C0/+0x3B8/subobj_1C0 are updated.
// @lift 00751880
// @this edi
// @class clRaceStateLiveWait
// @branches 21
// @indirect 0
// @extra 0x1C0,0x18,0x378,0x37C,0x3B4,0x3B8,0x3C0,0x3C4,0x3CC
// @delegated 0x1CC,0x1D0,0x1D4
void clRaceStateLiveWait::UpdateCameraPose(float deltaTime)
{
    if (flag_3BC != 0)                                        // +0x3BC
        return;

    // +0x3B4 countdown; the x87 compare returns on unordered or > 0.
    field_3B4 -= deltaTime;                                   // +0x3B4
    if (field_3B4 > 0.0f)                                     // lift 007518D2..007518DB
        return;
    field_3B4 = 0.0f;                                          // +0x3B4

    AppCameraLoaderView *loader =
        reinterpret_cast<AppCameraLoaderView *>(g_attractLoader); // 0x00EAF4B0
    if (loader == nullptr)                                    // lift 007518E7..007518E9
        return;

    clLiveWaitSubBlock *block = reinterpret_cast<clLiveWaitSubBlock *>(g_raceGlobalEF44); // 0x00EAEF44
    int32_t frames = 0;                                        // lift [esp+0xC]
    if (block != nullptr && block->field_04 > 0) {
        // Frame count snapped to a multiple of 60 (0x00A17738 = 60.0).
        frames = FloatToInt(static_cast<float>(block->field_04) / static_cast<float>(kFrameRate)
                            * static_cast<float>(kFrameRate)); // 0x008F1A20
    }

    // +0x3BC = 1 when the pose timer [field_3C0] equals the frame count and
    // +0x3BD is clear; otherwise 0 (lift 00751924..0075194D).
    if (flag_3BD == 0 && FloatToInt(field_3C0) == frames)      // 0x008F1A20
        flag_3BC = 1;                                         // +0x3BC
    else
        flag_3BC = 0;

    // Pose blending block, skipped when +0x3BE is set (lift 0075194D..007519B9).
    if (flag_3BE == 0) {
        field_3C0 += field_3C4;                                // +0x3C0, +0x3C4
        if (static_cast<float>(frames) < field_3C0 && flag_3BD != 0) {
            // Wrap the pose timer into [0, frames) (the lift subtracts in a
            // loop; the exact x87 termination is preserved as a while).
            while (frames != 0 && static_cast<float>(frames) <= field_3C0)
                field_3C0 -= static_cast<float>(frames);
        }
    }

    // Interpolate the camera parameters at t = field_3C0 + 0.5
    // (lift 007519BB..007519D9: 0x00A177D8 = 0.5).
    float interpolated[8];                                    // lift [esp+0x78]
    CameraParamLerp(interpolated, g_raceGlobalEF44,
                    static_cast<float>(field_3C0 + static_cast<float>(kHalfDouble))); // 0x0061F490

    // Scale the interpolated vector by +0x3B8; zero it when +0x3BC is set
    // (lift 007519E2..00751A2C).
    Vec3f camOffset;                                          // lift [esp+0x78]
    camOffset.x = interpolated[0] * field_3B8;
    camOffset.y = interpolated[1] * field_3B8;
    camOffset.z = interpolated[2] * field_3B8;
    if (flag_3BC != 0)
        camOffset.x = camOffset.y = camOffset.z = 0.0f;

    // +0x3BF selects the -1.0 scale (0x00992668) instead of 1.0.
    float scale = 1.0f;                                        // lift [esp+0xC]
    if (flag_3BF != 0)
        scale = kMinusOne;

    // Matrix source: matrix_override_ptr or the inline +0x3CC matrix.
    float *matrixOverride = reinterpret_cast<float *>(matrix_override_ptr); // +0x3C8
    if (matrixOverride == nullptr)
        matrixOverride = &field_3CC;

    // Transform the camera offset by the override matrix
    // (lift 00751A45..00751AA9): out = [esp+0x40], src = [esp+0x10].
    Vec3f transformedOffset;                                  // lift [esp+0x40]
    Vec3f scaledOffset;                                       // lift [esp+0x10]
    scaledOffset.x = scale * camOffset.x;
    scaledOffset.y = camOffset.y;
    scaledOffset.z = camOffset.z;
    TransformVec3Wrapper(&transformedOffset, &scaledOffset, matrixOverride); // 0x00849D50

    // Scale by -1.0 / 6.485... (0x00A17868, 0x00A18388) and round to int.
    float scaled = transformedOffset.x * kMinusOneDouble / kProjectionScale;
    int32_t rounded = FloatToInt(scaled);                      // 0x008F1A20
    if (block->field_04 <= 0)                                  // lift 00751ABC..00751AC8
        rounded = 0;
    else if (block->field_04 > 0)                              // lift 00751ACA..00751ADD
        rounded = FloatToInt(static_cast<float>(block->field_04)
                             / static_cast<float>(kFrameRate)
                             * static_cast<float>(kFrameRate)); // 0x008F1A20

    // field_3C0 clamp against the rounded value (lift 00751AE1..00751AFA):
    // when the rounded value is not greater than +0x3C0 the pose scale is 0.
    if (!(static_cast<float>(rounded) > field_3C0))
        scaled = 0.0f;

    // Camera offset = +0x398 vector scaled by `scaled`, added to +0x374
    // (lift 00751AFA..00751B51).
    field_374 = field_398;                                     // +0x374
    field_378 = field_39C;                                     // +0x378
    field_37C = field_3A0;                                     // +0x37C
    Vec3f arm;
    Vec3f camPos = *reinterpret_cast<Vec3f *>(&field_374);
    SubVec3(&arm, reinterpret_cast<Vec3f *>(&field_398), &camPos); // 0x00410140
    Vec3f scaledArm;                                          // lift [esp+0x24]
    ScaleVec3(&scaledArm, &arm, scaled);                       // 0x0040F960
    Vec3f upOffset;                                           // lift [esp+0x2C]
    AddVec3(&upOffset, &scaledArm, &camPos);                   // 0x0040F9C0

    // Build a 4x4 from upOffset: identity with the vector in the translation
    // row (lift 00751B51..00751BAC).
    Mat4 matrix;                                              // lift [esp+0x78]
    Mat4Identity(&matrix);                                    // 0x0041D9C0
    matrix.m[12] = upOffset.x;
    matrix.m[13] = upOffset.y;
    matrix.m[14] = upOffset.z;

    // Angle between the +0x18 camera position offset and the matrix:
    // helper_00832450 gives a vector, its x/z feed _CIatan2, the angle
    // builds a Y rotation that is multiplied into the matrix
    // (lift 00751BB1..00751C16).
    Vec3f angleVec;                                           // lift [esp+0x2C]
    helper_00832450(reinterpret_cast<float *>(&angleVec), subobj_018.position); // 0x00832450
    float angle = Atan2Impl(angleVec.x, angleVec.z);           // 0x008F1BDC
    Mat4 rotation;                                            // lift [esp+0x38]
    Mat4RotY(&rotation, angle);                                // 0x00838050
    Mat4MulInPlace(&rotation.m[0], matrix.m);                       // 0x005E3EB0

    // subobj_1C0.position = subobj_018.position + matrix translation;
    // subobj_1C0.target = { [esp+0x20] (stale slot), [esp+0x24], [esp+0x28] }
    // (lift 00751C1B..00751C92). [esp+0x20] is never written in this function.
    subobj_1C0.position[0] = subobj_018.position[0] + matrix.m[12];
    subobj_1C0.position[1] = subobj_018.position[1] + matrix.m[13];
    subobj_1C0.position[2] = subobj_018.position[2] + matrix.m[14];
    float staleSlot20 = 0.0f;                                 // lift [esp+0x20] never written
    subobj_1C0.target[0] = staleSlot20;                        // +0x1CC  NOT ESTABLISHED
    subobj_1C0.target[1] = angleVec.z;                         // +0x1D0
    subobj_1C0.target[2] = field_3B8;                          // +0x1D4

    // Publish the camera state and release the loader's pending camera
    // (lift 00751C98..00751D07).
    CameraEffectStateCopy(&loader->camera_B98, &subobj_1C0);   // 0x00405160
    if (flag_3BC != 0 && loader->field_EEC != 0) {
        loader->field_EEC = 0;
        loader->pendingCamera = loader;
        if (loader->field_EFC == 0 && 0.0f < loader->field_EF0)
            loader->pendingCamera = &loader->camera_D40;
        if (loader->field_F00 != 0)
            loader->pendingCamera = &loader->camera_9F0;
    }
    SecurityCheckCookie(g_gsCookie);                          // 0x008C68A1
}
}
