// vfx2_004D_curve.cpp - B14-fx continuation 2, group `vfx`.
// Curve/particle helpers in the 004D range reconstructed from the lifted
// bodies (lift/<VA>.c) following docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/vfx2.h"
namespace mkdx::fx {
namespace {

inline uint32_t selector(VfxCurveSource *source, uint32_t offset)
{
    return *reinterpret_cast<uint32_t *>(source->bytes + offset);
}

inline float *block(VfxCurveSource *source, uint32_t offset)
{
    return reinterpret_cast<float *>(source->bytes + offset);
}

} // namespace
// ---------------------------------------------------------------------------
// 004DB320 vfx_curve_object_004DB320   [reconstructed]
// Register ABI: ESI = output record, EBX = source object ([ebp+8]),
// [ebp+0xC] = float time, ret 0 (cdecl). Four independent sections, each
// gated on a source selector: +0x5C == 1 evaluates the curve at source+0x68
// and stores eval + output+0x54 into output+0x50; +0x8C == 1 transforms the
// block at source+0xB0 into output+0x20..0x2C; +0x70 == 2 does the same for
// source+0x84 into +0x30..0x3C; +0x40 == 1 for source+0x54 into +0x40..0x4C.
// The transform helper is called with EAX = source block, EDI = stack copy.
// @lift 004DB320
// @this esi
// @class VfxCurveOutput
// @branches 4
// @indirect 0
void vfx_curve_object_004DB320(VfxCurveSource *source, const float *time,
                               VfxCurveOutput *out)
{
    if (selector(source, 0x5C) == 1) {          // +0x5C
        float t = *time;
        float value = guest::vfx_curve_eval(
            t, block(source, 0x68));  // EDX = source+0x68
        out->field_50 = value + out->field_54;  // +0x50, +0x54
    }

    if (selector(source, 0x8C) == 1) {          // +0x8C
        float t = *time;
        uint32_t local[4];
        uint32_t *result = static_cast<uint32_t *>(
            guest::render_object_helper_004D4490(
                t, block(source, 0xB0), local));  // EAX = source+0xB0, EDI = local
        out->field_20 = result[0];              // +0x20
        out->field_24 = result[1];              // +0x24
        out->field_28 = result[2];              // +0x28
        out->field_2C = result[3];              // +0x2C
    }

    if (selector(source, 0x70) == 2) {          // +0x70
        float t = *time;
        uint32_t local[4];
        uint32_t *result = static_cast<uint32_t *>(
            guest::render_object_helper_004D4490(
                t, block(source, 0x84), local));  // EAX = source+0x84, EDI = local
        out->field_30 = result[0];              // +0x30
        out->field_34 = result[1];              // +0x34
        out->field_38 = result[2];              // +0x38
        out->field_3C = result[3];              // +0x3C
    }

    if (selector(source, 0x40) == 1) {          // +0x40
        float t = *time;
        uint32_t local[4];
        uint32_t *result = static_cast<uint32_t *>(
            guest::render_object_helper_004D4490(
                t, block(source, 0x54), local));  // EAX = source+0x54, EDI = local
        out->field_40 = result[0];              // +0x40
        out->field_44 = result[1];              // +0x44
        out->field_48 = result[2];              // +0x48
        out->field_4C = result[3];              // +0x4C
    }
}
}
