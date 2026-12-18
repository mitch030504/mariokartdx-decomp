// vfx3_004E.cpp - B14-fx continuation 3, group `vfx`.
// Particle spawn-timer update, reconstructed from the lifted body
// (lift/004E21E0.c) following docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/vfx3.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004E21E0 vfx_particle_spawn_timer_004E21E0   [reconstructed]
// Stack ABI (ret 8): [ebp+8] = owner emitter, [ebp+0xC] = config. Register
// ABI: ESI = per-emitter spawn state, EDI = PRNG state.
// Returns 0 while idle; otherwise returns the number of steps consumed.
//  - config byte +0x130 bit 0 set: return 0.
//  - when owner +0x68 == 0 and owner byte +0x7C == 0 and
//    state +0x04 >= state +0x08: return 0.
//  - when state +0x0C > 0: decrement it and return 0.
//  - accumulate state +0x00 += config +0x18 * state +0x10, steps =
//    (int)accumulator (ftol2); when owner byte +0x7C == 0 clamp the steps to
//    state +0x08 - state +0x04 if that is not larger; fewer than 1 step: 0.
//  - state +0x04 += steps, state +0x00 -= steps.
//  - config byte +0x100 == 1: steps % owner +0x74 selects either a fresh
//    +0x0C value from the hash helper or 0 plus one PRNG advance; otherwise
//    +0x0C is refilled from the hash helper through a float round trip.
// @lift 004E21E0
// @this esi
// @class VfxSpawnState
// @branches 11
// @indirect 0
int32_t vfx_particle_spawn_timer_004E21E0(VfxSpawnOwner *owner, VfxSpawnConfig *config,
                                          VfxSpawnState *state, VfxHashState *rng)
{
    if (config->flag_130 & 1)                    // +0x130
        return 0;

    if (owner->field_68 != 0 || owner->flag_7C != 0 ||   // +0x68, +0x7C
        state->field_04 < state->field_08) {      // +0x04, +0x08
        if (state->count_0C > 0) {                // +0x0C
            --state->count_0C;
            return 0;
        }
    } else {
        return 0;
    }

    state->accumulator_00 += config->dt_18 * state->scale_10;  // +0x00, +0x18, +0x10
    int32_t steps = guest::KEEP_ftol2(state->accumulator_00);  // st0 -> int

    if (owner->flag_7C == 0) {                    // +0x7C
        int32_t pending = static_cast<int32_t>(state->field_08) -  // +0x08
                          static_cast<int32_t>(state->field_04);   // +0x04
        if (steps - pending >= 0)
            steps = pending;
    }
    if (steps < 1)
        return 0;

    state->field_04 += static_cast<uint32_t>(steps);  // +0x04
    state->accumulator_00 -= static_cast<float>(steps);  // +0x00
    uint32_t used = static_cast<uint32_t>(state->field_04);

    if (config->flag_100 == 1) {                  // +0x100
        int32_t remainder = static_cast<int32_t>(used) % static_cast<int32_t>(owner->divisor_74);  // +0x74
        if (remainder == 0) {
            state->count_0C = static_cast<uint32_t>(
                guest::hash_table_bucket_index_005D56D0(
                    rng, reinterpret_cast<VfxHashTable *>(owner)));  // EAX = rng, ECX = owner
            return steps;
        }
        state->count_0C = 0;                     // +0x0C
        if (rng->flag_10) {                      // +0x10
            // xorshift-style advance of the four state words
            uint32_t w0 = rng->w0;               // +0x00
            uint32_t w1 = rng->w1;               // +0x04
            uint32_t w2 = rng->w2;               // +0x08
            uint32_t w3 = rng->w3;               // +0x0C
            uint32_t t = (w0 << 11) ^ w0;
            rng->w0 = w1;
            rng->w1 = w2;
            uint32_t u = w3 >> 11;
            u ^= t;
            u >>= 8;
            u ^= w3;
            u ^= t;
            rng->w2 = w3;
            rng->w3 = u;
        }
        return steps;
    }

    uint32_t bits = static_cast<uint32_t>(guest::hash_table_bucket_index_005D56D0(
        rng, reinterpret_cast<VfxHashTable *>(owner)));  // EAX = rng, ECX = owner
    float as_float = static_cast<float>(static_cast<int32_t>(bits));  // fild [ebp+8]
    state->count_0C =
        static_cast<uint32_t>(guest::KEEP_ftol2(as_float));  // +0x0C, int result
    return steps;
}
}
