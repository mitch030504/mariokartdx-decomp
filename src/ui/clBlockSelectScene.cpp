// ---------------------------------------------------------------------------
// clBlockSelectScene.cpp - reconstructed runtime sources, group "clBlockSelectScene" (20 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clBlockSelectScene.h"
namespace mkdx {
    namespace ui {
// 0x00772E80 - clBlockSelectScene__helper_00772E80
// @lift 00772E80
// @branches 5
// @indirect 0
// @calls 00772F00
uint32_t sub_00772E80(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    (void)a0;
    goto L_00772EA0;
    L_00772EA0:;
    if (gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(esi_unk * 4 + 0x990984) * 4 + 0xA918EC)) != 0xFFFFFFFF) {
        do {
            if (gmem<uint32_t>(gmem<uint32_t>(g_00EAEEC4) + eax_unk * 4 + 0x4) < 0x64) goto L_00772EE2;
        } while (field<uint32_t>(ecx_unk, 0x4) != 0xFFFFFFFF);
    }
    if ((int32_t)(esi_unk + 1) < 10) goto L_00772EA0;
    return sub_00772F00();
    L_00772EE2:;
    if (esi_unk != 0xFFFFFFFF) goto L_00772EEC;
    L_00772EEC:;
    return sub_00772F00();
}
// 0x00772F00 - msg_area_select_bg_tex_00772F00
// @lift 00772F00
// @this ecx
// @branches 5
// @indirect 0
uint32_t msg_area_select_bg_tex_00772F00(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4)
{
    uint32_t _ct;
    uint32_t t51;
    uint32_t t53;
    uint32_t t54;
    uint32_t t52;
    uint32_t t55;
    uint32_t ebx_unk = guest_undefined();
    uint32_t r56;
    uint32_t v_m24_unk = guest_undefined();
    uint32_t t57;
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t61;
    uint32_t v_m10;
    uint32_t v_m20;
    uint32_t v_m1C;
    uint32_t v_m18;
    uint32_t v_m14;
    uint32_t v_m24;
    uint32_t v_m5;
    uint32_t v_mC;
    double _fp0 = guest_undefined();
    double _fp1 = guest_undefined();
    (void)self;
    (void)a4;
    v_m10 = g_00EAEEC4;
    field<uint32_t>(in_esi, 0x94) = in_eax;
    _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    invoke(_ct, 0xBAA23380, in_eax, in_edi, in_ebx);
    t51 = field<uint32_t>(in_esi, 0x204);
    v_m20 = _fp0;
    t52 = field<uint32_t>(in_esi, 0x94);
    v_m1C = _fp0;
    t53 = field<uint32_t>(in_esi, 0x14);
    t54 = field<uint32_t>(t51, 0x40);
    v_m18 = _fp1;
    t55 = field<uint32_t>(t53, 0x70);
    v_m14 = _fp1;
    v_m24 = t54 + (t52 + t52 * 4) * 4;
    if (t55 != 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(ebx_unk) + 0x24);
        r56 = invoke(_ct, 0x9F6330);
        t57 = field<uint32_t>(ebx_unk, 0x1c) + (r56 + r56 * 4) * 4;
        gmem<uint32_t>(field<uint32_t>(ebx_unk, 0x1c) + (r56 + r56 * 4) * 4) = v_m24_unk;
        field<uint32_t>(t57, 0x4) = _fp0;
        field<uint32_t>(t57, 0x8) = _fp0;
        field<uint32_t>(t57, 0xc) = _fp1;
        field<uint32_t>(t57, 0x10) = _fp1;
    }
    v_m5 = 0;
    v_mC = 0;
    goto L_00772FA3;
    L_00772FA0:;
    L_00772FA3:;
    if (gmem<uint32_t>(in_esi + (ecx_unk + field<uint32_t>(in_esi, 0x94) * 8 + field<uint32_t>(in_esi, 0x94)) * 4 + 0x9C) != 0xFFFFFFFF) {
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>(eax_unk * 4 + 0xA9C9B8), (uint8_t)(ebx_unk & 0xFFFFFF00 | (int32_t)gmem<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4) + gmem<uint32_t>(eax_unk * 4 + 0x9909B0) * 4 + 0x4) >= 0x64 & 0xFF) != 0 & 0xFF);
        if ((uint8_t)(ebx_unk & 0xFFFFFF00 | (int32_t)gmem<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4) + gmem<uint32_t>(eax_unk * 4 + 0x9909B0) * 4 + 0x4) >= 0x64 & 0xFF) != 0) goto L_00772FFF;
        if (field<uint8_t>(ebp_unk, 0xffffffff) == (uint8_t)ebx_unk) {
            field<uint32_t>(in_esi, 0x8c) = field<uint32_t>(ebp_unk, 0xfffffff8);
            field<uint8_t>(ebp_unk, 0xffffffff) = 1;
        }
        t61 = field<uint32_t>(ebp_unk, 0xfffffff8) + 1;
        ++field<uint32_t>(ebp_unk, 0xfffffff8);
        if ((int32_t)t61 < 9) goto L_00772FA0;
        field<uint16_t>(in_esi, 0x98) = 0;
    return 0;
    }
    field<uint32_t>(in_esi, 0x90) = ecx_unk;
    field<uint16_t>(in_esi, 0x98) = 0;
    return 0;
    L_00772FFF:;
}
// 0x007730F0 - clBlockSelectScene__helper_007730F0
// @lift 007730F0
// @this ecx
// @branches 6
// @indirect 0
uint32_t sub_007730F0(uint32_t self, uint32_t d0, uint32_t a0)
{
    uint32_t __sf__ = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t v_m8;
    (void)self;
    (void)a0;
    if (__sf__) goto L_00773150;
    v_m8 = field<uint32_t>(d0, 0x90);
    L_00773110:;
    if ((int32_t)eax_unk >= (int32_t)field<uint32_t>(d0, 0x90)) goto L_00773147;
    if ((int32_t)gmem<uint32_t>(gmem<uint32_t>(g_00EAEEC4) + gmem<uint32_t>(gmem<uint32_t>(d0 + (eax_unk + field<uint32_t>(d0, 0x94) * 8 + field<uint32_t>(d0, 0x94)) * 4 + 0x9C) * 4 + 0x9909B0) * 4 + 0x4) >= 0x64) {
        if (!__sf__) goto L_00773110;
        return eax_unk | 0xFFFFFFFF;
    }
    if (eax_unk >= 0) {
        if ((int32_t)eax_unk < (int32_t)field<uint32_t>(d0, 0x90)) goto L_00773153;
    }
    L_00773153:;
    return 0;
    L_00773147:;
    L_00773150:;
}
// 0x00773160 - clBlockSelectScene__helper_00773160
// @lift 00773160
// @this ecx
// @branches 4
// @indirect 0
// @calls 007730F0, 007732C0, 004B75D0
uint32_t sub_00773160(uint32_t self, uint32_t d0, uint32_t in_esi)
{
    uint32_t r10;
    uint32_t eax_unk = guest_undefined();
    uint32_t edx_clobber = guest_undefined();
    (void)self;
    if ((int32_t)(field<uint32_t>(d0, 0x8c) + 1) >= (int32_t)field<uint32_t>(d0, 0x90)) goto L_007731AB;
    if (field<uint8_t>(d0, 0x98) != 0) goto L_007731AB;
    r10 = sub_007730F0(guest_undefined(), guest_undefined(), 1);
    if ((int32_t)r10 < 0) goto L_007731AB;
    field<uint32_t>(edx_clobber, 0x8c) = eax_unk;
    sub_007732C0(in_esi);
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, 0x61E);
    }
    return 0;
    L_007731AB:;
}
// 0x007731B0 - clBlockSelectScene__helper_007731B0
// @lift 007731B0
// @this ecx
// @branches 3
// @indirect 0
// @calls 004B75D0
uint32_t sub_007731B0(uint32_t in_eax, uint32_t self)
{
    uint32_t _ct;
    (void)self;
    if (field<uint8_t>(in_eax, 0x98) != 0) goto L_00773230;
    field<uint8_t>(in_eax, 0x98) = 1;
    field<uint8_t>(g_00EC2A08, 0x165) = 0;
    _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>(gmem<uint32_t>(in_eax + (field<uint32_t>(in_eax, 0x94) + field<uint32_t>(in_eax, 0x94) * 8 + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x9C) * 4 + 0xA9C8F0), 3);
    if (g_00EC2A34 == 0) goto L_00773230;
    sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x90));
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, 0x61D);
    }
    return 0;
    L_00773230:;
}
// 0x00776220 - clBlockSelectScene__helper_00776220
// @lift 00776220
// @branches 10
// @indirect 0
uint32_t sub_00776220(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t arg_7)
{
    uint32_t t58;
    uint32_t t59;
    uint32_t _ct;
    uint32_t edi_unk = guest_undefined();
    uint32_t t63;
    uint32_t ebx_unk = guest_undefined();
    uint32_t t68;
    uint32_t v_mC_unk = guest_undefined();
    uint32_t t70;
    uint32_t eax_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t a0_unk = guest_undefined();
    uint32_t v_m14_unk = guest_undefined();
    uint32_t t72;
    uint32_t v_m10;
    uint32_t v_mC;
    uint32_t v_m8;
    uint32_t v_m14;
    (void)a4;
    t58 = field<uint32_t>(in_eax, 0x84);
    field<uint32_t>(in_eax, 0x9c) = a0;
    field<uint32_t>(in_eax, 0x98) = 1;
    t59 = field<uint32_t>(t58, 0x58);
    v_m10 = g_00EAEEC4;
    _ct = field<uint32_t>(t59, 0x14);
    invoke(_ct, 0x38BB2535, 0, in_edi, in_esi, in_ebx);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    invoke(_ct, 0xD460E2C9, 0);
    do {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>(edi_unk), 0);
    } while (edi_unk + 4 < 0xA9CB70);
    t63 = field<uint32_t>(in_eax, 0x84) + 0x58;
    field<uint32_t>(in_eax, 0x9c) = a0;
    _ct = gmem<uint32_t>(gmem<uint32_t>(t63) + 0x14);
    invoke(_ct, 0x184AED9B, a0);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    invoke(_ct, 0xA02CA52, gmem<uint32_t>(field<uint32_t>(in_eax, 0x9c) * 4 + 0x990890));
    v_mC = 0;
    arg_7 = 1;
    v_m8 = 0;
    L_007762F0:;
    t68 = field<uint32_t>(in_eax, 0x84) + 0x58;
    t70 = (int32_t)gmem<uint32_t>(gmem<uint32_t>(g_00EAEEC4) + field<uint32_t>(ebx_unk, 0x9907c8) * 4 + 0x4) >= 0x64 & 0xFF;
    v_m14 = (int32_t)gmem<uint32_t>(gmem<uint32_t>(g_00EAEEC4) + field<uint32_t>(ebx_unk, 0x9907c8) * 4 + 0x4) >= 0x64 & 0xFF;
    invoke(_ct, field<uint32_t>(ebx_unk, 0xa9ca80), (int32_t)gmem<uint32_t>(gmem<uint32_t>(g_00EAEEC4) + field<uint32_t>(ebx_unk, 0x9907c8) * 4 + 0x4) >= 0x64 & 0xFF);
    v_mC = v_mC_unk + t70;
    goto L_00776330;
    L_00776330:;
    if (gmem<uint32_t>(gmem<uint32_t>(edi_unk * 4 + 0xA918EC)) != 0xFFFFFFFF) {
        do {
            if (eax_unk == ebx_unk) goto L_0077642A;
        } while (gmem<uint32_t>(edx_unk + ecx_unk * 4 + 0x4) != 0xFFFFFFFF);
    }
    if (edi_unk + 1 < 10) goto L_00776330;
    L_00776364:;
    if (edi_unk != gmem<uint32_t>(field<uint32_t>(in_eax, 0x9c) * 4 + 0x99079C)) goto L_00776395;
    if (a0_unk == 0) goto L_00776395;
    if (v_m14_unk != 1) {
        if (gmem<uint32_t>(gmem<uint32_t>(g_00EAEEC4) + field<uint32_t>(ebx_unk, 0x9907c8) * 4 + 0x4) == 0) goto L_00776395;
    }
    arg_7 = 0;
    L_00776395:;
    v_m8 = ebx_unk + 4;
    if (ebx_unk + 4 < 0xC8) goto L_007762F0;
    t72 = field<uint32_t>(in_eax, 0x84) + 0x58;
    field<uint8_t>(in_eax, 0xa0) = (uint8_t)(eax_unk & 0xFFFFFF00 | a0_unk & 0xFF);
    _ct = gmem<uint32_t>(gmem<uint32_t>(t72) + 0x14);
    invoke(_ct, 0x41181B1C, ((uint8_t)(eax_unk & 0xFFFFFF00 | a0_unk & 0xFF) == 0 & 0xFF) + 1);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    invoke(_ct, 0xDD07BC9D, v_mC_unk);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    invoke(_ct, 0x5E479724, field<uint32_t>(in_eax, 0x98));
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    return invoke(_ct, 0x626D7039, 0);
    L_0077642A:;
    goto L_00776364;
}
// 0x007D5E70 - clBlockSelectScene__vslot6_00A05024
// @lift 007D5E70
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clBlockSelectScene__vslot6_00A05024(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0xb4) == 0) {
        sub_00833670(self, 0xA04FD0, in_esi);
    }
    if (field<uint32_t>(self, 0xb8) < 0x10) goto L_007D5EA3;
    L_007D5EA3:;
    return 0;
}
// 0x007D5EB0 - clBlockSelectScene__vtable_init_007D5EB0
// @lift 007D5EB0
// @branches 0
// @indirect 0
// @calls 007E89D0, 00775EC0, 00772C50, 007FC000
uint32_t sub_007D5EB0(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)d0;
    g_exceptionList = frame - 12;
    sub_007E89D0(a0, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx, g_exceptionList, 0x918954, 0xFFFFFFFF, a4);
    v_m8 = 0;
    a0 = 0xA05024;
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    v_m8 = 1;
    field<uint32_t>(a0, 0xc0) = 0;
    sub_00775EC0(a0 + 0xC4);
    v_m8 = 2;
    sub_00772C50(a0 + 0x17C, a0 + 0x17C);
    v_m8 = 3;
    field<uint16_t>(a0, 0x388) = 0;
    sub_007FC000(1);
    g_exceptionList = v_m10;
    return a0;
}
// 0x007D5F60 - clBlockSelectScene__dtor_00A05024
// @lift 007D5F60
// @this ecx
// @branches 1
// @indirect 0
// @calls 007D5F90
uint32_t clBlockSelectScene__dtor_00A05024(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007D5F90(self, guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007D5F90 - clBlockSelectScene__vtable_init_007D5F90
// @lift 007D5F90
// @this ecx
// @branches 1
// @indirect 0
// @calls 00606C50, 0060D900, 00402CD0, 00776090, 007E8F40
uint32_t sub_007D5F90(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a6)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t26;
    uint32_t v_m10 = guest_undefined();
    uint32_t r28;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m14;
    (void)a1;
    (void)a6;
    g_exceptionList = frame - 12;
    a0 = 0xA05024;
    v_m8 = 0;
    v_m14 = a0 + 0x17C;
    field<uint32_t>(a0, 0x17c) = 0x9F6354;
    v_m8 = 3;
    sub_00606C50(a0 + 0x17C + 0x204, g_00A57ABC ^ frame, in_edi, in_esi, self, g_exceptionList, 0x91659A, 0xFFFFFFFF, a2);
    field<uint32_t>(a0, 0x17c) = 0x9DAB14;
    v_m8 = 4;
    sub_0060D900(a0 + 0x17C + 0x84);
    v_m8 = 2;
    sub_00402CD0(a0 + 0x17C + 12);
    v_m8 = 1;
    sub_00776090(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), a0 + 0xC4, guest_undefined(), guest_undefined());
    if (field<uint32_t>(a0, 0xb8) >= 0x10) {
        t26 = field<uint32_t>(a0, 0xa4);
        --g_00EAF02C;
        free(t26, t26);
    }
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    r28 = sub_007E8F40(a0);
    g_exceptionList = v_m10;
    return r28;
}
// 0x007D6070 - clBlockSelectScene__vslot8_00A05024
// @lift 007D6070
// @this ecx
// @branches 0
// @indirect 0
// @calls 007B3A70, 007B5690
uint32_t clBlockSelectScene__vslot8_00A05024(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    field<uint32_t>(self, 0xc0) = 6;
    sub_007B3A70(self, in_edi, in_esi, in_ebx);
    sub_007B5690();
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x38), 0x580), 0x14);
    invoke(_ct, 0x16EF4ED9, 3);
    field<uint32_t>(g_00EC2A08, 0x16c) = 1;
    field<uint32_t>(g_00EC2A08, 0x168) = 1;
    return 1;
}
// 0x007D60E0 - clBlockSelectScene__vslot9_00A05024
// @lift 007D60E0
// @this ecx
// @branches 0
// @indirect 0
// @calls 007B56C0
uint32_t clBlockSelectScene__vslot9_00A05024(uint32_t self)
{
    field<uint16_t>(g_00EC2A08, 0x164) = 0;
    return sub_007B56C0(self);
}
// 0x007D6100 - clBlockSelectScene__vslot11_00A05024
// @lift 007D6100
// @this ecx
// @branches 0
// @indirect 0
uint32_t clBlockSelectScene__vslot11_00A05024(uint32_t in_eax, uint32_t self)
{
    return in_eax & 0xFFFFFF00 | field<uint8_t>(self, 0x388) & 0xFF;
}
// 0x007D6110 - clBlockSelectScene__vslot14_00A05024
// @lift 007D6110
// @this ecx
// @branches 2
// @indirect 0
uint32_t clBlockSelectScene__vslot14_00A05024(uint32_t self)
{
    if (g_00EAEE58 == 0) goto L_007D6126;
    if (field<uint32_t>(g_00EAEE58, 0x3c) == 0x3C) {
        return field<uint32_t>(self, 0x154);
    }
    return 0;
    L_007D6126:;
}
// 0x007D6130 - clBlockSelectScene__vslot15_00A05024
// @lift 007D6130
// @this ecx
// @branches 4
// @indirect 0
// @calls 007730F0, 007732C0, 004B75D0
uint32_t clBlockSelectScene__vslot15_00A05024(uint32_t self, uint32_t in_esi)
{
    uint32_t r10;
    uint32_t eax_unk = guest_undefined();
    uint32_t edx_clobber = guest_undefined();
    if (field<uint32_t>(self, 0xc0) != 14) goto L_007D617B;
    if (field<uint8_t>(self, 0x214) != 0) goto L_007D617B;
    r10 = sub_007730F0(self, guest_undefined(), 0xFFFFFFFF);
    if ((int32_t)r10 < 0) goto L_007D617B;
    field<uint32_t>(edx_clobber, 0x8c) = eax_unk;
    sub_007732C0(in_esi);
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, 0x61E);
    }
    return 0;
    L_007D617B:;
}
// 0x007D6180 - clBlockSelectScene__vslot16_00A05024
// @lift 007D6180
// @this ecx
// @branches 1
// @indirect 0
// @calls 00773160
uint32_t clBlockSelectScene__vslot16_00A05024(uint32_t self)
{
    if (field<uint32_t>(self, 0xc0) == 14) {
    return sub_00773160(self, guest_undefined(), guest_undefined());
    }
    return 0;
}
// 0x007D61A0 - clBlockSelectScene__vslot17_00A05024
// @lift 007D61A0
// @this ecx
// @branches 3
// @indirect 0
// @calls 007731B0
uint32_t clBlockSelectScene__vslot17_00A05024(uint32_t self)
{
    uint32_t eax_unk = guest_undefined();
    if (field<uint32_t>(self, 0xc0) < 6) goto L_007D61B7;
    if (field<uint32_t>(self, 0xc0) <= 10) {
        field<uint8_t>(self, 0x165) = 1;
    }
    if (eax_unk == 14) {
    return sub_007731B0(guest_undefined(), self);
    }
    return 0;
    L_007D61B7:;
}
// 0x007D61D0 - clBlockSelectScene__vslot18_00A05024
// @lift 007D61D0
// @this ecx
// @branches 14
// @indirect 0
// @calls 008C6AED, 00838CC0, 00776220, 00772F00
uint32_t clBlockSelectScene__vslot18_00A05024(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t _ct;
    uint32_t r72;
    uint32_t r75;
    uint32_t eax_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t r71 = guest_undefined();
    uint32_t phi2;
    uint32_t esp_after_call67 = guest_undefined();
    uint32_t esp_after_call68 = guest_undefined();
    uint32_t v_mC;
    uint32_t v_m8;
    double _fp0;
    (void)a3;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x30);
    r72 = invoke(_ct, in_edi, in_esi, in_ebx);
    if ((uint8_t)r72 == 0) goto L_007D621D;
    if (field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) != 3) goto L_007D621D;
    if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x69) != 0) {
        if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6a) == 0) goto L_007D620B;
    }
    invoke(_ct);
    L_007D620B:;
    if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6b) != 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x44);
        invoke(_ct);
    }
    v_mC = 0xFFFFFFFF;
    v_m8 = 0;
    goto L_007D6230;
    L_007D6230:;
    if ((g_00EC5B68 & 1) != 0) goto L_007D62BF;
    g_00EC5B68 |= 1;
    if (g_00EAF4EC != 0) goto L_007D62B2;
    ++g_00EAF02C;
    r75 = malloc(0x1E88);
    if (r75 != 0) {
        ChangeDisplaySettingsW(eax_unk, eax_unk);
        sprintf(g_00EAF02C, 0xEAB8A0, 0xA10178, 0x1E88, g_00EAF02C);
        MessageBoxA(esi_unk, 0xEAB8A0, 0xA10168, 0x51000);
        L_007D62AC:;
        g_00EAF4EC = esi_unk;
        L_007D62B2:;
        sub_008C6AED(0x942A90);
        L_007D62BF:;
        if (g_00A5C33F != 0) {
            EnterCriticalSection(0xEABAAC);
        }
        if (g_00A5C33F != 0) {
            LeaveCriticalSection(0xEABAAC);
        }
        if ((uint8_t)ebx_unk == 0) goto L_007D6310;
        GetKeyState(field<uint32_t>(ebp_unk, 0xfffffffc) + 0x30);
        phi2 = (uint16_t)r71;
    } else {
        sub_00838CC0();
        goto L_007D62AC;
        L_007D6310:;
        phi2 = 0;
    }
    if ((uint8_t)phi2 < 0) {
        field<uint32_t>(ebp_unk, 0xfffffff8) = field<uint32_t>(ebp_unk, 0xfffffffc);
    }
    field<uint32_t>(ebp_unk, 0xfffffffc) = esi_unk + 1;
    if (esi_unk + 1 < 10) goto L_007D6230;
    if (field<uint32_t>(ebp_unk, 0xfffffff8) != 0xFFFFFFFF) {
        field<uint8_t>(self, 0x389) = 1;
        sub_00776220(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), field<uint32_t>(ebp_unk, 0xfffffff8), field<uint32_t>(ebp_unk, 0xfffffff8));
        field<uint32_t>(self, 0xc8) = _fp0;
        field<uint8_t>(self, 0xcc) = 0;
        sub_00772F00();
        gmem<uint32_t>(self + 0x17C + 0x4) = _fp0;
        gmem<uint8_t>(self + 0x17C + 0x8) = 0;
        field<uint32_t>(self, 0xc0) = 6;
    }
    _ct = gmem<uint32_t>(field<uint32_t>(self, 0xc0) * 4 + 0xA75248);
    invoke(_ct);
    _fp0 = field<uint32_t>(ebp_unk, 0x8);
    gmem<uint32_t>(esp_after_call67 + -4) = _fp0;
    invoke(_ct, self + 0xC4);
    _fp0 = field<uint32_t>(ebp_unk, 0x8);
    gmem<uint32_t>(esp_after_call68 + -4) = _fp0;
    return invoke(_ct, self + 0x17C);
    L_007D621D:;
}
// 0x007D63C0 - clBlockSelectScene__vslot19_00A05024
// @lift 007D63C0
// @branches 4
// @indirect 0
uint32_t clBlockSelectScene__vslot19_00A05024()
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t _ct;
    if ((int32_t)field<uint32_t>(ecx_unk, 0xc0) < 6) goto L_007D63E4;
    if ((int32_t)field<uint32_t>(ecx_unk, 0xc0) <= 10) {
        _ct = field<uint32_t>(field<uint32_t>(ecx_unk, 0xc4), 0x10);
        invoke(_ct);
    }
    if ((int32_t)field<uint32_t>(ecx_unk, 0xc0) < 12) goto L_007D6406;
    if ((int32_t)field<uint32_t>(ecx_unk, 0xc0) <= 0x10) {
    return invoke(field<uint32_t>(field<uint32_t>(ecx_unk, 0x17c), 0x10));
    }
    return 0;
    L_007D63E4:;
    L_007D6406:;
}
// 0x007D65C0 - clBlockSelectScene__member_007D65C0
// @lift 007D65C0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00772E80
uint32_t clBlockSelectScene__member_007D65C0(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t r7;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x17c), 0x8);
    r7 = invoke(_ct, in_edi, in_esi);
    if ((uint8_t)r7 != 0) {
        if (field<uint8_t>(self, 0x389) == 0) {
            sub_00772E80(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self + 0x17C);
        }
        field<uint32_t>(self, 0xc0) = 12;
    }
    return 0;
}
    }
}
#include "mkdx/ui/clBlockSelectAnimation.h"
