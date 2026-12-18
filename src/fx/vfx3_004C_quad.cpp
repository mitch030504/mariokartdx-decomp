// vfx3_004C_quad.cpp - B14-fx continuation 3, group `vfx`.
// Curve billboard quad builder, reconstructed from the lifted body
// (lift/004C4BA0.c) following docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/vfx3.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004C4BA0 vfx_curve_billboard_quad   [reconstructed]
// Register ABI: EAX = owner (moved to EDI), ECX = curve source record;
// stack: [ebp+8] = float output (ESI), [ebp+0xC] = record (EBX). Dispatch on
// (owner +0x4C) * 4 | owner +0x3C through the 6-entry table at 0x4C4C80:
//   0 -> multiply path, store, return;
//   1 -> curve-eval path, store, return;
//   2, 3 -> nothing;
//   4 -> multiply path, keep the value, shared block;
//   5 -> curve-eval path, keep the value, shared block.
// Multiply path: out[1] += src +0x18; value = out[1] * out[1] * owner +0x40.
// Curve-eval path: out[1] += src +0x18; value = curve(rec[0], owner+0x44) *
// out[1] * out[1].
// Shared block: out[0] = value; 16-byte block from 004D4490(owner+0x60, rec[0])
// copied to out[2..5]; out[2..4] normalized.
// @lift 004C4BA0
// @this edi
// @class VfxCurveQuadOwner
// @branches 6
// @indirect 0
// @delegatedGlobals 0x4C4BCB 0x4C4BEA 0x4C4C02 0x4C4C28 0x4C4C76 0x4C4C80
void vfx_curve_billboard_quad(VfxCurveQuadOwner *owner, VfxCurveQuadSrc *src,
                              float *out, VfxCurveQuadRec *rec)
{
    float value;

    switch ((owner->field_4C * 4) | owner->field_3C) {  // +0x4C, +0x3C, table 0x4C4C80
    case 0:
        out[1] += src->field_18;                  // +0x18
        out[0] = out[1] * out[1] * owner->scale_40;  // +0x40
        return;
    case 1:
        out[1] += src->field_18;                  // +0x18
        out[0] = static_cast<float>(guest::vfx_curve_eval(
                    rec->field_00,                // +0x00, stack argument
                    reinterpret_cast<uint8_t *>(owner) + 0x44)) *  // EDX = owner+0x44
                out[1] * out[1];
        return;
    case 2:
    case 3:
        return;
    case 4:
        out[1] += src->field_18;                  // +0x18
        value = out[1] * out[1] * owner->scale_40;  // +0x40
        break;
    case 5:
        out[1] += src->field_18;                  // +0x18
        value = static_cast<float>(guest::vfx_curve_eval(
                    rec->field_00,                // +0x00, stack argument
                    reinterpret_cast<uint8_t *>(owner) + 0x44)) *  // EDX = owner+0x44
                out[1] * out[1];
        break;
    default:
        return;
    }

    // shared block (cases 1 and 5)
    out[0] = value;
    uint32_t block[4];
    guest::render_object_helper_004D4490(
        reinterpret_cast<uint8_t *>(owner) + 0x60, rec->field_00, block);  // EDI = block
    out[2] = *reinterpret_cast<float *>(&block[0]);
    out[3] = *reinterpret_cast<float *>(&block[1]);
    out[4] = *reinterpret_cast<float *>(&block[2]);
    out[5] = *reinterpret_cast<float *>(&block[3]);
    guest::vec3_normalize(out + 2);               // ESI = out+2
}
}
