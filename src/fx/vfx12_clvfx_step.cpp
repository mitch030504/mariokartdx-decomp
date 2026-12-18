// vfx12_clvfx_step.cpp - B14-fx continuation 12, group `vfx`.
// 004C1CB0 clVfx::step: advance one clVfxInstance by delta_time. It copies the
// instance transform into the per-instance state, advances the age when state
// bit 3 is set, and runs the fade/scale block when state bit 6 is set.
//
// The x87 block that made this function "resisted" in cont-vfx10/11 was
// re-derived from the real opcodes (objdump of the image, not the lift's pop
// model): DE E2/DE E1 are FSUBRP/FSUBP - st(i) := st(0) - st(i), pop - which
// was verified with a live x87 test. With that, the two parity tests decode as
//   test ah,5  + jp  -> taken for greater/equal/unordered, so only `d < 0`
//                       falls through (clamp to 0 and use the constants);
//   test ah,0x44 + jnp -> taken only for equal (d == 0, same constant path).
// So the interpolation runs while the remaining life d = life - delta is
// positive (or NaN), and the clamp runs once it is <= 0.
#include "mkdx/fx/vfx11.h"
namespace mkdx::fx {
namespace {

// bit `index` of the +0x48/+0x4C bit set: flags[index / divisor] &
// (1 << (index % divisor)); the division is unsigned in the lift.
bool state_bit_test(const VfxInstanceStateView *state, uint32_t index)
{
    uint32_t word = index / state->divisor;
    uint32_t mask = 1u << (index % state->divisor);
    return (state->flags[word] & mask) != 0;
}

// The constant path at 004C1E1C: alpha from +0xCC and the three diagonal
// matrix elements scaled by +0xD0/+0xD4/+0xD8.
void step_apply_constants(VfxInstanceStateView *state)
{
    state->tint[3] = state->scale_CC;                 // +0xA0 = +0xCC
    state->world_matrix[0x00] *= state->scale_D0;     // +0x54
    state->world_matrix[0x05] *= state->scale_D4;     // +0x68
    state->world_matrix[0x0A] *= state->scale_D8;     // +0x7C
}

} // namespace
// ---------------------------------------------------------------------------
// 004C1CB0 vfx_instance_step_004C1CB0   [reconstructed, x87 chain resolved]
// [ebp+8] = clVfxInstance, [ebp+0xC] = delta time (float); ret 8.
//
// 1. the 16 dwords at instance+0xC are copied into state+0x54 (the state's
//    world matrix), and instance+0x4C..+0x58 into state+0x94..+0xA0 (tint);
// 2. state bit 3: age (+0xA4) += delta;
// 3. state bit 6: fade block -
//    a. life (+0xC4) == 0: constant path;
//    b. d = life - delta, life = d;
//       d < 0  : life = 0 and the constant path;
//       d == 0 : the constant path;
//       else   : t = 1 - d / period (+0xC8);
//                vec3_add_to(&state->D0, (1,1,1), t) writes three factors;
//                tint[3] = CC * t + instance->field_058 * (1 - t);
//                matrix diagonal (0x54/0x68/0x7C) *= the three factors.
// @lift 004C1CB0
// @this ebx   (the instance is the stack argument, loaded into ebx)
// @class clVfxInstance
// @branches 5
// @indirect 0
void vfx_instance_step_004C1CB0(clVfxInstance *self, float delta_time)
{
    VfxInstanceStateView *state =
        reinterpret_cast<VfxInstanceStateView *>(self->state);       // +0x00

    // 004C1CC7: rep movsd 0x10 dwords, ESI = instance+0xC, EDI = state+0x54.
    for (int i = 0; i < 0x10; ++i)
        state->world_matrix[i] =
            reinterpret_cast<float *>(&self->field_00C)[i];
    // 004C1CD0..0x004C1CEE: tint dwords.
    state->tint[0] = self->field_04C;                                 // +0x94 = +0x4C
    state->tint[1] = self->field_050;                                 // +0x98 = +0x50
    state->tint[2] = self->field_054;                                 // +0x9C = +0x54
    state->tint[3] = self->field_058;                                 // +0xA0 = +0x58

    // 004C1CF8: div by the divisor for index 3.
    if (state_bit_test(state, 3))
        state->age += delta_time;                                    // +0xA4

    // 004C1D23: div for index 6.
    if (!state_bit_test(state, 6))
        return;

    // 004C1D40: the fade block. The entry delta stays on the x87 stack.
    if (state->life_C4 == 0.0f) {
        // 004C1D53 jnp (0 == life) -> 004C1E18 -> constant path.
        step_apply_constants(state);
        return;
    }

    float d = state->life_C4 - delta_time;                            // 004C1D5F
    state->life_C4 = d;                                              // 004C1D69
    if (d < 0.0f) {
        // 004C1D76 jp not taken (less): clamp and use the constants.
        state->life_C4 = 0.0f;                                       // 004C1D7A
        step_apply_constants(state);
        return;
    }
    if (d == 0.0f) {
        // 004C1D90 jnp (d == 0).
        step_apply_constants(state);
        return;
    }

    // 004C1D96: fdiv [state+0xC8]; 004C1DAB fsubp st(1) -> 1 - d/period.
    float t = 1.0f - d / state->life_period_C8;
    float one[3] = {1.0f, 1.0f, 1.0f};
    float factors[3];
    // 004C1DC2: call 00849D80, ECX = &state->scale_D0, EDX = &one,
    // ESI = &factors, the float t is pushed on the stack.
    guest::vec3_add_to_00849D80(&state->scale_D0, one, factors, t);

    // 004C1DD3 fsubp -> 1 - t; * instance->field_058; += state->CC * t.
    state->tint[3] = state->scale_CC * t + self->field_058 * (1.0f - t); // +0xA0
    // 004C1DF8/FD/0E: diagonal scaling by the three factors.
    state->world_matrix[0x00] *= factors[0];                          // +0x54
    state->world_matrix[0x05] *= factors[1];                          // +0x68
    state->world_matrix[0x0A] *= factors[2];                          // +0x7C
}
}
