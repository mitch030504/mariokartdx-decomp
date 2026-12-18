// ---------------------------------------------------------------------------
// hint.cpp - reconstructed glue sources, group "hint" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/hint.h"
namespace mkdx {
    namespace glue {
// 0x006B4D90 - hint_tips_helper_006B4D90
// symbol-map: likely
// Hint-tips helper: loads the hint-tips category asset and a map insert.
// @lift 006B4D90
// @this ecx
// @branches 5
// @indirect 3
// @calls 006B50B0, 00886270, 008905C0, 00891070
uint32_t hint_tips_helper_006B4D90(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4)
{
    uint32_t r46;
    uint32_t t51;
    uint32_t t52;
    uint32_t r53;
    uint32_t t55;
    uint32_t t56;
    uint32_t r57;
    uint32_t ebx_unk = guest_undefined();
    uint32_t v_m8;
    (void)in_edi;
    r46 = sub_006B50B0(self, in_ebx, self, a4);
    if (r46 != 0x23) {
        field<uint32_t>(in_esi, 0x94) = 4;
    } else {
        sub_00886270(field<uint32_t>(in_esi, 0x14), 0x12);
        if (field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4) != 0) {
            sub_008905C0(field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4), field<uint32_t>(field<uint32_t>(in_esi, 0x98), 0x2c), in_esi + 0xA8, in_esi + 0xB0);
        }
        if (field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4) != 0) {
            sub_008905C0(field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4), field<uint32_t>(field<uint32_t>(in_esi, 0x9c), 0x2c), in_esi + 0xAC, in_esi + 0xB4);
        }
        if (field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4) != 0) {
            t51 = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4), 0x4);
            t52 = field<uint32_t>(field<uint32_t>(in_esi, 0xa4), 0x2c);
            v_m8 = 0x976457A7;
            r53 = sub_00891070(t51);
            gmem<uint32_t>(r53) = t52;
        }
        if (field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4) != 0) {
            t55 = field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4);
            t56 = field<uint32_t>(field<uint32_t>(in_esi, 0xa4), 0x2c);
            v_m8 = 0x976457A7;
            r57 = sub_00891070(t55);
            gmem<uint32_t>(r57) = t56;
        }
        invoke(field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14), 0x5D931B5C, field<uint32_t>(in_esi, 0xb0) + ebx_unk);
        invoke(field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14), 0xD6B31B2B, field<uint32_t>(in_esi, 0xb4) + ebx_unk);
        invoke(field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14), 0xE474D4E, 0);
        field<uint32_t>(in_esi, 0x94) = 1;
    }
    field<uint32_t>(g_00EC2A08, 0x16c) = 1;
    field<uint8_t>(g_00EC2A08, 0x165) = 0;
    return g_00EC2A08;
}
    }
}
