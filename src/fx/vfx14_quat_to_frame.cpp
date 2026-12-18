// vfx14_quat_to_frame.cpp - B14-fx continuation 14, group `vfx`.
// 00859FC0: quaternion -> 4x4 frame matrix.
//
// The x87 chain was decoded from the PE opcodes (tools/x87exact.py), because
// the lift elides every `fxch` in this body (0x859FE0, 0x859FFC, 0x85A01B,
// 0x85A032, 0x85A03C, 0x85A05F, 0x85A06F, 0x85A084, 0x85A088, 0x85A09B,
// 0x85A0AB, 0x85A0B5, 0x85A0C0, 0x85A0C4, 0x85A0C8) and mislabels the
// non-pop `fmul st(i)` form, which is what made the operand order
// undecidable. With the true stream the entries are fully determined:
//
//   s = (float)(2.0 / len2)                    // 0xA176E0 is the double 2.0
//   m[0]  = 1 - (z*s*z + y*s*y)                 m[1]  = z*s*w + y*s*x
//   m[2]  = z*s*x - y*s*w                      m[3]  = 0
//   m[4]  = y*s*x - z*s*w                      m[5]  = 1 - (z*s*z + x*s*x)
//   m[6]  = x*s*w + z*s*y                      m[7]  = 0
//   m[8]  = z*s*x + y*s*w                      m[9]  = z*s*y - x*s*w
//   m[10] = 1 - (x*s*x + y*s*y)                m[11] = 0
//   m[12..14] = 0                             m[15] = 1
//
// With s = 2/|q|^2 these are the textbook quaternion rotation entries with
// the sign of w flipped (equivalently the transpose of the usual row-vector
// matrix). Which convention the consumers expect is not established here.
#include "mkdx/fx/vfx14.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 00859FC0 vfx_frame_from_quat_00859FC0   [reconstructed]
// ABI: EAX = quaternion (moved to ESI), EDI = output matrix, no stack args.
// 00859EC0 returns the float sum of squares of the four components.
// @lift 00859FC0
// @this -   (EAX carries the quaternion, EDI the output)
// @branches 0
// @indirect 0
// @delegatedGlobals 0xA176E0
void vfx_frame_from_quat_00859FC0(VfxQuat *q, VfxFrameMatrix *out)
{
    const float len2 = guest::clNamCamSelectScene__helper_00859EC0(q);
    const float s = static_cast<float>(2.0 / static_cast<double>(len2));

    // Component * s products, computed and spilled exactly as the body does.
    const float xs = q->x * s;   // [ebp-8]  at 00859FE2
    const float ys = q->y * s;   // [ebp-4]  at 00859FEA
    const float zs = q->z * s;   // [ebp-0xC] at 00859FF0
    const float xx = q->x * xs;  // [ebp-0x20] at 00859FFE
    const float xy = q->y * xs;  // [ebp-0x18] at 0085A006
    const float xz = q->z * xs;  // [ebp-0x1C] at 0085A00E
    const float yy = q->y * ys;  // [ebp-0x10] at 0085A01D
    const float yz = q->z * ys;  // [ebp-8]  at 0085A025 (reused slot)
    const float zz = q->z * zs;  // [ebp-0xC] at 0085A034 (reused slot)
    const float xw = xs * q->w;  // [ebp-0x24] at 0085A03E
    const float yw = ys * q->w;  // [ebp-4]  at 0085A044 (reused slot)
    const float zw = zs * q->w;  // [ebp-0x14] at 0085A04A

    out->m[0x0] = 1.0f - (zz + yy);   // 0085A061
    out->m[0x1] = zw + xy;            // 0085A071
    out->m[0x2] = xz - yw;            // 0085A07C
    out->m[0x3] = 0.0f;               // 0085A081
    out->m[0x4] = xy - zw;            // 0085A08A
    out->m[0x5] = 1.0f - (zz + xx);   // 0085A09D
    out->m[0x6] = xw + yz;            // 0085A0A8
    out->m[0x7] = 0.0f;               // 0085A0AD
    out->m[0x8] = xz + yw;            // 0085A0B7
    out->m[0x9] = yz - xw;            // 0085A0BD
    out->m[0xA] = 1.0f - (xx + yy);   // 0085A0CA
    out->m[0xB] = 0.0f;               // 0085A0CD
    out->m[0xC] = 0.0f;               // 0085A0D0
    out->m[0xD] = 0.0f;               // 0085A0D3
    out->m[0xE] = 0.0f;               // 0085A0D6
    out->m[0xF] = 1.0f;               // 0085A0DB
}
}
