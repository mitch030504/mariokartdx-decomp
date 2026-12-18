// ---------------------------------------------------------------------------
// clCloneRuleLevelBarAnimation.cpp - reconstructed runtime sources, group "clCloneRuleLevelBarAnimation" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clCloneRuleLevelBarAnimation.h"
namespace mkdx {
    namespace ui {
// 0x00782840 - clCloneRuleLevelBarAnimation__dtor_delete_009F7114
// @lift 00782840
// @this ecx
// @branches 1
// @indirect 0
// @calls 00782870
uint32_t clCloneRuleLevelBarAnimation__dtor_delete_009F7114(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_00782870(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x00782870 - clCloneRuleLevelBarAnimation__vtable_init_00782870
// @lift 00782870
// @this ecx
// @branches 4
// @indirect 0
// @calls 004B86A0, 008C69E3, 0060D900, 00402CD0
uint32_t sub_00782870(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t46;
    uint32_t eax_unk = guest_undefined();
    uint32_t t49;
    uint32_t edi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t52;
    uint32_t t55;
    uint32_t r60;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m14;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    (void)a1;
    (void)a7;
    g_exceptionList = frame - 12;
    a0 = 0x9F7114;
    v_m8 = 1;
    if (field<uint32_t>(a0, 0x90) != 0) {
        t46 = field<uint32_t>(a0, 0x90);
        v_m14 = field<uint32_t>(a0, 0x90);
        if (t46 != 0) {
            sub_004B86A0(self, eax_unk);
            t49 = field<uint32_t>(a0, 0x90);
            --g_00EAF02C;
            free(t49);
            edi_unk = 0;
        }
        --g_00EAF02C;
        free(edi_unk);
        field<uint32_t>(a0, 0x90) = 0;
    }
    if (field<uint32_t>(a0, 0x94) != 0) {
        t52 = field<uint32_t>(a0, 0x94);
        field<uint32_t>(ebp_unk, 0xfffffff0) = field<uint32_t>(a0, 0x94);
        if (t52 != 0) {
            sub_004B86A0(eax_unk);
            t55 = field<uint32_t>(ebp_unk, 0xfffffff0);
            --g_00EAF02C;
            free(t55, t55);
            edi_unk = 0;
        }
        --g_00EAF02C;
        free(edi_unk);
        field<uint32_t>(a0, 0x94) = 0;
    }
    field<uint8_t>(ebp_unk, 0xfffffffc) = 0;
    sub_008C69E3(a0 + 0x98, 4, 2, 0x4BA390);
    a0 = 0x9DAB14;
    field<uint32_t>(ebp_unk, 0xfffffffc) = 2;
    sub_0060D900(a0 + 0x84);
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    r60 = sub_00402CD0(a0 + 12);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r60;
}
// 0x00782B60 - clCloneRuleLevelBarAnimation__vslot2_009F7114
// @lift 00782B60
// @this ecx
// @branches 3
// @indirect 0
uint32_t clCloneRuleLevelBarAnimation__vslot2_009F7114(uint32_t self)
{
    uint32_t eax_unk = guest_undefined();
    if (field<uint8_t>(field<uint32_t>(self, 0x90), 0x40) == 0) goto L_00782B88;
    if (field<uint8_t>(field<uint32_t>(self, 0x94), 0x40) == 0) goto L_00782B88;
    if (field<uint8_t>(self, 0x80) != 0) {
        return field<uint32_t>(self, 0x94) & 0xFFFFFF00 | 1;
    }
    return eax_unk & 0xFFFFFF00;
    L_00782B88:;
}
// 0x00782C20 - clCloneRuleLevelBarAnimation__dtor_009F7114
// @lift 00782C20
// @branches 2
// @indirect 0
// @calls 004B8C30
uint32_t clCloneRuleLevelBarAnimation__dtor_009F7114()
{
    uint32_t edi_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    sub_004B8C30(edi_unk, esi_unk);
    sub_004B8C30();
    if (field<uint8_t>(ecx_unk, 0x80) == 0) goto L_00782C5F;
    if (field<uint32_t>(ecx_unk, 0x8c) != 0xFFFFFFFF) {
    return invoke(gmem<uint32_t>(field<uint32_t>(ecx_unk, 0x8c) * 4 + 0xA796B0));
    }
    return 0;
    L_00782C5F:;
}
    }
}
