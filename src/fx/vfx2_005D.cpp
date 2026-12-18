// vfx2_005D.cpp - B14-fx continuation 2, group `vfx`.
// Functions in the 005D range reconstructed from the lifted bodies
// (lift/<VA>.c) following docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/vfx2.h"
namespace mkdx::fx {
namespace {

inline uint32_t setup_u32(VfxTypeSetupSource *source, uint32_t offset)
{
    return *reinterpret_cast<uint32_t *>(source->bytes + offset);
}

inline float setup_f32(VfxTypeSetupSource *source, uint32_t offset)
{
    return *reinterpret_cast<float *>(source->bytes + offset);
}

inline float *setup_block(VfxTypeSetupSource *source, uint32_t offset)
{
    return reinterpret_cast<float *>(source->bytes + offset);
}

} // namespace
// ---------------------------------------------------------------------------
// 005D6DA0 vfx_billboard_quad_build_005D6DA0   [reconstructed]
// Register ABI: EDI = object (4x4 matrix at +0x00), ESI = matrix (3x3 basis
// at +0x88..+0x94 and a fourth component), [ebp+8] = position vector,
// [ebp+0xC] = output record, [ebp+0x10] = extra argument. Computes the
// object's upper 3x3 times the four ESI components, adds the position and
// stores the result at output+0x54..+0x5C, then runs the three quad helpers
// (005DBCD0 with EAX = object, then 005DC070 and 005DC420 with
// (position, output, extra, matrix)).
// @lift 005D6DA0
// @this edi
// @class VfxMatrix4
// @branches 0
// @indirect 0
void vfx_billboard_quad_build_005D6DA0(VfxMatrix4 *object, VfxMatrix4 *matrix,
                                       const float *position, float *out,
                                       uint32_t extra)
{
    float *m = object->m;                      // +0x00..+0x3C
    const float *v = matrix->m + 0x88 / 4;      // +0x88..+0x94

    float x = m[0] * v[0] + m[4] * v[1] + m[8] * v[2] + m[12] * v[3];
    float y = m[1] * v[0] + m[5] * v[1] + m[9] * v[2] + m[13] * v[3];
    float z = m[2] * v[0] + m[6] * v[1] + m[10] * v[2] + m[14] * v[3];

    out[0x54 / 4] = position[0] + x;
    out[0x58 / 4] = position[1] + y;
    out[0x5C / 4] = position[2] + z;

    guest::vfx_billboard_quad_lerp_005DBCD0(object);   // this in EAX
    guest::vfx_billboard_quad_basis_005DC070(position, out, extra, matrix);
    guest::vfx_billboard_quad_from_camera_b(position, out, extra, matrix);
}
// ---------------------------------------------------------------------------
// 005D7CF0 vfx_billboard_quad_build_005D7CF0   [reconstructed]
// Identical body to 005D6DA0 with the sibling helper set
// 005DC8F0 / 005DCC90 / 005DD040.
// @lift 005D7CF0
// @this edi
// @class VfxMatrix4
// @branches 0
// @indirect 0
void vfx_billboard_quad_build_005D7CF0(VfxMatrix4 *object, VfxMatrix4 *matrix,
                                       const float *position, float *out,
                                       uint32_t extra)
{
    float *m = object->m;                      // +0x00..+0x3C
    const float *v = matrix->m + 0x88 / 4;      // +0x88..+0x94

    float x = m[0] * v[0] + m[4] * v[1] + m[8] * v[2] + m[12] * v[3];
    float y = m[1] * v[0] + m[5] * v[1] + m[9] * v[2] + m[13] * v[3];
    float z = m[2] * v[0] + m[6] * v[1] + m[10] * v[2] + m[14] * v[3];

    out[0x54 / 4] = position[0] + x;
    out[0x58 / 4] = position[1] + y;
    out[0x5C / 4] = position[2] + z;

    guest::vfx_billboard_quad_lerp_005DC8F0(object);   // this in EAX
    guest::vfx_billboard_quad_basis_005DCC90(position, out, extra, matrix);
    guest::vfx_billboard_quad_from_camera_c(position, out, extra, matrix);
}
// ---------------------------------------------------------------------------
// 005D90E0 vfx_billboard_quad_build_005D90E0   [reconstructed]
// Same register ABI and record arithmetic as 005D6DA0, with the ESI matrix
// basis at +0x40..+0x4C and helpers 005DD510 / 005DD870 / 005DDBE0.
// @lift 005D90E0
// @this edi
// @class VfxMatrix4
// @branches 0
// @indirect 0
void vfx_billboard_quad_build_005D90E0(VfxMatrix4 *object, VfxMatrix4 *matrix,
                                       const float *position, float *out,
                                       uint32_t extra)
{
    float *m = object->m;                      // +0x00..+0x3C
    const float *v = matrix->m + 0x40 / 4;      // +0x40..+0x4C

    float x = m[0] * v[0] + m[4] * v[1] + m[8] * v[2] + m[12] * v[3];
    float y = m[1] * v[0] + m[5] * v[1] + m[9] * v[2] + m[13] * v[3];
    float z = m[2] * v[0] + m[6] * v[1] + m[10] * v[2] + m[14] * v[3];

    out[0x54 / 4] = position[0] + x;
    out[0x58 / 4] = position[1] + y;
    out[0x5C / 4] = position[2] + z;

    guest::vfx_billboard_quad_lerp_005DD510(object);   // this in EAX
    guest::vfx_billboard_quad_basis_005DD870(position, out, extra, matrix);
    guest::vfx_billboard_quad_from_camera_005DDBE0(position, out, extra, matrix);
}
// ---------------------------------------------------------------------------
// 005D9D50 vfx_billboard_quad_build_005D9D50   [reconstructed]
// Same register ABI and record arithmetic as 005D6DA0, with the ESI matrix
// basis at +0x88..+0x94 and helpers 005DE070 / 005DE410 / 005DE7C0.
// @lift 005D9D50
// @this edi
// @class VfxMatrix4
// @branches 0
// @indirect 0
void vfx_billboard_quad_build_005D9D50(VfxMatrix4 *object, VfxMatrix4 *matrix,
                                       const float *position, float *out,
                                       uint32_t extra)
{
    float *m = object->m;                      // +0x00..+0x3C
    const float *v = matrix->m + 0x88 / 4;      // +0x88..+0x94

    float x = m[0] * v[0] + m[4] * v[1] + m[8] * v[2] + m[12] * v[3];
    float y = m[1] * v[0] + m[5] * v[1] + m[9] * v[2] + m[13] * v[3];
    float z = m[2] * v[0] + m[6] * v[1] + m[10] * v[2] + m[14] * v[3];

    out[0x54 / 4] = position[0] + x;
    out[0x58 / 4] = position[1] + y;
    out[0x5C / 4] = position[2] + z;

    guest::vfx_billboard_quad_lerp_005DE070(object);   // this in EAX
    guest::vfx_billboard_quad_basis_005DE410(position, out, extra, matrix);
    guest::vfx_billboard_quad_from_camera_d(position, out, extra, matrix);
}
// ---------------------------------------------------------------------------
// 005D9FE0 vfx_billboard_quad_build_005D9FE0   [reconstructed]
// Same register ABI and record arithmetic as 005D6DA0, with the ESI matrix
// basis at +0x88..+0x94 and helpers 005DEBB0 / 005DEF50 / 005DF300.
// @lift 005D9FE0
// @this edi
// @class VfxMatrix4
// @branches 0
// @indirect 0
void vfx_billboard_quad_build_005D9FE0(VfxMatrix4 *object, VfxMatrix4 *matrix,
                                       const float *position, float *out,
                                       uint32_t extra)
{
    float *m = object->m;                      // +0x00..+0x3C
    const float *v = matrix->m + 0x88 / 4;      // +0x88..+0x94

    float x = m[0] * v[0] + m[4] * v[1] + m[8] * v[2] + m[12] * v[3];
    float y = m[1] * v[0] + m[5] * v[1] + m[9] * v[2] + m[13] * v[3];
    float z = m[2] * v[0] + m[6] * v[1] + m[10] * v[2] + m[14] * v[3];

    out[0x54 / 4] = position[0] + x;
    out[0x58 / 4] = position[1] + y;
    out[0x5C / 4] = position[2] + z;

    guest::vfx_billboard_quad_lerp_005DEBB0(object);   // this in EAX
    guest::vfx_billboard_quad_basis_005DEF50(position, out, extra, matrix);
    guest::vfx_billboard_quad_from_camera_e(position, out, extra, matrix);
}
// ---------------------------------------------------------------------------
// 005DA940 vfx_type_setup_005DA940   [reconstructed]
// Register ABI: ESI = output record, EBX = source ([ebp+8]), ret 0 (cdecl).
// Initialises output+0x00..0x1C (0,0,0,1, 0,0,0,1). Then, per source selector:
// +0x40 == 0 copies the +0x44 float to output+0x20, == 1 evaluates the curve
// at +0x48 into it; +0x64 == 0 copies +0x68..+0x74 to output+0x24..0x30, == 1
// transforms the +0x78 block into it; +0x54 == 1 copies +0x58 to output+0x34,
// == 2 evaluates the curve at +0x5C into it. The curve helpers take their
// float argument from the x87 stack (0.0, loaded by fldz before each call).
// @lift 005DA940
// @this esi
// @class VfxTypeSetupOutput
// @branches 6
// @indirect 0
void vfx_type_setup_005DA940(VfxTypeSetupSource *source, VfxTypeSetupOutput *out)
{
    out->field_00 = 0;                        // +0x00
    out->field_04 = 0;                        // +0x04
    out->field_08 = 0;                        // +0x08
    out->field_0C = 0x3F800000u;              // +0x0C 1.0f
    out->field_1C = 0x3F800000u;              // +0x1C 1.0f
    out->field_10 = 0;                        // +0x10
    out->field_14 = 0;                        // +0x14
    out->field_18 = 0;                        // +0x18

    if (setup_u32(source, 0x40) == 0)         // +0x40
        out->field_20 = setup_f32(source, 0x44);  // +0x44
    if (setup_u32(source, 0x40) == 1) {
        out->field_20 = guest::vfx_curve_eval(
            0.0f, setup_block(source, 0x48));  // EDX = source+0x48
    }

    if (setup_u32(source, 0x64) == 0) {       // +0x64
        out->field_24 = setup_u32(source, 0x68);  // +0x68
        out->field_28 = setup_u32(source, 0x6C);  // +0x6C
        out->field_2C = setup_u32(source, 0x70);  // +0x70
        out->field_30 = setup_u32(source, 0x74);  // +0x74
    }
    if (setup_u32(source, 0x64) == 1) {       // +0x64
        uint32_t local[4];
        uint32_t *result = static_cast<uint32_t *>(
            guest::render_object_helper_004D4490(
                0.0f, setup_block(source, 0x78), local));  // EAX = source+0x78
        out->field_24 = result[0];            // +0x24
        out->field_28 = result[1];            // +0x28
        out->field_2C = result[2];            // +0x2C
        out->field_30 = result[3];            // +0x30
    }

    if (setup_u32(source, 0x54) == 1)         // +0x54
        out->field_34 = setup_f32(source, 0x58);  // +0x58
    if (setup_u32(source, 0x54) == 2) {
        out->field_34 = guest::vfx_curve_eval(
            0.0f, setup_block(source, 0x5C));  // EDX = source+0x5C
    }
}
}
