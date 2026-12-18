// ---------------------------------------------------------------------------
// clTeamSelectAnimationMessage.cpp - reconstructed runtime sources, group "clTeamSelectAnimationMessage" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTeamSelectAnimationMessage.h"
namespace mkdx {
    namespace ui {
// 0x007B3920 - clTeamSelectAnimationMessage__dtor_009FB3C4
// @lift 007B3920
// @this ecx
// @branches 4
// @indirect 0
uint32_t clTeamSelectAnimationMessage__dtor_009FB3C4(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r10;
    uint32_t __pf__ = guest_undefined();
    uint32_t r11;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x8);
    r10 = invoke(_ct, in_esi);
    if ((uint8_t)r10 == 0) goto L_007B396D;
    if (field<uint8_t>(self, 0x8) == 0) goto L_007B396D;
    if (__pf__) goto L_007B396D;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x18);
    r11 = invoke(_ct, 0xB141D0DB);
    if (r11 != 2) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, 0xB141D0DB, 2);
    }
    return 0;
    L_007B396D:;
}
    }
}
