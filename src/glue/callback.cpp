// ---------------------------------------------------------------------------
// callback.cpp - reconstructed glue sources, group "callback" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/callback.h"
namespace mkdx {
    namespace glue {
// 0x007916D0 - callback_map_register_007916D0
// symbol-map: likely
// After initialising a message block with id 0x16 through 0x886270, registers the +0x2C
//   interface method of two sub-objects into the maps at +0xA4 and +0xB0 under key 0x976457A7.
// @lift 007916D0
// @branches 4
// @indirect 0
// @calls 00886270, 008905C0, 00891070
uint32_t callback_map_register_007916D0(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t43;
    uint32_t t44;
    uint32_t r46;
    uint32_t ebp_unk = guest_undefined();
    uint32_t t49;
    uint32_t t50;
    uint32_t r52;
    uint32_t v_mC;
    (void)a3;
    sub_00886270(field<uint32_t>(in_eax, 0x14), 0x16, in_edi, in_esi, in_ebx);
    if (field<uint32_t>(field<uint32_t>(in_eax, 0x14), 0xd4) != 0) {
        sub_008905C0(field<uint32_t>(field<uint32_t>(in_eax, 0x14), 0xd4), field<uint32_t>(field<uint32_t>(in_eax, 0xa8), 0x2c), frame - 4, in_eax + 0xAC);
    }
    if (field<uint32_t>(field<uint32_t>(in_eax, 0x14), 0xd4) != 0) {
        t43 = field<uint32_t>(in_eax, 0xa4);
        t44 = field<uint32_t>(field<uint32_t>(in_eax, 0xa4), 0x2c);
        v_mC = 0x976457A7;
        r46 = sub_00891070(t43);
        gmem<uint32_t>(r46) = t44;
    }
    if (field<uint32_t>(field<uint32_t>(in_eax, 0x14), 0xd4) != 0) {
        sub_008905C0(field<uint32_t>(field<uint32_t>(in_eax, 0x14), 0xd4), field<uint32_t>(field<uint32_t>(in_eax, 0xb0), 0x2c), ebp_unk - 4, in_eax + 0xB4);
    }
    if (field<uint32_t>(field<uint32_t>(in_eax, 0x14), 0xd4) != 0) {
        t49 = field<uint32_t>(in_eax, 0xa4);
        t50 = field<uint32_t>(field<uint32_t>(in_eax, 0xa4), 0x2c);
        field<uint32_t>(ebp_unk, 0xfffffff8) = 0x976457A7;
        r52 = sub_00891070(t49);
        gmem<uint32_t>(r52) = t50;
    }
    return guest_undefined();
}
    }
}
