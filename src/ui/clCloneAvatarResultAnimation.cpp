// ---------------------------------------------------------------------------
// clCloneAvatarResultAnimation.cpp - reconstructed runtime sources, group "clCloneAvatarResultAnimation" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clCloneAvatarResultAnimation.h"
namespace mkdx {
    namespace ui {
// 0x0077ADE0 - clCloneAvatarResultAnimation__dtor_delete_009F6794
// @lift 0077ADE0
// @this ecx
// @branches 1
// @indirect 0
// @calls 0077AE10
uint32_t clCloneAvatarResultAnimation__dtor_delete_009F6794(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_0077AE10(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x0077AE10 - clCloneAvatarResultAnimation__vtable_init_0077AE10
// @lift 0077AE10
// @this ecx
// @branches 4
// @indirect 0
// @calls 004B86A0, 008494D0, 008C69E3, 00606C50, 0060D900, 00402CD0
uint32_t sub_0077AE10(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t61;
    uint32_t eax_unk = guest_undefined();
    uint32_t t64;
    uint32_t esi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t67;
    uint32_t t70;
    uint32_t r80;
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
    a0 = 0x9F6794;
    v_m8 = 6;
    if (field<uint32_t>(a0, 0xb0) != 0) {
        t61 = field<uint32_t>(a0, 0xb0);
        v_m14 = field<uint32_t>(a0, 0xb0);
        if (t61 != 0) {
            sub_004B86A0(self, eax_unk);
            t64 = field<uint32_t>(a0, 0xb0);
            --g_00EAF02C;
            free(t64);
            esi_unk = 0;
        }
        --g_00EAF02C;
        free(esi_unk);
        field<uint32_t>(a0, 0xb0) = 0;
    }
    if (field<uint32_t>(a0, 0xb4) != 0) {
        t67 = field<uint32_t>(a0, 0xb4);
        field<uint32_t>(ebp_unk, 0xfffffff0) = field<uint32_t>(a0, 0xb4);
        if (t67 != 0) {
            sub_004B86A0(eax_unk);
            t70 = field<uint32_t>(ebp_unk, 0xfffffff0);
            --g_00EAF02C;
            free(t70, t70);
            esi_unk = 0;
        }
        --g_00EAF02C;
        free(esi_unk);
        field<uint32_t>(a0, 0xb4) = 0;
    }
    sub_008494D0();
    field<uint8_t>(ebp_unk, 0xfffffffc) = 4;
    sub_008C69E3(a0 + 0xB8, 4, 2, 0x4BA390);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 3;
    sub_00606C50(a0 + 0xA8);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 2;
    sub_00606C50(a0 + 0xA0);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
    sub_00606C50(a0 + 0x98);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 0;
    sub_00606C50(a0 + 0x90);
    a0 = 0x9DAB14;
    field<uint32_t>(ebp_unk, 0xfffffffc) = 7;
    sub_0060D900(a0 + 0x84);
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    r80 = sub_00402CD0(a0 + 12);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r80;
}
// 0x0077B6F0 - clCloneAvatarResultAnimation__vslot2_009F6794
// @lift 0077B6F0
// @this ecx
// @branches 11
// @indirect 0
uint32_t clCloneAvatarResultAnimation__vslot2_009F6794(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r16;
    uint32_t r17;
    uint32_t r18;
    uint32_t r19;
    uint32_t r20;
    uint32_t eax_unk = guest_undefined();
    _ct = field<uint32_t>(field<uint32_t>(self, 0x90), 0x4);
    r16 = invoke(_ct, in_esi);
    if ((uint8_t)r16 == 0) goto L_0077B796;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x98), 0x4);
    r17 = invoke(_ct);
    if ((uint8_t)r17 == 0) goto L_0077B796;
    _ct = field<uint32_t>(field<uint32_t>(self, 0xa0), 0x4);
    r18 = invoke(_ct);
    if ((uint8_t)r18 == 0) goto L_0077B796;
    _ct = field<uint32_t>(field<uint32_t>(self, 0xa8), 0x4);
    r19 = invoke(_ct);
    if ((uint8_t)r19 == 0) goto L_0077B796;
    if (field<uint8_t>(field<uint32_t>(self, 0xb0), 0x40) == 0) goto L_0077B796;
    if (field<uint8_t>(field<uint32_t>(self, 0xb4), 0x40) == 0) goto L_0077B796;
    if (field<uint8_t>(self, 0x80) == 0) goto L_0077B796;
    if (field<uint8_t>(field<uint32_t>(self, 0xb8), 0x38) == 0) goto L_0077B796;
    if (field<uint8_t>(field<uint32_t>(self, 0xbc), 0x38) == 0) goto L_0077B796;
    if (field<uint32_t>(self, 0x2d0) == 0) goto L_0077B796;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x2d0), 0x8);
    r20 = invoke(_ct);
    if ((uint8_t)r20 != 0) {
        return eax_unk & 0xFFFFFF00 | 1;
    }
    return eax_unk & 0xFFFFFF00;
    L_0077B796:;
}
// 0x0077B7C0 - clCloneAvatarResultAnimation__dtor_009F6794
// @lift 0077B7C0
// @branches 5
// @indirect 0
// @calls 004B8C30, 006CAF80
uint32_t clCloneAvatarResultAnimation__dtor_009F6794()
{
    uint32_t esi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t r15;
    sub_004B8C30(esi_unk, ebx_unk);
    sub_004B8C30();
    if (field<uint8_t>(ecx_unk, 0x80) == 0) goto L_0077B848;
    if (field<uint32_t>(ecx_unk, 0x8c) != 0xFFFFFFFF) {
        field<uint8_t>(g_00EC2A08, 0x165) = 0;
        if ((int32_t)field<uint32_t>(ecx_unk, 0x8c) <= 0) goto L_0077B83B;
        if ((int32_t)field<uint32_t>(ecx_unk, 0x8c) >= 14) goto L_0077B83B;
        if (field<uint32_t>(g_00EAEE58, 0x3c) == 0x28) {
            r15 = sub_006CAF80(edi_unk);
            field<uint8_t>(ecx_unk, 0x2bd) = (uint8_t)r15;
            goto L_0077B83B;
        }
        field<uint8_t>(ecx_unk, 0x2bd) = (uint8_t)(g_00EC2A08 & 0xFFFFFF00 | field<uint8_t>(g_00EAEE6C, 0x6b) & 0xFF);
        L_0077B83B:;
    return invoke(gmem<uint32_t>(field<uint32_t>(ecx_unk, 0x8c) * 4 + 0xA798B8));
    }
    return 0;
    L_0077B848:;
}
    }
}
