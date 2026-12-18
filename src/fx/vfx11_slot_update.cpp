// vfx11_slot_update.cpp - B14-fx continuation 11, group `vfx`.
// 00612F60: per-slot update over the four 0x50-byte slots at [arg0+0x2CC];
// each slot's chain object is resolved, its matrix copied in, and the chain
// matrix list is updated through 005E3AE0 (vfx11_world_matrices.cpp).
#include "mkdx/fx/vfx11.h"
namespace mkdx::fx {
namespace {

inline float global_f32(uintptr_t addr)
{
    return *reinterpret_cast<const float *>(addr);
}

inline double global_f64(uintptr_t addr)
{
    return *reinterpret_cast<const double *>(addr);
}

} // namespace
// ---------------------------------------------------------------------------
// 00612F60 vfx_slot_update_00612F60   [reconstructed, one contested x87 test]
// [ebp+8] = owner; ret 4.
//
// for (i = 0; i < 4; ++i) over the 0x50-byte slots at owner+0x2CC:
// 1. chain = owner->chain_38; p = get_chain(chain);
//    if (p->field_8A4 == 0)   value = call([p->field_894], slot[-8])
//    else if (slot[-4] != -1)  value = call([p->field_898], slot[-4])
//    (the call walks p->+0x108 then two pointer derefs and calls the virtual
//    at object+0x6C with the argument; a null anywhere yields 0);
// 2. the 16-dword result is copied into the slot (also when the value is 0 -
//    the original copies from address 0 in that case, kept as it is);
// 3. 008745D0 fills the local block at [esp+0x28] from slot+0x30 and the
//    float at [0x98CF10];
// 4. the block at [esp+0x2C] is compared against the double [0xA17F38]
//    (-1000.0, the no-hit sentinel): jnp skips only an EQUAL compare (the
//    0x40 flag has odd parity; greater/less and unordered have even), so a
//    non-equal compare loads the dword at [esp+0x48] into ebx, and NaN also
//    loads it; owner->gate_408 == 0 forces ebx = 0;
//    if ebx changed, 00612B10(i, ebx) is called and slot->state_44 = ebx;
// 5. when ebx is negative, an entry of the [0xEC29CC] registry is looked up
//    and two calls through the [0x9434D0] pointer produce the 10-based
//    remainders that are scaled into floats and handed to 0076E820;
// 6. 005E3AE0(slot->chain_40) updates the chain's world matrices.
//
// The jnp at 0061304F is the MSVC double-compare idiom: skip when equal
// (C3 set, odd parity), fall through when greater, less or unordered.
// @lift 00612F60
// @branches 16
// @indirect 4
void vfx_slot_update_00612F60(VfxUpdateOwner *owner)
{
    // The stack cookie (g_A57ABC) is compiler bookkeeping.
    uint8_t *manager = reinterpret_cast<uint8_t *>(owner);
    void *chain = *reinterpret_cast<void **>(manager + 0x38);
    VfxUpdateSlot *slot = reinterpret_cast<VfxUpdateSlot *>(manager + 0x2CC);

    for (int32_t i = 0; i < 4; ++i) {
        // Resolve the chain object and call its +0x6C slot with `arg`.
        auto chain_call = [&](uint32_t sub_offset, uint32_t arg) -> uint32_t {
            uint8_t *p = static_cast<uint8_t *>(
                guest::get_chain_006770B0(chain));
            p = *reinterpret_cast<uint8_t **>(p + sub_offset);
            if (p == nullptr)
                return 0;
            p = *reinterpret_cast<uint8_t **>(p + 0x108);
            if (p == nullptr)
                return 0;
            uint8_t *q = *reinterpret_cast<uint8_t **>(p);
            if (q == nullptr)
                return 0;
            uint8_t *object = *reinterpret_cast<uint8_t **>(q);
            using Fn = uint32_t (*)(uint32_t);
            return reinterpret_cast<Fn>(
                *reinterpret_cast<void **>(object + 0x6C))(arg);
        };

        uint32_t value;
        if (*reinterpret_cast<uint32_t *>(
                static_cast<uint8_t *>(guest::get_chain_006770B0(chain)) + 0x8A4) == 0) {
            value = chain_call(0x894,
                               *reinterpret_cast<uint32_t *>(
                                   reinterpret_cast<uint8_t *>(slot) - 8));
        } else {
            uint32_t arg = *reinterpret_cast<uint32_t *>(
                reinterpret_cast<uint8_t *>(slot) - 4);
            if (arg == 0xFFFFFFFFu)
                goto compare;
            value = chain_call(0x898, arg);
        }

        // 0061301A: copy the chain object's 16 dwords into the slot. When the
        // chain lookup failed the original copies from address 0.
        for (int k = 0; k < 0x10; ++k)
            slot->matrix_00[k] =
                reinterpret_cast<float *>(static_cast<uintptr_t>(value))[k];

    compare:
        {
            VfxHitLocal hit;
            // EAX = esi+0x30, ECX = 0, EDI = &hit; stack: slot+0x30 and the
            // float at [0x98CF10].
            guest::clCarActItemKiller__hit_test(
                reinterpret_cast<uint8_t *>(slot) + 0x30, &hit,
                global_f32(g_98CF10));
            // 00613046: fucompp qword [g_A17F38] (-1000.0) vs hit.field_04;
            // jnp skips the equal case only.
            int32_t hit_value = 0;
            if (hit.field_04 != -1000.0f)
                hit_value = hit.field_20;
            if (owner->gate_408 == 0)                                 // +0x408
                hit_value = 0;
            if (hit_value != slot->state_44) {                        // +0x44
                guest::game_demo_effect_create_00612B10(i, hit_value);
                slot->state_44 = hit_value;
            }
            if (hit_value < 0) {
                uint8_t *registry = reinterpret_cast<uint8_t *>(g_EC29CC);
                uint32_t index = *reinterpret_cast<uint32_t *>(registry + 4);
                if (index != 0xFFFFFFFFu) {
                    uint8_t *entry = *reinterpret_cast<uint8_t **>(
                        registry + index * 4 + 0x10);
                    if (entry != nullptr) {
                        using ClockFn = int32_t (*)();
                        ClockFn clock =
                            reinterpret_cast<ClockFn>(g_9434D0);
                        int32_t remainder = clock() % 10;
                        float a = static_cast<float>(remainder) *
                                      global_f64(g_A17CD8) +
                                  global_f64(g_A177D8);
                        int32_t remainder2 = clock() % 10;
                        float b = static_cast<float>(remainder2) *
                                      global_f64(g_A17CD8) +
                                  global_f64(g_A17F10);
                        guest::waterripple__0076E820(
                            *reinterpret_cast<uint32_t *>(entry + 0x256C), a,
                            b, global_f32(g_98C118));
                    }
                }
            }
            // 00613109: the chain's +4 object is passed to the car actor
            // helper (ESI = [chain+4]->+0xC, EDX = hit.field_20, EAX = i).
            uint8_t *sub = *reinterpret_cast<uint8_t **>(
                static_cast<uint8_t *>(chain) + 4);
            if (sub != nullptr) {
                guest::car_actor_helper_00689920(
                    *reinterpret_cast<void **>(sub + 0xC), i, hit.field_20);
            }
        }

        // 0061312B: ECX = slot->chain_40.
        clVfxManager__update_world_matrices(
            *reinterpret_cast<VfxWorldUpdateList **>(
                reinterpret_cast<uint8_t *>(slot) + 0x40));

        slot = reinterpret_cast<VfxUpdateSlot *>(
            reinterpret_cast<uint8_t *>(slot) + 0x50);
    }
}
}
