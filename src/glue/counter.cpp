// ---------------------------------------------------------------------------
// counter.cpp - reconstructed glue sources, group "counter" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/counter.h"
namespace mkdx {
    namespace glue {
// 0x00776180 - counter_slot_assign_00776180
// symbol-map: likely
// Searches the ten id lists at 0xA918EC for the first id whose counter is below 100+list index,
//   then stores the chosen list index at +0x9C and the counter at +0x98 (capped at 0x3E7).
// @lift 00776180
// @this ecx
// @branches 5
// @indirect 0
uint32_t counter_slot_assign_00776180(uint32_t self, uint32_t a0)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t v_m8_unk = guest_undefined();
    uint32_t t15;
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t16;
    uint32_t v_m8;
    (void)self;
    v_m8 = 0;
    goto L_007761A0;
    L_007761A0:;
    if (gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(esi_unk * 4 + 0x99079C) * 4 + 0xA918EC)) == 0xFFFFFFFF) goto L_007761C8;
    L_007761B7:;
    if (gmem<uint32_t>(gmem<uint32_t>(g_00EAEEC4) + eax_unk * 4 + 4) < 0x64) {
        if (field<uint32_t>(ecx_unk, 0x4) != 0xFFFFFFFF) goto L_007761B7;
        L_007761C8:;
        if (esi_unk + 1 < 10) goto L_007761A0;
    } else {
        v_m8 = esi_unk;
    }
    field<uint32_t>(a0, 0x9c) = v_m8_unk;
    t15 = gmem<uint32_t>(gmem<uint32_t>(g_00EAEEC4) + 0x1BC) + 1;
    a0 = 0x3E7;
    v_m8 = t15;
    if ((int32_t)t15 > 0x3E7) {
        field<uint32_t>(a0, 0x98) = 0x3E7;
        return frame + 8;
    }
    t16 = v_m8_unk;
    field<uint32_t>(a0, 0x98) = v_m8_unk;
    return t16;
}
    }
}
