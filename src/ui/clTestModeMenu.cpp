// ---------------------------------------------------------------------------
// clTestModeMenu.cpp - reconstructed runtime sources, group "clTestModeMenu" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTestModeMenu.h"
namespace mkdx {
    namespace ui {
// 0x0084F5E0 - clTestModeMenu__helper_0084F5E0
// @lift 0084F5E0
// @this ecx
// @branches 15
// @indirect 0
uint32_t sub_0084F5E0(uint32_t self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t t31;
    uint32_t ebx_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t v_m8;
    uint32_t v_mC;
    (void)self;
    v_m8 = 0xFFFF;
    v_mC = 0;
    if (a1 < 0xFFFF) goto L_0084F600;
    L_0084F600:;
    if (gmem<uint32_t>(eax_unk) > 0) goto L_0084F607;
    L_0084F607:;
    a1 = gmem<uint32_t>(eax_unk);
    v_mC = 0xFFFF;
    v_m8 = 0;
    if (a2 < 0xFFFF) goto L_0084F61D;
    L_0084F61D:;
    if (gmem<uint32_t>(eax_unk) > 0) goto L_0084F624;
    L_0084F624:;
    a2 = 0xFFFF;
    v_mC = 0;
    if (a3 < 0xFFFF) goto L_0084F637;
    L_0084F637:;
    if (gmem<uint32_t>(eax_unk) > 0) goto L_0084F63E;
    L_0084F63E:;
    a3 = gmem<uint32_t>(eax_unk);
    a2 = 0xFFFF;
    v_mC = 0;
    if (a4 < 0xFFFF) goto L_0084F655;
    L_0084F655:;
    if (gmem<uint32_t>(eax_unk) > 0) goto L_0084F65C;
    L_0084F65C:;
    a2 = 0xFFFF;
    a4 = 0;
    if (a5 < 0xFFFF) goto L_0084F66F;
    L_0084F66F:;
    if (gmem<uint32_t>(eax_unk) > 0) goto L_0084F676;
    L_0084F676:;
    a2 = 0xFFFF;
    a4 = 0;
    if (a6 < 0xFFFF) goto L_0084F68D;
    L_0084F68D:;
    if (gmem<uint32_t>(eax_unk) > 0) goto L_0084F695;
    L_0084F695:;
    if (gmem<uint32_t>(eax_unk) != edx_unk) {
        t31 = gmem<uint32_t>(eax_unk);
        field<uint32_t>(a0, 0x58) = edx_unk;
        field<uint32_t>(a0, 0x48) = t31;
        field<uint32_t>(a0, 0x68) = edx_unk - t31;
    }
    if (ebx_unk != ecx_unk) {
        field<uint32_t>(a0, 0x5c) = ecx_unk;
        field<uint32_t>(a0, 0x4c) = ebx_unk;
        field<uint32_t>(a0, 0x6c) = ecx_unk - ebx_unk;
    }
    if (eax_unk != 0) {
        field<uint32_t>(a0, 0x60) = eax_unk;
        field<uint32_t>(a0, 0x50) = edi_unk + edi_unk * 1 - eax_unk;
        field<uint32_t>(a0, 0x70) = eax_unk - (edi_unk + edi_unk * 1 - eax_unk);
    }
    return 0;
}
    }
}
