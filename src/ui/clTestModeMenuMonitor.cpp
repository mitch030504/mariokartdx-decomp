// ---------------------------------------------------------------------------
// clTestModeMenuMonitor.cpp - reconstructed runtime sources, group "clTestModeMenuMonitor" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTestModeMenuMonitor.h"
namespace mkdx {
    namespace ui {
// 0x0078BF10 - helper_clTestModeMenuMonitor_0078BF10
// @lift 0078BF10
// @this ecx
// @branches 3
// @indirect 0
uint32_t helper_clTestModeMenuMonitor_0078BF10(uint32_t in_eax, uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r7;
    (void)self;
    if (field<uint8_t>(in_eax, 0xb0) == 0) goto L_0078BF56;
    if (field<uint8_t>(in_eax, 0xe4) != 0) {
        field<uint8_t>(in_eax, 0xe4) = 0;
        _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x94), 0x18);
        r7 = invoke(_ct, 0xF27E85FC, in_esi);
        if (r7 == 1) {
            _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x94), 0x14);
            invoke(_ct, 0xF27E85FC, 2);
        }
    }
    return 0;
    L_0078BF56:;
}
// 0x00820EA0 - clTestModeMenuMonitor__dtor_delete_00A0FE3C
// @lift 00820EA0
// @this ecx
// @branches 1
// @indirect 0
// @calls 00830CA0, 00820670, 00807100, 00807290
uint32_t clTestModeMenuMonitor__dtor_delete_00A0FE3C(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r29;
    uint32_t eax_unk = guest_undefined();
    uint32_t r28 = guest_undefined();
    uint32_t phi1;
    uint32_t t31;
    uint32_t _p;
    uint32_t t37;
    uint32_t phi2;
    uint32_t r36;
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    g_exceptionList = frame - 12;
    r29 = sub_00830CA0(self, 0x2C, g_00A57ABC ^ frame, in_edi, in_esi, self, g_exceptionList, 0x90A4CB, 0xFFFFFFFF, a2);
    v_m14 = r29;
    v_m8 = 0;
    if (r29 == 0) {
        sub_00820670(eax_unk);
        phi1 = r28;
        phi2 = frame - 4;
    } else {
        phi1 = 0;
        phi2 = frame;
    }
    t31 = field<uint32_t>(self, 0x4);
    field<uint32_t>(self, 0x10) = phi1;
    sub_00807100(t31, t31);
    _p = 0x4EC4EC4F * field<uint32_t>(g_00EC29C0, 0x4);
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x4) = (int32_t)(((int32_t)(_p >> 0x20) >> 3 >> 0x1F) + ((int32_t)(_p >> 0x20) >> 3) - (((int32_t)(_p >> 0x20) >> 3 >> 0x1F) + ((int32_t)(_p >> 0x20) >> 3) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1;
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x8) = 2;
    r36 = sub_00807290(0xCC);
    t37 = field<uint32_t>(self, 0x10);
    field<uint32_t>(self, 0x14) = 4;
    field<uint32_t>(t37, 0x24) = 5;
    g_exceptionList = field<uint32_t>(phi2, 0xfffffff4);
    return r36;
}
// 0x00820F60 - clTestModeMenuMonitor__vslot2_00A0FE3C
// @lift 00820F60
// @this ecx
// @branches 37
// @indirect 0
// @calls 004B9240, 0078BF10, 008C68A1, 00806BD0, 0078BEC0
uint32_t clTestModeMenuMonitor__vslot2_00A0FE3C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t __pf__ = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t t152;
    uint32_t t153;
    uint32_t v_mDC_unk = guest_undefined();
    uint32_t t155;
    uint32_t t146 = guest_undefined();
    uint32_t t158;
    uint32_t t147 = guest_undefined();
    uint32_t phi2;
    uint32_t phi3;
    uint32_t t162;
    uint32_t t164;
    uint32_t ebp_unk = guest_undefined();
    uint32_t fpu_sw = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t t166;
    uint32_t _n;
    uint32_t _d;
    uint32_t _jt;
    uint32_t t174;
    uint32_t t178;
    uint32_t t182;
    uint32_t t189;
    uint32_t v_m8;
    uint32_t v_mD8;
    uint32_t v_m68;
    uint32_t v_m54;
    uint32_t v_m40;
    uint32_t v_m2C;
    uint32_t v_m28;
    uint32_t v_m18;
    uint32_t v_m64;
    uint32_t v_m1C;
    uint32_t v_m6C;
    uint32_t v_m60;
    uint32_t v_m5C;
    uint32_t v_m58;
    uint32_t v_m50;
    uint32_t v_m4C;
    uint32_t v_m48;
    uint32_t v_m44;
    uint32_t v_m3C;
    uint32_t v_m38;
    uint32_t v_m34;
    uint32_t v_m30;
    uint32_t v_m24;
    uint32_t v_m20;
    uint32_t v_m14;
    uint32_t v_m10;
    uint32_t v_mC;
    uint32_t v_mDC;
    double _fp0;
    double _fp1;
    double _fp2;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    v_m8 = g_00A57ABC ^ frame;
    v_mD8 = self;
    if (g_00EAD0C8 != 0) {
        if (field<uint32_t>(g_00EAD0C8, 0x70) == 0) goto L_00821527;
        if (field<uint8_t>(field<uint32_t>(field<uint32_t>(g_00EAD0C8, 0x70), 0xa0), 0x40) == 0) goto L_00821527;
        if (field<uint32_t>(field<uint32_t>(g_00EAD0C8, 0x70), 0x94) == 0) goto L_00821527;
        if (field<uint32_t>(field<uint32_t>(self, 0x10), 0x24) == 5) {
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            v_m68 = 0x11E;
            v_m54 = 0x11E;
            v_m40 = 0x11E;
            v_m2C = 0x11E;
            v_m28 = 0x11E;
            v_m18 = 0x11E;
            v_m64 = 0xD0;
            v_m1C = 0xD0;
            v_m6C = 0xCD;
            v_m60 = edi_unk | 0xFFFFFFFF;
            v_m5C = 1;
            v_m58 = 0xCE;
            v_m50 = 0xEA;
            v_m4C = edi_unk | 0xFFFFFFFF;
            v_m48 = 1;
            v_m44 = 0xCF;
            v_m3C = 0x104;
            v_m38 = edi_unk | 0xFFFFFFFF;
            v_m34 = 1;
            v_m30 = 0xD1;
            v_m24 = edi_unk | 0xFFFFFFFF;
            v_m20 = 1;
            v_m14 = 0x152;
            v_m10 = edi_unk | 0xFFFFFFFF;
            v_mC = 1;
            if (!__pf__) goto L_0082105D;
            L_0082105D:;
            gmem<uint32_t>(frame + ecx_unk * 1 + 0xFFFFFFA4) = eax_unk;
            v_mDC = 5;
            do {
                if (field<uint8_t>(field<uint32_t>(esi_unk, 0xa0), 0x40) == 0) goto L_008210D2;
                if (eax_unk >= 0) {
                    t152 = field<uint32_t>(esi_unk, 0x94);
                    t153 = gmem<uint32_t>(edi_unk);
                    field<uint32_t>(esi_unk, 0x4) = eax_unk;
                    sub_004B9240(gmem<uint32_t>(t152), esi_unk, gmem<uint32_t>(eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4))) + gmem<uint32_t>(t152) * 1 + 0x30) + (gmem<uint32_t>(gmem<uint32_t>(t152) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t152) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t152) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t152), field<uint32_t>(edi_unk, 0xfffffff8), field<uint32_t>(edi_unk, 0xfffffffc), 0, gmem<uint32_t>(eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4))) + gmem<uint32_t>(t152) * 1 + 0x10), t153, 0, 0);
                }
                v_mDC = v_mDC_unk - 1;
            } while (v_mDC_unk != 1);
            if (g_00EAEC58 != 0) {
                if (g_00EAEC58 == 3) {
                    if (field<uint8_t>(field<uint32_t>(esi_unk, 0xa0), 0x40) != 0) {
                        t155 = field<uint32_t>(esi_unk, 0x94);
                        field<uint32_t>(esi_unk, 0x4) = 0x20;
                        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t155) + 0x530), esi_unk, gmem<uint32_t>(gmem<uint32_t>(t155) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t155) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t155) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t155) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t155), 0x163, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t155) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t155) + 0x510), 0xFFFFFFFF, 0, 0);
                    }
                    if (field<uint8_t>(field<uint32_t>(esi_unk, 0xa0), 0x40) == 0) goto L_0082131F;
                    field<uint32_t>(esi_unk, 0x4) = 0x21;
                    phi2 = gmem<uint32_t>(t146);
                    phi3 = 0x2D5;
                } else {
                    if (field<uint8_t>(field<uint32_t>(esi_unk, 0xa0), 0x40) != 0) {
                        t158 = field<uint32_t>(esi_unk, 0x94);
                        field<uint32_t>(esi_unk, 0x4) = 0x20;
                        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t158) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t158) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t158) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t158) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t158), esi_unk, gmem<uint32_t>(gmem<uint32_t>(t158) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t158) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t158) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t158) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t158), 0x145, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t158) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t158) + 0x510), 0xFFFFFFFF, 0, 0);
                    }
                    if (field<uint8_t>(field<uint32_t>(esi_unk, 0xa0), 0x40) == 0) goto L_0082131F;
                    field<uint32_t>(esi_unk, 0x4) = 0x21;
                    phi2 = gmem<uint32_t>(t147);
                    phi3 = 0x2F3;
                }
                sub_004B9240(field<uint32_t>(phi2, 0x558) + (field<uint32_t>(phi2, 0x8) + (field<uint32_t>(phi2, 0x4) + field<uint32_t>(phi2, 0x4) * 4) * 2) * 4 + 12 + phi2, esi_unk, field<uint32_t>(phi2, 0x558) + (field<uint32_t>(phi2, 0x8) + (field<uint32_t>(phi2, 0x4) + field<uint32_t>(phi2, 0x4) * 4) * 2) * 4 + 12 + phi2, phi3, 0x2A4, field<uint32_t>(phi2, 0x540));
                goto L_0082131F;
            }
            if (field<uint8_t>(field<uint32_t>(esi_unk, 0xa0), 0x40) != 0) {
                t162 = field<uint32_t>(esi_unk, 0x94);
                field<uint32_t>(esi_unk, 0x4) = 0x20;
                sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t162) + 0x530), esi_unk, gmem<uint32_t>(gmem<uint32_t>(t162) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t162) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t162) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t162) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t162), 0x190, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t162) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t162) + 0x510), 0xFFFFFFFF, 0, 0);
            }
            if (field<uint8_t>(field<uint32_t>(esi_unk, 0xa0), 0x40) == 0) goto L_0082131F;
            t164 = field<uint32_t>(esi_unk, 0x94);
            field<uint32_t>(esi_unk, 0x4) = 0x21;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t164) + 0x558), esi_unk, gmem<uint32_t>(gmem<uint32_t>(t164) + 0x558) + (gmem<uint32_t>(gmem<uint32_t>(t164) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t164) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t164) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t164), 0x2A8, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t164) + 0x540), gmem<uint32_t>(gmem<uint32_t>(t164) + 0x538), 0xFFFFFFFF, 0, 0);
            goto L_0082131F;
        }
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        L_0082131F:;
        _fp0 = field<uint32_t>(self, 0x20);
        _fp0 = _fp0 + field<uint32_t>(self, 0x18);
        field<uint32_t>(ebp_unk, 0xffffff2c) = _fp0;
        _fp1 = field<uint32_t>(ebp_unk, 0xffffff2c);
        field<uint32_t>(self, 0x18) = _fp1;
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            field<uint32_t>(self, 0x18) = _fp1;
            _fp2 = field<uint32_t>(self, 0x1c);
        } else {
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            if (parity8((uint8_t)(((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) goto L_00821367;
            field<uint32_t>(self, 0x18) = _fp0;
            _fp1 = field<uint32_t>(self, 0x1c);
        }
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(self, 0x20) = _fp0;
        L_00821367:;
        if (field<uint32_t>(field<uint32_t>(self, 0x10), 0x24) != 5) goto L_00821405;
        t166 = field<uint32_t>(self, 0x8);
        field<uint8_t>(ebp_unk, 0xffffff33) = (uint8_t)(((edx_unk & 0xFFFFFF00 | (uint8_t)field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) & 0xFFFFFF00 | (uint8_t)(edx_unk & 0xFFFFFF00 | (uint8_t)field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) >> 5 & 0xFF) & 0xFFFFFF00 | (uint8_t)((edx_unk & 0xFFFFFF00 | (uint8_t)field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) & 0xFFFFFF00 | (uint8_t)(edx_unk & 0xFFFFFF00 | (uint8_t)field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) >> 5 & 0xFF) & 1 & 0xFF);
        if ((int32_t)t166 > 0x14) {
            if (_n % _d == 0) goto L_008213AF;
        }
        if ((uint8_t)edx_unk == 0) goto L_008213CC;
        L_008213AF:;
        --field<uint32_t>(self, 0x14);
        field<uint32_t>(self, 0x18) = _fp0;
        _fp1 = field<uint32_t>(self, 0x1c);
        field<uint32_t>(self, 0x20) = _fp1;
        if ((int32_t)field<uint32_t>(self, 0x14) >= 0) goto L_00821405;
        field<uint32_t>(self, 0x14) = 4;
        goto L_00821405;
        L_008213CC:;
        if ((int32_t)field<uint32_t>(self, 0xc) > 0x14) {
            _n = (field<uint32_t>(self, 0xc) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(self, 0xc);
            if (_n % _d == 0) goto L_008213EA;
        }
        if ((uint8_t)ecx_unk == 0) goto L_00821405;
        L_008213EA:;
        ++field<uint32_t>(self, 0x14);
        field<uint32_t>(self, 0x18) = _fp0;
        _fp1 = field<uint32_t>(self, 0x1c);
        field<uint32_t>(self, 0x20) = _fp1;
        if ((int32_t)field<uint32_t>(self, 0x14) > 4) {
            field<uint32_t>(self, 0x14) = 0;
        }
        if ((field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0x10) == 0) goto L_00821527;
        if (field<uint32_t>(field<uint32_t>(self, 0x10), 0x24) == 5) {
            if (field<uint32_t>(self, 0x14) > 4) goto L_00821527;
            _jt = gmem<uint32_t>(field<uint32_t>(self, 0x14) * 4 + 0x821538);
            if (_jt != 0x82143B) {
                if (_jt == 0x821466) goto L_00821466;
                if (_jt == 0x821491) goto L_00821491;
                if (_jt == 0x8214BC) goto L_008214BC;
                if (_jt == 0x8214F1) goto L_008214F1;
    return invoke(_jt);
            }
            field<uint8_t>(field<uint32_t>(self, 0x4), 0x14) = 0;
            sub_0078BF10();
            field<uint32_t>(field<uint32_t>(self, 0x10), 0x24) = 0;
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
            L_00821466:;
            t174 = field<uint32_t>(self, 0x4);
            field<uint8_t>(field<uint32_t>(self, 0x4), 0x14) = 0;
            sub_0078BF10(t174);
            field<uint32_t>(field<uint32_t>(self, 0x10), 0x24) = 1;
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
            L_00821491:;
            t178 = field<uint32_t>(self, 0x4);
            field<uint8_t>(field<uint32_t>(self, 0x4), 0x14) = 0;
            sub_0078BF10(t178);
            field<uint32_t>(field<uint32_t>(self, 0x10), 0x24) = 2;
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
            L_008214BC:;
            t182 = field<uint32_t>(self, 0x4);
            field<uint8_t>(field<uint32_t>(self, 0x4), 0x14) = 0;
            sub_0078BF10(t182);
            field<uint32_t>(field<uint32_t>(self, 0x10), 0x24) = 3;
            field<uint32_t>(field<uint32_t>(self, 0x10), 0x28) = 0xFFFFFF70;
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
            L_008214F1:;
            if (eax_unk == 0) goto L_00821527;
            sub_00806BD0(self);
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
        }
        t189 = field<uint32_t>(self, 0x4);
        field<uint8_t>(field<uint32_t>(self, 0x4), 0x14) = 1;
        sub_0078BEC0(t189);
        field<uint32_t>(field<uint32_t>(self, 0x10), 0x24) = 5;
        L_00821527:;
    }
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
    L_008210D2:;
    L_00821405:;
}
// 0x00821550 - clTestModeMenuMonitor__vslot3_00A0FE3C
// @lift 00821550
// @this ecx
// @branches 1
// @indirect 0
uint32_t clTestModeMenuMonitor__vslot3_00A0FE3C(uint32_t self)
{
    uint32_t _ct;
    if (field<uint32_t>(self, 0x10) != 0) {
        _ct = field<uint32_t>(self, 0x10);
        invoke(_ct, 1);
    }
    return 0;
}
// 0x0082D980 - clTestModeMenuMonitor__vtable_init_0082D980
// @lift 0082D980
// @branches 2
// @indirect 0
// @calls 00830CA0, 008071F0, 00806B50
uint32_t sub_0082D980(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r10;
    uint32_t esi_unk = guest_undefined();
    double _fp0 = guest_undefined();
    double _fp1 = guest_undefined();
    r10 = sub_00830CA0(0x24, in_esi);
    if (r10 != 0) {
        sub_008071F0(guest_undefined(), in_edi);
        esi_unk = 0xA0FE3C;
        field<uint32_t>(esi_unk, 0x18) = _fp0;
        field<uint32_t>(esi_unk, 0x1c) = _fp1;
        field<uint32_t>(esi_unk, 0x20) = _fp1;
        if (g_00EAD0C8 != 0) {
            sub_00806B50(esi_unk);
        }
    }
    return 0;
}
    }
}
#include "mkdx/ui/clTestModeMenuTask.h"
