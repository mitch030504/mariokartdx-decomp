// vfx2_004C.cpp - B14-fx continuation 2, group `vfx`.
// Functions in the 004C range reconstructed from the lifted bodies
// (lift/<VA>.c) following docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include <cmath>
#include "mkdx/fx/vfx2.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004C1B30 clVfx__is_alive   [reconstructed]
// This in EAX. Tests three bits of the state's flag array (+0x48 indexed by
// bit / divisor at +0x4C): bit 4 first; if the instance's +0x08 flag is set,
// the draw layer (+0xC0 -> +0x134/+0x138) is checked and then the effect
// helper 004D6DF0; bit 6 is then guarded by the +0xC4 float and bit 3 by the
// +0xA4 float against [0xA17D18]. Returns 1 when a test hits, else 0.
// The catalog name is not confirmed by the body (see the previous slice's
// note): the result is consumed as a "destroy?" predicate together with +0x09.
// Unordered comparisons behave like the x87 flags: the +0xC4 and 0xA17D18
// tests fall through on NaN, never return.
// @lift 004C1B30
// @this eax
// @class VfxInstanceExt
// @branches 9
// @indirect 0
// @delegated 0x134 0x138
uint8_t clVfx__is_alive(VfxInstanceExt *self)
{
    clVfxInstanceState *state =
        reinterpret_cast<clVfxInstanceState *>(self->state);  // +0x00
    uint32_t divisor = state->divisor;                       // +0x4C
    uint32_t *flags = *reinterpret_cast<uint32_t **>(&state->flags);  // +0x48

    if (flags[4 / divisor] & (1u << (4 % divisor)))
        return 1;

    if (self->field_008) {                                  // +0x08
        uint8_t *owner = *reinterpret_cast<uint8_t **>(state);  // [state]
        uint8_t *draw_layer = *reinterpret_cast<uint8_t **>(owner + 0xC0);
        uint32_t layer_count = *reinterpret_cast<uint32_t *>(draw_layer + 0x134);
        if (layer_count != 0) {
            int32_t scaled = static_cast<int32_t>(layer_count << 16);
            int32_t limit = static_cast<int32_t>(
                *reinterpret_cast<uint32_t *>(draw_layer + 0x138));
            if (scaled < limit)
                return 1;
        }
        uint8_t alive = guest::effect__helper_004D6DF0();
        if (alive)
            return 1;
    }

    float value_C4 = *reinterpret_cast<float *>(
        reinterpret_cast<uint8_t *>(state) + 0xC4);
    if (flags[6 / divisor] & (1u << (6 % divisor))) {
        // fcomp 0.0 vs [state+0xC4]; test ah,1; je -> C0 clear (value <= 0)
        if (!std::isnan(value_C4) && !(value_C4 > 0.0f))
            return 1;
    }

    float value_A4 = *reinterpret_cast<float *>(
        reinterpret_cast<uint8_t *>(state) + 0xA4);
    if (flags[3 / divisor] & (1u << (3 % divisor))) {
        // fcomp [0xA17D18] vs [state+0xA4]; test ah,0x41; jnp -> ordered and
        // limit <= value
        float limit = reinterpret_cast<float &>(g_A17D18);  // 0xA17D18
        if (!std::isnan(limit) && !std::isnan(value_A4) && !(limit > value_A4))
            return 1;
    }

    return 0;
}
}
