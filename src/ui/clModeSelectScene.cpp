// ---------------------------------------------------------------------------
// clModeSelectScene.cpp - reconstructed runtime sources, group "clModeSelectScene" (19 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clModeSelectScene.h"
namespace mkdx {
    namespace ui {
// 0x007A7660 - clModeSelectScene__helper_007A7660
// @lift 007A7660
// @this ecx
// @branches 4
// @indirect 0
uint32_t sub_007A7660(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t _ct;
    uint32_t t17;
    uint32_t ecx_unk = guest_undefined();
    uint32_t v_m8_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t v_mC;
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)a3;
    (void)a0;
    (void)a1;
    (void)a2;
    _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>(field<uint32_t>(in_edi, 0xa0) * 4 + 0xA9C74C), 1, in_esi);
    t17 = (field<uint32_t>(in_edi, 0xa0) + field<uint32_t>(in_edi, 0xa0) * 2) * 4 + 0x98F8E8;
    v_mC = (field<uint32_t>(in_edi, 0xa0) + field<uint32_t>(in_edi, 0xa0) * 2) * 4 + 0x98F8E8;
    if ((int32_t)gmem<uint32_t>(t17) > 0) {
        v_m8 = 0;
        do {
            if (field<uint8_t>(in_edi, 0xa6) != 0) {
            }
            if (ecx_unk != 0xFFFFFFFF) {
                gmem<uint8_t>(gmem<uint32_t>(field<uint32_t>(in_edi, 0x14) + (gmem<uint32_t>(v_m8_unk + field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x14), 0x10), 0x5c) * 1) * 8 - gmem<uint32_t>(v_m8_unk + field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x14), 0x10), 0x5c) * 1)) * 8 + 0x8) + 0x40) = (uint8_t)(edx_unk & 0xFFFFFF00 | ecx_unk == esi_unk & 0xFF);
            }
            v_m8 = v_m8_unk + 0x18;
        } while ((int32_t)(esi_unk + 1) < (int32_t)gmem<uint32_t>(eax_unk));
    }
    return 0;
}
// 0x007A76F0 - clModeSelectScene__helper_007A76F0
// @lift 007A76F0
// @this ecx
// @branches 3
// @indirect 0
// @calls 004B75D0
uint32_t sub_007A76F0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1)
{
    uint32_t _ct;
    (void)self;
    (void)a0;
    (void)a1;
    _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>(field<uint32_t>(in_esi, 0xa0) * 4 + 0xA9C74C), 4, in_edi);
    if (field<uint32_t>(in_esi, 0xa0) != 0) goto L_007A774F;
    if (field<uint32_t>(in_esi, 0x9c) != 1) goto L_007A774F;
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x94));
    }
    return 0;
    L_007A774F:;
}
// 0x007A7750 - clModeSelectScene__helper_007A7750
// @lift 007A7750
// @this ecx
// @branches 14
// @indirect 0
// @calls 004032B0
uint32_t sub_007A7750(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0)
{
    uint32_t _ct;
    uint32_t r25;
    uint32_t _jt;
    uint32_t r27;
    uint32_t r28;
    uint32_t r29;
    uint32_t r30;
    uint32_t eax_unk = guest_undefined();
    uint32_t r31;
    uint32_t r32;
    (void)self;
    (void)in_edi;
    (void)a0;
    _ct = gmem<uint32_t>(gmem<uint32_t>(in_esi) + 0x8);
    r25 = invoke(_ct);
    if ((uint8_t)r25 == 0) {
    return 0;
    }
    if (field<uint32_t>(g_00EAEE6C, 0x10) - 2 > 3) goto L_007A7865;
    _jt = gmem<uint32_t>((field<uint32_t>(g_00EAEE6C, 0x10) - 2) * 4 + 0x7A786C);
    if (_jt != 0x7A777A) {
        if (_jt == 0x7A77A6) goto L_007A77A6;
        if (_jt == 0x7A77C5) goto L_007A77C5;
        if (_jt == 0x7A7848) goto L_007A7848;
    return invoke(_jt);
    }
    r27 = sub_004032B0(in_esi + 12, gmem<uint32_t>(field<uint32_t>(in_esi, 0xa0) * 4 + 0xA9C74C));
    if ((uint8_t)(r27 & 0xFFFFFF00 | (uint8_t)r27 == 0 & 0xFF) == 0) goto L_007A7867;
    field<uint8_t>(in_esi, 0xa4) = 1;
    return 0;
    L_007A77A6:;
    r28 = sub_004032B0(in_esi + 12, gmem<uint32_t>(field<uint32_t>(in_esi, 0xa0) * 4 + 0xA9C74C));
    return r28 & 0xFFFFFF00 | (uint8_t)r28 == 0 & 0xFF;
    L_007A77C5:;
    if (field<uint32_t>(in_esi, 0x9c) != 0) goto L_007A7810;
    r29 = sub_004032B0(in_esi + 12, gmem<uint32_t>(field<uint32_t>(in_esi, 0xa0) * 4 + 0xA9C7A0));
    if ((uint8_t)r29 != 0) {
        if (field<uint32_t>(in_esi, 0xa0) != 0) goto L_007A7865;
    }
    L_007A7800:;
    r30 = sub_004032B0(in_esi + 12);
    if ((uint8_t)r30 != 0) goto L_007A7865;
    return eax_unk & 0xFFFFFF00 | 1;
    L_007A7810:;
    if (field<uint32_t>(in_esi, 0x9c) != 1) goto L_007A7865;
    r31 = sub_004032B0(in_esi + 12, gmem<uint32_t>(field<uint32_t>(in_esi, 0xa0) * 4 + 0xA9C7A0));
    if ((uint8_t)r31 != 0) {
        if (field<uint32_t>(in_esi, 0xa0) != 0) goto L_007A7865;
    }
    goto L_007A7800;
    L_007A7848:;
    r32 = sub_004032B0(in_esi + 12, gmem<uint32_t>(field<uint32_t>(in_esi, 0xa0) * 4 + 0xA9C74C));
    return r32 & 0xFFFFFF00 | (uint8_t)r32 == 0 & 0xFF;
    L_007A7865:;
    L_007A7867:;
    return 0;
}
// 0x007A7AE0 - clModeSelectScene__helper_007A7AE0
// @lift 007A7AE0
// @this ecx
// @branches 3
// @indirect 0
// @calls 007A7880, 004B75D0
uint32_t sub_007A7AE0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7, uint32_t a3)
{
    uint32_t _ct;
    uint32_t edi_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    (void)self;
    (void)a1;
    (void)a7;
    (void)a3;
    sub_007A7880(in_edi, in_esi, in_ebx, a2);
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x90));
    }
    goto L_007A7B20;
    L_007A7B20:;
    do {
        _ct = field<uint32_t>(field<uint32_t>(a0, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((edi_unk + (esi_unk + field<uint32_t>(a0, 0xa0) * 2 + field<uint32_t>(a0, 0xa0)) * 2) * 4 + 0xA9C758), 0);
    } while (edi_unk + 1 < 2);
    if ((int32_t)(esi_unk + 1) < 3) goto L_007A7B20;
    return 0;
}
// 0x007A7CF0 - clModeSelectScene__helper_007A7CF0
// @lift 007A7CF0
// @this ecx
// @branches 8
// @indirect 0
// @calls 0071D700
uint32_t sub_007A7CF0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1)
{
    uint32_t _ct;
    uint32_t r15;
    uint32_t esi_unk = guest_undefined();
    uint32_t r16;
    uint32_t edi_unk = guest_undefined();
    uint32_t a0_unk = guest_undefined();
    uint32_t v_m8_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t v_mC;
    uint32_t v_m8;
    (void)self;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    _ct = gmem<uint32_t>(gmem<uint32_t>(a0) + 0x8);
    r15 = invoke(_ct, in_ebx);
    if ((uint8_t)r15 != 0) {
        v_mC = g_00A7AF18;
        if ((int32_t)g_00A7AF18 >= 0) {
            a0 = 0;
            v_m8 = 0;
            do {
                if (esi_unk != g_00A7AF18) {
                    r16 = sub_0071D700();
                    if ((uint8_t)r16 == 0) {
                        do {
                            _ct = field<uint32_t>(field<uint32_t>(a0, 0x64), 0x14);
                            invoke(_ct, gmem<uint32_t>((edi_unk + (a0_unk + field<uint32_t>(a0, 0xa0) * 2 + field<uint32_t>(a0, 0xa0)) * 2) * 4 + 0xA9C758), 0);
                        } while (edi_unk + 1 < 2);
                        goto L_007A7DAD;
                    }
                    if (gmem<uint32_t>(a1 + v_m8_unk * 4) == edi_unk) {
                    }
                    _ct = field<uint32_t>(field<uint32_t>(a0, 0x64), 0x14);
                    invoke(_ct, gmem<uint32_t>((edi_unk + (a0_unk + field<uint32_t>(a0, 0xa0) * 2 + field<uint32_t>(a0, 0xa0)) * 2) * 4 + 0xA9C758), ecx_unk);
                    if (edi_unk + 1 < 2) goto L_007A7D70;
                    L_007A7DAD:;
                    a0 = a0_unk + 1;
                }
                v_m8 = esi_unk + 1;
            } while ((int32_t)(esi_unk + 1) < 4);
        }
    }
    return 0;
    L_007A7D70:;
}
// 0x007E95B0 - clModeSelectScene__vslot6_00A0899C
// @lift 007E95B0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clModeSelectScene__vslot6_00A0899C(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0xb4) == 0) {
        sub_00833670(self, 0xA08948, in_esi);
    }
    if (field<uint32_t>(self, 0xb8) < 0x10) goto L_007E95E3;
    L_007E95E3:;
    return 0;
}
// 0x007E95F0 - clModeSelectScene__vtable_init_007E95F0
// @lift 007E95F0
// @branches 0
// @indirect 0
// @calls 007E89D0, 007A7330, 0071D870, 007EA020
uint32_t sub_007E95F0(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t ecx_clobber = guest_undefined();
    uint32_t r7;
    uint32_t r8;
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)d0;
    g_exceptionList = frame - 12;
    sub_007E89D0(a0, g_00A57ABC ^ frame, in_esi, in_ebx, g_exceptionList, 0x918745, 0xFFFFFFFF, a4);
    v_m8 = 0;
    a0 = 0xA0899C;
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    v_m8 = 1;
    sub_007A7330(in_edi, a0 + 0xC0);
    v_m8 = 2;
    field<uint32_t>(a0, 0x168) = 0;
    field<uint16_t>(a0, 0x16c) = 0;
    field<uint32_t>(a0, 0x170) = 1;
    field<uint8_t>(a0, 0x174) = 0;
    field<uint32_t>(a0, 0x34) = 0xFFFFFFFF;
    field<uint8_t>(a0, 0x40) = 0;
    field<uint8_t>(a0, 0x16e) = (uint8_t)(ecx_clobber & 0xFFFFFF00 | in_edi != 0xFFFFFFFF & 0xFF);
    r7 = sub_0071D870(ecx_clobber & 0xFFFFFF00 | in_edi != 0xFFFFFFFF & 0xFF);
    field<uint32_t>(a0, 0x170) = r7;
    r8 = sub_007EA020();
    field<uint8_t>(a0, 0x174) = (uint8_t)r8;
    g_exceptionList = v_m10;
    return a0;
}
// 0x007E96C0 - clModeSelectScene__dtor_00A0899C
// @lift 007E96C0
// @this ecx
// @branches 1
// @indirect 0
// @calls 007E96F0
uint32_t clModeSelectScene__dtor_00A0899C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007E96F0(self, guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007E96F0 - clModeSelectScene__vtable_init_007E96F0
// @lift 007E96F0
// @this ecx
// @branches 1
// @indirect 0
// @calls 007A75D0, 007E8F40
uint32_t sub_007E96F0(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t18;
    uint32_t v_m10 = guest_undefined();
    uint32_t r20;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)a4;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0xA0899C;
    v_m8 = 1;
    field<uint8_t>(field<uint32_t>(a0, 0x38), 0xec3) = 1;
    sub_007A75D0(a0 + 0xC0, guest_undefined(), guest_undefined(), a0 + 0xC0, g_00A57ABC ^ frame, in_esi, g_exceptionList, 0x9160C6, 0xFFFFFFFF, a1);
    if (field<uint32_t>(a0, 0xb8) >= 0x10) {
        t18 = field<uint32_t>(a0, 0xa4);
        --g_00EAF02C;
        free(t18);
    }
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    r20 = sub_007E8F40(a0);
    g_exceptionList = v_m10;
    return r20;
}
// 0x007E9790 - clModeSelectScene__vslot7_00A0899C
// @lift 007E9790
// @this ecx
// @branches 4
// @indirect 0
// @calls 00885CC0, 00690B20, 007E9490, 008C68A1
uint32_t clModeSelectScene__vslot7_00A0899C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t esp_after_call12 = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    gmem<uint32_t>(esp_after_call12 + -4) = g_00A57ABC ^ esp_after_call12 + -4;
    sub_00885CC0(1, in_edi, in_esi, in_ebx, self, a2);
    field<uint32_t>(field<uint32_t>(self, 0x3c), 0x64) = 0;
    g_00EB8FAC = 0;
    if (field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x64) != 0) {
        if (field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x60) != 0) {
            sub_00690B20();
        }
        field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x64) = 0;
    }
    if (field<uint8_t>(self, 0x42) == 0) goto L_007E97F8;
    if (g_00EAEE74 != 0) {
        sub_007E9490(1);
    }
    return sub_008C68A1(field<uint32_t>(esp_unk, 0xc) ^ esp_after_call0 + 12);
    L_007E97F8:;
}
// 0x007E9810 - clModeSelectScene__vslot10_00A0899C
// @lift 007E9810
// @this ecx
// @branches 2
// @indirect 0
// @calls 007E9440
uint32_t clModeSelectScene__vslot10_00A0899C(uint32_t in_eax, uint32_t self)
{
    if (field<uint8_t>(self, 0x42) == 0) goto L_007E9824;
    if (g_00EAEE74 != 0) {
    return sub_007E9440(self);
    }
    return in_eax & 0xFFFFFF00 | 1;
    L_007E9824:;
}
// 0x007E9830 - clModeSelectScene__vslot8_00A0899C
// @lift 007E9830
// @this ecx
// @branches 2
// @indirect 0
// @calls 007A7660, 007B3A00, 007FB330, 007B5690, 00800E60
uint32_t clModeSelectScene__vslot8_00A0899C(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t t36;
    uint32_t _ct;
    field<uint8_t>(self, 0x166) = (uint8_t)(in_eax & 0xFFFFFF00 | field<uint8_t>(self, 0x174) == 0 & 0xFF);
    sub_007A7660(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), in_edi, in_esi, in_ebx);
    t36 = field<uint32_t>(self, 0x38);
    field<uint32_t>(field<uint32_t>(self, 0x38), 0x514) = 5;
    sub_007B3A00(t36);
    sub_007FB330(1);
    sub_007B5690();
    if (field<uint8_t>(self, 0x174) != 0) {
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x38), 0x580), 0x14);
    invoke(_ct, 0x16EF4ED9);
    field<uint32_t>(g_00EC2A08, 0x16c) = 1;
    field<uint8_t>(field<uint32_t>(self, 0x38), 0xec3) = 0;
    if (g_00EAEE70 != 0) {
    return sub_00800E60(5);
    }
    return g_00EC2A08;
}
// 0x007E98E0 - clModeSelectScene__vslot9_00A0899C
// @lift 007E98E0
// @this ecx
// @branches 3
// @indirect 0
// @calls 007A76F0, 007BDD30, 007B3A70, 007B56C0
uint32_t clModeSelectScene__vslot9_00A0899C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r20;
    uint32_t eax_unk = guest_undefined();
    uint32_t _ct;
    uint32_t t22;
    field<uint16_t>(g_00EC2A08, 0x164) = 0;
    field<uint32_t>(g_00EC2A08, 0x16c) = 0;
    sub_007A76F0(self, guest_undefined(), guest_undefined(), in_esi, in_ebx);
    r20 = sub_007BDD30();
    if (r20 != 0x1D) {
        if (eax_unk != 0x1F) goto L_007E995E;
    }
    if (field<uint8_t>(field<uint32_t>(self, 0x38), 0x482) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x38), 0x450), 0x14);
        invoke(_ct, 0x7EAE8651, 2);
        t22 = field<uint32_t>(self, 0x38);
        field<uint16_t>(field<uint32_t>(self, 0x38), 0x480) = 0;
        field<uint8_t>(t22, 0x482) = 0;
    }
    sub_007B3A70(in_edi);
    L_007E995E:;
    return sub_007B56C0();
}
// 0x007E9970 - clModeSelectScene__vslot12_00A0899C
// @lift 007E9970
// @this ecx
// @branches 0
// @indirect 0
// @calls 007A7750
uint32_t clModeSelectScene__vslot12_00A0899C(uint32_t self, uint32_t in_esi)
{
    return sub_007A7750(self, guest_undefined(), guest_undefined(), in_esi);
}
// 0x007E9990 - clModeSelectScene__vslot15_00A0899C
// @lift 007E9990
// @this ecx
// @branches 3
// @indirect 0
// @calls 007A79D0
uint32_t clModeSelectScene__vslot15_00A0899C(uint32_t self, uint32_t in_esi)
{
    if (field<uint8_t>(self, 0x40) != 0) goto L_007E99B5;
    if ((int32_t)field<uint32_t>(self, 0x170) < 3) {
        if (field<uint8_t>(self, 0x174) == 0) goto L_007E99B5;
    }
    sub_007A79D0(self, in_esi);
    L_007E99B5:;
    return 0;
}
// 0x007E99C0 - clModeSelectScene__vslot16_00A0899C
// @lift 007E99C0
// @this ecx
// @branches 3
// @indirect 0
// @calls 007A7A50
uint32_t clModeSelectScene__vslot16_00A0899C(uint32_t self, uint32_t in_esi)
{
    if (field<uint8_t>(self, 0x40) != 0) goto L_007E99E5;
    if ((int32_t)field<uint32_t>(self, 0x170) < 3) {
        if (field<uint8_t>(self, 0x174) == 0) goto L_007E99E5;
    }
    sub_007A7A50(self, in_esi);
    L_007E99E5:;
    return 0;
}
// 0x007E99F0 - clModeSelectScene__vslot17_00A0899C
// @lift 007E99F0
// @this ecx
// @branches 6
// @indirect 0
// @calls 007A7AE0, 007BF870
uint32_t clModeSelectScene__vslot17_00A0899C(uint32_t self, uint32_t in_esi, uint32_t a1)
{
    uint32_t r26;
    g_00EAEF68 = 0;
    sub_007A7AE0(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self + 0xC0, in_esi, self, a1);
    if (field<uint32_t>(self, 0x170) == 2) {
        if (field<uint32_t>(self, 0x168) == 1) {
            g_00EB8F88 = 4;
        }
        ++field<uint32_t>(self, 0x168);
    return 0;
    }
    if ((int32_t)field<uint32_t>(self, 0x170) > 2) {
        if (field<uint32_t>(self, 0x168) == 1) {
            g_00EB8F88 = (field<uint32_t>(self, 0x15c) != 0 & 0xFF) * 4 + 4;
        }
        ++field<uint32_t>(self, 0x168);
    return 0;
    }
    if (field<uint32_t>(self, 0x15c) == 1) {
        g_00EB8F88 = 1;
        r26 = sub_007BF870(1, 1, field<uint32_t>(field<uint32_t>(self, 0x3c), 0x70), field<uint32_t>(field<uint32_t>(self, 0x3c), 0x74));
        if ((uint8_t)r26 == 0) goto L_007E9AB1;
        g_00EAEF68 = 0x64;
    return 0;
    }
    g_00EB8F88 = 0;
    L_007E9AB1:;
    return 0;
}
// 0x007E9AC0 - clModeSelectScene__vslot18_00A0899C
// @lift 007E9AC0
// @this ecx
// @branches 58
// @indirect 0
// @calls 007E9040, 007FB880, 00830E90, 0071D700, 007BDAA0, 007A79D0, 007A7A50, 007A7CF0, 007E94F0, 0071D760, 007E9440, 007A3590, 008C68A1
uint32_t clModeSelectScene__vslot18_00A0899C(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_unk = guest_undefined();
    uint32_t _ct;
    uint32_t r196;
    uint32_t r200;
    uint32_t esp_after_call86 = guest_undefined();
    uint32_t esp_after_call87 = guest_undefined();
    uint32_t r206;
    uint32_t ebx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t t209;
    uint32_t r215;
    uint32_t r228;
    uint32_t r229;
    uint32_t eax_unk = guest_undefined();
    uint32_t r230;
    uint32_t ecx_unk = guest_undefined();
    uint32_t t231;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t esp_after_call100 = guest_undefined();
    uint32_t esp_after_call79 = guest_undefined();
    uint32_t r235;
    uint32_t r236;
    uint32_t esp_after_call102 = guest_undefined();
    uint32_t esp_after_call80 = guest_undefined();
    uint32_t phi6;
    uint32_t t239;
    uint32_t r245;
    double _fp0;
    double _fp1;
    (void)d0;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    (void)a0;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFC0) - 0x34 + 0x30) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFC0) - 0x34;
    if (g_00EAF498 != 0) {
        if ((int32_t)field<uint32_t>(self, 0x2c) >= 0) {
            field<uint32_t>(esp_unk, 0x10) = self + 0x48;
        } else {
            field<uint32_t>(esp_unk, 0x10) = self + (field<uint32_t>(self, 0x2c) + field<uint32_t>(self, 0x2c) * 4) * 4 + 0x48;
        }
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x30);
        r196 = invoke(_ct);
        if ((uint8_t)r196 == 0) goto L_007E9C82;
        if (field<uint8_t>(self, 0x40) == 0) {
            if (field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) != 3) goto L_007E9D12;
            field<uint8_t>(g_00EC2A08, 0x165) = 1;
            if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x69) != 0) {
                _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x3C);
                invoke(_ct);
                goto L_007E9D12;
            }
            if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6a) != 0) {
                _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x40);
                invoke(_ct);
                goto L_007E9D12;
            }
            if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6b) != 0) goto L_007E9B7D;
            if (g_00EAEE6C != 0) {
                r200 = sub_007E9040();
                if ((uint8_t)r200 == 0) goto L_007E9D12;
            }
            field<uint8_t>(g_00EC2A08, 0x165) = 0;
            _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x44);
            invoke(_ct);
            sub_007FB880(field<uint32_t>(self, 0x3c));
            _fp0 = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x3c), 0x14), 0x47c);
            gmem<uint32_t>(esp_after_call86 - 8 + 0x1C) = _fp0;
            _fp1 = gmem<uint32_t>(esp_after_call86 - 8 + 0x1C);
            gmem<uint64_t>(esp_after_call86 - 0xFFFFFFF8) = _fp1;
            sub_00830E90(g_00A77C2C, 0x9FCB78, g_00A77C2C);
            _fp0 = gmem<uint32_t>(esp_after_call87 + 0x24);
            field<uint32_t>(g_00EAEE5C, 0x3d0) = _fp0;
            if (field<uint8_t>(self, 0x42) != 0) {
                field<uint8_t>(field<uint32_t>(esp_unk, 0x10), 0x1) = 1;
                do {
                    r206 = sub_0071D700();
                    if ((uint8_t)r206 == 0) goto L_007E9C0E;
                    if (gmem<uint8_t>(ebx_unk) != 0) {
                        field<uint8_t>(field<uint32_t>(esp_unk, 0x10), 0x1) = 0;
                    }
                } while ((int32_t)(esi_unk + 1) < 4);
                field<uint8_t>(esp_unk, 0x10) = 1;
                field<uint8_t>(self, 0x40) = 1;
                if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xe14) == 0) goto L_007E9D12;
                if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xe20) != 0) goto L_007E9D12;
                t209 = field<uint32_t>(g_00EAEE6C, 0x14);
                field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xe24) = 0;
                _ct = field<uint32_t>(field<uint32_t>(t209, 0xdf8), 0x14);
                invoke(_ct, g_00A9C6C8, 1);
                field<uint8_t>(t209, 0xe20) = 1;
                goto L_007E9D12;
            }
            sub_007BDAA0(field<uint32_t>(self, 0x3c));
            goto L_007E9D12;
        }
        if (field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) != 3) {
            field<uint8_t>(g_00EC2A08, 0x165) = 0;
        }
        if (field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) != 3) goto L_007E9CDB;
        if (field<uint8_t>(self, 0x41) != 0) {
            if (field<uint32_t>(self, 0x34) == 0) {
                if (field<uint32_t>(self, 0x15c) != 1) goto L_007E9CD4;
                sub_007A79D0();
                goto L_007E9CD4;
            }
            if (field<uint32_t>(self, 0x15c) == 0) {
                sub_007A7A50();
            }
            field<uint8_t>(self, 0x16d) = 1;
        }
        if (field<uint8_t>(self, 0x16d) == 0) goto L_007E9D12;
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x30);
        r215 = invoke(_ct);
        if ((uint8_t)r215 == 0) goto L_007E9D12;
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x44);
        invoke(_ct);
        if (field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) == 6) {
            field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) = 0xFFFFFFFF;
            goto L_007E9D12;
        }
        ++field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10);
        L_007E9D12:;
        if (field<uint8_t>(self, 0x42) == 0) goto L_007E9FB3;
        field<uint32_t>(field<uint32_t>(esp_unk, 0x10), 0x4) = field<uint32_t>(self, 0x15c);
        if (field<uint8_t>(self, 0x48) == 0) {
            field<uint32_t>(esp_unk, 0x1c) = field<uint32_t>(self, 0x4c);
        } else {
            field<uint32_t>(esp_unk, 0x1c) = esi_unk | 0xFFFFFFFF;
        }
        if (field<uint8_t>(self, 0x5c) == 0) {
            field<uint32_t>(esp_unk, 0x20) = field<uint32_t>(self, 0x60);
        } else {
            field<uint32_t>(esp_unk, 0x20) = esi_unk | 0xFFFFFFFF;
        }
        if (field<uint8_t>(self, 0x70) == 0) {
            field<uint32_t>(esp_unk, 0x24) = field<uint32_t>(self, 0x74);
        } else {
            field<uint32_t>(esp_unk, 0x24) = esi_unk | 0xFFFFFFFF;
        }
        if (field<uint8_t>(self, 0x84) == 0) {
            field<uint32_t>(esp_unk, 0x28) = field<uint32_t>(self, 0x88);
        } else {
            field<uint32_t>(esp_unk, 0x28) = esi_unk | 0xFFFFFFFF;
        }
        sub_007A7CF0(self + 0xC0, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self + 0xC0, esp_unk + 0x1C);
        if (field<uint32_t>(self, 0x34) != (esi_unk | 0xFFFFFFFF)) goto L_007E9F15;
        if (field<uint8_t>(self, 0x40) == 0) goto L_007E9F15;
        r228 = sub_007E94F0(self);
        if ((uint8_t)r228 == 0) goto L_007E9F15;
        field<uint32_t>(esp_unk, 0x18) = esi_unk | 0xFFFFFFFF;
        r229 = sub_0071D760();
        if (r229 != field<uint32_t>(self, 0x2c)) {
            field<uint32_t>(esp_unk, 0x14) = 0;
            field<uint32_t>(esp_unk, 0x1c) = eax_unk | 0xFFFFFFFF;
            field<uint32_t>(esp_unk, 0x2c) = 0;
            field<uint32_t>(esp_unk, 0x20) = eax_unk | 0xFFFFFFFF;
            field<uint32_t>(esp_unk, 0x30) = 0;
            field<uint32_t>(esp_unk, 0x24) = eax_unk | 0xFFFFFFFF;
            field<uint32_t>(esp_unk, 0x34) = 0;
            field<uint32_t>(esp_unk, 0x28) = eax_unk | 0xFFFFFFFF;
            field<uint32_t>(esp_unk, 0x38) = 0;
            L_007E9DF0:;
            r230 = sub_0071D700();
            if ((uint8_t)r230 == 0) goto L_007E9E21;
            L_007E9E00:;
            if (gmem<uint32_t>(esp_unk + eax_unk * 4 + 0x1C) == ecx_unk) {
                if (eax_unk + 1 < 4) goto L_007E9E00;
                t231 = field<uint32_t>(esp_unk, 0x14);
                ++gmem<uint32_t>(esp_unk + field<uint32_t>(esp_unk, 0x14) * 4 + 0x2C);
                gmem<uint32_t>(esp_unk + t231 * 4 + 0x1C) = ecx_unk;
                field<uint32_t>(esp_unk, 0x14) = t231 + 1;
                L_007E9E21:;
                if ((int32_t)(esi_unk + 1) < 4) goto L_007E9DF0;
                sub_00830E90(gmem<uint32_t>(esp_after_call0 + -12 + 0x2C), 0xA0661C, gmem<uint32_t>(esp_after_call0 + -20 + 0x30), gmem<uint32_t>(esp_after_call0 + -16 + 0x3C), gmem<uint32_t>(esp_after_call0 + -12 + 0x2C), gmem<uint32_t>(esp_after_call0 + -8 + 0x38), gmem<uint32_t>(esp_after_call0 + -4 + 0x28), field<uint32_t>(esp_unk, 0x34), field<uint32_t>(esp_unk, 0x28), field<uint32_t>(esp_unk, 0x38));
                do {
                    if (esi_unk == 0) goto L_007E9EAD;
                    if (ebx_unk > 0) {
                        do {
                            if (gmem<uint32_t>(esp_unk + eax_unk * 4 + 0x2C) != esi_unk) goto L_007E9E90;
                            if (edx_unk <= gmem<uint32_t>(esp_unk + eax_unk * 4 + 0x1C)) goto L_007E9E90;
                            L_007E9E90:;
                        } while (eax_unk + 1 < ebx_unk);
                    }
                } while (edx_unk == 0x270F);
            } else {
                ++gmem<uint32_t>(esp_unk + eax_unk * 4 + 0x2C);
                goto L_007E9E21;
                L_007E9EAD:;
                if (edx_unk == 0x270F) goto L_007E9EB9;
            }
            field<uint32_t>(esp_unk, 0x18) = edx_unk;
            L_007E9EB9:;
            sub_00830E90(field<uint32_t>(esp_unk, 0x18), 0xA06644, field<uint32_t>(esp_unk, 0x18));
            gmem<uint8_t>(gmem<uint32_t>(esp_after_call100 + 0x18) + 0xC) = 1;
            phi6 = esp_after_call79 + 8;
        } else {
            r235 = sub_0071D760();
            if (gmem<uint8_t>(self + (r235 + r235 * 4) * 4 + 0x54) == 0) goto L_007E9F15;
            r236 = sub_0071D760();
            gmem<uint32_t>(esp_after_call102 + 0x18) = gmem<uint32_t>(self + (r236 + r236 * 4) * 4 + 0x58);
            phi6 = esp_after_call80;
        }
        if (field<uint32_t>(phi6, 0x18) != 0xFFFFFFFF) {
            t239 = field<uint32_t>(esp_unk, 0x18);
            field<uint32_t>(field<uint32_t>(esp_unk, 0x10), 0x10) = field<uint32_t>(esp_unk, 0x18);
            field<uint32_t>(self, 0x34) = t239;
            field<uint8_t>(self, 0x16c) = 1;
        }
        if (field<uint8_t>(self, 0x16c) != 0) {
            if (g_00EAEE74 == 0) goto L_007E9F76;
            if (g_00EAEE6C == 0) goto L_007E9F76;
            if (g_00EAEE58 != 0) {
            }
            if (gmem<uint8_t>(g_00EAEE74) == 0) goto L_007E9F76;
            gmem<uint8_t>(g_00EAEE74 + (field<uint32_t>(g_00EAEE74, 0x54) + field<uint32_t>(g_00EAEE74, 0x54) * 4) * 4 + 0x4) = 1;
            if (gmem<uint32_t>(g_00EAEE74 + (field<uint32_t>(g_00EAEE74, 0x54) + field<uint32_t>(g_00EAEE74, 0x54) * 4) * 4 + 0x8) != edx_unk) {
                gmem<uint32_t>(g_00EAEE74 + (field<uint32_t>(g_00EAEE74, 0x54) + field<uint32_t>(g_00EAEE74, 0x54) * 4) * 4 + 0x8) = edx_unk;
                gmem<uint32_t>(g_00EAEE74 + (field<uint32_t>(g_00EAEE74, 0x54) + field<uint32_t>(g_00EAEE74, 0x54) * 4) * 4 + 0xC) = 0x4650;
            }
            field<uint8_t>(self, 0x16c) = 0;
        }
        if (field<uint8_t>(self, 0x40) == 0) goto L_007E9FB3;
        if (field<uint8_t>(self, 0x41) != 0) goto L_007E9FB3;
        if (field<uint32_t>(self, 0x34) == 0xFFFFFFFF) goto L_007E9FB3;
        if (g_00EAEE74 != 0) {
            r245 = sub_007E9440();
            if ((uint8_t)r245 == 0) goto L_007E9FB3;
        }
        sub_007A3590();
        field<uint8_t>(self, 0x41) = 1;
        L_007E9FB3:;
        gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
        invoke(_ct, self + 0xC0);
    }
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x3c) ^ esp_after_call0 + 12);
    L_007E9B7D:;
    L_007E9C0E:;
    L_007E9C82:;
    L_007E9CD4:;
    L_007E9CDB:;
    L_007E9F15:;
    L_007E9F76:;
}
// 0x007E9FE0 - clModeSelectScene__vslot19_00A0899C
// @lift 007E9FE0
// @branches 2
// @indirect 0
uint32_t clModeSelectScene__vslot19_00A0899C()
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t _ct;
    uint32_t esi_unk = guest_undefined();
    uint32_t r10;
    _ct = gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x2C);
    r10 = invoke(_ct, esi_unk);
    if ((uint8_t)r10 != 0) {
        if (field<uint8_t>(field<uint32_t>(ecx_unk, 0x38), 0xec3) == 0) {
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(ecx_unk, 0x38), 0x484), 0x10);
            invoke(_ct);
        }
    return invoke(field<uint32_t>(field<uint32_t>(ecx_unk, 0xc0), 0x10));
    }
    return 0;
}
    }
}
#include "mkdx/ui/clModeSelectAnimation.h"
