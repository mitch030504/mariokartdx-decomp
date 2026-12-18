// ---------------------------------------------------------------------------
// clTestModeMenuNet.cpp - reconstructed runtime sources, group "clTestModeMenuNet" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTestModeMenuNet.h"
namespace mkdx {
    namespace ui {
// 0x00808390 - helper_clTestModeMenuNet_00808390
// @lift 00808390
// @branches 1
// @indirect 0
uint32_t helper_clTestModeMenuNet_00808390(uint32_t in_eax)
{
    uint32_t _p = guest_undefined();
    field<uint32_t>(in_eax, 0x8) = 0xFF;
    if (g_00EAEC58 != 0) {
        g_00A5CAC0 = 15;
        g_00A5CAC4 = 0x1A;
        in_eax = 0xFF;
        field<uint32_t>(in_eax, 0x4) = 0x208;
        return in_eax;
    }
    in_eax = g_00A5CAC0 * 8 - g_00A5CAC0;
    field<uint32_t>(in_eax, 0x4) = _p;
    return in_eax;
}
// 0x00822D60 - clTestModeMenuNet__dtor_delete_00A0FE84
// @lift 00822D60
// @this ecx
// @branches 0
// @indirect 0
// @calls 00807100, 00807290
uint32_t clTestModeMenuNet__dtor_delete_00A0FE84(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _p;
    uint32_t r10;
    sub_00807100(field<uint32_t>(self, 0x4), field<uint32_t>(self, 0x4), in_edi, in_esi);
    _p = 0x4EC4EC4F * field<uint32_t>(g_00EC29C0, 0x4);
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x4) = (int32_t)(((int32_t)(_p >> 0x20) >> 3 >> 0x1F) + ((int32_t)(_p >> 0x20) >> 3) - (((int32_t)(_p >> 0x20) >> 3 >> 0x1F) + ((int32_t)(_p >> 0x20) >> 3) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1;
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x8) = 2;
    r10 = sub_00807290(0x146);
    field<uint32_t>(self, 0x10) = 4;
    return r10;
}
// 0x00822DC0 - clTestModeMenuNet__vslot2_00A0FE84
// @lift 00822DC0
// @this ecx
// @branches 41
// @indirect 0
// @calls 00808340, 004B9240, 00849910, 00830CA0, 008234F0, 00806B50, 008071F0, 00808390, 00806BD0, 008C68A1
uint32_t clTestModeMenuNet__vslot2_00A0FE84(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esi_unk = guest_undefined();
    uint32_t r176;
    uint32_t fpu_sw = guest_undefined();
    uint32_t edx_clobber = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t t182;
    uint32_t t184;
    uint32_t ebx_unk = guest_undefined();
    uint32_t t189;
    uint32_t esp_unk = guest_undefined();
    uint32_t t190;
    uint32_t edx_unk = guest_undefined();
    uint32_t t188;
    uint32_t t195;
    uint32_t t196;
    uint32_t t171 = guest_undefined();
    uint32_t t199;
    uint32_t t172 = guest_undefined();
    uint32_t t202;
    uint32_t t173 = guest_undefined();
    uint32_t phi3;
    uint32_t phi2;
    uint32_t _n;
    uint32_t _d;
    uint32_t t206;
    uint32_t __sf__ = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t t209;
    uint32_t _jt;
    uint32_t r212;
    uint32_t r174 = guest_undefined();
    uint32_t phi6;
    uint32_t r215;
    uint32_t r219;
    uint32_t r223;
    uint32_t v_m14;
    uint32_t g_exceptionList;
    uint32_t v_m80;
    uint32_t v_m8C;
    uint32_t v_mB4;
    uint32_t v_m78;
    uint32_t v_m74;
    uint32_t v_m70;
    uint32_t v_m6C;
    uint32_t v_m68;
    uint32_t v_m64;
    uint32_t v_m60;
    uint32_t v_m5C;
    uint32_t v_m58;
    uint32_t v_m54;
    uint32_t v_m50;
    uint32_t v_m4C;
    uint32_t v_m48;
    uint32_t v_m44;
    uint32_t v_m40;
    uint32_t v_m3C;
    uint32_t v_m38;
    uint32_t v_m34;
    uint32_t v_m30;
    uint32_t v_m2C;
    uint32_t v_m28;
    uint32_t v_m24;
    uint32_t v_m20;
    uint32_t v_m1C;
    uint32_t v_m18;
    uint32_t v_m88;
    uint32_t v_m84;
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp4;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    v_m14 = g_00A57ABC ^ frame;
    g_exceptionList = frame - 12;
    v_m80 = self;
    if (g_00EAD0C8 == 0) goto L_008234B3;
    if (field<uint32_t>(g_00EAD0C8, 0x70) == 0) goto L_008234B3;
    if (field<uint8_t>(field<uint32_t>(field<uint32_t>(g_00EAD0C8, 0x70), 0xa0), 0x40) == 0) goto L_008234B3;
    if (field<uint32_t>(field<uint32_t>(g_00EAD0C8, 0x70), 0x94) == 0) goto L_008234B3;
    v_m8C = g_00EAF4A4;
    v_mB4 = _fp0;
    v_m78 = 0xA0F840;
    v_m74 = 0x147;
    v_m70 = 0x12C;
    v_m6C = 0xD0;
    v_m68 = 0xA0F858;
    v_m64 = 0x14E;
    v_m60 = 0x12C;
    v_m5C = 0xEA;
    v_m58 = 0xA0F878;
    v_m54 = 0x14F;
    v_m50 = 0x12C;
    v_m4C = 0x104;
    v_m48 = 0xA0F898;
    v_m44 = 0x150;
    v_m40 = 0x12C;
    v_m3C = 0x11E;
    v_m38 = 0xA0EC30;
    v_m34 = 0x151;
    v_m30 = 0x12C;
    v_m2C = 0x16C;
    v_m28 = esi_unk | 0xFFFFFFFF;
    v_m24 = esi_unk | 0xFFFFFFFF;
    v_m20 = esi_unk | 0xFFFFFFFF;
    v_m1C = esi_unk | 0xFFFFFFFF;
    v_m18 = esi_unk | 0xFFFFFFFF;
    r176 = sub_00808340(self + 0x14, self + 0x14);
    if (parity8((uint8_t)((r176 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) goto L_00822EE4;
    L_00822EE4:;
    gmem<uint32_t>(frame + field<uint32_t>(edx_clobber, 0x10) * 4 + 0xFFFFFFDC) = esi_unk;
    v_m88 = 0;
    v_m84 = frame - 0x68;
    goto L_00822F03;
    do {
        L_00822F03:;
        field<uint32_t>(ebp_unk, 0xffffff74) = field<uint32_t>(esi_unk, 0xfffffffc);
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_00822F9A;
        if ((int32_t)eax_unk >= 0) {
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            t182 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = eax_unk;
            t184 = gmem<uint32_t>(gmem<uint32_t>(t182) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)))) * 1 + 0x30) + ((gmem<uint32_t>(gmem<uint32_t>(t182) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t182) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t182) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t182));
            field<uint32_t>(ebp_unk, 0xffffff74) = field<uint32_t>(field<uint32_t>(ebp_unk, 0xffffff80), 0xfffffffc);
            sub_004B9240(t184, edi_unk, gmem<uint32_t>(gmem<uint32_t>(t182) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)))) * 1 + 0x30) + ((gmem<uint32_t>(gmem<uint32_t>(t182) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t182) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t182) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t182)), field<uint32_t>(field<uint32_t>(ebp_unk, 0xffffff80), 0xfffffffc), field<uint32_t>(ebp_unk, 0xffffff80), gmem<uint32_t>(field<uint32_t>(edi_unk, 0x94) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)))) * 1 + 0x18), gmem<uint32_t>(field<uint32_t>(edi_unk, 0x94) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)))) * 1 + 0x10), ebx_unk, 0, 0);
        }
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(ebp_unk, 0xffffff88) = (uint8_t)(ebx_unk >> 0x10);
        _fp0 = field<uint32_t>(ebp_unk, 0xffffff88);
        field<uint32_t>(ebp_unk, 0xffffff88) = (uint8_t)(ebx_unk >> 8);
        t188 = field<uint32_t>(esi_unk, 0xfffffff4);
        field<uint32_t>(ebp_unk, 0xffffff64) = _fp0;
        _fp2 = field<uint32_t>(ebp_unk, 0xffffff88);
        t189 = field<uint32_t>(ebp_unk, 0xffffff64);
        field<uint32_t>(ebp_unk, 0xffffff88) = (uint8_t)ebx_unk;
        gmem<uint32_t>(esp_unk - 0xFFFFFFF0) = t189;
        field<uint32_t>(ebp_unk, 0xffffff68) = _fp2;
        _fp3 = field<uint32_t>(ebp_unk, 0xffffff88);
        t190 = field<uint32_t>(ebp_unk, 0xffffff68);
        field<uint32_t>(ebp_unk, 0xffffff88) = ebx_unk >> 0x18;
        gmem<uint32_t>(esp_unk - 0x10 + 0x4) = t190;
        field<uint32_t>(ebp_unk, 0xffffff6c) = _fp3;
        _fp4 = field<uint32_t>(ebp_unk, 0xffffff88);
        gmem<uint32_t>(esp_unk - 0x10 + 0x8) = field<uint32_t>(ebp_unk, 0xffffff6c);
        field<uint32_t>(ebp_unk, 0xffffff70) = _fp1;
        gmem<uint32_t>(esp_unk - 0x10 + 0xC) = field<uint32_t>(ebp_unk, 0xffffff70);
        sub_00849910(edx_unk, t188, 0);
        t195 = field<uint32_t>(ebp_unk, 0xffffff7c);
        field<uint32_t>(ebp_unk, 0xffffff80) += 0x10;
        field<uint32_t>(ebp_unk, 0xffffff7c) = t195 + 1;
    } while (t195 + 1 < 5);
    if (g_00EAEC58 != 0) {
        if (g_00EAEC58 != 3) {
            if ((uint8_t)eax_unk != 0) {
                t196 = field<uint32_t>(edi_unk, 0x94);
                field<uint32_t>(edi_unk, 0x4) = 0x20;
                sub_004B9240(0x2D, edi_unk, gmem<uint32_t>(gmem<uint32_t>(t196) + 0x530) + ((gmem<uint32_t>(gmem<uint32_t>(t196) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t196) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t196) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t196)), 0x163, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t196) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t196) + 0x510), 0xFFFFFFFF, 0, 0);
            }
            if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_008232B7;
            field<uint32_t>(edi_unk, 0x4) = 0x21;
            phi2 = gmem<uint32_t>(gmem<uint32_t>(t171) + 0x558) + ((gmem<uint32_t>(gmem<uint32_t>(t171) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t171) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t171) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t171));
            phi3 = 0x2D5;
            goto L_008232B0;
        }
        if ((uint8_t)eax_unk != 0) {
            t199 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x20;
            sub_004B9240(0x145, edi_unk, gmem<uint32_t>(gmem<uint32_t>(t199) + 0x530) + ((gmem<uint32_t>(gmem<uint32_t>(t199) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t199) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t199) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t199)), 0x145, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t199) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t199) + 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_008232B7;
        field<uint32_t>(edi_unk, 0x4) = 0x21;
        phi2 = gmem<uint32_t>(gmem<uint32_t>(t172) + 0x558) + ((gmem<uint32_t>(gmem<uint32_t>(t172) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t172) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t172) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t172));
        phi3 = 0x2F3;
        goto L_008232B0;
    }
    if ((uint8_t)(field<uint32_t>(edi_unk, 0xa0) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) & 0xFF) != 0) {
        t202 = field<uint32_t>(edi_unk, 0x94);
        field<uint32_t>(edi_unk, 0x4) = 0x20;
        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t202) + 0x518), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t202) + 0x530) + ((gmem<uint32_t>(gmem<uint32_t>(t202) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t202) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t202) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t202)), 0x190, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t202) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t202) + 0x510), 0xFFFFFFFF, 0, 0);
    }
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_008232B7;
    field<uint32_t>(edi_unk, 0x4) = 0x21;
    phi2 = gmem<uint32_t>(gmem<uint32_t>(t173) + 0x558) + ((gmem<uint32_t>(gmem<uint32_t>(t173) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t173) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t173) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t173));
    phi3 = gmem<uint32_t>(gmem<uint32_t>(t173) + 0x540);
    L_008232B0:;
    sub_004B9240(phi3, edi_unk, phi2);
    L_008232B7:;
    if ((int32_t)field<uint32_t>(field<uint32_t>(ebp_unk, 0xffffff84), 0x8) > 0x14) {
        _n = (field<uint32_t>(field<uint32_t>(ebp_unk, 0xffffff84), 0x8) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(field<uint32_t>(ebp_unk, 0xffffff84), 0x8);
        if (_n % _d == 0) goto L_008232E9;
    }
    if ((uint8_t)(ebx_unk & 0xFFFFFF00 | (field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) >> 5 & 1) != 0 & 0xFF) == 0) goto L_00823302;
    L_008232E9:;
    t206 = field<uint32_t>(ebp_unk, 0xffffff84);
    field<uint32_t>(field<uint32_t>(ebp_unk, 0xffffff84), 0x14) = _fp0;
    _fp1 = field<uint32_t>(t206, 0x18);
    field<uint32_t>(t206, 0x1c) = _fp1;
    --field<uint32_t>(t206, 0x10);
    if (!__sf__) goto L_00823344;
    field<uint32_t>(ecx_unk, 0x10) = 4;
    goto L_00823344;
    L_00823302:;
    if ((int32_t)field<uint32_t>(field<uint32_t>(ebp_unk, 0xffffff84), 0xc) > 0x14) {
        _n = (field<uint32_t>(field<uint32_t>(ebp_unk, 0xffffff84), 0xc) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(field<uint32_t>(ebp_unk, 0xffffff84), 0xc);
        if (_n % _d == 0) goto L_00823329;
    }
    if ((uint8_t)((ebx_unk & 0xFFFFFF00 | (field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) >> 5 & 1) != 0 & 0xFF) & 0xFFFFFF00 | (field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) >> 6 & 1) != 0 & 0xFF) == 0) goto L_00823344;
    L_00823329:;
    t209 = field<uint32_t>(ebp_unk, 0xffffff84);
    field<uint32_t>(field<uint32_t>(ebp_unk, 0xffffff84), 0x14) = _fp0;
    _fp1 = field<uint32_t>(t209, 0x18);
    field<uint32_t>(t209, 0x1c) = _fp1;
    ++field<uint32_t>(t209, 0x10);
    if ((int32_t)field<uint32_t>(t209, 0x10) >= 5) {
        field<uint32_t>(ecx_unk, 0x10) = 0;
    }
    if ((field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) >> 4 & 1) == 0) goto L_008234B3;
    if (field<uint32_t>(ecx_unk, 0x10) > 4) goto L_008234B3;
    _jt = gmem<uint32_t>(field<uint32_t>(ecx_unk, 0x10) * 4 + 0x8234D0);
    if (_jt != 0x823371) {
        if (_jt == 0x8233BE) goto L_008233BE;
        if (_jt == 0x823412) goto L_00823412;
        if (_jt == 0x82345F) goto L_0082345F;
        if (_jt == 0x8234A5) goto L_008234A5;
    return invoke(_jt);
    }
    r212 = sub_00830CA0(0xA8);
    field<uint32_t>(ebp_unk, 0xffffff84) = r212;
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0;
    if (r212 == 0) {
        sub_008234F0(eax_unk);
        phi6 = r174;
    } else {
        phi6 = 0;
    }
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    if (phi6 == 0) goto L_008234B3;
    if (g_00EAD0C8 == 0) goto L_008234B3;
    sub_00806B50(eax_unk);
    goto L_008234B3;
    L_008233BE:;
    r215 = sub_00830CA0(0xC4);
    if (r215 == 0) goto L_008234B3;
    sub_008071F0(guest_undefined(), guest_undefined());
    esi_unk = 0xA0F8CC;
    field<uint32_t>(esi_unk, 0x24) = _fp0;
    field<uint32_t>(esi_unk, 0x28) = _fp1;
    field<uint32_t>(esi_unk, 0x2c) = _fp1;
    sub_00808390();
    if (g_00EAD0C8 == 0) goto L_008234B3;
    sub_00806B50(esi_unk);
    goto L_008234B3;
    L_00823412:;
    r219 = sub_00830CA0(0xB4);
    if (r219 == 0) goto L_008234B3;
    sub_008071F0(guest_undefined(), guest_undefined());
    esi_unk = 0xA0F8E4;
    field<uint32_t>(esi_unk, 0x24) = _fp0;
    field<uint32_t>(esi_unk, 0x28) = _fp1;
    field<uint32_t>(esi_unk, 0x2c) = _fp1;
    sub_00808390();
    if (g_00EAD0C8 == 0) goto L_008234B3;
    sub_00806B50(esi_unk);
    goto L_008234B3;
    L_0082345F:;
    r223 = sub_00830CA0(0x28);
    if (r223 == 0) goto L_008234B3;
    sub_008071F0(guest_undefined(), guest_undefined());
    esi_unk = 0xA0F8FC;
    field<uint32_t>(esi_unk, 0x10) = _fp0;
    field<uint32_t>(esi_unk, 0x14) = _fp1;
    field<uint32_t>(esi_unk, 0x18) = _fp1;
    sub_00808390();
    if (g_00EAD0C8 == 0) goto L_008234B3;
    sub_00806B50(esi_unk);
    goto L_008234B3;
    L_008234A5:;
    if (g_00EAD0C8 != 0) {
        sub_00806BD0();
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffff0) ^ ebp_unk);
    L_00822F9A:;
    L_00823344:;
    L_008234B3:;
}
// 0x0082DA70 - clTestModeMenuNet__vtable_init_0082DA70
// @lift 0082DA70
// @branches 2
// @indirect 0
// @calls 00830CA0, 008071F0, 00806B50
uint32_t sub_0082DA70(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r10;
    uint32_t esi_unk = guest_undefined();
    double _fp0 = guest_undefined();
    double _fp1 = guest_undefined();
    r10 = sub_00830CA0(0x20, in_esi);
    if (r10 != 0) {
        sub_008071F0(guest_undefined(), in_edi);
        esi_unk = 0xA0FE84;
        field<uint32_t>(esi_unk, 0x14) = _fp0;
        field<uint32_t>(esi_unk, 0x18) = _fp1;
        field<uint32_t>(esi_unk, 0x1c) = _fp1;
        if (g_00EAD0C8 != 0) {
            sub_00806B50(esi_unk);
        }
    }
    return 0;
}
    }
}
#include "mkdx/ui/clTestModeMenuTask.h"
