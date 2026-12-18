// vfx2_004C_004D.cpp - B14-fx continuation 2, group `vfx`.
// Billboard quad builders whose helper sets live in the 004C/004D range,
// reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/vfx2.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004C67B0 vfx_billboard_from_camera_004C67B0   [reconstructed]
// Register ABI: EDI = object (4x4 matrix at +0x00), ESI = matrix (basis at
// +0x64..+0x70), [ebp+8] = position vector, [ebp+0xC] = output record,
// [ebp+0x10] = extra argument. Computes the object's upper 3x3 times the four
// ESI components, adds the position and stores it at output+0x54..+0x5C, then
// runs 004D3980 (EAX = object), 004D3CE0 and 004D4050 with
// (position, output, extra, matrix).
// @lift 004C67B0
// @this edi
// @class VfxMatrix4
// @branches 0
// @indirect 0
void vfx_billboard_from_camera_004C67B0(VfxMatrix4 *object, VfxMatrix4 *matrix,
                                        const float *position, float *out,
                                        uint32_t extra)
{
    float *m = object->m;                      // +0x00..+0x3C
    const float *v = matrix->m + 0x64 / 4;      // +0x64..+0x70

    float x = m[0] * v[0] + m[4] * v[1] + m[8] * v[2] + m[12] * v[3];
    float y = m[1] * v[0] + m[5] * v[1] + m[9] * v[2] + m[13] * v[3];
    float z = m[2] * v[0] + m[6] * v[1] + m[10] * v[2] + m[14] * v[3];

    out[0x54 / 4] = position[0] + x;
    out[0x58 / 4] = position[1] + y;
    out[0x5C / 4] = position[2] + z;

    guest::vfx_billboard_quad_lerp_004D3980(object);   // this in EAX
    guest::vfx_billboard_quad_basis_004D3CE0(position, out, extra, matrix);
    guest::vfx_billboard_quad_from_camera_004D4050(position, out, extra, matrix);
}
// ---------------------------------------------------------------------------
// 004D9140 vfx_billboard_from_camera_004D9140   [reconstructed]
// Same register ABI and record arithmetic as 004C67B0, with the ESI matrix
// basis at +0x78..+0x84 and helpers 005127F0 / 00512B80 / 00512F20.
// @lift 004D9140
// @this edi
// @class VfxMatrix4
// @branches 0
// @indirect 0
void vfx_billboard_from_camera_004D9140(VfxMatrix4 *object, VfxMatrix4 *matrix,
                                        const float *position, float *out,
                                        uint32_t extra)
{
    float *m = object->m;                      // +0x00..+0x3C
    const float *v = matrix->m + 0x78 / 4;      // +0x78..+0x84

    float x = m[0] * v[0] + m[4] * v[1] + m[8] * v[2] + m[12] * v[3];
    float y = m[1] * v[0] + m[5] * v[1] + m[9] * v[2] + m[13] * v[3];
    float z = m[2] * v[0] + m[6] * v[1] + m[10] * v[2] + m[14] * v[3];

    out[0x54 / 4] = position[0] + x;
    out[0x58 / 4] = position[1] + y;
    out[0x5C / 4] = position[2] + z;

    guest::vfx_billboard_quad_lerp_005127F0(object);   // this in EAX
    guest::vfx_billboard_quad_basis_00512B80(position, out, extra, matrix);
    guest::vfx_billboard_quad_from_camera_f(position, out, extra, matrix);
}
}
