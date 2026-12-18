// ---------------------------------------------------------------------------
// animation.cpp - reconstructed runtime sources, group "animation" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/animation.h"
namespace mkdx {
    namespace ui {
// 0x007B0CA0 - animation_state_set_007B0CA0
// @lift 007B0CA0
// @this ecx
// @branches 4
// @indirect 0
uint32_t animation_state_set_007B0CA0(uint32_t in_eax, uint32_t self, uint32_t d0, uint32_t a0)
{
    uint32_t ecx_unk = guest_undefined();
    (void)self;
    if (field<uint32_t>(in_eax, 0x8) == 1) {
        field<uint32_t>(in_eax, 0x8) = 2;
    }
    if (d0 == 0) goto L_007B0CC1;
    if (d0 != 1) {
        if (d0 != 2) goto L_007B0CC3;
    }
    L_007B0CC3:;
    field<uint8_t>(in_eax, 0x15) = (uint8_t)ecx_unk;
    field<uint32_t>(in_eax, 0x1c) = a0;
    field<uint32_t>(in_eax, 0x18) = d0;
    return in_eax;
    L_007B0CC1:;
}
    }
}
