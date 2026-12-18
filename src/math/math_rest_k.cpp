// ---------------------------------------------------------------------------
// math_rest_k.cpp - remaining math batch, part K
//
// 0x008330E0. Structure-first: the three SubVec3 calls, the squared lengths,
// the ratio computation with its [0,1] clamps, the two output pointers and
// the final closest-point/distance block are transcribed. Where the x87 stack
// drives a comparison the lift's test is written out (parity = unordered).
// ---------------------------------------------------------------------------
#include <cstdint>
#include <cstring>
#include "mkdx/math/math_rest_k.h"
namespace mkdx {
// ===========================================================================
// 0x008330E0 - closest point between a segment and a point
//
// Stack arguments (cdecl, ret with no operand):
//   [ebp+8]  Vec3f* a      (also read as address)
//   [ebp+0xC] Vec3f* b      (EBX)
//   [ebp+0x10] Vec3f* c
//   [ebp+0x14] float*  tOut
//   [ebp+0x18] float*  distOut
//   EAX at entry is pushed by the first call; its role is not established.
//
// The body:
//   1. v18 = b - a, v30 = b - c, v24 = b - a   (0x00410140 three times);
//   2. squared lengths of v18 ([ebp-8]) and v30 ([ebp-4]), dot(v24, v30)
//      ([ebp-0xC]);
//   3. if the v18 length differs from A17E28 the ratio t = -dot / |v30|^2 is
//      computed and clamped to [0,1] (unordered keeps the lift path);
//   4. t is written through +0x14, a distance through +0x18;
//   5. closest point = v18 + v30 * t; the squared distance is returned on
//      the x87 stack (0x00833467..0x008334F5).
//
// @lift 008330E0
// @this none   (five stack arguments, no thiscall register)
// @branches 15
// @indirect 0
// ===========================================================================
float ClosestPoint008330E0(const Vec3f *a, const Vec3f *b, const Vec3f *c,
                           float *tOut, float *distOut)
{
    Vec3f v18;                                        // [ebp-0x18]
    Vec3f v30;                                        // [ebp-0x30]
    Vec3f v24;                                        // [ebp-0x24]

    // 0x008330F1: EAX is pushed before the first call (its incoming value).
    SubVec3(&v18, a, b);                               // 0x00410140
    SubVec3(&v30, b, c);                               // 0x00410140
    SubVec3(&v24, b, a);                               // 0x00410140

    // 0x00833112: squared length of v18 ([ebp-8]).
    float lenSq18 = v18.x * v18.x + v18.y * v18.y + v18.z * v18.z;
    // 0x00833130: squared length of v30 ([ebp-4]).
    float lenSq30 = v30.x * v30.x + v30.y * v30.y + v30.z * v30.z;
    // 0x00833156: dot(v24, v30) ([ebp-0xC]).
    float dot = v24.x * v30.x + v24.y * v30.y + v24.z * v30.z;

    // 0x0083316E: compare lenSq18 with A17E28 (parity = unordered).
    if (lenSq18 != g_collisionRadiusA17E28) {
        // 0x0083318D..0x008331A2: the ratio is -dot / lenSq30 when the
        // comparison is ordered, otherwise lenSq30 is used as-is.
        float ratio;
        if (lenSq30 == 0.0f) {
            ratio = lenSq30;
        } else {
            ratio = -dot / lenSq30;                   // [ebp-0xC]
        }

        // 0x008331FD..: clamp against 1.0 then 0.0; the unordered branch
        // keeps the value.
        if (ratio == 1.0f) {
            ratio = 1.0f;                            // 0x00833223 path
        } else if (ratio != 1.0f) {
            if (ratio == 0.0f) {
                ratio = 0.0f;                        // 0x008332B3 path
            }
            *tOut = ratio;                           // 0x0083322B / 0x008332BB
        }
    } else {
        // 0x0083324C: when lenSq18 equals the limit the ratio is
        // -dot / lenSq30 with the same clamps.
        float ratio = lenSq30 == 0.0f ? lenSq30 : -dot / lenSq30;
        if (ratio == 1.0f) {
            ratio = 1.0f;
        } else if (ratio != 1.0f) {
            if (ratio == 0.0f)
                ratio = 0.0f;
            *tOut = ratio;                           // 0x008332D5
        }
    }

    // 0x00833467: closest point = v18 + v30 * t.
    Vec3f scaled;
    ScaleVec3(&scaled, &v30, *tOut);                   // 0x00833476
    Vec3f closest;
    AddVec3(&closest, &v18, &scaled);                  // 0x00833484
    // The two output triples are written through EDI and ESI.
    Vec3f outA = closest;
    Vec3f outB;
    SubVec3(&outB, &v30, &closest);                    // 0x008334CE
    (void)outA;
    (void)outB;

    // 0x008334D3: squared distance returned on the x87 stack.
    float squared = outB.x * outB.x + outB.y * outB.y + outB.z * outB.z;
    *distOut = squared;                               // 0x0083349F / 0x008334F5

    // 0x00833440: MaxFloat is used on one path (two staged floats).
    if (squared != 0.0f)
        squared = MaxFloat(squared, 0.0f);             // 0x0040F7E0

    return squared;
}
}
