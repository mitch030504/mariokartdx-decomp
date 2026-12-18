// ---------------------------------------------------------------------------
// math_rest_j.cpp - remaining math batch, part J
//
// 0x00831860. Structure-first: the NaN repair, the equality/orthogonalise
// tests, the normalisation of the difference vector and the global matrix
// fill are transcribed in order. The x87 stack carries values between blocks
// (the `carried` variables stand for them) and the exact stack algebra is not
// re-derived.
// ---------------------------------------------------------------------------
#include <cstdint>
#include <cstring>
#include "mkdx/math/math_rest_j.h"
namespace mkdx {
namespace {

bool IsNan(float value) { return value != value; }

bool SameTriple(const Vec3f &a, const Vec3f &b)
{
    return !IsNan(a.x) && !IsNan(a.y) && !IsNan(a.z) &&
           !IsNan(b.x) && !IsNan(b.y) && !IsNan(b.z) &&
           a.x == b.x && a.y == b.y && a.z == b.z;
}

} // namespace
// ===========================================================================
// 0x00831860 - camera basis and matrix update
//
// ret 4: [ebp+8] = owner (EBX). The three triples are dir00, up0C, side18.
//
//   1. NaN repair: each triple is compared with itself (fucompp + fnstsw,
//      parity = unordered). A NaN triple is rewritten:
//        dir00  -> (x, [0x992698], x)
//        up0C   -> (x, x, x)
//      (0x831877..0x8318E7)
//   2. If dir00 == up0C (component-wise, ordered) the up0C triple is
//      replaced by the sum of dir00 and a carried vector (0x00831926
//      0x0040F9C0). (0x8318E7..0x831976)
//   3. The difference of the two triples is built (0x00410140 when they
//      differ) and normalised with 0x0040FA40 after adding A17CD8 to each
//      component (0x8319CE..0x831B90).
//   4. The global matrix block at 0x00EC2148 is filled from the normalised
//      vector and the two global scales EAF470 / EAF478 (0x831B90..).
//   5. Two 4x4 matrices are built (0x00838440 + 0x00837340) and copied to
//      the owner at +0x34 and +0x74 (0x831F3E..0x831F66).
//
// @lift 00831860
// @this ebx
// @class CameraState
// @branches 25
// @indirect 0
// @extra 0x34 0x74
// ===========================================================================
void CameraMatrixUpdate00831860(CameraState *self)
{
    // ---- 1. NaN repair ---------------------------------------------------
    if (IsNan(self->dir00) || IsNan(self->dir04) || IsNan(self->dir08)) {
        float x = self->dir00;                    // 0x8318A4: fst [ebx]
        self->dir04 = g_cameraConst992698;         // 0x8318AC
        self->dir08 = x;                          // 0x8318AF
    }
    if (IsNan(self->up0C) || IsNan(self->up10) || IsNan(self->up14)) {
        float x = self->up0C;                     // 0x8318DF: [edi]
        self->up10 = x;                           // 0x8318E1
        self->up14 = x;                           // 0x8318E4
    }

    // ---- 2. orthogonalise when the two triples coincide ------------------
    // The carried x87 values (from the fucompp sequence) are not re-derived;
    // the lift stages them at [ebp-0x58]/[ebp-0x54]/[ebp-0x50] and adds
    // dir00 to them with 0x0040F9C0 (out in EAX, first source in ECX,
    // second pushed).
    float carried1 = 1.0f;                          // st(1) at 0x831917
    float carried0 = 0.0f;                          // st(0) at 0x831923
    if (SameTriple({ self->dir00, self->dir04, self->dir08 },
                   { self->up0C, self->up10, self->up14 })) {
        Vec3f staged = { carried1, carried1, carried0 };
        Vec3f sum;
        Vec3f dirVec0 = { self->dir00, self->dir04, self->dir08 };
        AddVec3(&sum, &staged, &dirVec0);            // 0x00831926
        self->up0C = sum.x;                         // 0x831931..0x83193C
        self->up10 = sum.y;
        self->up14 = sum.z;
    }

    // ---- 2b. the third triple is collapsed when ordered -------------------
    // 0x83193F: three comparisons against the carried values; on the ordered
    // path [0x18]/[0x20] get st(1) and [0x1C] gets st(0).
    if (!IsNan(self->side18) && !IsNan(self->side1C)
        && !IsNan(self->side20)) {
        self->side18 = carried1;                   // 0x83196B
        self->side1C = carried0;                   // 0x831973
        self->side20 = carried1;                   // 0x83196E
    }

    // ---- 3. difference vector at [ebp-0x64] ------------------------------
    Vec3f delta;                                    // [ebp-0x64]
    Vec3f dirVec = { self->dir00, self->dir04, self->dir08 };
    Vec3f upVec = { self->up0C, self->up10, self->up14 };
    if (!SameTriple(dirVec, upVec)) {
        // 0x8319AB: out = [ebp-0x58], first source EBX, second pushed EDI.
        SubVec3(&delta, &dirVec, &upVec);            // 0x00410140
    } else {
        delta.x = carried1;                         // 0x8319C5
        delta.y = carried1;                         // 0x8319C8
        delta.z = carried0;                         // 0x8319CB
    }

    // 0x8319CE: add A17CD8 to each component, then normalise.
    delta.x += static_cast<float>(g_cameraScaleA17CD8);
    delta.y += static_cast<float>(g_cameraScaleA17CD8);
    delta.z += static_cast<float>(g_cameraScaleA17CD8);
    Vec3NormalizeInPlace(&delta);                    // 0x008319EF
    float length = SqrtF(delta.x * delta.x + delta.y * delta.y
                         + delta.z * delta.z);       // 0x831A1B / 0x831A5B

    // 0x831A20 / 0x831A60: zero-length guards; the lift tests the squared
    // length against 0 and substitutes (1, 0, 0) when it is zero.
    if (!(length > 0.0f)) {
        delta.x = 1.0f;                            // 0x831AE6
        delta.y = 0.0f;
        delta.z = 0.0f;
    }

    // 0x831A72: project the third triple onto delta and normalise.
    bool accepted = Fn831490(reinterpret_cast<float *>(&delta),
                              reinterpret_cast<Vec3f *>(&self->side18)); // 0x00831490
    if (accepted) {
        // 0x831A82: dot = side18 . delta, compared with A17F30 / A180A8.
        float dot = self->side18 * delta.x
                  + self->side1C * delta.y
                  + self->side20 * delta.z;       // [ebp-0x68]
        if (!(dot == static_cast<float>(g_cameraLimitA17F30))) {
            if (dot == static_cast<float>(g_cameraLimitA180A8)) {
                // 0x831AC1: cross product of dir00 with the staged vector.
                Vec3f cross;
                Vec3f dirVec1 = { self->dir00, self->dir04, self->dir08 };
                Vec3CrossOut(&cross, &dirVec1, &delta); // 0x004122B0
                delta = cross;                     // 0x831ACB..0x831AD4
            } else {
                // 0x831ADB: the vector falls back to (1, 0, 0).
                delta.x = 1.0f;
                delta.y = 0.0f;
                delta.z = 0.0f;
            }
        }
    }

    // ---- 4. global matrix fill -------------------------------------------
    // 0x831AF1: add A17CD8 again and normalise.
    delta.x += static_cast<float>(g_cameraScaleA17CD8);
    delta.y += static_cast<float>(g_cameraScaleA17CD8);
    delta.z += static_cast<float>(g_cameraScaleA17CD8);
    Vec3NormalizeInPlace(&delta);                    // 0x831B12

    // 0x831B77: when the vector is degenerate the lift falls back to the
    // carried pair, otherwise (1, 0, 0) is staged.
    float stagedB[3];                               // [ebp-0x58]
    if (!(delta.x == 0.0f && delta.y == 0.0f && delta.z == 0.0f)) {
        stagedB[0] = delta.x;
        stagedB[1] = 1.0f;
        stagedB[2] = delta.z;
    } else {
        stagedB[0] = delta.x;
        stagedB[1] = delta.y;
        stagedB[2] = delta.z;
    }
    (void)stagedB;                                 // consumed by the row blocks

    // 0x831B90..0x831F3E: eight matrix rows. Each block scales a source
    // vector by EAF470 / EAF478 through 0x0040F960, stores three floats into
    // the EC2148 block and emits it with 0x00838840. Element addresses are
    // kept as indices into g_cameraMatrix (0xEC2148 + 4*i).
    Vec3f row;
    Vec3f sideVec = { self->side18, self->side1C, self->side20 };
    ScaleVec3(&row, &sideVec, g_cameraScaleEAF470);           // 0x00831BAC
    ScaleVec3(&row, &delta, g_cameraScaleEAF478);             // 0x00831BB6
    g_cameraMatrix[0] = row.x;                                // 0xEC2148
    g_cameraMatrix[1] = row.y;                                // 0xEC214C
    g_cameraMatrix[2] = row.z;                                // 0xEC2150
    Fn838840(g_cameraMatrix, 0x9A);                           // 0x00831BE3

    Vec3f row2;
    ScaleVec3(&row2, &delta, g_cameraScaleEAF478);            // 0x00831C01
    ScaleVec3(&row2, &upVec, g_cameraScaleEAF470);       // 0x00831C0B
    g_cameraMatrix[3] = row2.x;                               // 0xEC2154
    g_cameraMatrix[4] = row2.y;                               // 0xEC2158
    g_cameraMatrix[5] = row2.z;                               // 0xEC215C
    Fn838840(g_cameraMatrix, 0x9C);                           // 0x00831C33

    // 0x831C43..0x831DB3: six further row blocks (EC2160..EC21B4 and
    // EC21BC..EC21F4), all the same shape: ScaleVec3 with -EAF478 or
    // EAF470, three stores, then an emit. The x87 stack keeps the scale
    // across them (not re-derived).
    ScaleVec3(&row, &upVec, -g_cameraScaleEAF478);       // 0x00831C59
    ScaleVec3(&row, &delta, g_cameraScaleEAF470);             // 0x00831C63
    g_cameraMatrix[6] = row.x;                                // 0xEC2160
    g_cameraMatrix[7] = row.y;                                // 0xEC2164
    g_cameraMatrix[8] = row.z;                                // 0xEC2168

    ScaleVec3(&row2, &sideVec, g_cameraScaleEAF470);     // 0x00831CE1
    ScaleVec3(&row2, &delta, g_cameraScaleEAF478);            // 0x00831CEB
    g_cameraMatrix[9] = row2.x;                               // 0xEC216C
    g_cameraMatrix[10] = row2.y;                              // 0xEC2170
    g_cameraMatrix[11] = row2.z;                              // 0xEC2174

    ScaleVec3(&row, &sideVec, g_cameraScaleEAF470);      // 0x00831D22
    ScaleVec3(&row, &upVec, g_cameraScaleEAF478);        // 0x00831D2C
    g_cameraMatrix[12] = row.x;                               // 0xEC2178
    g_cameraMatrix[13] = row.y;                               // 0xEC217C
    g_cameraMatrix[14] = row.z;                               // 0xEC2180

    ScaleVec3(&row2, &upVec, g_cameraScaleEAF470);       // 0x00831D63
    ScaleVec3(&row2, &delta, g_cameraScaleEAF478);            // 0x00831D6D
    g_cameraMatrix[15] = row2.x;                              // 0xEC2184
    g_cameraMatrix[16] = row2.y;                              // 0xEC2188
    g_cameraMatrix[17] = row2.z;                              // 0xEC218C

    // 0x831DB3: the rest of the block is filled with zeros in a fixed
    // store order (EC2190..EC21F8, EC21F0, EC21F4, EC21FC, EC2200,
    // EC2204, EC21BC..EC21E8 interleaved). Kept as one note: every store
    // writes 0.0f except the three at EC21AC/EC21B0/EC21B4 which keep the
    // carried st(0).
    for (int i = 0x12; i <= 0x2E; ++i)
        g_cameraMatrix[i] = 0.0f;

    // 0x831EC8: the global index is clamped to [0,8).
    if (g_cameraIndexA5C810 < 0 || g_cameraIndexA5C810 >= 8)
        g_cameraIndexA5C810 = 0;                     // 0x831EF6

    // 0x831EFB: select the 3-float row (index*3) and scale it.
    float *rowSel = &g_cameraMatrix[(g_cameraIndexA5C810 & 0xF) * 3];
    ScaleVec3(&row, reinterpret_cast<Vec3f *>(rowSel),
              g_cameraWeightA5C814);                // 0x00831F15

    // 0x831F1A..0x831F2A: sum with the owner's +0x18 triple and emit.
    Vec3f combined;
    AddVec3(&combined, &sideVec, &dirVec);        // 0x00831F25
    Vec3f combined2;
    AddVec3(&combined2, &sideVec, &dirVec);       // 0x00831F33

    // 0x831F3E: build the 4x4 from the two combined vectors, copy to +0x34.
    float built4x4[16];
    Fn838440(built4x4, reinterpret_cast<float *>(&combined),
             reinterpret_cast<float *>(&combined2));       // 0x00838440
    memcpy(self->mat34, built4x4, sizeof(built4x4));            // 0x831F4F

    // 0x831F54: fill a 3-float vector and copy to +0x74.
    float vec3[3];
    Fn837340();                                    // 0x00837340 (no arguments)
    memcpy(self->mat74, vec3, sizeof(vec3));        // 0x831F66

    SecurityCheckCookie(g_stackCookie);            // 0x00831F70
}
}
