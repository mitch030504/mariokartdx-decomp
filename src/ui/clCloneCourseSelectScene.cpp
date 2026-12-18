// ---------------------------------------------------------------------------
// clCloneCourseSelectScene.cpp - reconstructed runtime sources, group "clCloneCourseSelectScene" (21 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clCloneCourseSelectScene.h"
namespace mkdx {
    namespace ui {
// 0x00780970 - clCloneCourseSelectScene__helper_00780970
// @lift 00780970
// @branches 21
// @indirect 0
// @calls 00780790
uint32_t sub_00780970(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t _ct;
    uint32_t t157;
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t t158;
    uint32_t ebx_unk = guest_undefined();
    uint32_t v_m10_unk = guest_undefined();
    uint32_t t159;
    uint32_t v_m8_unk = guest_undefined();
    uint32_t t160;
    uint32_t esi_unk = guest_undefined();
    uint32_t t163;
    uint32_t t164;
    uint32_t t165;
    uint32_t t166;
    uint32_t t167;
    uint32_t t168;
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t v_m18_unk = guest_undefined();
    uint32_t r169;
    uint32_t t170;
    uint32_t t174;
    uint32_t t175;
    uint32_t v_m1C_unk = guest_undefined();
    uint32_t r176;
    uint32_t t177;
    uint32_t edx_unk = guest_undefined();
    uint32_t t182;
    uint32_t t184;
    uint32_t r185;
    uint32_t t186;
    uint32_t t188;
    uint32_t v_mC_unk = guest_undefined();
    uint32_t t191;
    uint32_t v_m20_unk = guest_undefined();
    uint32_t v_m14_unk = guest_undefined();
    uint32_t v_m14;
    uint32_t v_mC;
    uint32_t v_m8;
    uint32_t v_m10;
    uint32_t v_m18;
    uint32_t v_m20;
    uint32_t v_m24;
    uint32_t v_m28;
    uint32_t v_m1C;
    uint32_t v_m38;
    uint32_t v_m34;
    uint32_t v_m30;
    uint32_t v_m2C;
    double _fp0;
    double _fp1;
    (void)a3;
    sub_00780790(in_edi, in_esi, in_ebx);
    if ((int32_t)field<uint32_t>(g_00EAEE5C, 0xd4) <= 9) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0xACE408B0, 0);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0xBEC22E71, 10 - field<uint32_t>(g_00EAEE5C, 0xd4));
        goto L_00780A09;
    }
    if (field<uint32_t>(g_00EAEE5C, 0xd4) == 10) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0xACE408B0, 2);
        goto L_00780A09;
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    invoke(_ct, 0xACE408B0, 1);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    invoke(_ct, 0xBEC22E71, field<uint32_t>(g_00EAEE5C, 0xd4) - 9);
    L_00780A09:;
    if (field<uint32_t>(in_eax, 0x98) == 10) {
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    invoke(_ct, 0x716EF703);
    if (field<uint32_t>(in_eax, 0x98) == 10) goto L_00780AC5;
    L_00780A4D:;
    t157 = field<uint32_t>(in_eax, 0x98);
    v_m14 = 0xEBDDA0;
    if (t157 != 10) {
        v_m14 = 0xEBDDC8;
    }
    if ((int32_t)eax_unk <= 0) goto L_00780DD6;
    v_mC = ecx_unk;
    L_00780A70:;
    v_m8 = 0;
    goto L_00780A80;
    L_00780A80:;
    t158 = gmem<uint32_t>(eax_unk * 4 + 0xA8F4A8);
    v_m10 = 0;
    v_m18 = t158;
    do {
        if (ecx_unk != 0) {
            if (gmem<uint32_t>(eax_unk) == gmem<uint32_t>(field<uint32_t>(in_eax, 0x94) + ebx_unk * 4)) goto L_00780ACC;
        }
        t159 = v_m10_unk + 1;
        v_m10 = v_m10_unk + 1;
    } while (t159 < 4);
    t160 = v_m8_unk + 1;
    v_m8 = v_m8_unk + 1;
    if (t160 < 0x14) goto L_00780A80;
    goto L_00780AE5;
    L_00780AC5:;
    goto L_00780A4D;
    L_00780ACC:;
    if (gmem<uint32_t>(v_m8_unk * 4 + 0xA8F4A8) == 0) goto L_00780AE5;
    if (gmem<uint32_t>(eax_unk) >= 0) {
        if (eax_unk < 0x14) goto L_00780AE7;
    }
    L_00780AE7:;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    invoke(_ct, field<uint32_t>(esi_unk, 0xffffffb4), gmem<uint32_t>(eax_unk * 4 + 0xA78C98));
    t163 = gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(in_eax, 0x94) + ebx_unk * 4) + gmem<uint32_t>(field<uint32_t>(in_eax, 0x94) + ebx_unk * 4) * 2) * 4 + 0xA792E4);
    t164 = gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(in_eax, 0x94) + ebx_unk * 4) + gmem<uint32_t>(field<uint32_t>(in_eax, 0x94) + ebx_unk * 4) * 2) * 4 + 0xA792E0);
    v_m20 = gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(in_eax, 0x94) + ebx_unk * 4) + gmem<uint32_t>(field<uint32_t>(in_eax, 0x94) + ebx_unk * 4) * 2) * 4 + 0xA792E0 + 0x8);
    v_m24 = t163;
    t165 = field<uint32_t>(field<uint32_t>(in_eax, 0xb4), 0x40) + (t164 + t164 * 4 + (t164 + t164 * 4) + (t164 + t164 * 4 + (t164 + t164 * 4)));
    v_m28 = t164;
    v_m1C = t164 + t164 * 4 + (t164 + t164 * 4) + (t164 + t164 * 4 + (t164 + t164 * 4));
    v_m8 = t165;
    if (field<uint32_t>(esi_unk, 0xffffffe4) >= 0x10) {
    }
    v_m10 = ecx_unk;
    t166 = field<uint32_t>(in_eax, 0x84);
    v_m38 = _fp0;
    t167 = field<uint32_t>(t166, 0x8);
    v_m34 = _fp0;
    t168 = field<uint32_t>(t167, 0x70);
    v_m30 = _fp1;
    v_m18 = t168;
    v_m2C = _fp1;
    if (t168 != 0) {
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _ct = gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x24);
        r169 = invoke(_ct, ecx_unk);
        t170 = field<uint32_t>(v_m18_unk, 0x1c) + (r169 + r169 * 4) * 4;
        gmem<uint32_t>(field<uint32_t>(v_m18_unk, 0x1c) + (r169 + r169 * 4) * 4) = v_m8_unk;
        field<uint32_t>(t170, 0x4) = _fp0;
        field<uint32_t>(t170, 0x8) = _fp0;
        field<uint32_t>(t170, 0xc) = _fp1;
        field<uint32_t>(t170, 0x10) = _fp1;
    }
    v_m18 = field<uint32_t>(field<uint32_t>(in_eax, 0xa4), 0x40) + eax_unk;
    if (gmem<uint32_t>(esi_unk) >= 0x10) {
    }
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
    t174 = field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x8);
    v_m38 = _fp1;
    t175 = field<uint32_t>(t174, 0x70);
    v_m34 = _fp1;
    v_m1C = t175;
    v_m30 = _fp0;
    v_m2C = _fp0;
    if (t175 != 0) {
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _ct = gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x24);
        r176 = invoke(_ct, eax_unk);
        t177 = field<uint32_t>(v_m1C_unk, 0x1c) + (r176 + r176 * 4) * 4;
        gmem<uint32_t>(field<uint32_t>(v_m1C_unk, 0x1c) + (r176 + r176 * 4) * 4) = v_m18_unk;
        field<uint32_t>(t177, 0x4) = _fp1;
        field<uint32_t>(t177, 0x8) = _fp1;
        field<uint32_t>(t177, 0xc) = _fp0;
        field<uint32_t>(t177, 0x10) = _fp0;
    }
    v_m18 = field<uint32_t>(field<uint32_t>(in_eax, 0xac), 0x40) + (edx_unk + edx_unk * 4) * 8;
    if (field<uint32_t>(esi_unk, 0x1c) >= 0x10) {
    }
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
    t182 = field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x8);
    v_m38 = _fp1;
    t184 = field<uint32_t>(t182, 0x70);
    v_m34 = _fp1;
    v_m1C = t184;
    v_m30 = _fp0;
    v_m2C = _fp0;
    if (t184 != 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x24);
        r185 = invoke(_ct, edx_unk);
        t186 = field<uint32_t>(v_m1C_unk, 0x1c) + (r185 + r185 * 4) * 4;
        gmem<uint32_t>(field<uint32_t>(v_m1C_unk, 0x1c) + (r185 + r185 * 4) * 4) = v_m18_unk;
        field<uint32_t>(t186, 0x4) = _fp1;
        field<uint32_t>(t186, 0x8) = _fp1;
        field<uint32_t>(t186, 0xc) = _fp0;
        field<uint32_t>(t186, 0x10) = _fp0;
    }
    t188 = field<uint32_t>(in_eax, 0x84) + 0x58;
    v_m1C = field<uint32_t>(in_eax, 0x84) + 0x58;
    v_m18 = gmem<uint32_t>(t188);
    _ct = gmem<uint32_t>(gmem<uint32_t>(t188) + 0x14);
    invoke(_ct, gmem<uint32_t>(v_mC_unk), ((int32_t)ebx_unk >= (int32_t)((int32_t)(field<uint32_t>(in_eax, 0x98) - (field<uint32_t>(in_eax, 0x98) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1) & 0xFF) + ((int32_t)ebx_unk >= (int32_t)((int32_t)(field<uint32_t>(in_eax, 0x98) - (field<uint32_t>(in_eax, 0x98) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1) & 0xFF) * 1 + 5);
    t191 = field<uint32_t>(in_eax, 0x84) + 0x58;
    v_m1C = field<uint32_t>(in_eax, 0x84) + 0x58;
    v_m18 = gmem<uint32_t>(t191);
    _ct = gmem<uint32_t>(gmem<uint32_t>(t191) + 0x14);
    invoke(_ct, field<uint32_t>(esi_unk, 0xffffffbc), ((int32_t)ebx_unk < (int32_t)((int32_t)(field<uint32_t>(in_eax, 0x98) - (field<uint32_t>(in_eax, 0x98) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1) & 0xFF) + ((int32_t)ebx_unk < (int32_t)((int32_t)(field<uint32_t>(in_eax, 0x98) - (field<uint32_t>(in_eax, 0x98) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1) & 0xFF) * 1 + 1);
    if (ebx_unk >= (int32_t)(field<uint32_t>(in_eax, 0x98) - (field<uint32_t>(in_eax, 0x98) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, field<uint32_t>(esi_unk, 0xffffffb8), 1);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, field<uint32_t>(esi_unk, 0xffffffc0), 2);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, field<uint32_t>(esi_unk, 0xffffffc4), 1);
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    invoke(_ct, field<uint32_t>(esi_unk, 0xffffffc8), 1);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    invoke(_ct, field<uint32_t>(esi_unk, 0xffffffcc), v_m20_unk == 0 & 0xFF);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    invoke(_ct, gmem<uint32_t>(v_m14_unk + ebx_unk * 4), 1);
    v_mC = v_mC_unk + 0x14;
    if ((int32_t)(ebx_unk + 1) < (int32_t)field<uint32_t>(in_eax, 0x98)) goto L_00780A70;
    L_00780DD6:;
    return 0;
    L_00780AE5:;
}
// 0x007810A0 - clCloneCourseSelectScene__helper_007810A0
// @lift 007810A0
// @this ecx
// @branches 7
// @indirect 0
// @calls 004032B0
uint32_t sub_007810A0(uint32_t self, uint32_t in_esi, uint32_t a0)
{
    uint32_t _jt;
    uint32_t eax_unk = guest_undefined();
    uint32_t r8;
    (void)self;
    (void)a0;
    if (field<uint32_t>(g_00EAEE6C, 0x10) - 2 <= 3) {
        _jt = gmem<uint32_t>((field<uint32_t>(g_00EAEE6C, 0x10) - 2) * 4 + 0x781108);
        if (_jt != 0x7810B7) {
            if (_jt == 0x7810E7) goto L_007810E7;
            if (_jt == 0x7810EA) goto L_007810EA;
            if (_jt == 0x7810F7) goto L_007810F7;
    return invoke(_jt);
        }
        if (field<uint32_t>(in_esi, 0x98) == 10) goto L_007810D0;
        L_007810D0:;
        r8 = sub_004032B0(field<uint32_t>(in_esi, 0x84), eax_unk);
        if ((uint8_t)(r8 & 0xFFFFFF00 | (uint8_t)r8 == 0 & 0xFF) == 0) goto L_00781106;
        field<uint8_t>(in_esi, 0xa0) = 1;
    return 0;
        L_007810E7:;
        return eax_unk & 0xFFFFFF00 | 1;
        L_007810EA:;
        return field<uint32_t>(in_esi, 0x8c) == 4 & 0xFF;
        L_007810F7:;
        return field<uint32_t>(in_esi, 0x8c) == 6 & 0xFF;
    }
    L_00781106:;
    return 0;
}
// 0x00781120 - clCloneCourseSelectScene__helper_00781120
// @lift 00781120
// @this ecx
// @branches 4
// @indirect 0
uint32_t sub_00781120(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t _ct;
    uint32_t edx_unk = guest_undefined();
    uint32_t t16;
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    (void)a0;
    if (field<uint32_t>(in_eax, 0x98) == 10) {
        L_00781143:;
        if (field<uint32_t>(in_eax, 0x98) <= 0) goto L_0078119C;
        v_m8 = ecx_unk - edi_unk;
    } else {
        goto L_00781143;
        L_00781160:;
    }
    if (field<uint32_t>(in_eax, 0x9c) == ebx_unk) {
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    invoke(_ct, edx_unk);
    if (ebx_unk + 1 < field<uint32_t>(in_eax, 0x98)) goto L_00781160;
    L_0078119C:;
    t16 = field<uint32_t>(in_eax, 0x84) + 0x58;
    field<uint32_t>(in_eax, 0x8c) = 5;
    _ct = gmem<uint32_t>(gmem<uint32_t>(t16) + 0x14);
    return invoke(_ct, 0xD3E6351, 2);
}
// 0x007811D0 - clCloneCourseSelectScene__helper_007811D0
// @lift 007811D0
// @this ecx
// @branches 3
// @indirect 0
// @calls 00780F90, 00780DE0, 004B75D0
uint32_t sub_007811D0(uint32_t in_eax, uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t phi2;
    (void)self;
    (void)in_esi;
    if (field<uint32_t>(in_eax, 0x9c) == 0) goto L_00781280;
    if (field<uint32_t>(in_eax, 0x98) != 10) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>(field<uint32_t>(in_eax, 0x9c) * 4 + 0xEBDDA0));
        phi2 = gmem<uint32_t>(field<uint32_t>(in_eax, 0x9c) * 4 + 0xEBDCE0);
    } else {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>(field<uint32_t>(in_eax, 0x9c) * 4 + 0xEBDDC8));
        phi2 = gmem<uint32_t>(field<uint32_t>(in_eax, 0x9c) * 4 + 0xEBDD08);
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    invoke(_ct, phi2, 0);
    sub_00780F90(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), 0);
    --field<uint32_t>(in_eax, 0x9c);
    sub_00780DE0(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    sub_00780F90(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), 1);
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x8c));
    }
    return 0;
    L_00781280:;
}
// 0x00781290 - clCloneCourseSelectScene__helper_00781290
// @lift 00781290
// @this ecx
// @branches 3
// @indirect 0
// @calls 00780F90, 00780DE0, 004B75D0
uint32_t sub_00781290(uint32_t in_eax, uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t phi2;
    (void)self;
    (void)in_esi;
    if (field<uint32_t>(in_eax, 0x9c) == field<uint32_t>(in_eax, 0x98) - 1) goto L_0078134B;
    if (field<uint32_t>(in_eax, 0x98) != 10) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>(field<uint32_t>(in_eax, 0x9c) * 4 + 0xEBDDA0));
        phi2 = gmem<uint32_t>(field<uint32_t>(in_eax, 0x9c) * 4 + 0xEBDCE0);
    } else {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>(field<uint32_t>(in_eax, 0x9c) * 4 + 0xEBDDC8));
        phi2 = gmem<uint32_t>(field<uint32_t>(in_eax, 0x9c) * 4 + 0xEBDD08);
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    invoke(_ct, phi2, 0);
    sub_00780F90(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), 0);
    ++field<uint32_t>(in_eax, 0x9c);
    sub_00780DE0(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    sub_00780F90(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), 1);
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x8c));
    }
    return 0;
    L_0078134B:;
}
// 0x00781350 - clCloneCourseSelectScene__helper_00781350
// @lift 00781350
// @branches 3
// @indirect 0
// @calls 00780F90, 00780DE0, 004B75D0
uint32_t sub_00781350(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t phi3;
    uint32_t edi_unk = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    if (field<uint32_t>(in_eax, 0x9c) < (int32_t)(field<uint32_t>(in_eax, 0x98) - (field<uint32_t>(in_eax, 0x98) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1) {
    }
    if (field<uint32_t>(in_eax, 0x98) != 10) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>(field<uint32_t>(in_eax, 0x9c) * 4 + 0xEBDDA0));
        phi3 = gmem<uint32_t>(field<uint32_t>(in_eax, 0x9c) * 4 + 0xEBDCE0);
    } else {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>(field<uint32_t>(in_eax, 0x9c) * 4 + 0xEBDDC8));
        phi3 = gmem<uint32_t>(field<uint32_t>(in_eax, 0x9c) * 4 + 0xEBDD08);
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    invoke(_ct, phi3, 0);
    sub_00780F90(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), 0);
    field<uint32_t>(in_eax, 0x9c) = edi_unk;
    sub_00780DE0(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    sub_00780F90(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), 1);
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x8c));
    }
    return 0;
}
// 0x00781420 - clCloneCourseSelectScene__helper_00781420
// @lift 00781420
// @this ecx
// @branches 3
// @indirect 0
// @calls 00780DE0, 004B75D0
uint32_t sub_00781420(uint32_t self, uint32_t a0, uint32_t a1)
{
    uint32_t t19;
    uint32_t t20;
    (void)self;
    (void)a0;
    (void)a1;
    sub_00780DE0(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    if (g_00EC2A34 == 0) goto L_00781463;
    sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x90));
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, 0x61D);
    }
    if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xebd) != 0) {
        t19 = field<uint32_t>(g_00EAEE6C, 0x14);
        field<uint16_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x480) = 0;
        return t19;
    }
    t20 = field<uint32_t>(g_00EAEE6C, 0x14);
    field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xebc) = 0;
    return t20;
    L_00781463:;
}
// 0x007DBFB0 - clCloneCourseSelectScene__vslot6_00A05CEC
// @lift 007DBFB0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clCloneCourseSelectScene__vslot6_00A05CEC(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0xb4) == 0) {
        sub_00833670(self, 0xA05C90, in_esi);
    }
    if (field<uint32_t>(self, 0xb8) < 0x10) goto L_007DBFE3;
    L_007DBFE3:;
    return 0;
}
// 0x007DBFF0 - clCloneCourseSelectScene__vtable_init_007DBFF0
// @lift 007DBFF0
// @branches 0
// @indirect 0
// @calls 007E89D0, 00780320, 007FC000
uint32_t sub_007DBFF0(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)d0;
    g_exceptionList = frame - 12;
    sub_007E89D0(a0, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx, g_exceptionList, 0x9188D5, 0xFFFFFFFF, a4);
    v_m8 = 0;
    a0 = 0xA05CEC;
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    v_m8 = 1;
    sub_00780320(a0 + 0xC0);
    v_m8 = 2;
    field<uint8_t>(a0, 0x17c) = 0;
    sub_007FC000(1);
    g_exceptionList = v_m10;
    return a0;
}
// 0x007DC080 - clCloneCourseSelectScene__dtor_00A05CEC
// @lift 007DC080
// @this ecx
// @branches 1
// @indirect 0
// @calls 007DC0B0
uint32_t clCloneCourseSelectScene__dtor_00A05CEC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007DC0B0(self, guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007DC0B0 - clCloneCourseSelectScene__vtable_init_007DC0B0
// @lift 007DC0B0
// @this ecx
// @branches 1
// @indirect 0
// @calls 007806D0, 007E8F40
uint32_t sub_007DC0B0(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t14;
    uint32_t v_m10 = guest_undefined();
    uint32_t r16;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)a4;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0xA05CEC;
    v_m8 = 1;
    sub_007806D0(guest_undefined(), guest_undefined(), guest_undefined(), a0 + 0xC0, g_00A57ABC ^ frame, in_esi, g_exceptionList, 0x9160C6, 0xFFFFFFFF, a1);
    if (field<uint32_t>(a0, 0xb8) >= 0x10) {
        t14 = field<uint32_t>(a0, 0xa4);
        --g_00EAF02C;
        free(t14, t14);
    }
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    r16 = sub_007E8F40(a0);
    g_exceptionList = v_m10;
    return r16;
}
// 0x007DC140 - clCloneCourseSelectScene__vslot7_00A05CEC
// @lift 007DC140
// @this ecx
// @branches 0
// @indirect 0
// @calls 00885CC0, 00780970
uint32_t clCloneCourseSelectScene__vslot7_00A05CEC(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)self;
    sub_00885CC0(4, in_edi, in_esi);
    return sub_00780970(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
}
// 0x007DC170 - clCloneCourseSelectScene__vslot8_00A05CEC
// @lift 007DC170
// @this ecx
// @branches 1
// @indirect 0
// @calls 007B3A00, 007FB330, 007B5690
uint32_t clCloneCourseSelectScene__vslot8_00A05CEC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t edx_unk = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    if (field<uint32_t>(self, 0x158) == 10) goto L_007DC196;
    L_007DC196:;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x144), 0x58), 0x14);
    invoke(_ct, edx_unk);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x144), 0x58), 0x14);
    invoke(_ct, 0xD3E6351, 1);
    field<uint32_t>(field<uint32_t>(self, 0x38), 0x514) = 0x17;
    sub_007B3A00();
    sub_007FB330(1);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x38), 0x580), 0x14);
    invoke(_ct, 0x16EF4ED9, 0);
    sub_007B5690();
    field<uint32_t>(g_00EC2A08, 0x16c) = 1;
    field<uint32_t>(g_00EC2A08, 0x168) = 1;
    return g_00EC2A08;
}
// 0x007DC230 - clCloneCourseSelectScene__vslot9_00A05CEC
// @lift 007DC230
// @this ecx
// @branches 0
// @indirect 0
// @calls 00781120, 007B56C0
uint32_t clCloneCourseSelectScene__vslot9_00A05CEC(uint32_t self, uint32_t in_esi)
{
    sub_00781120(guest_undefined(), self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), in_esi);
    sub_007B56C0();
    field<uint16_t>(g_00EC2A08, 0x164) = 0;
    field<uint32_t>(g_00EC2A08, 0x16c) = 0;
    return g_00EC2A08;
}
// 0x007DC270 - clCloneCourseSelectScene__vslot11_00A05CEC
// @lift 007DC270
// @this ecx
// @branches 2
// @indirect 0
// @calls 007FB6C0
uint32_t clCloneCourseSelectScene__vslot11_00A05CEC(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r7;
    uint32_t _ct;
    uint32_t r8;
    r7 = sub_007FB6C0(self, in_edi, in_esi);
    if ((uint8_t)r7 == 0) goto L_007DC29D;
    _ct = field<uint32_t>(field<uint32_t>(self, 0xc0), 0x8);
    r8 = invoke(_ct);
    if ((uint8_t)r8 != 0) {
        return 1;
    }
    return 0;
    L_007DC29D:;
}
// 0x007DC2B0 - clCloneCourseSelectScene__vslot12_00A05CEC
// @lift 007DC2B0
// @this ecx
// @branches 0
// @indirect 0
// @calls 007810A0
uint32_t clCloneCourseSelectScene__vslot12_00A05CEC(uint32_t self, uint32_t in_esi)
{
    return sub_007810A0(self, guest_undefined(), in_esi);
}
// 0x007DC2C0 - clCloneCourseSelectScene__vslot14_00A05CEC
// @lift 007DC2C0
// @this ecx
// @branches 0
// @indirect 0
uint32_t clCloneCourseSelectScene__vslot14_00A05CEC(uint32_t self)
{
    return gmem<uint32_t>(field<uint32_t>(self, 0x154) + field<uint32_t>(self, 0x15c) * 4);
}
// 0x007DC2D0 - clCloneCourseSelectScene__vslot15_00A05CEC
// @lift 007DC2D0
// @this ecx
// @branches 0
// @indirect 0
// @calls 007811D0
uint32_t clCloneCourseSelectScene__vslot15_00A05CEC(uint32_t self)
{
    return sub_007811D0(guest_undefined(), self, guest_undefined());
}
// 0x007DC2E0 - clCloneCourseSelectScene__vslot16_00A05CEC
// @lift 007DC2E0
// @this ecx
// @branches 0
// @indirect 0
// @calls 00781290
uint32_t clCloneCourseSelectScene__vslot16_00A05CEC(uint32_t self)
{
    return sub_00781290(guest_undefined(), self, guest_undefined());
}
// 0x007DC2F0 - clCloneCourseSelectScene__vslot17_00A05CEC
// @lift 007DC2F0
// @this ecx
// @branches 5
// @indirect 0
// @calls 00781420, 0069E460, 0069E530
uint32_t clCloneCourseSelectScene__vslot17_00A05CEC(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t t31;
    uint32_t r33;
    uint32_t eax_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t r35;
    uint32_t esi_unk = guest_undefined();
    sub_00781420(self, in_edi, in_esi);
    field<uint32_t>(self, 0x14c) = 1;
    t31 = gmem<uint32_t>(self + 0xC0 + 0x94);
    g_00EB8F88 = 1;
    r33 = sub_0069E460(t31);
    if (r33 == 0) {
        g_00EB8FAC = gmem<uint32_t>(eax_unk);
    } else {
        g_00EB8FAC = 0x16;
    }
    r35 = sub_0069E530();
    g_00EB8FA4 = edi_unk;
    g_00EB8FB0 = r35;
    if ((int32_t)(edi_unk & 0x80000001) >= 0) goto L_007DC35C;
    L_007DC35C:;
    g_00EB8F90 = 0;
    g_00EB8FB8 = 3;
    if ((int32_t)gmem<uint32_t>(self + 0xC0 + 0x9C) < (int32_t)((int32_t)(gmem<uint32_t>(self + 0xC0 + 0x98) - (gmem<uint32_t>(self + 0xC0 + 0x98) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1)) goto L_007DC38E;
    L_007DC38E:;
    g_00EB8FA8 = esi_unk;
    g_00EB8FD8 = 0;
    if ((int32_t)esi_unk >= 3) goto L_007DC3BD;
    if (g_00EB8F8C != 2) {
        g_00EB8F8C = 0;
        return 0;
    }
    g_00EB8F8C = 0;
    return 0;
    L_007DC3BD:;
}
// 0x007DC3E0 - clCloneCourseSelectScene__vslot18_00A05CEC
// @lift 007DC3E0
// @this ecx
// @branches 9
// @indirect 0
// @calls 00781350, 007E9040, 007BDAA0, 00830E90
uint32_t clCloneCourseSelectScene__vslot18_00A05CEC(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t _ct;
    uint32_t r43;
    uint32_t r48;
    uint32_t esp_after_call34 = guest_undefined();
    uint32_t t51;
    uint32_t esp_after_call35 = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    double _fp0;
    double _fp1;
    (void)a0;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x30);
    r43 = invoke(_ct, in_edi, in_esi, a2);
    if ((uint8_t)r43 == 0) goto L_007DC4E1;
    if (field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) != 3) goto L_007DC4E1;
    if (field<uint8_t>(self, 0x17c) == 0) {
        field<uint8_t>(self, 0x17c) = (uint8_t)(field<uint32_t>(self, 0x3c) & 0xFFFFFF00 | 1);
        field<uint16_t>(g_00EC2A08, 0x164) = 0x101;
    }
    if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x69) != 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x3C);
        invoke(_ct);
        goto L_007DC4E1;
    }
    if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6a) != 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x40);
        invoke(_ct);
        goto L_007DC4E1;
    }
    if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6c) != 0) {
        sub_00781350(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
        goto L_007DC4E1;
    }
    if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6b) != 0) goto L_007DC47F;
    if (g_00EAEE6C != 0) {
        r48 = sub_007E9040();
        if ((uint8_t)r48 == 0) goto L_007DC4E1;
    }
    field<uint16_t>(g_00EC2A08, 0x164) = 0;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x44);
    invoke(_ct);
    sub_007BDAA0(field<uint32_t>(self, 0x3c));
    _fp0 = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x3c), 0x14), 0x47c);
    t51 = field<uint32_t>(self, 0x3c);
    gmem<uint32_t>(esp_after_call34 - 8 + 0x44) = _fp0;
    _fp1 = gmem<uint32_t>(esp_after_call34 - 8 + 0x44);
    gmem<uint64_t>(esp_after_call34 - 0xFFFFFFF8) = _fp1;
    sub_00830E90(t51, 0x9FCB78, g_00A77C30);
    _fp0 = gmem<uint32_t>(esp_after_call35 + 0x4C);
    field<uint32_t>(g_00EAEE5C, 0x3d4) = _fp0;
    L_007DC4E1:;
    gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
    return invoke(_ct, self + 0xC0);
    L_007DC47F:;
}
    }
}
#include "mkdx/ui/clCloneCourseSelectAnimation.h"
