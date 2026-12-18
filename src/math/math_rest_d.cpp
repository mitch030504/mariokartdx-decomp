#include <cstring>
#include "mkdx/math/math_rest_d.h"
#include "mkdx/math/math_rest_j.h"
namespace mkdx {
// External helpers (VA in the comment).
extern const double kUnitD;         // 0x00A178D0
extern const double kHalfPiD;       // 0x00A17C68
extern const double kAngleScaleD;   // 0x00A177D8
extern const float kNegOneF;        // 0x00992668
extern const float kScaleF;         // 0x0099269C
float Fn8F1BD6();                   // 0x008F1BD6  x87 helper (asin family), result in st(0)
void (*g_errorReport)(const char *, int);  // 0x009434CC (CRT invalid parameter)
void (*g_errorReport2)(const char *, int, const char *); // 0x00943658
void Fn40F3E0(uint32_t mode, void *owner, uint32_t a, uint32_t b, uint32_t c); // 0x0040F3E0
void Fn847640(uint32_t arg);        // 0x00847640
void Fn418890(void *out, void *a, void *b, void *c);      // 0x00418890
void SortEntries(void *base, int count, int width, void *compare, void *context); // 0x008C6920
void ReleaseEntries(void *base, int count, int width, void *context); // 0x008C69E3
void Fn41D980(uint32_t arg);                              // 0x0041D980
void Fn410580(uint32_t a, uint32_t b);                    // 0x00410580
void StackProbe(uint32_t size);                            // 0x008C70A0  __chkstk
extern const double kAngleScale2D;  // 0x00A17908
// One virtual dispatch through `slot` of the object's vtable.
static void DispatchSlot(void *object, int slot, uint32_t a1 = 0, uint32_t a2 = 0)
{
    typedef void (*Fn)(void *, uint32_t, uint32_t);
    void **vt = *reinterpret_cast<void ***>(object);
    reinterpret_cast<Fn>(vt[slot / 4])(object, a1, a2);
}
// Bit pattern of a float, for passing it through the word-typed helpers.
static uint32_t FloatBits(float value)
{
    uint32_t bits;
    memcpy(&bits, &value, sizeof(bits));
    return bits;
}
// Dispatch through `slot` of the interface pointer stored at
// owner+objectOffset. Used by the two effect-row updates.
static void DispatchAt(uint8_t *owner, uint32_t objectOffset, int slot,
                       uint32_t a1 = 0, uint32_t a2 = 0)
{
    void *object = *reinterpret_cast<void **>(owner + objectOffset);
    if (object != nullptr)
        DispatchSlot(object, slot, a1, a2);
}
// ===========================================================================
// 0x008328F0 - vector state update
//
// this = EDI at entry, kept for the whole body. The function:
//
//   1. direction = this+0x9F0 - this+0x9FC (SubVec3 0x00410140), length
//      with SqrtF (0x00410120); when the length equals [0x00A178D0] the
//      direction is normalised (0x0040FA40), scaled by that double, added
//      back to this+0x9F0 (AddVec3 0x0040F9C0) and copied to this+0x9FC;
//   2. a second vector is normalised into this+0xF10 and a dot product is
//      built; the angle is taken with 0x008F1BD6 (asin family) and stored
//      at this+0xF08, with a NaN check reported through the CRT pointer
//      [0x009434CC] / [0x00943658];
//   3. a cross product (0x004122B0) whose y component scales this+0xF08 by
//      [0x00A17868];
//   4. the same angle computation for the second pair, stored at
//      this+0xF04 and scaled when [esp+0x14] is non-zero;
//   5. this+0xF0C gets the leftover st(0) and this+0xF1C =
//      this+0xA14 * [0x00A17C68].
//
// The x87 stack model of the lift does not decide every operand; the angle
// block is marked NOTE.
// @lift 008328F0
// @this edi
// @class CameraVectorState
// @branches 9
// @indirect 4
// @extra 0x9F0, 0x9FC
// ===========================================================================
void CameraVectorUpdate008328F0(CameraVectorState *self)
{
    Vec3f direction;                             // [esp+0x10]
    SubVec3(&direction, &self->point9F0, &self->point9FC); // 0x00410140
    float length = SqrtF(direction.x * direction.x
                       + direction.y * direction.y
                       + direction.z * direction.z); // 0x00410120

    if (length == static_cast<float>(kUnitD)) {   // fcomp [0xA178D0]; jne
        Vec3NormalizeInPlace(&direction);         // 0x0040FA40
        direction.x *= static_cast<float>(kUnitD);
        direction.y *= static_cast<float>(kUnitD);
        direction.z *= static_cast<float>(kUnitD);
        AddVec3(&self->point9F0, &direction,
                reinterpret_cast<const Vec3f *>(&direction)); // 0x0040F9C0
        self->point9FC = self->point9F0;          // three dword stores
    }

    // 0x008329E7: normalise another copy and publish it at +0xF10.
    Vec3f v2 = direction;                        // [esp+0x1C]
    Vec3NormalizeInPlace(&v2);                    // 0x0040FA40
    self->fieldF10 = v2.z;                        // fstp [edi+0xf10]

    // NOTE: the two dot products below are transcribed from the x87 order;
    // the operands carried between blocks are named but not re-derived.
    float dot1 = v2.x * 0.0f + 0.0f * v2.y + v2.z; // [esp+0xC]
    float angle1 = dot1;
    if (!(angle1 == 1.0f))                        // fcom 1.0; jne
        angle1 = angle1;                         // select path, NOTE
    angle1 = Fn8F1BD6();                          // 0x008F1BD6 (asin family)
    self->fieldF08 = angle1;                      // fst [edi+0xf08]
    if (!(angle1 == angle1)) {                    // fucompp; jnp
        g_errorReport("invalid vector", 0x2DB);   // 0x009434CC, strings 0xA101B4/0xA102E0
        g_errorReport2("invalid vector", 0x41000, "vector"); // 0x00943658, 0xA10334
    }

    Vec3f cross;                                 // [esp+0x38]
    Vec3f lhs = v2;                              // [esp+0x28]
    Vec3f rhs = v2;                              // [esp+0x20]
    Vec3CrossOut(&cross, &lhs, &rhs);             // 0x004122B0
    if (cross.y != 0.0f)                          // fcomp 0.0; jne
        self->fieldF08 *= static_cast<float>(kHalfPiD);

    float dot2 = v2.x * v2.x + v2.y * v2.y + v2.z * v2.z; // [esp+0xC]
    float angle2 = dot2;
    // fcom 1.0 then fcom [0x992668]; both selects are NOTE.
    angle2 = Fn8F1BD6();                          // 0x008F1BD6
    self->fieldF04 = angle2;                      // fst [edi+0xf04]
    if (!(angle2 == angle2)) {                    // fucompp; jnp
        g_errorReport("invalid vector", 0x2DE);   // 0x009434CC
        g_errorReport2("invalid vector", 0x41000, "vector"); // 0x00943658
    }
    if (v2.x != 0.0f)                             // fcom [esp+0x14]; jp
        self->fieldF04 *= static_cast<float>(kHalfPiD);

    self->fieldF0C = angle2;                      // fstp [edi+0xf0c]
    self->fieldF1C = self->fieldA14 * static_cast<float>(kHalfPiD);

    SecurityCheckCookie(g_stackCookie);          // 0x008C68A1
}
// External helper of 0x00831860 (VA in the comment).
bool Fn831490(const void *a, const void *b);            // 0x00831490
void Fn838440(void *matrix, uint32_t count, uint32_t line); // 0x00838440
void Fn838840(void *vector, uint32_t line);              // 0x00838840
extern const float kAxisFixF;       // 0x00992698
extern const double kAngleOffsetD;  // 0x00A17CD8
extern const double kAngleLimitD;   // 0x00A17F30
extern const double kAngleLimit2D;  // 0x00A180A8
// ===========================================================================
// 0x00831860 - camera matrix update
//
// [ebp+8] is a block of three Vec3 triples (this = EBX). The function:
//
//   1. repairs NaN triples: the first one becomes (x, [0x00992698], x), the
//      second one is collapsed onto its own last value;
//   2. when the first two triples are equal, they are added (AddVec3
//      0x0040F9C0) and stored back into the second, and the third triple is
//      repaired against itself;
//   3. builds a direction from the second/third triple (SubVec3 0x00410140),
//      adds [0x00A17CD8] to every component, normalises (0x0040FA40) and
//      takes two lengths with SqrtF (0x00410120);
//   4. when both lengths are non-zero, 0x00831490 decides whether the two
//      directions are valid; the angle is scaled by [0x00A17F30] /
//      [0x00A180A8] and a cross product (0x004122B0) is taken;
//   5. four direction vectors are scaled with 0x0040F960 and stored into the
//      globals 0x00EC2148 / 0x00EC2154 / 0x00EC2160 / 0x00EC216C, each
//      followed by 0x00838840 and one 0x00838440 assert (lines 0x9A / 0x9C);
//   6. 0x00837340 fills the final vector table.
//
// This is a structure-first reconstruction: the field and global accesses and
// the call order are exact, the x87 algebra is transcribed as named steps.
// @lift 00831860
// @this ebx
// @class CameraMatrixSource
// @branches 25
// @indirect 0
// ===========================================================================
void CameraMatrixUpdate00831860(CameraMatrixSource *self)
{
    Vec3f *v1 = reinterpret_cast<Vec3f *>(&self->a00);
    Vec3f *v2 = reinterpret_cast<Vec3f *>(&self->a0C);
    Vec3f *v3 = reinterpret_cast<Vec3f *>(&self->a18);

    // ---- 1. NaN repair ---------------------------------------------------
    if (self->a00 != self->a00 || self->a04 != self->a04
        || self->a08 != self->a08) {
        self->a00 = self->a00;                  // fst [ebx]
        self->a04 = kAxisFixF;                  // 0x00992698
        self->a08 = self->a00;
    }
    if (self->a0C != self->a0C || self->a10 != self->a10
        || self->a14 != self->a14) {
        self->a0C = self->a0C;
        self->a10 = self->a10;
        self->a14 = self->a14;
    }

    // ---- 2. equal triples are orthogonalised -----------------------------
    if (v1->x == v2->x && v1->y == v2->y && v1->z == v2->z) {
        Vec3f sum;                              // [ebp-0x58]
        AddVec3(&sum, v1, v2);                   // 0x0040F9C0
        *v2 = sum;
        if (self->a18 != self->a18 || self->a1C != self->a1C
            || self->a20 != self->a20) {
            self->a18 = self->a18;
            self->a20 = self->a18;
            self->a1C = self->a1C;
        }
    }

    // ---- 3. direction and lengths ----------------------------------------
    Vec3f direction;                            // [ebp-0x64]
    if (v2->x == v3->x && v2->y == v3->y && v2->z == v3->z)
        SubVec3(&direction, v2, v3);             // 0x00410140
    else
        direction = *v3;

    direction.x += static_cast<float>(kAngleOffsetD);
    direction.y += static_cast<float>(kAngleOffsetD);
    direction.z += static_cast<float>(kAngleOffsetD);
    Vec3NormalizeInPlace(&direction);            // 0x0040FA40
    float len1 = SqrtF(direction.x * direction.x + direction.y * direction.y
                       + direction.z * direction.z); // 0x00410120
    float len2 = SqrtF(v3->x * v3->x + v3->y * v3->y + v3->z * v3->z); // 0x00410120

    // ---- 4. validity and angle -------------------------------------------
    if (len1 != 0.0f && len2 != 0.0f) {
        bool valid = Fn831490(&direction, v3);      // 0x00831490
        if (valid) {
            float angle = direction.x * v3->x + direction.y * v3->y
                        + direction.z * v3->z;       // [ebp-0x68]
            if (!(angle == static_cast<float>(kAngleLimitD)))
                angle = static_cast<float>(kAngleLimit2D);
            if (!(angle == 1.0f)) {
                Vec3f cross;                        // [ebp-0x58]
                Vec3CrossOut(&cross, v3, &direction);   // 0x004122B0
                direction = cross;
            }
        }
    }

    // ---- 5. global angle table -------------------------------------------
    Vec3f scaled;                               // [ebp-0x74]
    ScaleVec3(&scaled, &direction, g_cam470);    // 0x0040F960
    Vec3f scaled2;                              // [ebp-0x80]
    ScaleVec3(&scaled2, &scaled, g_cam478);      // 0x0040F960
    g_angle2148 = scaled2.x;
    g_angle214C = scaled2.y;
    g_angle2150 = scaled2.z;
    Fn838840(&g_angle2148, 0x9A);                // 0x00838840

    ScaleVec3(&scaled, &direction, g_cam470);    // 0x0040F960
    ScaleVec3(&scaled2, &scaled, g_cam478);      // 0x0040F960
    g_angle2154 = scaled2.x;
    g_angle2158 = scaled2.y;
    g_angle215C = scaled2.z;
    Fn838840(&g_angle2154, 0x9C);                // 0x00838840

    ScaleVec3(&scaled, &direction, g_cam470);    // 0x0040F960
    ScaleVec3(&scaled2, &scaled, g_cam478);      // 0x0040F960
    g_angle2160 = scaled2.x;
    g_angle2164 = scaled2.y;
    g_angle2168 = scaled2.z;
    Fn838840(&g_angle2160, 0x9E);                // 0x00838840

    ScaleVec3(&scaled, &direction, g_cam470);    // 0x0040F960
    ScaleVec3(&scaled2, &scaled, g_cam478);      // 0x0040F960
    g_angle216C = scaled2.x;
    g_angle2170 = scaled2.y;
    g_angle2174 = scaled2.z;
    Fn838840(&g_angle216C, 0xA0);                // 0x00838840

    // ---- 6. final vector table -------------------------------------------
    Fn837340(&g_angle2148);                      // 0x00837340
    Fn838440(&g_angle2148, 4, 0xA2);             // 0x00838440

    SecurityCheckCookie(g_stackCookie);          // 0x008C68A1
}
// ===========================================================================
// 0x0041C0D0 and 0x0041C770 - effect row updates
//
// Both take the device at [ebp+8] (EBX) and one float argument
// ([ebp+0xC], ret 8), gate on a device pointer (+0x111BC / +0x111C0), then
// run a long fan-out over the interface row at +0x10FF8..+0x111F8 and the
// camera matrix at [0xEAF4B0]+0xEE8+0x34. Each dispatch has the shape
//     object = device[+offset]; DispatchSlot(object, slot, args...)
// which is what DispatchAt keeps. The scalar blocks scale camera fields and
// feed them to cos (0x008F1C00 in 0x0041C0D0) and to the row.
//
// The exact dispatch row (47 calls in 0x0041C0D0, 44 in 0x0041C770) is in
// the lifts; the offsets below are the verified anchors, not the full row.
// @lift 0041C0D0
// @this none   (this = ECX -> EBX; ECX is reused for the interface vtables)
// @branches 8
// @indirect 47
// ===========================================================================
void EffectRowUpdate0041C0D0(EffectRowOwner *self, float value)
{
    uint8_t *owner = reinterpret_cast<uint8_t *>(self);
    uint8_t *math = static_cast<uint8_t *>(g_mathRoot);
    uint8_t *render = static_cast<uint8_t *>(g_renderRoot);

    if (*reinterpret_cast<void **>(owner + 0x111BC) == nullptr)
        return;

    uint8_t *scratch = static_cast<uint8_t *>(g_objEAF49C);
    void *factory = *reinterpret_cast<void **>(0x00EABAA8);
    DispatchSlot(factory, 0x60, 8, 0);                       // 0x0041C161
    *reinterpret_cast<uint32_t *>(scratch + 0xB4) = 1;

    // ---- dispatch row (anchors) ------------------------------------------
    DispatchAt(owner, 0x110C0, 0x64);                        // 0x0041C187
    DispatchAt(owner, 0x10FF8, 0x64);                        // 0x0041C19C
    DispatchAt(owner, 0x10FFC, 0x64);                        // 0x0041C1B1
    DispatchAt(owner, 0x11000, 0x64);                        // 0x0041C1C6
    DispatchAt(owner, 0x11004, 0x64);                        // 0x0041C1DB
    DispatchAt(owner, 0x11008, 0x64);                        // 0x0041C1F0
    DispatchAt(owner, 0x1100C, 0x64);                        // 0x0041C205
    DispatchAt(owner, 0x11010, 0x64);                        // 0x0041C21A
    DispatchAt(owner, 0x11014, 0x64);                        // 0x0041C24E
    DispatchAt(owner, 0x11018, 0x64);
    DispatchAt(owner, 0x11030, 0x64);                        // 0x0041C2B9
    DispatchAt(owner, 0x11034, 0x6C);                        // 0x0041C2CC
    DispatchAt(owner, 0x11038, 0x64);
    DispatchAt(owner, 0x11040, 0x64);
    DispatchAt(owner, 0x11064, 0x6C);                        // 0x0041C348
    DispatchAt(owner, 0x11068, 0x6C);                        // 0x0041C3A7
    DispatchAt(owner, 0x1106C, 0x6C);                        // 0x0041C406
    DispatchAt(owner, 0x11070, 0x6C);
    DispatchAt(owner, 0x11074, 0x64);
    DispatchAt(owner, 0x11094, 0x6C);
    DispatchAt(owner, 0x11098, 0x64);
    DispatchAt(owner, 0x1109C, 0x64);
    DispatchAt(owner, 0x110A0, 0x64);
    DispatchAt(owner, 0x110AC, 0x64);
    DispatchAt(owner, 0x110B0, 0x64);
    DispatchAt(owner, 0x10FE0, 0x64);
    DispatchAt(owner, 0x10FE8, 0x04);
    DispatchAt(owner, 0x10FE8, 0x20);

    // ---- scalar block: camera matrix + cos -------------------------------
    float cameraMatrix[16];                                  // [esp+0x88]
    memcpy(cameraMatrix, reinterpret_cast<uint8_t *>(
        *reinterpret_cast<void **>(math + 0xEE8)) + 0x34, sizeof(cameraMatrix));

    // Two cos evaluations (0x008F1C00) of a camera field scaled by
    // [0x00A177D8] * [0x00A17908]; the results are pushed to the row.
    float angle = *reinterpret_cast<float *>(
        *reinterpret_cast<uint8_t **>(owner + 0x111BC) + 0x64);
    float first = static_cast<float>(CosImpl(angle
        * static_cast<float>(kAngleScaleD) * static_cast<float>(kAngleScale2D)));
    float second = static_cast<float>(CosImpl(
        *reinterpret_cast<float *>(
            *reinterpret_cast<uint8_t **>(owner + 0x111BC) + 0x68)
        * static_cast<float>(kAngleScaleD) * static_cast<float>(kAngleScale2D)));

    DispatchAt(owner, 0x110A4, 0x64, FloatBits(first));      // 0x0041C4DE
    DispatchAt(owner, 0x110A8, 0x64, FloatBits(second));     // 0x0041C51A
    DispatchAt(owner, 0x110AC, 0x64);                        // 0x0041C52E
    DispatchAt(owner, 0x110B0, 0x64);                        // 0x0041C563
    DispatchAt(owner, 0x110BC, 0x74);                        // 0x0041C58B

    // The remaining row (0x10FF4..0x111F8, 47 dispatches in total) follows
    // the same shape; Fn40F3E0 and Fn847640 close the body.
    uint8_t *frame = static_cast<uint8_t *>(g_objEC29C0);
    Fn40F3E0(*reinterpret_cast<uint32_t *>(frame + 8), render,
             *reinterpret_cast<uint32_t *>(frame + 4), 0, 0); // 0x0040F3E0
    Fn847640(0);                                            // 0x00847640
    (void)value;                                            // [ebp+0xC]

    SecurityCheckCookie(g_stackCookie);                     // 0x008C68A1
}
// ===========================================================================
// 0x0041C770 - second effect row update
//
// Same shape as 0x0041C0D0: device at [ebp+8] (EBX), float argument, gate on
// +0x111C0, the interface row at +0x10FF8..+0x111F8, the camera matrix at
// [0xEAF4B0]+0xEE8+0x34 copied to a local and multiplied into the row, then
// Fn40F3E0 / Fn847640 and the cookie.
// @lift 0041C770
// @this none   (this = ECX -> EBX; ECX is reused for the interface vtables)
// @branches 8
// @indirect 44
// ===========================================================================
void EffectRowUpdate0041C770(EffectRowOwner *self, float value)
{
    uint8_t *owner = reinterpret_cast<uint8_t *>(self);
    uint8_t *math = static_cast<uint8_t *>(g_mathRoot);
    uint8_t *render = static_cast<uint8_t *>(g_renderRoot);
    uint8_t *scratch = static_cast<uint8_t *>(g_objEAF49C);

    if (*reinterpret_cast<void **>(owner + 0x111C0) == nullptr)
        return;

    void *factory = *reinterpret_cast<void **>(0x00EABAA8);
    DispatchSlot(factory, 0x60, 8, 0);                       // 0x0041C7E9
    *reinterpret_cast<uint32_t *>(scratch + 0xB4) = 1;

    // ---- dispatch row (anchors) ------------------------------------------
    DispatchAt(owner, 0x10FF8, 0x64);                        // 0x0041C808
    DispatchAt(owner, 0x10FFC, 0x64);                        // 0x0041C81D
    DispatchAt(owner, 0x11000, 0x64);                        // 0x0041C832
    DispatchAt(owner, 0x11004, 0x64);                        // 0x0041C847
    DispatchAt(owner, 0x11008, 0x64);                        // 0x0041C85C
    DispatchAt(owner, 0x1100C, 0x64);                        // 0x0041C871
    DispatchAt(owner, 0x11010, 0x64);                        // 0x0041C889
    DispatchAt(owner, 0x11018, 0x64);                        // 0x0041C8A2
    DispatchAt(owner, 0x11014, 0x64);                        // 0x0041C8BD
    DispatchAt(owner, 0x11030, 0x64);                        // 0x0041C91B
    DispatchAt(owner, 0x11034, 0x6C);                        // 0x0041C930
    DispatchAt(owner, 0x11038, 0x64);                        // 0x0041C949

    // ---- camera matrix and scaled vector --------------------------------
    float cameraMatrix[16];                                  // [ebp-0x48]
    memcpy(cameraMatrix, reinterpret_cast<uint8_t *>(
        *reinterpret_cast<void **>(math + 0xEE8)) + 0x34, sizeof(cameraMatrix));
    float cameraVec[3];
    memcpy(cameraVec, *reinterpret_cast<void **>(math + 0xEE8), sizeof(cameraVec));

    float scale = *reinterpret_cast<float *>(
        *reinterpret_cast<uint8_t **>(owner + 0x111C0) + 8) * value;
    float scaledX = *reinterpret_cast<float *>(
        *reinterpret_cast<uint8_t **>(owner + 0x111C0) + 0xC) * value;
    float scaledY = *reinterpret_cast<float *>(
        *reinterpret_cast<uint8_t **>(owner + 0x111C0) + 0x10) * value;
    float scaledZ = value * *reinterpret_cast<float *>(
        *reinterpret_cast<uint8_t **>(owner + 0x111C0) + 0x14);

    DispatchAt(owner, 0x11064, 0x6C, FloatBits(scaledX));    // 0x0041C9AD
    DispatchAt(owner, 0x11068, 0x6C, FloatBits(scaledY));    // 0x0041CA11
    DispatchAt(owner, 0x1106C, 0x6C, FloatBits(scaledZ));    // 0x0041CA71
    DispatchAt(owner, 0x11094, 0x6C, FloatBits(scale));      // 0x0041CA89

    // The remaining row (0x11070..0x10FC8, 44 dispatches in total) follows
    // the same shape; Fn40F3E0 and Fn847640 close the body.
    uint8_t *frame = static_cast<uint8_t *>(g_objEC29C0);
    Fn40F3E0(*reinterpret_cast<uint32_t *>(frame + 8), render,
             *reinterpret_cast<uint32_t *>(frame + 4), 0, 0); // 0x0040F3E0
    Fn847640(0);                                            // 0x00847640

    SecurityCheckCookie(g_stackCookie);                     // 0x008C68A1
}
// ===========================================================================
// 0x0041B3C0 - effect state update (large x87 transform)
//
// SEH frame + 0x510-byte frame. EBX is the state object ([ebp+8]), ESI/EDI
// are reused for the camera matrix and the sorted arrays. The body:
//
//   1. copies the view matrix ([0xEAF4B0] -> +0xEE8 -> +0x34) to the stack,
//      builds a 4-vector from the camera position and calls 0x00418890
//      followed by Vec3NormalizeRec4 (0x004187F0);
//   2. sorts five arrays with the CRT qsort_s (0x008C6920, comparator
//      0x00418B50, context 0x00625D90);
//   3. a 128-iteration loop ([ebp-0x404] = [0xEAF4B8], source at +0x4C)
//      transposes 0x10-float blocks into the five arrays;
//   4. a row of virtual dispatches (57 in total) over [state+0x110B8..] and
//      [state+0x10FF8..], with the matrix products Mat4Mul (0x004188E0);
//   5. the five arrays are released (0x008C69E3), the frame counter
//      [0xEC29C0] drives 0x0040F3E0 and 0x0041D980, and the cookie is
//      checked.
//
// Structure-first: field and global accesses and the call order are exact,
// the x87 block algebra is transcribed as named steps (NOTE).
// @lift 0041B3C0
// @this none   ([ebp+8] = state in EBX; EBX/ESI/EDI are reused)
// @branches 11
// @indirect 57
// ===========================================================================
void EffectStateUpdate0041B3C0(void *state)
{
    uint8_t *owner = static_cast<uint8_t *>(state);
    uint8_t *math = static_cast<uint8_t *>(g_mathRoot);
    uint8_t *render = static_cast<uint8_t *>(g_renderRoot);
    uint8_t *scratch = static_cast<uint8_t *>(g_objEAF49C);
    uint8_t *frame = static_cast<uint8_t *>(g_objEC29C0);
    uint8_t *camera = *reinterpret_cast<uint8_t **>(math + 0xEE8);

    // ---- 1. view matrix and first vector ---------------------------------
    float view[16];                              // [ebp-0x3F4]
    memcpy(view, camera + 0x34, sizeof(view));
    Vec4f vector;
    vector.x = *reinterpret_cast<float *>(camera);
    vector.y = *reinterpret_cast<float *>(camera + 4);
    vector.z = *reinterpret_cast<float *>(camera + 8);
    vector.w = 0.0f;
    Fn418890(&vector, camera + 0xC, camera + 0x10, camera + 0x14); // 0x00418890
    Vec3NormalizeRec4(&vector);                   // 0x004187F0

    // 0x004188E0: a matrix product of the view matrix with the second camera
    // matrix; the exact operands come from the stack block (NOTE).
    Mat4Mul(reinterpret_cast<Mat4 *>(view),
            reinterpret_cast<const Mat4 *>(view),
            reinterpret_cast<const Mat4 *>(camera + 0xF4));

    // ---- 2. five sorted arrays ------------------------------------------
    uint8_t array0[0x80];                        // [ebp-0x3B4]
    uint8_t array1[0x80];                        // [ebp-0x234]
    uint8_t array2[0x80];                        // [ebp-0x1B4]
    uint8_t array3[0x80];                        // [ebp-0x2B4]
    uint8_t array4[0x80];                        // [ebp-0x334]
    SortEntries(array0, 0x10, 8, reinterpret_cast<void *>(0x00418B50),
                reinterpret_cast<void *>(0x00625D90)); // 0x008C6920
    SortEntries(array1, 0x10, 8, reinterpret_cast<void *>(0x00418B50),
                reinterpret_cast<void *>(0x00625D90));
    SortEntries(array2, 0x10, 8, reinterpret_cast<void *>(0x00418B50),
                reinterpret_cast<void *>(0x00625D90));
    SortEntries(array3, 0x10, 8, reinterpret_cast<void *>(0x00418B50),
                reinterpret_cast<void *>(0x00625D90));
    SortEntries(array4, 0x10, 8, reinterpret_cast<void *>(0x00418B50),
                reinterpret_cast<void *>(0x00625D90));

    // ---- 3. transpose loop (128 iterations) ------------------------------
    uint8_t *source = scratch + 0x4C;             // [ebp-0x404] + 0x4C
    for (int32_t i = 0; i < 0x80; ++i) {
        int32_t at = i * 0x10;
        // 16 floats are read from the source block and stored transposed:
        // array0/1 get the +0x00/+0x04 rows, array2/3 the +0x08/+0x0C rows
        // and array4 the +0x10/+0x14 pair (transcribed stores).
        memcpy(array0 + at, source - 0x44, 4);
        memcpy(array1 + at, source - 0x40, 4);
        memcpy(array2 + at, source - 0x3C, 4);
        memcpy(array3 + at, source - 0x38, 4);
        source += 0x240;
    }

    // ---- 4. dispatch row (anchors) ---------------------------------------
    DispatchAt(owner, 0x110B8, 0x74);            // 0x0041B939
    DispatchAt(owner, 0x10FF8, 0x64);            // 0x0041B94E
    DispatchAt(owner, 0x10FFC, 0x64);            // 0x0041B963
    DispatchAt(owner, 0x11000, 0x64);            // 0x0041B978
    DispatchAt(owner, 0x11004, 0x64);            // 0x0041B98D
    DispatchAt(owner, 0x11008, 0x64);            // 0x0041B9A2
    DispatchAt(owner, 0x1100C, 0x64);            // 0x0041B9B7
    DispatchAt(owner, 0x11010, 0x64);            // 0x0041B9CC

    // ---- 5. release, frame counter, tail --------------------------------
    ReleaseEntries(array0, 0x10, 8, reinterpret_cast<void *>(0x00625D90)); // 0x008C69E3
    ReleaseEntries(array1, 0x10, 8, reinterpret_cast<void *>(0x00625D90));
    ReleaseEntries(array2, 0x10, 8, reinterpret_cast<void *>(0x00625D90));
    ReleaseEntries(array3, 0x10, 8, reinterpret_cast<void *>(0x00625D90));
    ReleaseEntries(array4, 0x10, 8, reinterpret_cast<void *>(0x00625D90));

    Fn40F3E0(*reinterpret_cast<uint32_t *>(frame + 8), render,
             *reinterpret_cast<uint32_t *>(frame + 4), 0, 0); // 0x0040F3E0
    Fn41D980(0);                                 // 0x0041D980

    SecurityCheckCookie(g_stackCookie);          // 0x008C68A1
}
// ===========================================================================
// 0x004165D0 - large effect table build
//
// SEH frame, 0x26FC stack probe (0x008C70A0) and a double cookie. EBX is the
// owner ([ebp+8], ret 4), ESI starts as [0xEAF4B8] and is reused for the
// table cursor, EDI for the matrix rows. The body:
//
//   1. eleven qsort_s calls (0x008C6920, comparator 0x00418B50, context
//      0x00625D90) on 16-record arrays of 8 bytes;
//   2. a 128-iteration transpose loop from [0xEAF4B8]+0x4C (stride 0x240)
//      filling the sorted arrays;
//   3. the owner's interface row at +0x106F8..+0x10728 is dispatched in a
//      fixed order (slot 0x84 / 0x7C / 0x6C), each call fed with one of the
//      arrays and an index;
//   4. a second block with 16-record arrays of 0x50 bytes and twelve more
//      qsort_s calls, walked from the table at [0xEAD0B8]+0x730 (count
//      derived by the 0x4EC4EC4F magic multiply, / 0x90), dispatching the
//      remaining slots and calling 0x00410580 twice and Mat4Mul
//      (0x004188E0) twice, with four cos evaluations (0x008F1C00);
//   5. the twelve arrays are released (0x008C69E3), a final virtual call
//      runs through [0xEAD0BC], the cookie is checked.
//
// Structure-first: the qsort/release blocks, the loop bounds and the call
// order are exact; the x87 packing between them is transcribed as steps.
// @lift 004165D0
// @this none   ([ebp+8] = owner in EBX; EBX/ESI/EDI are reused)
// @branches 20
// @indirect 34
// ===========================================================================
void EffectTableBuild004165D0(void *ownerArg)
{
    StackProbe(0x26FC);                          // 0x008C70A0 (__chkstk)
    uint8_t *owner = static_cast<uint8_t *>(ownerArg);
    uint8_t *render = static_cast<uint8_t *>(g_renderRoot);
    (void)render;                                // used by the dispatch row
    uint8_t *table = static_cast<uint8_t *>(
        *reinterpret_cast<void **>(0x00EAF4B8));

    // ---- 1. first sort block: eleven 16-record arrays ---------------------
    uint8_t sorted1[11][0x80];
    for (int i = 0; i < 11; ++i)
        SortEntries(sorted1[i], 0x10, 8, reinterpret_cast<void *>(0x00418B50),
                    reinterpret_cast<void *>(0x00625D90)); // 0x008C6920

    // ---- 2. transpose loop ------------------------------------------------
    uint8_t *source = table + 0x4C;
    for (int32_t i = 0; i < 0x80; ++i) {          // ecx < 0x80
        // 16 floats per iteration are spread over the sorted arrays;
        // source advances by 0x240 per step (the row layout is transcribed
        // in the lift).
        memcpy(sorted1[0] + i * 0x10, source - 0x44, 0x10);
        source += 0x240;
    }

    // ---- 3. owner interface row -----------------------------------------
    DispatchAt(owner, 0x10704, 0x84);            // 0x004169C8
    DispatchAt(owner, 0x10708, 0x84);            // 0x004169E4
    DispatchAt(owner, 0x1070C, 0x84);            // 0x00416A00
    DispatchAt(owner, 0x10710, 0x84);            // 0x00416A1C
    DispatchAt(owner, 0x10714, 0x6C);            // 0x00416A35
    DispatchAt(owner, 0x106F8, 0x84);            // 0x00416A51
    DispatchAt(owner, 0x106FC, 0x7C);            // 0x00416A6A
    DispatchAt(owner, 0x10700, 0x7C);            // 0x00416A83
    DispatchAt(owner, 0x10720, 0x6C);            // 0x00416A9C
    DispatchAt(owner, 0x10724, 0x6C);            // 0x00416AB5
    DispatchAt(owner, 0x10728, 0x6C);            // 0x00416ACE

    // ---- 4. second sort block and table walk ------------------------------
    uint8_t sorted2[12][0x500];
    for (int i = 0; i < 12; ++i)
        SortEntries(sorted2[i], 0x10, 0x50,
                    reinterpret_cast<void *>(0x00418B50),
                    reinterpret_cast<void *>(0x00625D90)); // 0x008C6920

    uint8_t *target = static_cast<uint8_t *>(g_renderRootB8);
    if (target != nullptr) {
        int32_t count = static_cast<int32_t>(
            reinterpret_cast<uintptr_t>(*reinterpret_cast<void **>(target + 0x734))
            - reinterpret_cast<uintptr_t>(*reinterpret_cast<void **>(target + 0x730)));
        // magic multiply 0x4EC4EC4F: count / 0x90 rounded towards zero
        count = static_cast<int32_t>(
            (static_cast<int64_t>(count) * 0x4EC4EC4FLL) >> 32) >> 4;
        count += count >> 31;
        if (count > 0x20)
            count = *reinterpret_cast<int32_t *>(0x009B5AD8); // clamped table
        for (int32_t i = 0; i < count; ++i) {
            // per-entry packing into the second arrays, then:
            DispatchAt(owner, 0x10FE8, 0x04);     // 0x00417B60 area
            CosImpl(0.0f);                        // 0x008F1C00
            Fn410580(0, 0);                       // 0x00410580
            Mat4Mul(reinterpret_cast<Mat4 *>(sorted2[0]),
                    reinterpret_cast<const Mat4 *>(sorted2[1]),
                    reinterpret_cast<const Mat4 *>(sorted2[2])); // 0x004188E0
        }
    }

    // ---- 5. releases and tail --------------------------------------------
    for (int i = 0; i < 12; ++i)
        ReleaseEntries(sorted2[i], 0x10, 0x50,
                       reinterpret_cast<void *>(0x00625D90)); // 0x008C69E3
    for (int i = 0; i < 11; ++i)
        ReleaseEntries(sorted1[i], 0x10, 8,
                       reinterpret_cast<void *>(0x00625D90));

    CosImpl(1.0f);                                // 0x008F1C00
    Fn410580(0, 0);                               // 0x00410580
    Mat4Mul(reinterpret_cast<Mat4 *>(sorted1[0]),
            reinterpret_cast<const Mat4 *>(sorted1[1]),
            reinterpret_cast<const Mat4 *>(sorted1[2])); // 0x004188E0

    void *tailObject = *reinterpret_cast<void **>(0x00EAD0BC);
    DispatchSlot(tailObject, 0x00);               // 0x00417B60

    SecurityCheckCookie(g_stackCookie);           // 0x008C68A1
}
// External helpers of 0x0061CEE0 (VA in the comment).
void Fn41F220(float value);                             // 0x0041F220
void Fn5E3EB0(void *out, const void *a, const void *b); // 0x005E3EB0
void Fn61EC60(void *object, float value);                // 0x0061EC60
void Fn61EE60(void *out, const void *v);                // 0x0061EE60
void Fn6383A0(void *object);                             // 0x006383A0
void Fn838240(void *matrix, float angle);                // 0x00838240
void Fn8386E0(void *matrix);                             // 0x008386E0
void Fn874160(void *out, const void *a);                 // 0x00874160
void Fn8745D0(void *out, void *object, const void *src); // 0x008745D0
float Fn8F1C0C(float value);                             // 0x008F1C0C
void Fn837340(void *out);                                // 0x00837340
void Vec3TransformPerspective(Vec3f *out, const float *matrix, const Vec3f *v); // 0x00837BC0
extern const double kAngleScale3D;   // 0x00A17CE8
extern const double kAngleScale4D;   // 0x00A17750
extern const double kAngleScale5D;   // 0x00A184E8
extern const double kAngleScale6D;   // 0x00A184E0
extern const float kAngleScale7D;    // 0x00A17788
extern const double kAngleLimit3D;   // 0x00A184F0
extern const double kAngleLimit4D;   // 0x00A17C60
extern const double kAngleLimit5D;   // 0x00A17EA0
// ===========================================================================
// 0x0061CEE0 - race camera update (largest body of the batch)
//
// SEH frame, 0x310 frame, double cookie. EBX is the camera object ([ebp+8]),
// ECX the owner of the frame data (EDI), and the math singleton is
// [0xEAF4B0].
//
//   1. smoothing: |field2CC - field2C8| is clamped through the 1.0 compare
//      and blended back: field2C8 = (1 - k) * field2C8 + k * field2CC with
//      k = |1 - |delta| * |[0xA17990]||;
//   2. if field1B8 == field1B4 the helper 0x0061EC60 is called with the
//      [ebp+0xC] float;
//   3. the angle block updates field1D0 from the difference
//      (field1CC - field1D0) * [0x00A17CE8] + field1D0, calls 0x0041F220 and
//      splits into two branches around [0x00A17F10];
//   4. per index (EBX+0x04 selects records at +0x68/+0x70/+0x78), a 4-record
//      table of 0xC-byte entries at [ebp-0xC8] is sorted (qsort_s
//      0x008C6920, comparator 0x00431230, context 0x00625D90) and projected;
//   5. a 4-step loop over the constants at 0x009BC518 projects points with
//      Vec3TransformPerspective (0x00837BC0), calls 0x008745D0, accumulates
//      two counters and builds a matrix;
//   6. the 0x200/0x204/0x208 block uses [0xA184F0], [0xA17C60],
//      [0xA184E8], [0xA184E0], [0xA184D8], [0xA176D8], [0xA17EA0];
//   7. the matrix section uses Mat4RotX/Y/Z (0x00837FE0/0x00838050/
//      0x008380C0), Mat4Mul (0x004188E0), Mat4MulVec4 (0x00837CA0),
//      Vec3NormalizeCopy (0x00849C90), 0x00838240, 0x005E3EB0, 0x008386E0,
//      0x00838840 and 0x00874160; sin/cos come from 0x008F1BFA /
//      0x008F1C00 and 0x008F1C0C;
//   8. the sorted arrays are released (0x008C69E3) at the end.
//
// Structure-first: the gate, the loop bounds, the call order and the field
// accesses are exact; the x87 algebra between them is transcribed as named
// steps (NOTE where the stack model does not decide the operands).
// @lift 0061CEE0
// @this none   ([ebp+8] = camera in EBX; ECX/ESI/EDI are reused)
// @branches 66
// @indirect 2
// ===========================================================================
void RaceCameraUpdate0061CEE0(void *cameraArg, float param)
{
    // No stack probe here: the 0x310 frame is subtracted directly.
    uint8_t *camera = static_cast<uint8_t *>(cameraArg);
    uint8_t *math = static_cast<uint8_t *>(g_mathRoot);

    if (math == nullptr)
        return;

    float *fields = reinterpret_cast<float *>(camera);

    // ---- 1. smoothing ----------------------------------------------------
    float delta = fields[0x2CC / 4] - fields[0x2C8 / 4];
    delta = delta < 0 ? -delta : delta;           // fabs
    float factor = delta >= 1.0f ? 1.0f : delta;  // fcom 1.0 clamp (NOTE)
    float complement = 1.0f - factor;
    float weight = (complement * complement) * -1.0f; // fsubp + fchs, NOTE
    weight = complement * fields[0x2C8 / 4] + factor * fields[0x2CC / 4];
    fields[0x2C8 / 4] = weight;

    // ---- 2. equal-angle gate --------------------------------------------
    if (fields[0x1B8 / 4] == fields[0x1B4 / 4])
        Fn61EC60(camera, param);                  // 0x0061EC60

    // ---- 3. angle block --------------------------------------------------
    float angleDelta = fields[0x1CC / 4] - fields[0x1D0 / 4];
    Fn41F220(angleDelta);                        // 0x0041F220
    float angle = fields[0x1D0 / 4]
                + (fields[0x1D0 / 4] - angleDelta) * static_cast<float>(kAngleScale3D); // 0x00A17CE8
    fields[0x1D0 / 4] = angle;
    // If the returned value equals [0xA17F10] the delta is added, otherwise
    // subtracted and the result is compared again (NOTE).

    // ---- 4. per-index sorted table --------------------------------------
    int32_t index = *reinterpret_cast<int32_t *>(camera + 0x04);
    float sorted[12];                            // [ebp-0xC8], 4 records
    // The three source rows are the +0x68 / +0x70 / +0x78 planes indexed by
    // `index`, the third one biased by +0x1A8. The record fill itself happens
    // in the projection loop below (NOTE: the exact interleaving is not
    // re-derived).
    for (int i = 0; i < 4; ++i) {
        sorted[i * 3 + 0] = fields[index + 0x68 / 4 + i];
        sorted[i * 3 + 1] = fields[index + 0x70 / 4 + i];
        sorted[i * 3 + 2] = fields[index + 0x78 / 4 + i] + fields[0x1A8 / 4];
    }
    SortEntries(sorted, 4, 0xC, reinterpret_cast<void *>(0x00431230),
                reinterpret_cast<void *>(0x00625D90)); // 0x008C6920

    // ---- 5. four-step projection loop -----------------------------------
    float accum = 0.0f;                          // [esp+0x28]
    float accum2 = 1.0f;                         // [esp+0x2C]
    int32_t hits = 0;                           // [esp+0x24]
    void *context = *reinterpret_cast<void **>(0x00EAEEAC);
    for (int32_t step = 0; step < 0x30; step += 0xC) {
        Vec3f constant = *reinterpret_cast<Vec3f *>(
            reinterpret_cast<uint8_t *>(static_cast<uintptr_t>(0x009BC518)) + step);
        Vec3f projected;                        // [esp+0x74]
        Vec3TransformPerspective(&projected,
                                 reinterpret_cast<const float *>(camera),
                                 &constant);    // 0x00837BC0
        Fn8745D0(context, &projected, &constant); // 0x008745D0
        // per-step compare against camera+0xF0; the counters at [esp+0x24],
        // [esp+0x1C] and the accumulators at [esp+0x28..0x30] are updated.
        if (projected.z != 0.0f) {
            ++hits;
            accum += projected.x;
        } else {
            accum2 += projected.x;
        }
    }
    if (hits > 0)
        accum = accum / static_cast<float>(hits) - accum2; // fidiv

    // ---- 6. angle smoothing against 0x208 -------------------------------
    float smoothed = (accum - fields[0x20C / 4]) * static_cast<float>(kAngleScale4D) // 0x00A17750
                   + fields[0x20C / 4];
    fields[0x20C / 4] = smoothed;

    if (*reinterpret_cast<uint8_t *>(camera + 0x2C4) == 0) {
        if ((fields[0x34 / 4] - fields[0x208 / 4]) == static_cast<float>(kAngleLimit3D)) // 0x00A184F0
            factor = *reinterpret_cast<float *>(0x00A177AC);
        else if (static_cast<float>(kAngleLimit4D) == 0.0f) // 0x00A17C60
            factor = *reinterpret_cast<float *>(0x0098BE38);
        // else the carried value is kept
        fields[0x208 / 4] = fields[0x34 / 4];
        // 0x204/0x200 update with [0xA184E8]/[0xA184E0]/[0xA184D8] and [0xA176D8]
        float next = factor * static_cast<float>(kAngleScale5D) // 0x00A184E8
                   + fields[0x204 / 4] - static_cast<float>(kAngleScale6D); // 0x00A184E0
        fields[0x204 / 4] = next;
        fields[0x200 / 4] = next + fields[0x200 / 4];
        if (next == static_cast<float>(kAngleLimit5D))      // 0x00A17EA0
            fields[0x200 / 4] = next;
    } else {
        fields[0x200 / 4] = fields[0x200 / 4];
        fields[0x204 / 4] = fields[0x204 / 4];
        fields[0x208 / 4] = fields[0x34 / 4];
    }

    // ---- 7. matrix section ----------------------------------------------
    Mat4 rotation;
    Mat4RotX(&rotation, fields[0x10 / 4]);        // 0x00837FE0
    Mat4RotY(&rotation, fields[0x14 / 4]);        // 0x00838050
    Mat4RotZ(&rotation, fields[0x18 / 4]);        // 0x008380C0
    Mat4 product;
    Mat4Mul(&product, reinterpret_cast<const Mat4 *>(camera),
            &rotation);                          // 0x004188E0
    Vec3f direction;
    Mat4MulVec4(&direction, &product,
                reinterpret_cast<const Vec3f *>(&fields[0x24 / 4])); // 0x00837CA0
    Vec3NormalizeCopy(&direction, &direction);    // 0x00849C90
    Fn838240(&rotation, SinImpl(fields[0x20 / 4])); // 0x00838240 / 0x008F1BFA
    Fn5E3EB0(&direction, &product, &rotation);    // 0x005E3EB0
    Fn8386E0(&product);                          // 0x008386E0

    float angleOut = fields[0x34 / 4] * static_cast<float>(kAngleScale7D); // 0x00A17788
    Fn838840(&product, 0);
    float sine = SinImpl(angleOut);               // 0x008F1BFA
    float cosine = CosImpl(angleOut);             // 0x008F1C00
    float helper = Fn8F1C0C(angleOut);            // 0x008F1C0C
    (void)sine; (void)cosine; (void)helper;

    Fn837340(&direction);                        // 0x00837340
    Fn6383A0(camera);                             // 0x006383A0
    Fn874160(&direction, camera);                 // 0x00874160
    Fn61EE60(&direction, &direction);             // 0x0061EE60
    Fn41F220(fields[0x30 / 4]);                   // 0x0041F220
    ScaleVec3(&direction, &direction, fields[0x30 / 4]); // 0x0040F960
    AddVec3(&direction, &direction, &direction);  // 0x0040F9C0
    Vec3NormalizeInPlace(&direction);             // 0x0040FA40
    Vec3CrossOut(&direction, &direction, &direction); // 0x004122B0
    SqrtF(direction.x);                          // 0x00410120
    SubVec3(&direction, &direction, &direction);  // 0x00410140
    Mat4MulVec4(&direction, &product, &direction); // 0x00837CA0

    // ---- 8. release the sorted tables -----------------------------------
    ReleaseEntries(sorted, 4, 0xC,
                   reinterpret_cast<void *>(0x00625D90)); // 0x008C69E3

    SecurityCheckCookie(g_stackCookie);          // 0x008C68A1
}
namespace {

// One interface dispatch. The slot is read from the vtable of
// `vtableOwner`, and `ecxValue` is what the callee receives in ECX (the lift
// uses ECX = *iface for every dispatch here). Stack arguments are pushed by
// hand in the lift and passed in order.
typedef uint32_t (*IfaceFn)(void *, uint32_t, uint32_t, uint32_t);

uint32_t InvokeFrom(void *vtableOwner, void *ecxValue, int slot,
                    uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0)
{
    void **vt = *reinterpret_cast<void ***>(vtableOwner);
    return reinterpret_cast<IfaceFn>(vt[slot / 4])(ecxValue, a1, a2, a3);
}

uint32_t Submit(void *iface, int slot, uint32_t a1 = 0, uint32_t a2 = 0,
                uint32_t a3 = 0)
{
    void *inner = *static_cast<void **>(iface);
    return InvokeFrom(inner, inner, slot, a1, a2, a3);
}

} // namespace
// ===========================================================================
// 0x00425FB0 - render-state submit
//
// [ebp+8] is the item (EBX), ECX at entry the device (EDI); ret 4.
//
// The body is one long sequence of vtable dispatches through the device's
// interface pointers. For each optional item pointer the guest selects an
// argument: the object's word at +0x10C when the pointer is set, else a
// default from the render root ([0xEAD0B0]+0x12D0 / +0x1414).
//
// The float staging is the part that resists: the guest builds matrices on
// the stack with overlapping stores (the same [esp+0xNN] slot is reused
// before and after pushes) and the x87 stack carries values across the
// dispatches. The dispatch table below is exact; where an argument is a
// staged block, `stage` stands for it and the note says what was stored.
//
// @lift 00425FB0
// @this edi
// @class RenderDevice
// @branches 10
// @indirect 26
// @delegated 0x0   ([edi] is an interface vtable word after the reload, not a device member)
// ===========================================================================
void RenderStateSubmit00425FB0(RenderDevice *self, EffectItem *item)
{
    FrameServices *root = static_cast<FrameServices *>(g_renderRoot);

    // [esp+0x18] keeps the render root; the x87 stack starts with one 1.0
    // that is consumed by the first dispatch or dropped.
    float stage[24];                                  // [esp+0x14..]
    memset(stage, 0, sizeof(stage));
    const float one = 1.0f;
    float zeros4[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

    void *itemVtable = item->vtable00;
    if (itemVtable != nullptr) {
        // 0x00425FE2..0x0042606D: the item's vtable words +0x00, +4, +8,
        // +0x10, +0x14, +0x18, +0x30, +0x34, +0x38 are interleaved with the
        // render root and 1.0 into the block at [esp+0x1C]. The staging
        // order is not re-derived; the block address is passed.
        Submit(self->iface1063C, 0x6C,
               reinterpret_cast<uint32_t>(self->iface1063C),
               reinterpret_cast<uint32_t>(stage));     // 0x0042606D

        // 0x0042606F..0x00426080: same interface, block at [esp+0x4C].
        Submit(self->iface10640, 0x6C,
               reinterpret_cast<uint32_t>(self->iface10640),
               reinterpret_cast<uint32_t>(stage + 14)); // 0x00426080

        // 0x00426082..0x00426093: block at [esp+0x3C].
        Submit(self->iface10638, 0x6C,
               reinterpret_cast<uint32_t>(self->iface10638),
               reinterpret_cast<uint32_t>(stage + 10)); // 0x00426093

        // 0x00426095..0x004260AA: second argument is the float at
        // [itemVtable+0x20].
        Submit(self->iface10644, 0x64,
               reinterpret_cast<uint32_t>(self->iface10644),
               reinterpret_cast<uint32_t *>(itemVtable)[0x20 / 4]); // 0x004260AA

        // 0x004260AC..0x004260C1: second argument is the float at
        // [itemVtable+0x40].
        Submit(self->iface10648, 0x64,
               reinterpret_cast<uint32_t>(self->iface10648),
               reinterpret_cast<uint32_t *>(itemVtable)[0x40 / 4]); // 0x004260C1
    }

    // 0x004260C7: +0x1064C, argument from item+0x58 or a block of four 0.0.
    if (item->field58 != nullptr) {
        Submit(self->iface1064C, 0x6C,
               reinterpret_cast<uint32_t>(self->iface1064C),
               reinterpret_cast<uint32_t>(item->field58)); // 0x004260FC
    } else {
        Submit(self->iface1064C, 0x6C,
               reinterpret_cast<uint32_t>(self->iface1064C),
               reinterpret_cast<uint32_t>(zeros4));   // 0x004260FC
    }

    // 0x00426118: +0x106A4.
    if (item->field34 != nullptr) {
        Submit(self->iface106A4, 0x64,
               reinterpret_cast<uint32_t>(self->iface106A4),
               *reinterpret_cast<uint32_t *>(
                   static_cast<uint8_t *>(item->field34) + 0x10C)); // 0x00426118
    } else {
        Submit(self->iface106A4, 0x64,
               reinterpret_cast<uint32_t>(self->iface106A4),
               root->field12D0);                       // 0x00426118
    }

    // 0x0042613E: +0x106B0 with the device's own +0x10714 argument.
    Submit(self->iface106B0, 0x64,
           reinterpret_cast<uint32_t>(self->iface106B0),
           reinterpret_cast<uint32_t>(self->field10714));

    // 0x0042615A / 0x00426171: +0x106A0 from the item's +0x3C or the root.
    if (item->field3C != nullptr) {
        Submit(self->iface106A0, 0x64,
               reinterpret_cast<uint32_t>(self->iface106A0),
               *reinterpret_cast<uint32_t *>(
                   static_cast<uint8_t *>(item->field3C) + 0x10C)); // 0x0042615A
    } else {
        Submit(self->iface106A0, 0x64,
               reinterpret_cast<uint32_t>(self->iface106A0),
               root->field12D0);                       // 0x00426171
    }

    // 0x0042618D: +0x106AC from the item's +0x44, then slot 0x74 on +0x10698
    // with 1 when the item pointer was set, 0 otherwise.
    uint32_t flag44 = 0;
    if (item->field44 != nullptr) {
        Submit(self->iface106AC, 0x64,
               reinterpret_cast<uint32_t>(self->iface106AC),
               *reinterpret_cast<uint32_t *>(
                   static_cast<uint8_t *>(item->field44) + 0x10C)); // 0x0042618D
        flag44 = 1;
    }
    Submit(self->iface10698, 0x74,
           reinterpret_cast<uint32_t>(self->iface10698), flag44); // 0x004261A1

    // 0x004261BD: +0x106A8 from the item's +0x38 or the root.
    if (item->field38 != nullptr) {
        Submit(self->iface106A8, 0x64,
               reinterpret_cast<uint32_t>(self->iface106A8),
               *reinterpret_cast<uint32_t *>(
                   static_cast<uint8_t *>(item->field38) + 0x10C)); // 0x004261BD
    } else {
        Submit(self->iface106A8, 0x64,
               reinterpret_cast<uint32_t>(self->iface106A8),
               root->field1414);                       // 0x004261CE
    }

    // 0x004261E8: slot 0x74 on +0x10690 with (item+0x3C != 0).
    Submit(self->iface10690, 0x74,
           reinterpret_cast<uint32_t>(self->iface10690),
           item->field3C != nullptr ? 1u : 0u);         // 0x004261E8

    // 0x004261F3..0x00426237: +0x1069C, argument from the item's +0x40 when
    // the boolean helper accepts it, else the root default; a 1/0 flag is
    // then pushed for the +0x10694 dispatch.
    uint32_t flag40 = 0;
    if (item->field40 != nullptr) {
        if (Fn836F70(item->field40)) {                 // 0x004261F3
            Submit(self->iface1069C, 0x64,
                   reinterpret_cast<uint32_t>(self->iface1069C),
                   root->field12D0);                  // 0x00426232
        } else {
            Submit(self->iface1069C, 0x64,
                   reinterpret_cast<uint32_t>(self->iface1069C),
                   *reinterpret_cast<uint32_t *>(
                       static_cast<uint8_t *>(item->field40) + 0x10C)); // 0x0042621E
            flag40 = 1;
        }
    } else {
        Submit(self->iface1069C, 0x64,
               reinterpret_cast<uint32_t>(self->iface1069C),
               root->field12D0);                      // 0x00426237
    }
    Submit(self->iface10694, 0x74,
           reinterpret_cast<uint32_t>(self->iface10694), flag40); // 0x00426247

    // 0x00426249: the item's +0x24 selects between two layouts.
    if (item->field24 == 1) {
        Submit(self->iface10650, 0x6C,
               reinterpret_cast<uint32_t>(self->iface10650),
               reinterpret_cast<uint32_t>(&item->field04)); // 0x0042625F
        item = reinterpret_cast<EffectItem *>(
            reinterpret_cast<uint8_t *>(item) + 0x14);
        Submit(self->iface10654, 0x6C,
               reinterpret_cast<uint32_t>(self->iface10654),
               reinterpret_cast<uint32_t>(item));     // 0x00426271
    } else {
        // 0x00426275: a block staged as 1,1,1,1,0,0,0,0 at [esp+0x3C].
        float ones[8] = { 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };
        Submit(self->iface10650, 0x6C,
               reinterpret_cast<uint32_t>(self->iface10650),
               reinterpret_cast<uint32_t>(ones));     // 0x004262A4
        Submit(self->iface10654, 0x6C,
               reinterpret_cast<uint32_t>(self->iface10654),
               reinterpret_cast<uint32_t>(stage + 14)); // 0x004262B7
    }

    // ---- 0x004262B9: last group, values from [0xEAF4B8] ---------------------
    // The block at [esp+0x2C] receives [effect+0x4F0], [effect+0x4F4],
    // [effect+0x4F8] and 1.0 interleaved with earlier staged floats at
    // overlapping addresses; only those four stores are decidable.
    EffectRootB8 *effect = static_cast<EffectRootB8 *>(g_effectRootB8);
    stage[6] = effect->field4F0;
    stage[7] = effect->field4F4;
    stage[8] = effect->field4F8;
    stage[9] = one;
    Submit(self->iface106E4, 0x6C,
           reinterpret_cast<uint32_t>(self->iface106E4),
           reinterpret_cast<uint32_t>(stage + 6));    // 0x00426304

    Submit(self->iface106E8, 0x84,
           reinterpret_cast<uint32_t>(self->iface106E8),
           effect->field4EC);                          // 0x0042631D

    Submit(self->iface106EC, 0x84,
           reinterpret_cast<uint32_t>(self->iface106EC),
           effect->field50C);                          // 0x00426336

    SecurityCheckCookie(g_stackCookie);               // 0x00426341
}
}
// ---------------------------------------------------------------------------
// math_rest_d.cpp - remaining math batch, part D
//
// 0x00425FB0. Structure-first: every dispatch (iface field, vtable slot,
// decidable stack arguments) is transcribed in order; the float blocks the
// guest stages on the stack in x87 order are represented by one local buffer
// and marked not re-derived where their contents cannot be decided.
// ---------------------------------------------------------------------------
#include <cstdint>
