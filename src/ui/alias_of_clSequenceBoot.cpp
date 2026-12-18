// ---------------------------------------------------------------------------
// alias_of_clSequenceBoot.cpp - reconstructed runtime sources, group "alias_of_clSequenceBoot" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/alias_of_clSequenceBoot.h"
namespace mkdx {
    namespace ui {
// 0x007DB0B0 - alias_of_clSequenceBoot__attr_update_007DB0B0
// @lift 007DB0B0
// @branches 3
// @indirect 0
// @calls 007FB6C0
uint32_t alias_of_clSequenceBoot__attr_update_007DB0B0(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r10;
    uint32_t eax_unk = guest_undefined();
    uint32_t _ct;
    uint32_t r11;
    uint32_t r12;
    r10 = sub_007FB6C0(in_edi);
    if ((uint8_t)r10 != 0) goto L_007DB0C1;
    do {
        return eax_unk & 0xFFFFFF00;
        L_007DB0C1:;
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0xc0), 0x8);
        r11 = invoke(_ct);
        if ((uint8_t)r11 == 0) goto L_007DB0BE;
    } while (field<uint32_t>(in_esi, 0x240) == 0);
    _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x240), 0x1c);
    r12 = invoke(_ct);
    return r12 & 0xFFFFFF00 | (uint8_t)r12 != 0 & 0xFF;
    L_007DB0BE:;
}
    }
}
