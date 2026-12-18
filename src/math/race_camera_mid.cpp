// ---------------------------------------------------------------------------
// race_camera_mid.cpp - 0x0061CEE0 RaceCameraUpdate, mid-section.
//
// This file finishes the mid-section 0x0061D418..0x0061E93B of the largest
// body of the batch. The earlier sections (0x0061CEE0..0x0061D418) and the
// epilogue (0x0061E994..0x0061E9B8) are reconstructed in
// ../cont-rest3/src/math/math_rest_d.cpp; they are delegated, not repeated.
//
// Conventions (same as the parent batch):
//   * `camF[0xNN/4]` / `ownerF[0xNN/4]` are the exact dword accesses of the
//     lift, with the byte offset kept in the index.
//   * every call edge carries its VA; the register setup the lift shows is
//     written next to it when the callee's argument model is not established.
//   * the x87 blocks are transcribed as named steps. Where the stack model
//     does not decide an operand the comment says NOTE instead of guessing.
//   * branches follow the lift's signedness (jl / jle / jne / jp).
// ---------------------------------------------------------------------------
#include <cstring>
#include "mkdx/math/race_camera.h"
namespace mkdx {
// Constants of the mid-section (VA in the comment).
extern const double kAngleScale3D;   // 0x00A17CE8
extern const double kAngleScale4D;   // 0x00A17750
extern const double kAngleScale5D;   // 0x00A184E8
extern const double kAngleScale6D;   // 0x00A184E0
extern const double kAngleScale8D;   // 0x00A184D8
extern const double kAngleScale9D;   // 0x00A176D8
extern const double kAngleScale10D;  // 0x00A17880
extern const double kAngleScale11D;  // 0x00A17CD8
extern const double kAngleScale12D;  // 0x00A17D20
extern const double kAngleScale13D;  // 0x00A18208
extern const double kAngleScale14D;  // 0x00A184C0
extern const double kAngleScale15D;  // 0x00A176E0
extern const double kAngleScale16D;  // 0x00A17908
extern const double kAngleScale17D;  // 0x00A17A60
extern const double kAngleScale18D;  // 0x00A17A68
extern const double kAngleScale19D;  // 0x00A17CD0
extern const double kAngleScale20D;  // 0x00A179A8
extern const double kAngleScale21D;  // 0x00A17F38
extern const double kAngleScale22D;  // 0x00A176A0
extern const double kAngleScale23D;  // 0x00A184B8
extern const float kAngleScale7D;    // 0x00A17788
extern const float kConstA17774;     // 0x00A17774
extern const float kConstA177AC;     // 0x00A177AC
extern const float kConst98BE38;     // 0x0098BE38
extern const float kConstA184D0;     // 0x00A184D0
extern const float kConstA184C8;     // 0x00A184C8
extern const float kConstA17740;     // 0x00A17740
extern const float kConst996C30;     // 0x00996C30
extern const float kConst992690;     // 0x00992690
extern const float kConst9F5F20;     // 0x009F5F20
extern const float kConst94677C;     // 0x0094677C
extern const Mat4 kMatrix9BC548;     // 0x009BC548 (esi at 0x0061D604)
// NaN test matching the lift's parity meaning (unordered compare).
static bool IsNan(float value) { return value != value; }
// The index at [ebx+0x04] aliases matrix0[1]; the camera stores the record
// index in the same dword as the first matrix row.
static int32_t RecordIndex(RaceCamera *cam)
{
    return reinterpret_cast<int32_t *>(cam->matrix0)[1];
}
// ===========================================================================
// 0x0061CEE0 - race camera update, mid-section
//
// Entry state of the mid-section (0x0061D418):
//   EBX = camera ([ebp+8]), ECX = frame owner (saved at [esp+0x98]),
//   [esp+0xA8] = math singleton, [esp+0x1C]/[esp+0x24] = projection counters,
//   [esp+0x50..0x30] = projection accumulators, [esp+0x28..0x30] = a vector.
//
// The regions reconstructed here, in order:
//   0x0061D418  mode +0x2C5: owner matrix -> +0x1F4..+0x1FC
//   0x0061D45A  x87 select against +0x200, accumulate, normalize
//   0x0061D4C1  basis matrix (two cross products), 0x008386E0, 0x00838840
//   0x0061D6BD  camera mode +0x1C8 (1 / 2 / other) matrix handling
//   0x0061D863  vector updates, +0x180/+0x184 block, record table at +0x04
//   0x0061D9DB  per-index record-table blend (0x78 / 0xA0 / 0xA4 / 0xB8)
//   0x0061DA25  +0x190 loop
//   0x0061DC3B  mode +0x1C8 second test, 0x0061EC60 gate, matrix copy
//   0x0061DCBA  option bits +0x1F0: bit 2, bit 4, bit 1 matrix sections
//   0x0061E224  [ebp+0x18] angle blend
//   0x0061E30C  store into math+0x24, +0x1B0 matrix, vtable object +0x1EC
//   0x0061E3E0  projection, +0x198 accumulation, +0x1D0 block
//   0x0061E67D  +0x2C5 == 0 block: 0x008745D0 pairs, +0x210/+0x2D0
//   0x0061E812  [0x00EAEF40] state machine
//   0x0061E8B9  +0x214 wrap, record stores, release
// ===========================================================================
// @lift 0061CEE0
// @this none   (camera is [ebp+8] in EBX; ECX/ESI/EDI are reused as scratch)
// @branches 66
// @indirect 2
// ===========================================================================
void RaceCameraUpdate0061CEE0(void *cameraArg, void *frameOwner,
                              float arg0C, float arg10, float arg14,
                              uint8_t arg18, float arg1C, float arg20,
                              float arg24)
{
    (void)arg1C;  // [ebp+0x1C] is read by the delegated sections
    RaceCamera *cam = static_cast<RaceCamera *>(cameraArg);
    float *camF = reinterpret_cast<float *>(cam);
    float *ownerF = reinterpret_cast<float *>(frameOwner);
    void *mathRoot = g_mathRoot;                  // [esp+0xA8]

    // Slots of the 0x310 frame. The lift's [esp+0xNN] addresses shift with
    // every push; each block comment repeats the raw offset where it matters.
    // [esp+0x1C] and [esp+0x24] are read both as ints (counters) and as
    // floats (x87 spills), hence the Word union.
    union Word { float f; int32_t i; };
    Word w1C{};
    Word w24{};
    float s14 = 0.0f;                            // [esp+0x14]
    float s18 = 0.0f;                            // [esp+0x18]
    float s20 = 0.0f;                            // [esp+0x20]
    float s94 = 0.0f;                            // [esp+0x94]
    Vec3f v28{};                                // [esp+0x28]
    Vec3f v34{};                                // [esp+0x34]
    Vec3f v40{};                                // [esp+0x40]
    Vec3f v4C{};                                // [esp+0x4C]
    Vec3f v58{};                                // [esp+0x58]
    Vec3f v64{};                                // [esp+0x64]
    Vec3f v70{};                                // [esp+0x70]
    Vec3f v7C{};                                // [esp+0x7C]
    Vec3f v88{};                                // [esp+0x88]
    Vec3f v9C{};                                // [esp+0x9C]
    Mat4 mtxA{};                                // [esp+0xB4]
    Mat4 mtxB{};                                // [esp+0xF4]
    Mat4 mtxC{};                                // [esp+0x134]
    Mat4 v174{};                                // [esp+0x174] matrix, also used as a 3-vector
    Vec3f v254{};                               // [esp+0x254]
    float s1A8 = 0.0f;                           // [esp+0x1A8]
    float s1B4 = 0.0f;                           // [esp+0x1B4]
    float s1B8 = 0.0f;                           // [esp+0x1B8]
    Vec3f v1CC{};                               // [esp+0x1CC]
    uint8_t f1D8 = 0;                            // [esp+0x1D8]
    uint8_t f270 = 0;                            // [esp+0x270] (writer outside this section)
    float projectionTable[0x40]{};               // [esp+0x2E8] (filled before this section)

    // The prologue (SEH frame, 0x310, double cookie) and the first sections
    // are reconstructed in cont-rest3. Their call edges:
    //   Fn61EC60(camera, arg0C)        0x0061EC60  at 0x0061CFF2
    //   Fn41F220(angle delta)          0x0041F220  at 0x0061D019
    //   ScaleVec3 (three calls)        0x0040F960  at 0x0061D08A/9D/B0
    //   SortEntries(sorted, 4, 0xC, comparator 0x00431230, context 0x00625D90)
    //                                 0x008C6920  at 0x0061D10D
    //   TransformVec3                 0x00837BC0  at 0x0061D1B3
    //   Fn8745D0(context, out, source) 0x008745D0  at 0x0061D1E7
    // Globals: g_mathRoot (0x00EAF4B0) and, in the epilogue, g_stackCookie
    // (0x00A57ABC). The projection loop walks the four 3-float constants at
    // 0x009BC518 (stride 0xC) and reads the context at [0xEAEEAC].

    // ---- [0x0061D418] camera mode byte +0x2C5 ---------------------------
    if (cam->field2C5 != 0) {
        // 0x0061D421: the frame owner's 0x40-byte block is copied to mtxB,
        // then three dwords go to +0x1F4..+0x1FC.
        std::memcpy(&mtxB, frameOwner, 0x40);               // rep movsd 0x10
        cam->field1F4.x = ownerF[0x10 / 4];                 // 0x0061D43D
        cam->field1F4.y = ownerF[0x14 / 4];                 // 0x0061D446
        cam->field1F4.z = ownerF[0x18 / 4];                 // 0x0061D44F
    } else {
        // ---- [0x0061D45A] x87 select against +0x200 --------------------
        // fld [ebx+0x200]; fld [esp+0x50]; fcom st(1); parity splits; the
        // ordered path compares again against [ebx+0x200].
        // NOTE: the min/max reading of the sequence is not established; the
        // lift keeps [esp+0x50] on equality and +0x200 otherwise.
        w24.f = (v4C.y == cam->field200) ? v4C.y : cam->field200;

        // 0x0061D497: faddp st(2) -> [esp+0xA0] (y of the 0x9C vector).
        v9C.y += w24.f;

        // 0x0061D48E: signed compare of the projection counter, then either
        // Vec3NormalizeInPlace(&v28) or a raw store of the x87 value.
        if (w1C.i > 0) {
            Vec3NormalizeInPlace(&v28);                    // 0x0061D4AA
        } else {
            // 0x0061D4B3: fst [esp+0x28]; fld1; fstp [esp+0x2c];
            // fstp [esp+0x30]. The surviving st(0) is not modelled (NOTE).
            v28.y = 1.0f;
        }

        // ---- [0x0061D4C1] basis matrix ---------------------------------
        v70 = v28;                                         // 0x61D4C1..D8
        Vec3f ownerVec{ownerF[0], ownerF[1], ownerF[2]};   // [esp+0x4C]
        Vec3CrossOut(&v7C, &v70, &ownerVec);                // 0x0061D504
        v58 = v7C;                                        // [esp+0x58]
        Vec3CrossOut(&v7C, &v58, &v70);                     // 0x0061D52D

        // 0x0061D53E..0x0061D5ED: the 4x4 basis at [esp+0xB4]. Row 0 is the
        // second cross product, row 1 the v28 vector, row 2 the first cross
        // product, row 3 the homogeneous row (the lift writes the entries of
        // row 3 first and the rest later; the final contents are these).
        mtxA.m[0] = v7C.x;   mtxA.m[1] = v7C.y;   mtxA.m[2] = v7C.z;   mtxA.m[3] = 0.0f;
        mtxA.m[4] = v28.x;   mtxA.m[5] = v28.y;   mtxA.m[6] = v28.z;   mtxA.m[7] = 0.0f;
        mtxA.m[8] = v58.x;   mtxA.m[9] = v58.y;   mtxA.m[10] = v58.z;  mtxA.m[11] = 0.0f;
        mtxA.m[12] = 0.0f;   mtxA.m[13] = 0.0f;   mtxA.m[14] = 0.0f;   mtxA.m[15] = 1.0f;

        // 0x0061D5F4: fld1; fstp [esp+0xF4]; then a 16-dword copy
        // [esp+0xB4] -> [esp+0xF4] (mtxA -> mtxB).
        std::memcpy(&mtxB, &mtxA, 0x40);                    // rep movsd 0x10

        // 0x0061D5FF: esi = 0x009BC548, edx = &mtxB; one stack word (line
        // 0x1B7) is released by `add esp, 4` after the call.
        Fn8386E0(&mtxB);                                   // 0x008386E0
        Fn838840(&v9C, 0x1B8);                              // 0x0061D618
        mtxB.m[0x30 / 4] = v9C.x;                           // 0x0061D62E
        mtxB.m[0x34 / 4] = v9C.y;                           // 0x0061D635
        mtxB.m[0x38 / 4] = v9C.z;                           // 0x0061D63C

        if (cam->field1F0 == 0) {
            // ---- 0x0061D655: displacement add --------------------------
            v70 = Vec3f{0.0f, 1.0f, 0.0f};                  // [esp+0x70..0x78]
            // 0x0061D67F: SubVec3(out = &v7C, a = cam+0x1F4, stack words
            // 0x00996C30 (float) and &v70). The callee's argument model is
            // not established beyond the register setup (NOTE).
            SubVec3(&v7C, &cam->field1F4, &v70);            // 0x00410140
            // 0x0061D68A: ScaleVec3(out = &v70, v = v7C, same stack float).
            ScaleVec3(&v70, &v7C, kConst996C30);            // 0x0040F960
            cam->field1F4.x += v70.x;                       // 0x61D691/97
            cam->field1F4.y += v70.y;                       // 0x61D6A0/A6
            cam->field1F4.z += v70.z;                       // 0x61D6AF/B5
        }
    }

    // ---- [0x0061D6BD] camera mode +0x1C8 ---------------------------------
    if (cam->field1C8 == 1) {
        // 0x0061D6C8: 16-dword copy mtxB -> camera+0xF4; +0x20C = st(0).
        std::memcpy(&cam->matrix0F4, &mtxB, 0x40);          // rep movsd 0x10
        cam->field20C = s20;                               // NOTE: source st(0)
    } else if (cam->field1C8 == 2) {
        // 0x0061D6F2: TransformVec3 with ecx = cam+0x1BC, edx = &v7C,
        // pushed &mtxB (the out/src assignment is NOTE).
        TransformVec3(&v7C, &cam->field1BC, mtxB.m);       // 0x00837BC0
        std::memcpy(&mtxA, &mtxB, 0x40);                    // 0x0061D72F
        Fn838840(&v58, 0x1D3);                              // 0x0061D743
        mtxB.m[0x30 / 4] = v58.x;                           // 0x0061D75A
        mtxB.m[0x34 / 4] = v58.y;                           // 0x0061D765
        mtxB.m[0x38 / 4] = v58.z;                           // 0x0061D770
        // 0x0061D793: Fn838240(out = &mtxA, in = &mtxB[1], +0x2C8,
        // 0x00A17774); the returned matrix is copied to camera+0xF4.
        void *rotated = Fn838240(&mtxA, &mtxB.m[1], cam->field2C8,
                                 kConstA17774);
        std::memcpy(&cam->matrix0F4, rotated, 0x40);        // 0x0061D7A8
    } else {
        // ---- [0x0061D7AF] the "other" mode ------------------------------
        // 0x0061D7FF: Fn838240(out = cam+0xF4, in = &mtxB, +0x2C8,
        // 0x00A17774); the result is copied back to camera+0xF4.
        void *rotated = Fn838240(camF + 0xF4 / 4, &mtxB, cam->field2C8,
                                 kConstA17774);
        std::memcpy(&cam->matrix0F4, rotated, 0x40);        // 0x0061D80B
        Fn837340(reinterpret_cast<Vec3f *>(camF + 0xF4 / 4)); // 0x0061D81D
        SubVec3(&v58, reinterpret_cast<Vec3f *>(camF + 0x124 / 4),
                &v70);                                     // 0x0061D831
        Mat4MulVec4(&v7C, &mtxB, &v58);                     // 0x0061D844
        cam->field1BC = v7C;                               // 0x61D84B..5D
    }

    // ---- [0x0061D863] vector updates and angle block ---------------------
    // v34 -= v40 and v64 -= v40 (three components each), then a
    // Mat4MulVec4 against camera+0xF4.
    v34.x -= v40.x;                                        // 0x0061D878
    v34.y -= v40.y;                                        // 0x0061D888
    v34.z -= v40.z;                                        // 0x0061D89A
    v64.x -= v40.x;                                        // 0x0061D8AC
    v64.y -= v40.y;                                        // 0x0061D8B4
    v64.z -= v40.z;                                        // 0x0061D8BC
    Mat4MulVec4(&v70, &cam->matrix0F4, &v40);               // 0x0061D8C4
    camF[0x124 / 4] += v70.x;                               // 0x0061D8D3
    camF[0x128 / 4] += v70.y;                               // 0x0061D8E3
    camF[0x12C / 4] += v70.z;                               // 0x0061D8F3

    // 0x0061D8F9: compare +0x180 against 0 (parity -> 0x0061DACA).
    if (!IsNan(cam->field180)) {
        // 0x0061D91A..0x0061D955: cos(+0x184) and sin(+0x184) scale
        // +0x174 / +0x178 into the 0x40 / 0x44 slots.
        v40.x = cam->field174 * CosImpl(cam->field184);     // 0x008F1C00
        v40.y = cam->field178 * SinImpl(cam->field184);     // 0x008F1BFA
        cam->field180 -= arg0C;                             // 0x0061D97F..8B
        // 0x0061D991: fcomp 0x00A176A0; when the compare is ordered the
        // branch at 0x0061D9A0 stores st(0) (the fldz value) back to +0x180.
        // NOTE: the exact operand of that store is not re-derived.
        if (!IsNan(cam->field180))
            cam->field180 = 0.0f;
    } else {
        // ---- 0x0061DACA: unordered path --------------------------------
        cam->field180 = 0.0f;                              // 0x0061DACC
        // 0x0061DAD2..0x61DB08: blend +0x174 / +0x178 toward the saved
        // values with the saved factor (x87 stack, NOTE).
        float blend174 = (s18 - cam->field174) * s20 + cam->field174;
        float blend178 = (s18 - cam->field178) * s20 + cam->field178;
        cam->field174 = blend174;
        cam->field178 = blend178;
        // 0x0061DB0E..0x61DB1C: cos(+0x184) * blend174 into 0x40,
        // sin(+0x184) * blend178 into 0x44.
        v40.x = CosImpl(cam->field184) * blend174;          // 0x008F1C00
        v40.y = SinImpl(cam->field184) * blend178;          // 0x008F1BFA
        cam->field184 += arg0C;                             // 0x0061DB69
        // 0x0061DB7D: clamp against 0x00A184D0 / 0x00A184C8.
        if (cam->field184 >= kConstA184D0)
            cam->field184 -= kConstA184C8;
    }

    // 0x0061D9A6 / 0x0061DB9C: +0x184 step and clamp.
    cam->field184 += s18;   // st(1), NOTE: the saved x87 value is the 0x18 slot
    if (cam->field184 >= kConstA184D0)
        cam->field184 -= kConstA184C8;

    // ---- [0x0061D9DB] per-index record-table blend -----------------------
    {
        int32_t index = RecordIndex(cam);                    // [ebx+0x04]
        float *row = camF + index * 3;                      // [ebx + eax*4]
        row[0x1E] = (camF[index * 3 + 0x28] + v40.x - row[0x1E])
                    * kConstA17740 + row[0x1E];             // 0x61D9E1..DA01
        row[0x1F] = (camF[index * 3 + 0x29] + v40.y - row[0x1F])
                    * kConstA17740 + row[0x1F];             // 0x61DA0A..DA20
    }

    // ---- [0x0061DA25] the +0x190 loop ------------------------------------
    // 0x0061DBE6 jumps back here; the loop leaves through 0x0061DC3B.
    for (;;) {
        if (!IsNan(cam->field190)) {
            // 0x0061DA3F..0x61DAB2: blend the 0x78 record toward +0x188 and
            // the 0x10 record toward (delta * 0x00A17880 * +0x18C + 0xA8 -
            // 0x10), then consume +0x190. The two blend factors are x87
            // stack values (saved st(4)/st(3)); NOTE.
            int32_t index = RecordIndex(cam);
            float *row = camF + index * 3;
            s18 = cam->field188 - camF[index * 3 + 0x2E];   // 0x61DA45..4C
            row[0x1E] = (s18 + camF[index * 3 + 0x2E] - row[0x1E])
                        * s20 + row[0x1E];                  // 0x61DA5D..6D (factor: saved st(4), NOTE)
            float delta = s18 * static_cast<float>(kAngleScale10D)
                        * cam->field18C + camF[index * 3 + 0x2A]
                        - row[0x04];                        // 0x61DA77..8E
            row[0x04] += w24.f * delta;                     // 0x61DA90..98
            cam->field190 -= s18;                          // 0x61DAA0..AC
            // 0x0061DAB2: fcompp against 0.0; on order, fst [ebx+0x190]
            // and leave the loop (0x0061DAC5 -> 0x0061DC3B).
            break;
        }
        // ---- 0x0061DBEB: the unordered path ----------------------------
        cam->field188 = s20;                               // 0x61DBF1
        cam->field18C = s20;                               // 0x61DBF7
        cam->field190 = s20;                               // 0x61DBFD
        int32_t index = RecordIndex(cam);                    // eax
        camF[index * 3 + 0x1E] =
            (camF[index * 3 + 0x2E] - camF[index * 3 + 0x1E])
            * static_cast<float>(kAngleScale11D) + camF[index * 3 + 0x1E]; // 0x61DC03..1E
        camF[index * 3 + 0x04] =
            (camF[index * 3 + 0x2A] - camF[index * 3 + 0x04])
            * static_cast<float>(kAngleScale11D) + camF[index * 3 + 0x04]; // 0x61DC2C..39
        // 0x0061DBE6: jmp 0x61DA25
    }

    // ---- [0x0061DC3B] second test of camera mode +0x1C8 ------------------
    if (cam->field1C8 != 0) {
        // 0x0061DC42: 16-dword copy camera+0xF4 -> camera+0x134.
        std::memcpy(&cam->matrix134, &cam->matrix0F4, 0x40);
        if (cam->field1C8 == 1) {
            // 0x0061DC60: if +0x1B8 == +0x1B4 then +0x1B8 = +0x1B4 and
            // Fn61EC60(camera, old +0x1B4) is called.
            if (cam->field1B8 == cam->field1B4) {
                cam->field1B8 = cam->field1B4;              // 0x0061DC7C
                Fn61EC60(cam, cam->field1B4);               // 0x0061DC87
            }
            cam->field1B4 = cam->field1B8 = s20;            // 0x61DC8E..9E
            cam->field1C8 = 0;                              // 0x0061DC94
        } else {
            cam->field1C8 = 0;                              // 0x0061DCAB
        }
        // Both paths jump to 0x0061E224.
    } else {
        // ---- [0x0061DCBA] the +0x1F0 option-bit sections ----------------
        // 0x0061DCBC: Fn838240(out = camera+0x134, in = camera+0xF4, v28.z,
        // +0x1A4 * [esp+0x14]) - the stack arguments are read from the push
        // sequence (NOTE on their order).
        Fn838240(camF + 0x134 / 4, camF + 0xF4 / 4, v28.z,
                 cam->field1A4 * s14);                      // 0x0061DCEB
        std::memcpy(&cam->matrix134, &mtxA, 0x40);           // 0x0061DCFA

        if ((cam->field1F0 & 2) != 0) {
            // ---- bit 2: 0x0061DD09 -------------------------------------
            // normalize { +0x134, +0x138 overwritten by 0, +0x13C }, then
            // normalize { +0x114, 0, +0x11C }, then a dot product.
            v28.x = camF[0x134 / 4];
            v28.y = 0.0f;                                   // 0x0061DD27
            v28.z = camF[0x13C / 4];
            Vec3NormalizeCopy(&v7C, &v28);                  // 0x00849C90
            v4C.x = camF[0x114 / 4];
            v4C.y = 0.0f;                                   // 0x0061DD74
            v4C.z = camF[0x11C / 4];
            Vec3NormalizeCopy(&v7C, &v4C);                  // 0x00849C90
            s14 = v7C.x * v7C.x + v7C.y * v7C.y + v7C.z * v7C.z; // 0x61DD85

            mtxA = Mat4{};
            mtxA.m[0] = mtxA.m[5] = mtxA.m[10] = mtxA.m[15] = 1.0f; // 0x61DE02..2E
            // 0x0061DE4A: Mat4RotY(mtxA, s14 * 0x00A17D20), then the returned
            // rotation is multiplied into mtxA (0x005E3EB0).
            Mat4RotY(&mtxA, s14 * static_cast<float>(kAngleScale12D));
            Mat4MulInPlace(&mtxA, &mtxA);
            // 0x0061DE71: Mat4Mul(mtxC, camera+0x134, mtxA).
            Mat4Mul(&mtxC, &cam->matrix134, &mtxA);
            std::memcpy(&cam->matrix134, &mtxC, 0x40);      // 0x0061DE93
            Mat4MulVec4(&v7C, &mtxA, &v88);                 // 0x0061DE95
            SubVec3(&v7C, &cam->field1F4, &v70);            // 0x0061DED4
            ScaleVec3(&v40, &v7C, cam->field200);           // 0x0061DEDF
            cam->field1F4.x += v40.x;                       // 0x61DEE6..EC
            cam->field1F4.y += v40.y;                       // 0x61DEF5..FB
            cam->field1F4.z += v40.z;                       // 0x61DF04..0A
        }

        if ((cam->field1F0 & 4) != 0) {
            // ---- bit 4: 0x0061DF10 -------------------------------------
            // The 0x88 vector and an identity mtxA, then Mat4RotZ with
            // [ebp+0x20] * 0x00A18208.
            v88 = Vec3f{camF[0x88 / 4], camF[0x8C / 4], camF[0x90 / 4]};
            mtxA = Mat4{};
            mtxA.m[0] = mtxA.m[5] = mtxA.m[10] = mtxA.m[15] = 1.0f; // 0x61DF9E..B3
            Mat4RotZ(&mtxA, arg20 * static_cast<float>(kAngleScale13D)); // 0x61DFCE
            Mat4MulInPlace(&mtxA, &mtxA);                   // 0x005E3EB0
            Mat4MulVec4(&v7C, &mtxA, &v88);                 // 0x0061DFFA
            v88 = v7C;                                     // 0x61E016..24 write-back
            if (cam->field1AC == 3) {
                // 0x0061E02D: accumulate the projected vector into +0x1F4.
                SubVec3(&v7C, &cam->field1F4, &v88);        // 0x0061E042
                ScaleVec3(&v70, &v7C, cam->field200);       // 0x0061E04D
                cam->field1F4.x += v70.x;                   // 0x61E054..5F
                cam->field1F4.y += v70.y;                   // 0x61E068..6E
                cam->field1F4.z += v70.z;                   // 0x61E077..7D
                // 0x0061E083: fld [0x00992690] is pushed as an extra
                // argument before the shared accumulation at 0x0061E097.
                w24.f = kConst992690;                      // NOTE: constant
            }
            // 0x0061E097: shared accumulation.
            SubVec3(&v7C, &cam->field1F4, &v88);            // 0x0061E0A4
            ScaleVec3(&v40, &v7C, cam->field200);           // 0x0061E0AF
            cam->field1F4.x += v40.x;                       // 0x61E0B6..BC
            cam->field1F4.y += v40.y;                       // 0x61E0C5..CB
            cam->field1F4.z += v40.z;                       // 0x61E0D4..DA
        }

        if ((cam->field1F0 & 1) != 0) {
            // ---- bit 1: 0x0061E0E0 -------------------------------------
            mtxA = Mat4{};
            mtxA.m[0] = mtxA.m[5] = mtxA.m[10] = mtxA.m[15] = 1.0f; // 0x61E14D..62
            Mat4RotX(&mtxA, arg24 * static_cast<float>(kAngleScale12D)); // 0x61E17D
            Mat4MulInPlace(&mtxA, &mtxA);                   // 0x005E3EB0
            Mat4MulVec4(&v7C, &mtxA, &v88);                 // 0x0061E1A9
            SubVec3(&v7C, &cam->field1F4, &v88);            // 0x0061E1E8
            ScaleVec3(&v40, &v7C, cam->field200);           // 0x0061E1F3
            cam->field1F4.x += v40.x;                       // 0x61E1FA..200
            cam->field1F4.y += v40.y;                       // 0x61E209..20F
            cam->field1F4.z += v40.z;                       // 0x61E218..21E
        }
    }

    // ---- [0x0061E224] angle blend gated by [ebp+0x18] --------------------
    if (arg18 != 0) {
        // 0x0061E22E: if s94 == +0x194, +0x194 = s94.
        if (s94 == cam->field194)
            cam->field194 = s94;                           // 0x0061E246
        // 0x0061E24C: 0x00A184C0 * +0x194 - +0x194.
        s18 = static_cast<float>(kAngleScale14D) * cam->field194
              - cam->field194;
        // 0x0061E25A: ratio = arg10 / arg14, clamped to [0, 1] by the
        // fcom / fld1 sequence (0x0061E262..0x0061E280).
        float ratio = arg14 != 0.0f ? arg10 / arg14 : 0.0f;
        if (!(ratio >= 0.0f)) ratio = 0.0f;                 // 0x0061E26D
        if (!(ratio <= 1.0f)) ratio = 1.0f;                 // 0x0061E27E
        s14 = ratio;                                       // [esp+0x14]
        // 0x0061E290: Fn8F1C0C(ratio); then s94 += result * s18.
        float shaped = Fn8F1C0C(ratio);                     // 0x008F1C0C
        s94 += shaped * s18;                               // 0x0061E2A5..B0
        // 0x0061E2B7: delta = s94 - +0x194; compare with 0x00A176A0 and pick
        // the correction constant (0x009F5F20 or 0x00996C30).
        float delta = s94 - cam->field194;                  // [esp+0x14]
        if (delta == static_cast<float>(kAngleScale22D)) {
            s14 = delta * kConst9F5F20 + cam->field194;     // 0x0061E2D9..E7
        } else {
            s14 = delta * kConst996C30 + cam->field194;     // 0x0061E2EF..FD
        }
    } else {
        s14 = s94;                                         // 0x0061E305
    }
    cam->field194 = s14;                                   // 0x0061E313

    // ---- [0x0061E30C] math store, +0x1B0 matrix, vtable object ----------
    // 0x0061E319: [mathRoot+0x24] = +0x194 * 0x00A17908.
    reinterpret_cast<float *>(mathRoot)[0x24 / 4] =
        cam->field194 * static_cast<float>(kAngleScale16D);
    // 0x0061E31F: 16-dword copy camera+0x134 -> v174.
    std::memcpy(&v174, &cam->matrix134, 0x40);
    if (cam->field1B0 == 1) {
        // 0x0061E34D: +0x1E4 += 0x00A184B8; Mat4RotY then Mat4Mul build
        // the matrix copied back to v174.
        cam->field1E4 += static_cast<float>(kAngleScale23D);
        Mat4RotY(&mtxB, cam->field1E4);                     // 0x00838050
        Mat4Mul(&mtxB, &cam->matrix134, &v174);             // 0x004188E0
        std::memcpy(&v174, &mtxB, 0x40);                    // 0x0061E39E
    }

    // 0x0061E3A0: optional object at +0x1EC, two indirect calls.
    if (cam->field1EC != nullptr) {
        void **vt = *reinterpret_cast<void ***>(cam->field1EC);
        // 0x0061E3BE: call [vtable+4] with (this, arg0C, &v174).
        typedef uint8_t (*Slot1)(void *, float, void *);
        uint8_t accepted = reinterpret_cast<Slot1>(vt[1])(cam->field1EC,
                                                          arg0C, &v174);
        if (accepted != 0 && cam->field1EC != nullptr) {
            // 0x0061E3D4: call [vtable+0] with (this, 1), clear +0x1EC.
            typedef void (*Slot0)(void *, uint32_t);
            reinterpret_cast<Slot0>(vt[0])(cam->field1EC, 1);
            cam->field1EC = nullptr;                        // 0x0061E3D6
        }
    }

    // ---- [0x0061E3E0] projection and +0x198 accumulation -----------------
    TransformVec3(&v7C, &v64, v174.m);                      // 0x0061E3F3 (see NOTE)
    TransformVec3(&v7C, &v34, v174.m);                      // 0x0061E41F (see NOTE)
    AddVec3(&v40, reinterpret_cast<Vec3f *>(camF + 0x198 / 4), &v7C); // 0x0061E42F
    // 0x0061E434: fucomp of +0x1D0; the block runs on the unordered result.
    if (IsNan(cam->field1D0)) {
        // 0x0061E461: Mat4MulVec4(&v7C, camera+0x134, { +0xE8 * +0x1D0,
        // saved, saved }); the projected vector is added to 0x34.. and the
        // second vector { +0xEC * +0x1D0, 0, 0 } is added to 0x64...
        v40 = Vec3f{camF[0xE8 / 4] * cam->field1D0, s18, s18}; // NOTE: two st slots
        Mat4MulVec4(&v7C, &cam->matrix134, &v40);           // 0x00837CA0
        v34.x += v7C.x;                                    // 0x0061E493..9B
        v34.y += v7C.y;                                    // 0x0061E4A2..B8
        v40.x += v7C.z;                                    // 0x0061E4B4..C8
        v40 = Vec3f{camF[0xEC / 4] * cam->field1D0, 0.0f, 0.0f}; // 0x61E4C2..D2
        Mat4MulVec4(&v7C, &cam->matrix134, &v40);           // 0x00837CA0
        v64.x += v7C.x;                                    // 0x0061E4DF..E1
        v64.y += v7C.y;                                    // 0x0061E4E8..EC
        v64.z += v7C.z;                                    // 0x0061E4F3..F7
    }

    // ---- [0x0061E4FF] frame copy and projected-vector compare ------------
    Fn874160(&v1CC, &cam->field230);                        // 0x0061E52A
    if (f1D8 != 0) {
        // 0x0061E540: normalize the 0x64 vector, dot it with the 0x28
        // vector, compare lengths (SqrtF at 0x0061E579 / 0x0061E648).
        SubVec3(&v64, &v64, &v70);                          // 0x00410140
        float lenA = SqrtF(v64.x * v64.x + v64.y * v64.y
                           + v64.z * v64.z);               // 0x00410120
        Vec3NegateOut(&v1CC, &v1CC);                        // 0x0061EE60
        SubVec3(&v64, &v64, &v1CC);                         // 0x00410140
        ScaleVec3(&v70, &v64, lenA);                        // 0x0040F960
        AddVec3(&v70, &v70, &v1CC);                         // 0x0040F9C0
        v34.x += v70.x;                                    // 0x0061E5FC..0F
        v34.y += v70.y;
        v34.z += v70.z;
        SubVec3(&v64, &v64, &v70);                          // 0x00410140
        float lenB = SqrtF(v64.x * v64.x + v64.y * v64.y
                           + v64.z * v64.z);               // 0x00410120
        // 0x0061E65C: fcompp(lenA, lenB); the ordered case copies the 0x28
        // vector over 0x34, the unordered case keeps the 0x34 vector.
        if (!IsNan(lenB) && !IsNan(lenA))                   // 0x0061E663 jp
            v34 = v28;                                     // 0x0061E671..79
    }

    // ---- [0x0061E67D] +0x2C5 == 0 block -----------------------------------
    if (cam->field2C5 == 0) {
        // 0x0061E68A: Fn8745D0(context, &v34, 0x00A17788) and a second
        // Fn8745D0(context, &[esp+0x254], 0x00A17788); the outputs are
        // compared and 0x006383A0 is called on equality / unconditionally.
        void *context = g_contextEAEEAC;                   // 0x00EAEEAC
        Fn8745D0(context, &v34, &kAngleScale7D);            // 0x0061E6A6
        Fn8745D0(context, &v254, &kAngleScale7D);           // 0x0061E6C5
        if (v34.y == v254.x)
            Fn6383A0(&s1B4);                               // 0x0061E6ED (eax = &[esp+0x1B4], NOTE)
        Fn6383A0(&cam->field230);                          // 0x0061E6FF
        if (f1D8 != 0) {
            // 0x0061E712: compare the 0x1B8 slot with 0x00A17F38. When the
            // compare is ordered and 0x00A17A60 equals |v34.y - +0x1B8| the
            // +0x2D0 angle is blended, otherwise it decays by 0x00A179A8.
            if (!IsNan(s1B8)) {
                float diff = v34.y - s1B8;
                if (diff < 0.0f) diff = -diff;              // fabs 0x0061E73A
                if (static_cast<float>(kAngleScale17D) == diff) {
                    bool apply = true;
                    if (cam->field210 != 0) {
                        if (s1A8 + static_cast<float>(kAngleScale19D) != s18)
                            apply = false;                 // 0x0061E77A jnp
                    }
                    if (apply) {
                        cam->field2D0 =
                            (s18 + w24.f - (s18 + cam->field2D0))
                            * static_cast<float>(kAngleScale10D)
                            + cam->field2D0;               // 0x61E780..9E
                    }
                } else {
                    cam->field2D0 *= static_cast<float>(kAngleScale20D); // 0x61E7B8
                }
            }
            // 0x0061E7C2: add the normalized 0x64 direction to v34.
            SubVec3(&v64, &v64, &v70);                      // 0x00410140
            Vec3NormalizeCopy(&v40, &v64);                  // 0x00849C90
            v34.x += v40.x;                                // 0x0061E7F0
            v34.y += v40.y;
            v34.z += v40.z;
        }
    }

    // ---- [0x0061E812] state machine at [0x00EAEF40] ----------------------
    if (g_stateEAEF40 == 1) {
        Fn8745D0(nullptr, &v34, &kAngleScale7D);            // 0x0061E841
        g_stateEAEF40 = 2;                                 // 0x0061E837
        if (f270 != 0) {
            // 0x0061E857..0x61E890: the s1B8 slot is compared with
            // 0x00A17F38, then s1B8 - 0x00A17A68 with s1B4, then s1B4 with
            // +0x214; only a full match stores +0x214 and resets the state.
            if (!IsNan(s1B8)
                && !IsNan(s1B8 - static_cast<float>(kAngleScale18D))
                && (s1B8 - static_cast<float>(kAngleScale18D)) == s1B4
                && s1B4 == cam->field214) {
                cam->field214 = s1B4;                       // 0x0061E895
                g_stateEAEF40 = 1;                         // 0x0061E89B
            }
        } else {
            g_stateEAEF40 = 1;                             // 0x0061E8A9
        }
    } else {
        // 0x0061E8B5: fld [esp+0x38] - the value stays on the x87 stack.
    }

    // ---- [0x0061E8B9] +0x214 wrap and record stores -----------------------
    if (cam->field214 == static_cast<float>(kAngleScale22D)) {
        v34.y = 0.0f - cam->field214;                       // 0x0061E8D2
        cam->field214 = cam->field214 * static_cast<float>(kAngleScale3D); // 0x0061E8DC
        if (!IsNan(cam->field214))
            cam->field214 = 0.0f;                           // 0x0061E8FF
    }
    // 0x0061E909: v34.y = +0x2D0 + v34.y, then the record at 0x34..3C and
    // the block at 0x174 are stored through ESI and EAX.
    v34.y = cam->field2D0 + v34.y;                          // 0x0061E916
    // ESI reaching 0x0061E922 is the last assignment in the lift (camera+0x134
    // at 0x0061E467, inside the 0x1D0 branch); NOTE on the reaching
    // definition. EAX is the math root at [esp+0xA8].
    camF[0x134 / 4] = v34.x;                                // 0x0061E922 [esi]
    camF[0x138 / 4] = v34.y;                                // 0x0061E932 [esi+4]
    camF[0x13C / 4] = v34.z;                                // 0x0061E935 [esi+8]
    float *out = reinterpret_cast<float *>(mathRoot);
    out[0x2C / 4] = kConst94677C;                           // 0x0061E938 [eax+0x2c]
    out[0x00 / 4] = v34.x;                                  // 0x0061E93B
    out[0x04 / 4] = v34.y;                                  // 0x0061E93D
    out[0x08 / 4] = v34.z;                                  // 0x0061E944
    out[0x0C / 4] = v64.x;                                  // 0x0061E94B
    out[0x10 / 4] = v64.y;                                  // 0x0061E952
    out[0x14 / 4] = v64.z;                                  // 0x0061E955
    out[0x18 / 4] = cam->field1F4.x;                        // 0x0061E95E
    out[0x1C / 4] = cam->field1F4.y;                        // 0x0061E967
    out[0x20 / 4] = cam->field1F4.z;                        // 0x0061E977

    // ---- release and tail ------------------------------------------------
    // 0x0061E970..0x0061E98F: ReleaseEntries at [esp+0x2E8], 4 records of
    // 0xC bytes with context 0x00625D90; the count word is first set to -1.
    ReleaseEntries(projectionTable, 4, 0xC,
                   reinterpret_cast<void *>(0x00625D90));   // 0x008C69E3
    // The epilogue (0x0061E994..0x0061E9B7) restores the SEH chain and calls
    // SecurityCheckCookie(g_stackCookie) at 0x0061E9AF.
}
}
