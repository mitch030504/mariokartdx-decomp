// vfx13_curve_accumulate.cpp - B14-fx continuation 13, group `vfx`.
// 004D9CB0 calls_only_vfx_curve_eval: a small curve accumulator re-examined
// from the real opcodes (the lift elides the `fxch st(1)` at 0x4D9D2E and
// 0x4D9D42).
#include "mkdx/fx/vfx13.h"
#include "mkdx/fx/guest/vfx.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004D9CB0 vfx_curve_accumulate_004D9CB0   [reconstructed from the opcodes]
// ECX = self, EDX = source, ESI = float accumulator, [ebp+8] = pointer whose
// first float is the curve argument. `ret` with no immediate.
//
// self->field_3C selects:
//   0: v = *acc;
//      s = v + (v - 1.0) * self->field_40 * source->field_18;   (0x4D9D18)
//      *acc = s;
//      q = 1.0 - s;   *acc = (q < g_946774) ? s : 1.0;          (0x4D9D4A)
//   1: s = 004C3FD0(self, &self->field_44, arg) * source->field_18 + *acc;
//      *acc = s;                                              (0x4D9CDA)
//      r = C - s;   (C = the double at 0xA176D0)                (0x4D9CF3)
//      *acc = (r >= g_946774) ? 1.0 : <caller's x87 st0>;       (0x4D9CFB)
//   other: return.
//
// The last store of selector 1 is the undecidable part: when r < g the code
// stores the x87 slot below r, which this function never pushed - the caller's
// st0. The reconstruction names it `incomingSt0`. Everything else is decided
// by the instruction stream.
// @lift 004D9CB0
// @branches 4
// @indirect 0
void vfx_curve_accumulate_004D9CB0(VfxCurveAccumulator *self,
                                   VfxCurveAccumSource *source, float *acc,
                                   const float *arg, float incomingSt0)
{
    uint32_t selector = self->field_3C;                             // +0x3C
    if (selector == 0) {
        float v = *acc;
        float s = v + (v - 1.0f) * self->field_40 * source->field_18; // +0x40 +0x18
        *acc = s;
        float q = 1.0f - s;
        float limit = *reinterpret_cast<float *>(&g_946774);         // 0x946774
        *acc = (q < limit) ? s : 1.0f;
        return;
    }
    if (selector != 1)
        return;

    float t = source->field_18;                                      // +0x18
    float v = static_cast<float>(
        guest::vfx_curve_eval(reinterpret_cast<uintptr_t>(self) + 0x44,
                              *arg)) * t + *acc;
    *acc = v;

    double constant = *reinterpret_cast<double *>(&g_A176D0);        // 0xA176D0
    float r = static_cast<float>(constant) - v;
    float limit = *reinterpret_cast<float *>(&g_946774);              // 0x946774
    *acc = (r >= limit) ? 1.0f : incomingSt0;
}
}
