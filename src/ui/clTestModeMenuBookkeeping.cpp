// ---------------------------------------------------------------------------
// clTestModeMenuBookkeeping.cpp - reconstructed runtime sources, group "clTestModeMenuBookkeeping" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTestModeMenuBookkeeping.h"
namespace mkdx {
    namespace ui {
// 0x00807BF0 - clTestModeMenuBookkeeping__draw
// @lift 00807BF0
// @this ecx
// @branches 20
// @indirect 0
uint32_t clTestModeMenuBookkeeping__draw(uint32_t self, uint32_t d0, uint32_t in_esi)
{
    uint32_t edx_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    (void)self;
    (void)d0;
    if (g_00EAEC58 != 0) goto L_00807D3E;
    if ((int32_t)in_esi > 0) {
        goto L_00807C10;
        L_00807C10:;
        if (0x30 > (uint16_t)gmem<uint16_t>(edx_unk + ecx_unk * 2)) goto L_00807C32;
        if (0x39 >= (uint16_t)eax_unk) {
            goto L_00807D30;
        }
        if (0x61 > (uint16_t)eax_unk) goto L_00807C50;
        if (0x7A >= (uint16_t)eax_unk) {
            goto L_00807D30;
        }
        if (0x41 > (uint16_t)eax_unk) goto L_00807C6E;
        if (0x5A >= (uint16_t)eax_unk) {
            goto L_00807D30;
        }
        if (0x20 == (uint16_t)eax_unk) {
            goto L_00807D30;
        }
        if (0x2E == (uint16_t)eax_unk) {
            goto L_00807D30;
        }
        if (0x2D == (uint16_t)eax_unk) {
            goto L_00807D30;
        }
        if (0x5F == (uint16_t)eax_unk) {
            goto L_00807D30;
        }
        if (0x3B == (uint16_t)eax_unk) {
            goto L_00807D30;
        }
        if (0x2C == (uint16_t)eax_unk) {
            goto L_00807D30;
        }
        if (0x3F == (uint16_t)eax_unk) {
            goto L_00807D30;
        }
        if (0x28 == (uint16_t)eax_unk) {
            goto L_00807D30;
        }
        if (0x29 == (uint16_t)eax_unk) {
            goto L_00807D30;
        }
        if (0x2F == (uint16_t)eax_unk) {
            goto L_00807D30;
        }
        if (0x3A != (uint16_t)eax_unk) goto L_00807D34;
        L_00807D30:;
        gmem<uint16_t>(edx_unk + ecx_unk * 2) = (uint16_t)eax_unk;
        L_00807D34:;
        if ((int32_t)(ecx_unk + 1) < (int32_t)in_esi) goto L_00807C10;
    }
    return 0;
    L_00807C32:;
    L_00807C50:;
    L_00807C6E:;
    L_00807D3E:;
}
// 0x00809BA0 - clTestModeMenuBookkeeping__dtor_delete_00A0FE9C
// @lift 00809BA0
// @this ecx
// @branches 1
// @indirect 0
// @calls 00807100, 005FD3A0
uint32_t clTestModeMenuBookkeeping__dtor_delete_00A0FE9C(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _p;
    uint32_t t19;
    (void)in_esi;
    (void)in_edi;
    if (g_00EAEC58 != 0) {
        g_00A5CAB4 = 15;
    }
    sub_00807100(field<uint32_t>(self, 0x4), field<uint32_t>(self, 0x4));
    _p = 0x4EC4EC4F * field<uint32_t>(g_00EC29C0, 0x4);
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x4) = (int32_t)(((int32_t)(_p >> 0x20) >> 3 >> 0x1F) + ((int32_t)(_p >> 0x20) >> 3) - (((int32_t)(_p >> 0x20) >> 3 >> 0x1F) + ((int32_t)(_p >> 0x20) >> 3) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1;
    t19 = field<uint32_t>(self, 0x4);
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x8) = 2;
    field<uint32_t>(self, 0x10) = 2;
    field<uint32_t>(self, 0x14) = 0;
    return sub_005FD3A0(t19, field<uint32_t>(g_00EC2A08, 0x190) + 0x38);
}
// 0x00809C20 - clTestModeMenuBookkeeping__vslot2_00A0FE9C
// @lift 00809C20
// @branches 97
// @indirect 0
// @calls 008C70A0, 008F1A20, 008C6F7E, 00807BF0, 004B9240, 008083E0, 008C68A1, 00806B50
uint32_t clTestModeMenuBookkeeping__vslot2_00A0FE9C(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t esp_after_call154 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t t399;
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t t401;
    uint32_t edx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t esp_after_call155 = guest_undefined();
    uint32_t r407;
    uint32_t _p;
    uint32_t t408;
    uint32_t t409;
    uint32_t _n;
    uint32_t _d;
    uint32_t esp_after_call156 = guest_undefined();
    uint32_t esp_after_call157 = guest_undefined();
    uint32_t esp_after_call158 = guest_undefined();
    uint32_t esp_after_call159 = guest_undefined();
    uint32_t esp_after_call160 = guest_undefined();
    uint32_t esp_after_call161 = guest_undefined();
    uint32_t esp_after_call162 = guest_undefined();
    uint32_t esp_after_call163 = guest_undefined();
    uint32_t esp_after_call164 = guest_undefined();
    uint32_t esp_after_call165 = guest_undefined();
    uint32_t esp_after_call166 = guest_undefined();
    uint32_t t423;
    uint32_t t424;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t426;
    uint32_t t437;
    uint32_t t438;
    uint32_t r439;
    uint32_t esp_after_call168 = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t r440;
    uint32_t esp_after_call169 = guest_undefined();
    uint32_t r441;
    uint32_t esp_after_call170 = guest_undefined();
    uint32_t esp_after_call171 = guest_undefined();
    uint32_t esp_after_call172 = guest_undefined();
    uint32_t esp_after_call173 = guest_undefined();
    uint32_t esp_after_call174 = guest_undefined();
    uint32_t t447;
    uint32_t esp_after_call175 = guest_undefined();
    uint32_t esp_after_call176 = guest_undefined();
    uint32_t esp_after_call177 = guest_undefined();
    uint32_t esp_after_call178 = guest_undefined();
    uint32_t r451;
    uint32_t esp_after_call179 = guest_undefined();
    uint32_t esp_after_call180 = guest_undefined();
    uint32_t esp_after_call181 = guest_undefined();
    uint32_t t455;
    uint32_t t456;
    uint32_t t458;
    uint32_t t462;
    uint32_t t464;
    uint32_t fpu_sw = guest_undefined();
    uint32_t t472;
    uint32_t t478;
    uint32_t t481;
    uint32_t t486;
    uint32_t t491;
    uint32_t t497;
    uint32_t t499;
    uint32_t t500;
    uint32_t t501;
    uint32_t __sf__ = guest_undefined();
    uint32_t t508;
    uint32_t r509;
    uint32_t esp_after_call197 = guest_undefined();
    uint32_t r514;
    double _fp0;
    double _fp1;
    double _fp2;
    (void)in_ebx;
    (void)in_esi;
    sub_008C70A0(a3);
    gmem<uint32_t>(esp_after_call154 + 0x15C0) = g_00A57ABC ^ esp_after_call154;
    gmem<uint32_t>(esp_after_call154 + -12 + 0x38) = ecx_clobber;
    if (g_00EAD0C8 == 0) goto L_0080BA57;
    t399 = field<uint32_t>(g_00EAD0C8, 0x70);
    field<uint32_t>(esp_unk, 0x18) = field<uint32_t>(g_00EAD0C8, 0x70);
    if (t399 == 0) goto L_0080BA57;
    if (field<uint8_t>(field<uint32_t>(eax_unk, 0xa0), 0x40) == 0) goto L_0080BA57;
    if (field<uint32_t>(eax_unk, 0x94) == 0) goto L_0080BA57;
    field<uint32_t>(esp_unk, 0x30) = 0x18;
    if (g_00EAEC58 != 0) {
        field<uint32_t>(esp_unk, 0x30) = 15;
    }
    field<uint32_t>(esp_unk, 0x28) = 0x25;
    if (g_00EAEC58 == 0) {
        field<uint32_t>(esp_unk, 0x28) = 0xFF05;
    }
    if (field<uint32_t>(ecx_clobber, 0x14) == 0) {
        t401 = field<uint32_t>(ecx_unk, 0xc);
        field<uint32_t>(esp_unk, 0x20) = field<uint32_t>(ecx_unk, 0x8);
        field<uint32_t>(esp_unk, 0x10) = t401;
        field<uint32_t>(esp_unk, 0x14) = 0xF423F;
        if (field<uint32_t>(ecx_unk, 0x18) <= 0xF423F) goto L_00809CED;
        L_00809CED:;
        field<uint32_t>(esp_unk, 0x1c) = gmem<uint32_t>(edx_unk);
        field<uint32_t>(esp_unk, 0x14) = 0xF423F;
        if (field<uint32_t>(ecx_unk, 0x20) <= 0xF423F) goto L_00809D02;
        L_00809D02:;
        field<uint32_t>(esp_unk, 0x48) = gmem<uint32_t>(edx_unk);
        field<uint32_t>(esp_unk, 0x14) = 0xF423F;
        if (field<uint32_t>(ecx_unk, 0x24) <= 0xF423F) goto L_00809D17;
        L_00809D17:;
        field<uint32_t>(esp_unk, 0x40) = gmem<uint32_t>(edx_unk);
        field<uint32_t>(esp_unk, 0x14) = 0xF423F;
        if (field<uint32_t>(ecx_unk, 0x2c) <= 0xF423F) goto L_00809D2C;
        L_00809D2C:;
        field<uint32_t>(esp_unk, 0xc) = gmem<uint32_t>(edx_unk);
        field<uint32_t>(esp_unk, 0x14) = 1;
        if ((int32_t)esi_unk < 1) goto L_00809D47;
        L_00809D47:;
        _fp0 = field<uint32_t>(ecx_unk, 0x14);
        _n = (field<uint32_t>(esp_unk, 0x10) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(esp_unk, 0x10);
        _d = gmem<uint32_t>(esi_unk);
        r407 = sub_008F1A20();
        t408 = gmem<uint32_t>(esp_after_call155 + 0x20);
        gmem<uint32_t>(esp_after_call155 + 0x4C) = r407;
        gmem<uint32_t>(esp_after_call155 + 0x24) = _p >> 0x20 >> 11;
        gmem<uint32_t>(esp_after_call155 + 0x14) = _p >> 0x20 >> 5;
        gmem<uint32_t>(esp_after_call155 + 0x20) = t408 + _p;
        _p = 0x91A2B3C5 * gmem<uint32_t>(esp_after_call155 + 0x10);
        t409 = gmem<uint32_t>(esp_after_call155 + 0x10);
        gmem<uint32_t>(esp_after_call155 + 0x54) = _p >> 0x20 >> 11;
        gmem<uint32_t>(esp_after_call155 + 0x34) = _p >> 0x20 >> 5;
        gmem<uint32_t>(esp_after_call155 + 0x50) = _p >> 0x20 >> 11;
        gmem<uint32_t>(esp_after_call155 + -4 + 0x14) = t409 + _p;
        gmem<uint32_t>(esp_after_call155 + -12 + 0x50) = _n / _d + _p;
        gmem<uint32_t>(esp_after_call155 + -12 + 0x48) = _p >> 0x20 >> 5;
        sub_008C6F7E(esp_after_call155 + -4 + 0x3CC, esp_after_call155 + -4 + 0x3CC, 0, 0x1200);
        wsprintfW(esp_after_call156 + -8 + 0x3D0, 0xA0E494, 1, 2);
        wsprintfW(esp_after_call157 + -12 + 0x5E4, esp_after_call157 + -12 + 0x5E4, 0xA0E4A4, gmem<uint32_t>(esp_after_call157 + -4 + 0x38), gmem<uint32_t>(esp_after_call157 + 0x24), gmem<uint32_t>(esp_after_call157 + 0x30) - ((gmem<uint32_t>(esp_after_call157 + 0x24) << 4) - gmem<uint32_t>(esp_after_call157 + 0x24) + ((gmem<uint32_t>(esp_after_call157 + 0x24) << 4) - gmem<uint32_t>(esp_after_call157 + 0x24)) + ((gmem<uint32_t>(esp_after_call157 + 0x24) << 4) - gmem<uint32_t>(esp_after_call157 + 0x24) + ((gmem<uint32_t>(esp_after_call157 + 0x24) << 4) - gmem<uint32_t>(esp_after_call157 + 0x24))) * 1));
        wsprintfW(esp_after_call158 + -12 + 0x7D4, esp_after_call158 + -12 + 0x7D4, 0xA0E4A4, gmem<uint32_t>(esp_after_call158 + -4 + 0x58), gmem<uint32_t>(esp_after_call158 + 0x58), gmem<uint32_t>(esp_after_call158 + 0x34) - ((gmem<uint32_t>(esp_after_call158 + 0x58) << 4) - gmem<uint32_t>(esp_after_call158 + 0x58) + ((gmem<uint32_t>(esp_after_call158 + 0x58) << 4) - gmem<uint32_t>(esp_after_call158 + 0x58)) + ((gmem<uint32_t>(esp_after_call158 + 0x58) << 4) - gmem<uint32_t>(esp_after_call158 + 0x58) + ((gmem<uint32_t>(esp_after_call158 + 0x58) << 4) - gmem<uint32_t>(esp_after_call158 + 0x58)))));
        wsprintfW(esp_after_call159 + -12 + 0x9D4, esp_after_call159 + -12 + 0x9D4, 0xA0E4A4, gmem<uint32_t>(esp_after_call159 + -4 + 0x54), gmem<uint32_t>(esp_after_call159 + 0x50), gmem<uint32_t>(esp_after_call159 + 0x58) - ((gmem<uint32_t>(esp_after_call159 + 0x50) << 4) - gmem<uint32_t>(esp_after_call159 + 0x50) + ((gmem<uint32_t>(esp_after_call159 + 0x50) << 4) - gmem<uint32_t>(esp_after_call159 + 0x50)) + ((gmem<uint32_t>(esp_after_call159 + 0x50) << 4) - gmem<uint32_t>(esp_after_call159 + 0x50) + ((gmem<uint32_t>(esp_after_call159 + 0x50) << 4) - gmem<uint32_t>(esp_after_call159 + 0x50)))));
        wsprintfW(esp_after_call160 + -8 + 0xBD0, esp_after_call160 + -8 + 0xBD0, 0xA0E4D0, gmem<uint32_t>(esp_after_call160 + 0x60), gmem<uint16_t>(esp_after_call160 + 0x3C));
        wsprintfW(esp_after_call161 + -4 + 0xDDC, 0xA0E4F8, gmem<uint32_t>(esp_after_call161 + 0x2C));
        wsprintfW(gmem<uint32_t>(esp_after_call162 + 0x64), esp_after_call162 + -4 + 0xFCC, 0xA0E4F8, gmem<uint32_t>(esp_after_call162 + 0x64));
        wsprintfW(esp_after_call163 + -4 + 0x11CC, esp_after_call163 + -4 + 0x11CC, 0xA0E4F8, gmem<uint32_t>(esp_after_call163 + 0x4C));
        wsprintfW(esp_after_call164 + -4 + 0x13CC, 0xA0E4F8, gmem<uint32_t>(esp_after_call164 + 0x18));
        gmem<uint32_t>(esp_after_call165 + 12 + 0x1C) = 9;
        do {
            do {
            } while ((uint16_t)(ecx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != 0);
            sub_00807BF0();
            --gmem<uint32_t>(esp_after_call166 + 0x1C);
        } while (gmem<uint32_t>(esp_after_call166 + 0x1C) != 1);
        field<uint32_t>(esp_unk, 0x100) = _p;
        field<uint32_t>(esp_unk, 0x10c) = esp_unk + 0x3C8;
        field<uint32_t>(esp_unk, 0x12c) = 0x78;
        field<uint32_t>(esp_unk, 0x140) = 0x78;
        field<uint32_t>(esp_unk, 0x104) = 0x30;
        field<uint32_t>(esp_unk, 0x118) = 0x30;
        field<uint32_t>(esp_unk, 0x15c) = esp_unk + 0x7C8;
        field<uint32_t>(esp_unk, 0x134) = esp_unk + 0x5C8;
        field<uint32_t>(esp_unk, 0x184) = esp_unk + 0x9C8;
        field<uint32_t>(esp_unk, 0x114) = g_00A5CAB4 * 8 - g_00A5CAB4 + (g_00A5CAB4 * 8 - g_00A5CAB4) + (g_00A5CAB4 * 8 - g_00A5CAB4 + (g_00A5CAB4 * 8 - g_00A5CAB4));
        field<uint32_t>(esp_unk, 0x1ac) = esp_unk + 0xBC8;
        field<uint32_t>(esp_unk, 0x20) = _p;
        field<uint32_t>(esp_unk, 0x1b4) = _p;
        field<uint32_t>(esp_unk, 0xf8) = 0;
        field<uint32_t>(esp_unk, 0xfc) = 0x1AE;
        field<uint32_t>(esp_unk, 0x108) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x110) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x11c) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x120) = 0;
        field<uint32_t>(esp_unk, 0x124) = 0x1AF;
        field<uint32_t>(esp_unk, 0x128) = g_00A5CAB4 << 4;
        field<uint32_t>(esp_unk, 0x130) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x138) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x13c) = g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2)) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2)));
        field<uint32_t>(esp_unk, 0x144) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x148) = 0;
        field<uint32_t>(esp_unk, 0x14c) = 0x1B0;
        field<uint32_t>(esp_unk, 0x150) = g_00A5CAB4 << 4;
        field<uint32_t>(esp_unk, 0x154) = 0x90;
        field<uint32_t>(esp_unk, 0x158) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x160) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x164) = g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2)) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2)));
        field<uint32_t>(esp_unk, 0x168) = 0x90;
        field<uint32_t>(esp_unk, 0x16c) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x170) = 0;
        field<uint32_t>(esp_unk, 0x174) = 0x1B1;
        field<uint32_t>(esp_unk, 0x178) = g_00A5CAB4 << 4;
        field<uint32_t>(esp_unk, 0x17c) = 0xA8;
        field<uint32_t>(esp_unk, 0x180) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x188) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x18c) = g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2)) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2)));
        field<uint32_t>(esp_unk, 0x190) = 0xA8;
        field<uint32_t>(esp_unk, 0x194) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x198) = 0;
        field<uint32_t>(esp_unk, 0x19c) = 0x1B2;
        field<uint32_t>(esp_unk, 0x1a0) = g_00A5CAB4 << 4;
        field<uint32_t>(esp_unk, 0x1a4) = 0xC0;
        field<uint32_t>(esp_unk, 0x1a8) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x1b0) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x1b8) = 0xC0;
        field<uint32_t>(esp_unk, 0x1bc) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x1c0) = 0;
        field<uint32_t>(esp_unk, 0x1c4) = 0x1B3;
        field<uint32_t>(esp_unk, 0x1c8) = g_00A5CAB4 << 4;
        field<uint32_t>(esp_unk, 0x1cc) = 0xD8;
        field<uint32_t>(esp_unk, 0x1d0) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x1d4) = esp_unk + 0xDC8;
        field<uint32_t>(esp_unk, 0x1d8) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x1dc) = field<uint32_t>(esp_unk, 0x20);
        field<uint32_t>(esp_unk, 0x1fc) = esp_unk + 0xFC8;
        field<uint32_t>(esp_unk, 0x204) = field<uint32_t>(esp_unk, 0x20);
        field<uint32_t>(esp_unk, 0x1f0) = g_00A5CAB4 << 4;
        field<uint32_t>(esp_unk, 0x218) = g_00A5CAB4 << 4;
        field<uint32_t>(esp_unk, 0x224) = esp_unk + 0x11C8;
        t423 = field<uint32_t>(esp_unk, 0x20);
        field<uint32_t>(esp_unk, 0x240) = g_00A5CAB4 << 4;
        field<uint32_t>(esp_unk, 0x22c) = t423;
        field<uint32_t>(esp_unk, 0x254) = t423;
        field<uint32_t>(esp_unk, 0x274) = esp_unk + 0x3C8;
        field<uint32_t>(esp_unk, 0x24c) = esp_unk + 0x13C8;
        field<uint32_t>(esp_unk, 0x268) = (g_00A5CAB4 << 4) - g_00A5CAB4 + ((g_00A5CAB4 << 4) - g_00A5CAB4);
        field<uint32_t>(esp_unk, 0x26c) = 0x30;
        field<uint32_t>(esp_unk, 0x27c) = _p;
        field<uint32_t>(esp_unk, 0x280) = 0x30;
        field<uint32_t>(esp_unk, 0x294) = 0x78;
        field<uint32_t>(esp_unk, 0x29c) = esp_unk + 0x5C8;
        field<uint32_t>(esp_unk, 0x2a8) = 0x78;
        field<uint32_t>(esp_unk, 0x1e0) = 0xD8;
        field<uint32_t>(esp_unk, 0x1e4) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x1e8) = 0;
        field<uint32_t>(esp_unk, 0x1ec) = 0x1B4;
        field<uint32_t>(esp_unk, 0x1f4) = 0xF0;
        field<uint32_t>(esp_unk, 0x1f8) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x200) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x208) = 0xF0;
        field<uint32_t>(esp_unk, 0x20c) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x210) = 0;
        field<uint32_t>(esp_unk, 0x214) = 0x1B5;
        field<uint32_t>(esp_unk, 0x21c) = 0x108;
        field<uint32_t>(esp_unk, 0x220) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x228) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x230) = 0x108;
        field<uint32_t>(esp_unk, 0x234) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x238) = 0;
        field<uint32_t>(esp_unk, 0x23c) = 0x1B6;
        field<uint32_t>(esp_unk, 0x244) = 0x120;
        field<uint32_t>(esp_unk, 0x248) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x250) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x258) = 0x120;
        field<uint32_t>(esp_unk, 0x25c) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x260) = 0;
        field<uint32_t>(esp_unk, 0x264) = 0x1AE;
        field<uint32_t>(esp_unk, 0x270) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x278) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x284) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x288) = 0;
        field<uint32_t>(esp_unk, 0x28c) = 0x1AF;
        field<uint32_t>(esp_unk, 0x290) = g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2)) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2)));
        field<uint32_t>(esp_unk, 0x298) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x2a0) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x2a4) = _p;
        field<uint32_t>(esp_unk, 0x2ac) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x2b0) = 0;
        field<uint32_t>(esp_unk, 0x2b4) = 0x1B0;
        field<uint32_t>(esp_unk, 0x2b8) = g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2)) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2)));
        field<uint32_t>(esp_unk, 0x2bc) = 0x90;
        field<uint32_t>(esp_unk, 0x2c0) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x2c4) = esp_unk + 0x7C8;
        field<uint32_t>(esp_unk, 0x2c8) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x2cc) = _p;
        field<uint32_t>(esp_unk, 0x2d0) = 0x90;
        field<uint32_t>(esp_unk, 0x2e4) = 0xA8;
        field<uint32_t>(esp_unk, 0x2f8) = 0xA8;
        field<uint32_t>(esp_unk, 0x2ec) = esp_unk + 0x9C8;
        field<uint32_t>(esp_unk, 0x30c) = 0xC0;
        field<uint32_t>(esp_unk, 0x320) = 0xC0;
        field<uint32_t>(esp_unk, 0x314) = esp_unk + 0xBC8;
        field<uint32_t>(esp_unk, 0x334) = 0xD8;
        field<uint32_t>(esp_unk, 0x348) = 0xD8;
        field<uint32_t>(esp_unk, 0x33c) = esp_unk + 0xDC8;
        field<uint32_t>(esp_unk, 0x35c) = 0xF0;
        field<uint32_t>(esp_unk, 0x370) = 0xF0;
        field<uint32_t>(esp_unk, 0x364) = esp_unk + 0xFC8;
        field<uint32_t>(esp_unk, 0x2e0) = g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2)) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2)));
        field<uint32_t>(esp_unk, 0x308) = g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2)) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2)));
        field<uint32_t>(esp_unk, 0x330) = g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2)) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2)));
        field<uint32_t>(esp_unk, 0x358) = g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2)) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2)));
        field<uint32_t>(esp_unk, 0x380) = g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2)) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2)));
        field<uint32_t>(esp_unk, 0x384) = 0x108;
        field<uint32_t>(esp_unk, 0x398) = 0x108;
        field<uint32_t>(esp_unk, 0x3a8) = g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2)) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2) + (g_00A5CAB4 + g_00A5CAB4 * 2 + (g_00A5CAB4 + g_00A5CAB4 * 2)));
        field<uint32_t>(esp_unk, 0x38c) = esp_unk + 0x11C8;
        field<uint32_t>(esp_unk, 0x2d4) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x2d8) = 0;
        field<uint32_t>(esp_unk, 0x2dc) = 0x1B1;
        field<uint32_t>(esp_unk, 0x2e8) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x2f0) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x2f4) = _p;
        field<uint32_t>(esp_unk, 0x2fc) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x300) = 0;
        field<uint32_t>(esp_unk, 0x304) = 0x1B2;
        field<uint32_t>(esp_unk, 0x310) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x318) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x31c) = _p;
        field<uint32_t>(esp_unk, 0x324) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x328) = 0;
        field<uint32_t>(esp_unk, 0x32c) = 0x1B3;
        field<uint32_t>(esp_unk, 0x338) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x340) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x344) = _p;
        field<uint32_t>(esp_unk, 0x34c) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x350) = 0;
        field<uint32_t>(esp_unk, 0x354) = 0x1B4;
        field<uint32_t>(esp_unk, 0x360) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x368) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x36c) = _p;
        field<uint32_t>(esp_unk, 0x374) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x378) = 0;
        field<uint32_t>(esp_unk, 0x37c) = 0x1B5;
        field<uint32_t>(esp_unk, 0x388) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x390) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x394) = _p;
        field<uint32_t>(esp_unk, 0x39c) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x3a0) = 0;
        field<uint32_t>(esp_unk, 0x3a4) = 0x1B6;
        field<uint32_t>(esp_unk, 0x3ac) = 0x120;
        field<uint32_t>(esp_unk, 0x3b0) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x3b4) = esp_unk + 0x13C8;
        field<uint32_t>(esp_unk, 0x3b8) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x3bc) = _p;
        field<uint32_t>(esp_unk, 0x3c0) = 0x120;
        field<uint32_t>(esp_unk, 0x3c4) = in_edi | 0xFFFFFFFF;
        if (g_00EAEC58 != 0) goto L_0080A5CB;
        L_0080A5CB:;
        field<uint32_t>(esp_unk, 0x1c) = 0x12;
        do {
            if (field<uint32_t>(esi_unk, 0xfffffff0) != 0) {
                if (field<uint32_t>(esi_unk, 0xfffffff4) < 0) goto L_0080A66B;
                if (field<uint8_t>(field<uint32_t>(field<uint32_t>(esp_unk, 0x18), 0xa0), 0x40) == 0) goto L_0080A66B;
                if (eax_unk < 0) goto L_0080A66B;
                t424 = field<uint32_t>(esp_unk, 0x18);
                field<uint32_t>(field<uint32_t>(esp_unk, 0x18), 0x4) = eax_unk;
                t426 = field<uint32_t>(t424, 0x94);
                gmem<uint32_t>(esp_after_call0 + -12 + 0x1C) = field<uint32_t>(t424, 0x94);
                gmem<uint32_t>(esp_after_call0 + -28 + 0x28) = gmem<uint32_t>(t426);
            }
            sub_004B9240(field<uint32_t>(esp_unk, 0x38));
            L_0080A66B:;
            --field<uint32_t>(esp_unk, 0x1c);
        } while (field<uint32_t>(esp_unk, 0x1c) - 1 != 0);
        goto L_0080B129;
    }
    if (field<uint32_t>(ecx_clobber, 0x14) == 1) {
        field<uint32_t>(esp_unk, 0xc) = 0xF423F;
        if (field<uint32_t>(ecx_unk, 0x30) <= 0xF423F) goto L_0080A69A;
        L_0080A69A:;
        field<uint32_t>(esp_unk, 0x40) = gmem<uint32_t>(edx_unk);
        field<uint32_t>(esp_unk, 0xc) = 0xF423F;
        if (field<uint32_t>(ecx_unk, 0x1c) <= 0xF423F) goto L_0080A6AF;
        L_0080A6AF:;
        field<uint32_t>(esp_unk, 0x48) = gmem<uint32_t>(edx_unk);
        field<uint32_t>(esp_unk, 0xc) = 0xF423F;
        if (field<uint32_t>(ecx_unk, 0x34) <= 0xF423F) goto L_0080A6C4;
        L_0080A6C4:;
        field<uint32_t>(esp_unk, 0x20) = gmem<uint32_t>(edx_unk);
        field<uint32_t>(esp_unk, 0xc) = 0xF423F;
        if (field<uint32_t>(ecx_unk, 0x38) <= 0xF423F) goto L_0080A6D9;
        L_0080A6D9:;
        field<uint32_t>(esp_unk, 0x1c) = gmem<uint32_t>(esi_unk);
        field<uint32_t>(esp_unk, 0xc) = 0xF423F;
        if (field<uint32_t>(ecx_unk, 0x3c) <= 0xF423F) goto L_0080A6EE;
        L_0080A6EE:;
        field<uint32_t>(esp_unk, 0x34) = gmem<uint32_t>(esi_unk);
        field<uint32_t>(esp_unk, 0xc) = 0xF423F;
        if (field<uint32_t>(ecx_unk, 0x40) <= 0xF423F) goto L_0080A703;
        L_0080A703:;
        field<uint32_t>(esp_unk, 0x14) = gmem<uint32_t>(esi_unk);
        field<uint32_t>(esp_unk, 0xc) = 0xF423F;
        if (field<uint32_t>(ecx_unk, 0x44) <= 0xF423F) goto L_0080A718;
        L_0080A718:;
        t437 = esi_unk + edx_unk + field<uint32_t>(esp_unk, 0x1c);
        field<uint32_t>(esp_unk, 0x3c) = gmem<uint32_t>(ecx_unk);
        t438 = t437 + field<uint32_t>(esp_unk, 0x20);
        field<uint32_t>(esp_unk, 0xc) = 1;
        field<uint32_t>(esp_unk, 0x10) = t438;
        if ((int32_t)t438 < 1) goto L_0080A741;
        L_0080A741:;
        _fp0 = field<uint32_t>(esp_unk, 0x20);
        _fp0 = _fp0 / gmem<uint32_t>(eax_unk);
        r439 = sub_008F1A20();
        gmem<uint32_t>(esp_after_call168 + 0x4C) = r439;
        gmem<uint32_t>(esp_after_call168 + 0xC) = 1;
        if ((int32_t)esi_unk < 1) goto L_0080A76F;
        L_0080A76F:;
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp0 = field<uint32_t>(esp_unk, 0x1c);
        _fp0 = _fp0 / gmem<uint32_t>(eax_unk);
        r440 = sub_008F1A20();
        gmem<uint32_t>(esp_after_call169 + 0x50) = r440;
        gmem<uint32_t>(esp_after_call169 + 0xC) = 1;
        if ((int32_t)esi_unk < 1) goto L_0080A795;
        L_0080A795:;
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp0 = field<uint32_t>(esp_unk, 0x34);
        _fp0 = _fp0 / gmem<uint32_t>(eax_unk);
        r441 = sub_008F1A20();
        gmem<uint32_t>(esp_after_call170 + 0x44) = r441;
        gmem<uint32_t>(esp_after_call170 + 0xC) = 1;
        if ((int32_t)esi_unk >= 1) {
            field<uint32_t>(esp_unk, 0x24) = esp_unk + 12;
        } else {
            field<uint32_t>(esp_unk, 0x24) = esp_unk + 0x10;
        }
        sub_008C6F7E(esp_after_call0 + -4 + 0x3CC, 0, 0x1200);
        wsprintfW(esp_after_call171 + -8 + 0x3D0, esp_after_call171 + -8 + 0x3D0, 0xA0E494, 2, 2);
        wsprintfW(esp_after_call172 + -4 + 0x5DC, 0xA0E518, gmem<uint32_t>(esp_after_call172 + 0x50));
        wsprintfW(gmem<uint32_t>(esp_after_call173 + 0x64), esp_after_call173 + -4 + 0x7CC, 0xA0E518, gmem<uint32_t>(esp_after_call173 + 0x64));
        t447 = gmem<uint32_t>(esp_after_call174 + 0x2C);
        gmem<uint32_t>(esp_after_call174 + -4 + 0x2C) = gmem<uint16_t>(esp_after_call174 + 0x34);
        wsprintfW(t447, esp_after_call174 + -12 + 0x9D4, 0xA0E528, t447, gmem<uint32_t>(esp_after_call174 + -4 + 0x50), gmem<uint16_t>(esp_after_call174 + 0x34));
        wsprintfW(gmem<uint32_t>(esp_after_call175 + 0x64), esp_after_call175 + -12 + 0xBD4, 0xA0E528, gmem<uint32_t>(esp_after_call175 + 0x30), gmem<uint32_t>(esp_after_call175 + 0x64), gmem<uint32_t>(esp_after_call175 + 0x3C));
        wsprintfW(esp_after_call176 + -12 + 0xDD4, esp_after_call176 + -12 + 0xDD4, 0xA0E528, gmem<uint32_t>(esp_after_call176 + 0x48), gmem<uint32_t>(esp_after_call176 + 0x58), gmem<uint32_t>(esp_after_call176 + 0x3C));
        _fp0 = gmem<uint32_t>(esp_after_call177 + 0x28);
        _fp0 = _fp0 / gmem<uint32_t>(gmem<uint32_t>(esp_after_call177 + 0x38));
        r451 = sub_008F1A20(gmem<uint32_t>(esp_after_call177 + 0x3C));
        wsprintfW(gmem<uint32_t>(esp_after_call178 + 0x18), esp_after_call178 + -8 + 0xFD4, 0xA0E528, gmem<uint32_t>(esp_after_call178 + 0x18), r451);
        wsprintfW(esp_after_call179 + -8 + 0x13D0, esp_after_call179 + -8 + 0x13D0, 0xA0E518, gmem<uint32_t>(esp_after_call179 + 0x50));
        gmem<uint32_t>(esp_after_call180 + 12 + 0x14) = 9;
        do {
            do {
            } while ((uint16_t)(ecx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != 0);
            sub_00807BF0();
            --gmem<uint32_t>(esp_after_call181 + 0x14);
        } while (eax_unk != esi_unk);
        field<uint32_t>(esp_unk, 0x134) = esp_unk + 0x5C8;
        field<uint32_t>(esp_unk, 0xc) = (g_00A5CAB4 << 5) - g_00A5CAB4;
        field<uint32_t>(esp_unk, 0x13c) = (g_00A5CAB4 << 5) - g_00A5CAB4;
        field<uint32_t>(esp_unk, 0x10c) = esp_unk + 0x3C8;
        field<uint32_t>(esp_unk, 0x15c) = esp_unk + 0x7C8;
        t455 = field<uint32_t>(esp_unk, 0xc);
        field<uint32_t>(esp_unk, 0x100) = _p;
        field<uint32_t>(esp_unk, 0x164) = t455;
        field<uint32_t>(esp_unk, 0x104) = 0x30;
        field<uint32_t>(esp_unk, 0x118) = 0x30;
        field<uint32_t>(esp_unk, 0x178) = (g_00A5CAB4 << 4) - g_00A5CAB4;
        field<uint32_t>(esp_unk, 0x198) = esp_unk + 0x9C8;
        field<uint32_t>(esp_unk, 0xf8) = 0;
        field<uint32_t>(esp_unk, 0xfc) = 0x1AE;
        field<uint32_t>(esp_unk, 0x108) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x110) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x114) = g_00A5CAB4 * 8 - g_00A5CAB4 + (g_00A5CAB4 * 8 - g_00A5CAB4) + (g_00A5CAB4 * 8 - g_00A5CAB4 + (g_00A5CAB4 * 8 - g_00A5CAB4));
        field<uint32_t>(esp_unk, 0x11c) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x120) = 0;
        field<uint32_t>(esp_unk, 0x124) = 0x1BE;
        field<uint32_t>(esp_unk, 0x128) = g_00A5CAB4 << 4;
        field<uint32_t>(esp_unk, 0x12c) = 0x78;
        field<uint32_t>(esp_unk, 0x130) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x138) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x140) = 0x78;
        field<uint32_t>(esp_unk, 0x144) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x148) = 0;
        field<uint32_t>(esp_unk, 0x14c) = 0x1BF;
        field<uint32_t>(esp_unk, 0x150) = g_00A5CAB4 << 4;
        field<uint32_t>(esp_unk, 0x154) = 0x90;
        field<uint32_t>(esp_unk, 0x158) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x160) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x168) = 0x90;
        field<uint32_t>(esp_unk, 0x16c) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x170) = 0;
        field<uint32_t>(esp_unk, 0x174) = 0x1C0;
        field<uint32_t>(esp_unk, 0x17c) = 0xC0;
        field<uint32_t>(esp_unk, 0x180) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x184) = 0;
        field<uint32_t>(esp_unk, 0x188) = 0x1C1;
        field<uint32_t>(esp_unk, 0x18c) = g_00A5CAB4 << 4;
        field<uint32_t>(esp_unk, 0x190) = 0xD8;
        field<uint32_t>(esp_unk, 0x194) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x19c) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x1a0) = g_00A5CAB4 * 8 - g_00A5CAB4 + (g_00A5CAB4 * 8 - g_00A5CAB4) + (g_00A5CAB4 * 8 - g_00A5CAB4 + (g_00A5CAB4 * 8 - g_00A5CAB4));
        field<uint32_t>(esp_unk, 0x1a4) = 0xD8;
        field<uint32_t>(esp_unk, 0x1a8) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x1ac) = 0;
        field<uint32_t>(esp_unk, 0x1b0) = 0x1C2;
        field<uint32_t>(esp_unk, 0x1b4) = g_00A5CAB4 << 4;
        field<uint32_t>(esp_unk, 0x1b8) = 0xF0;
        field<uint32_t>(esp_unk, 0x1bc) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x1c0) = esp_unk + 0xBC8;
        field<uint32_t>(esp_unk, 0x1c4) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x1c8) = g_00A5CAB4 * 8 - g_00A5CAB4 + (g_00A5CAB4 * 8 - g_00A5CAB4) + (g_00A5CAB4 * 8 - g_00A5CAB4 + (g_00A5CAB4 * 8 - g_00A5CAB4));
        field<uint32_t>(esp_unk, 0x1cc) = 0xF0;
        field<uint32_t>(esp_unk, 0x1d0) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x1d4) = 0;
        field<uint32_t>(esp_unk, 0x1d8) = 0x1C3;
        field<uint32_t>(esp_unk, 0x1dc) = g_00A5CAB4 << 4;
        field<uint32_t>(esp_unk, 0x204) = g_00A5CAB4 << 4;
        field<uint32_t>(esp_unk, 0x208) = 0x120;
        field<uint32_t>(esp_unk, 0x21c) = 0x120;
        field<uint32_t>(esp_unk, 0x22c) = (g_00A5CAB4 << 4) - g_00A5CAB4 + ((g_00A5CAB4 << 4) - g_00A5CAB4);
        field<uint32_t>(esp_unk, 0x238) = esp_unk + 0x3C8;
        field<uint32_t>(esp_unk, 0x1f0) = g_00A5CAB4 * 8 - g_00A5CAB4 + (g_00A5CAB4 * 8 - g_00A5CAB4) + (g_00A5CAB4 * 8 - g_00A5CAB4 + (g_00A5CAB4 * 8 - g_00A5CAB4));
        field<uint32_t>(esp_unk, 0x218) = g_00A5CAB4 * 8 - g_00A5CAB4 + (g_00A5CAB4 * 8 - g_00A5CAB4) + (g_00A5CAB4 * 8 - g_00A5CAB4 + (g_00A5CAB4 * 8 - g_00A5CAB4));
        field<uint32_t>(esp_unk, 0x240) = _p;
        field<uint32_t>(esp_unk, 0x230) = 0x30;
        field<uint32_t>(esp_unk, 0x244) = 0x30;
        field<uint32_t>(esp_unk, 0x260) = esp_unk + 0x5C8;
        field<uint32_t>(esp_unk, 0x1e8) = esp_unk + 0xDC8;
        field<uint32_t>(esp_unk, 0x210) = esp_unk + 0xFC8;
        field<uint32_t>(esp_unk, 0x258) = 0x78;
        field<uint32_t>(esp_unk, 0x26c) = 0x78;
        field<uint32_t>(esp_unk, 0x288) = esp_unk + 0x7C8;
        field<uint32_t>(esp_unk, 0x2a4) = _p;
        field<uint32_t>(esp_unk, 0x1e0) = 0x108;
        field<uint32_t>(esp_unk, 0x1e4) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x1ec) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x1f4) = 0x108;
        field<uint32_t>(esp_unk, 0x1f8) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x1fc) = 0;
        field<uint32_t>(esp_unk, 0x200) = 0x1C4;
        field<uint32_t>(esp_unk, 0x20c) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x214) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x220) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x224) = 0;
        field<uint32_t>(esp_unk, 0x228) = 0x1AE;
        field<uint32_t>(esp_unk, 0x234) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x23c) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x248) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x24c) = 0;
        field<uint32_t>(esp_unk, 0x250) = 0x1BE;
        field<uint32_t>(esp_unk, 0x254) = _p;
        field<uint32_t>(esp_unk, 0x25c) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x264) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x268) = _p;
        field<uint32_t>(esp_unk, 0x270) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x274) = 0;
        field<uint32_t>(esp_unk, 0x278) = 0x1BF;
        field<uint32_t>(esp_unk, 0x27c) = _p;
        field<uint32_t>(esp_unk, 0x280) = 0x90;
        field<uint32_t>(esp_unk, 0x284) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x28c) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x290) = _p;
        field<uint32_t>(esp_unk, 0x294) = 0x90;
        field<uint32_t>(esp_unk, 0x298) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x29c) = 0;
        field<uint32_t>(esp_unk, 0x2a0) = 0x1C0;
        field<uint32_t>(esp_unk, 0x2a8) = 0xC0;
        field<uint32_t>(esp_unk, 0x2ac) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x2b0) = 0;
        field<uint32_t>(esp_unk, 0x2b4) = 0x1C1;
        field<uint32_t>(esp_unk, 0x2b8) = _p;
        field<uint32_t>(esp_unk, 0x2bc) = 0xD8;
        field<uint32_t>(esp_unk, 0x2c0) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x2c4) = esp_unk + 0x9C8;
        field<uint32_t>(esp_unk, 0x2c8) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x2cc) = _p;
        field<uint32_t>(esp_unk, 0x2d0) = 0xD8;
        field<uint32_t>(esp_unk, 0x2e4) = 0xF0;
        field<uint32_t>(esp_unk, 0x2f8) = 0xF0;
        field<uint32_t>(esp_unk, 0x2ec) = esp_unk + 0xBC8;
        field<uint32_t>(esp_unk, 0x2e0) = _p;
        field<uint32_t>(esp_unk, 0x308) = _p;
        field<uint32_t>(esp_unk, 0x30c) = 0x108;
        field<uint32_t>(esp_unk, 0x320) = 0x108;
        field<uint32_t>(esp_unk, 0x330) = _p;
        field<uint32_t>(esp_unk, 0x314) = esp_unk + 0xDC8;
        field<uint32_t>(esp_unk, 0x2d4) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x2d8) = 0;
        field<uint32_t>(esp_unk, 0x2dc) = 0x1C2;
        field<uint32_t>(esp_unk, 0x2e8) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x2f0) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x2f4) = _p;
        field<uint32_t>(esp_unk, 0x2fc) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x300) = 0;
        field<uint32_t>(esp_unk, 0x304) = 0x1C3;
        field<uint32_t>(esp_unk, 0x310) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x318) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x31c) = _p;
        field<uint32_t>(esp_unk, 0x324) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x328) = 0;
        field<uint32_t>(esp_unk, 0x32c) = 0x1C4;
        field<uint32_t>(esp_unk, 0x334) = 0x120;
        field<uint32_t>(esp_unk, 0x338) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x33c) = esp_unk + 0xFC8;
        field<uint32_t>(esp_unk, 0x340) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x344) = _p;
        field<uint32_t>(esp_unk, 0x348) = 0x120;
        field<uint32_t>(esp_unk, 0x34c) = in_edi | 0xFFFFFFFF;
        if (g_00EAEC58 != 0) goto L_0080AE88;
        L_0080AE88:;
        field<uint32_t>(esp_unk, 0x14) = 15;
        do {
            if (field<uint32_t>(esi_unk, 0xfffffff0) != 0) {
                if (field<uint32_t>(esi_unk, 0xfffffff4) < 0) goto L_0080AF2D;
                if (field<uint8_t>(field<uint32_t>(field<uint32_t>(esp_unk, 0x18), 0xa0), 0x40) == 0) goto L_0080AF2D;
                if (eax_unk < 0) goto L_0080AF2D;
                t456 = field<uint32_t>(esp_unk, 0x18);
                field<uint32_t>(field<uint32_t>(esp_unk, 0x18), 0x4) = eax_unk;
                t458 = field<uint32_t>(t456, 0x94);
                gmem<uint32_t>(esp_after_call0 + -12 + 0x1C) = field<uint32_t>(t456, 0x94);
                gmem<uint32_t>(esp_after_call0 + -28 + 0x28) = gmem<uint32_t>(t458);
            }
            sub_004B9240();
            L_0080AF2D:;
            --field<uint32_t>(esp_unk, 0x14);
        } while (field<uint32_t>(esp_unk, 0x14) - 1 != 0);
        field<uint32_t>(esp_unk, 0x6c) = esp_unk + 0x13C8;
        field<uint32_t>(esp_unk, 0x5c) = 0x1C6;
        field<uint32_t>(esp_unk, 0xac) = 0x1C6;
        field<uint32_t>(esp_unk, 0x60) = g_00A5CAB4 << 4;
        field<uint32_t>(esp_unk, 0xb0) = _p;
        field<uint32_t>(esp_unk, 0x74) = (g_00A5CAB4 << 5) - g_00A5CAB4;
        field<uint32_t>(esp_unk, 0x58) = 0;
        field<uint32_t>(esp_unk, 0x64) = 0x138;
        field<uint32_t>(esp_unk, 0x68) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x70) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x78) = 0x138;
        field<uint32_t>(esp_unk, 0x7c) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x80) = 0;
        field<uint32_t>(esp_unk, 0x84) = 0;
        field<uint32_t>(esp_unk, 0x88) = 0;
        field<uint32_t>(esp_unk, 0x8c) = 0;
        field<uint32_t>(esp_unk, 0x90) = 0;
        field<uint32_t>(esp_unk, 0x94) = 0;
        field<uint32_t>(esp_unk, 0x98) = 0;
        field<uint32_t>(esp_unk, 0x9c) = 0;
        field<uint32_t>(esp_unk, 0xa0) = 0;
        field<uint32_t>(esp_unk, 0xa4) = 0;
        field<uint32_t>(esp_unk, 0xa8) = 0;
        field<uint32_t>(esp_unk, 0xb4) = 0x138;
        field<uint32_t>(esp_unk, 0xb8) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0xbc) = esp_unk + 0x13C8;
        field<uint32_t>(esp_unk, 0xc0) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0xc4) = _p;
        field<uint32_t>(esp_unk, 0xc8) = 0x138;
        field<uint32_t>(esp_unk, 0xcc) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0xd0) = 0;
        field<uint32_t>(esp_unk, 0xd4) = 0;
        field<uint32_t>(esp_unk, 0xd8) = 0;
        field<uint32_t>(esp_unk, 0xdc) = 0;
        field<uint32_t>(esp_unk, 0xe0) = 0;
        field<uint32_t>(esp_unk, 0xe4) = 0;
        field<uint32_t>(esp_unk, 0xe8) = 0;
        field<uint32_t>(esp_unk, 0xec) = 0;
        field<uint32_t>(esp_unk, 0xf0) = 0;
        field<uint32_t>(esp_unk, 0xf4) = 0;
        if (g_00EAEC58 != 0) goto L_0080B078;
        L_0080B078:;
        field<uint32_t>(esp_unk, 0x14) = 4;
        do {
            if (field<uint32_t>(esi_unk, 0xfffffff0) != 0) {
                if (field<uint32_t>(esi_unk, 0xfffffff4) < 0) goto L_0080B11C;
                if (field<uint8_t>(field<uint32_t>(field<uint32_t>(esp_unk, 0x18), 0xa0), 0x40) == 0) goto L_0080B11C;
                if (eax_unk < 0) goto L_0080B11C;
                t462 = field<uint32_t>(esp_unk, 0x18);
                field<uint32_t>(field<uint32_t>(esp_unk, 0x18), 0x4) = eax_unk;
                t464 = field<uint32_t>(t462, 0x94);
                gmem<uint32_t>(esp_after_call0 + -12 + 0x1C) = field<uint32_t>(t462, 0x94);
                gmem<uint32_t>(esp_after_call0 + -28 + 0x28) = gmem<uint32_t>(t464);
            }
            sub_004B9240(gmem<uint32_t>(esp_after_call0 + -32 + 0x38));
            L_0080B11C:;
            --field<uint32_t>(esp_unk, 0x14);
        } while (field<uint32_t>(esp_unk, 0x14) - 1 != 0);
    }
    sub_008083E0(field<uint32_t>(esp_unk, 0x38) + 0x24, field<uint32_t>(esp_unk, 0x38) + 0x24);
    if (field<uint32_t>(field<uint32_t>(esp_unk, 0x38), 0x14) == 0) {
        field<uint32_t>(esp_unk, 0x60) = _p;
        field<uint32_t>(esp_unk, 0x74) = _p;
        field<uint32_t>(esp_unk, 0x88) = _p;
        field<uint32_t>(esp_unk, 0x58) = 0;
        field<uint32_t>(esp_unk, 0x5c) = 0x1B7;
        field<uint32_t>(esp_unk, 0x64) = 0x168;
        field<uint32_t>(esp_unk, 0x68) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x6c) = 0;
        field<uint32_t>(esp_unk, 0x70) = 0x1B8;
        field<uint32_t>(esp_unk, 0x78) = 0x180;
        field<uint32_t>(esp_unk, 0x7c) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x80) = 0;
        field<uint32_t>(esp_unk, 0x84) = 0x1B9;
        field<uint32_t>(esp_unk, 0x8c) = 0x198;
        field<uint32_t>(esp_unk, 0x90) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x94) = 0;
        field<uint32_t>(esp_unk, 0x98) = 0x1B7;
        field<uint32_t>(esp_unk, 0x9c) = g_00A5CAB4 + g_00A5CAB4 * 4 + (g_00A5CAB4 + g_00A5CAB4 * 4) + (g_00A5CAB4 + g_00A5CAB4 * 4 + (g_00A5CAB4 + g_00A5CAB4 * 4));
        field<uint32_t>(esp_unk, 0xa0) = 0x168;
        field<uint32_t>(esp_unk, 0xa4) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0xa8) = 0;
        field<uint32_t>(esp_unk, 0xac) = 0x1B8;
        field<uint32_t>(esp_unk, 0xb0) = g_00A5CAB4 + g_00A5CAB4 * 4 + (g_00A5CAB4 + g_00A5CAB4 * 4) + (g_00A5CAB4 + g_00A5CAB4 * 4 + (g_00A5CAB4 + g_00A5CAB4 * 4));
        field<uint32_t>(esp_unk, 0xb4) = 0x180;
        field<uint32_t>(esp_unk, 0xb8) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0xbc) = 0;
        field<uint32_t>(esp_unk, 0xc0) = 0x1B9;
        field<uint32_t>(esp_unk, 0xc4) = g_00A5CAB4 + g_00A5CAB4 * 4 + (g_00A5CAB4 + g_00A5CAB4 * 4) + (g_00A5CAB4 + g_00A5CAB4 * 4 + (g_00A5CAB4 + g_00A5CAB4 * 4));
        field<uint32_t>(esp_unk, 0xc8) = 0x198;
        field<uint32_t>(esp_unk, 0xcc) = in_edi | 0xFFFFFFFF;
        if (g_00EAEC58 != 0) goto L_0080B246;
        L_0080B246:;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        if (!parity8((uint8_t)((g_00A5CAB4 + g_00A5CAB4 * 4 + (g_00A5CAB4 + g_00A5CAB4 * 4) + (g_00A5CAB4 + g_00A5CAB4 * 4 + (g_00A5CAB4 + g_00A5CAB4 * 4)) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) goto L_0080B25B;
        L_0080B25B:;
        gmem<uint32_t>(ecx_unk + (field<uint32_t>(esi_unk, 0x10) + field<uint32_t>(esi_unk, 0x10) * 4) * 4 + 0x10) = edx_unk;
        field<uint32_t>(esp_unk, 0x10) = ecx_unk + 0x10;
        field<uint32_t>(esp_unk, 0x24) = 3;
        goto L_0080B280;
        L_0080B280:;
        if (field<uint32_t>(field<uint32_t>(esp_unk, 0x10), 0xfffffff0) != 0) {
            if (field<uint32_t>(eax_unk, 0xfffffff4) < 0) goto L_0080B315;
            if (field<uint8_t>(field<uint32_t>(esi_unk, 0xa0), 0x40) == 0) goto L_0080B315;
            if (eax_unk < 0) goto L_0080B315;
            t472 = field<uint32_t>(esi_unk, 0x94);
            field<uint32_t>(esi_unk, 0x4) = eax_unk;
            gmem<uint32_t>(esp_after_call0 + -4 + 0x18) = gmem<uint32_t>(t472);
        }
        sub_004B9240(esi_unk);
        L_0080B315:;
        field<uint32_t>(esp_unk, 0x10) += 0x14;
        --field<uint32_t>(esp_unk, 0x24);
        if (field<uint32_t>(esp_unk, 0x24) != 1) goto L_0080B280;
        goto L_0080B50C;
    }
    if (field<uint32_t>(field<uint32_t>(esp_unk, 0x38), 0x14) == 1) {
        field<uint32_t>(esp_unk, 0x60) = _p;
        field<uint32_t>(esp_unk, 0x74) = _p;
        field<uint32_t>(esp_unk, 0x88) = _p;
        field<uint32_t>(esp_unk, 0x58) = 0;
        field<uint32_t>(esp_unk, 0x5c) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x64) = 0x168;
        field<uint32_t>(esp_unk, 0x68) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x6c) = 0;
        field<uint32_t>(esp_unk, 0x70) = 0x1B8;
        field<uint32_t>(esp_unk, 0x78) = 0x180;
        field<uint32_t>(esp_unk, 0x7c) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x80) = 0;
        field<uint32_t>(esp_unk, 0x84) = 0x1B9;
        field<uint32_t>(esp_unk, 0x8c) = 0x198;
        field<uint32_t>(esp_unk, 0x90) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x94) = 0;
        field<uint32_t>(esp_unk, 0x98) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0x9c) = g_00A5CAB4 + g_00A5CAB4 * 4 + (g_00A5CAB4 + g_00A5CAB4 * 4) + (g_00A5CAB4 + g_00A5CAB4 * 4 + (g_00A5CAB4 + g_00A5CAB4 * 4));
        field<uint32_t>(esp_unk, 0xa0) = 0x168;
        field<uint32_t>(esp_unk, 0xa4) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0xa8) = 0;
        field<uint32_t>(esp_unk, 0xac) = 0x1B8;
        field<uint32_t>(esp_unk, 0xb0) = g_00A5CAB4 + g_00A5CAB4 * 4 + (g_00A5CAB4 + g_00A5CAB4 * 4) + (g_00A5CAB4 + g_00A5CAB4 * 4 + (g_00A5CAB4 + g_00A5CAB4 * 4));
        field<uint32_t>(esp_unk, 0xb4) = 0x180;
        field<uint32_t>(esp_unk, 0xb8) = in_edi | 0xFFFFFFFF;
        field<uint32_t>(esp_unk, 0xbc) = 0;
        field<uint32_t>(esp_unk, 0xc0) = 0x1B9;
        field<uint32_t>(esp_unk, 0xc4) = g_00A5CAB4 + g_00A5CAB4 * 4 + (g_00A5CAB4 + g_00A5CAB4 * 4) + (g_00A5CAB4 + g_00A5CAB4 * 4 + (g_00A5CAB4 + g_00A5CAB4 * 4));
        field<uint32_t>(esp_unk, 0xc8) = 0x198;
        field<uint32_t>(esp_unk, 0xcc) = in_edi | 0xFFFFFFFF;
        if (g_00EAEC58 != 0) goto L_0080B42D;
        L_0080B42D:;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        if (!parity8((uint8_t)((g_00A5CAB4 + g_00A5CAB4 * 4 + (g_00A5CAB4 + g_00A5CAB4 * 4) + (g_00A5CAB4 + g_00A5CAB4 * 4 + (g_00A5CAB4 + g_00A5CAB4 * 4)) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) goto L_0080B442;
        L_0080B442:;
        gmem<uint32_t>(ecx_unk + (field<uint32_t>(esi_unk, 0x10) + field<uint32_t>(esi_unk, 0x10) * 4) * 4 + 0x10) = edx_unk;
        field<uint32_t>(esp_unk, 0x10) = ecx_unk + 0x10;
        field<uint32_t>(esp_unk, 0x24) = 3;
        do {
            if (field<uint32_t>(field<uint32_t>(esp_unk, 0x10), 0xfffffff0) != 0) {
                if (field<uint32_t>(eax_unk, 0xfffffff4) < 0) goto L_0080B4F5;
                if (field<uint8_t>(field<uint32_t>(esi_unk, 0xa0), 0x40) == 0) goto L_0080B4F5;
                if (eax_unk < 0) goto L_0080B4F5;
                t478 = field<uint32_t>(esi_unk, 0x94);
                field<uint32_t>(esi_unk, 0x4) = eax_unk;
                gmem<uint32_t>(esp_after_call0 + -4 + 0x18) = gmem<uint32_t>(t478);
            }
            sub_004B9240(esi_unk);
            L_0080B4F5:;
            field<uint32_t>(esp_unk, 0x10) += 0x14;
            --field<uint32_t>(esp_unk, 0x24);
        } while (field<uint32_t>(esp_unk, 0x24) != 1);
        goto L_0080B50C;
    }
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    L_0080B50C:;
    field<uint32_t>(esp_unk, 0x10) = 0x1A;
    if (g_00EAEC58 == 0) goto L_0080B699;
    field<uint32_t>(esp_unk, 0x10) = 15;
    if (g_00EAEC58 == 3) {
        if (field<uint8_t>(field<uint32_t>(esi_unk, 0xa0), 0x40) != 0) {
            t481 = field<uint32_t>(esi_unk, 0x94);
            field<uint32_t>(esi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t481) + 0x530), esi_unk, gmem<uint32_t>(gmem<uint32_t>(t481) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t481) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t481) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t481) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t481), 0x190 - (gmem<uint32_t>(esp_after_call0 + -20 + 0x24) + gmem<uint32_t>(esp_after_call0 + -20 + 0x24) * 2), 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t481) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t481) + 0x510), in_edi | 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(esi_unk, 0xa0), 0x40) == 0) goto L_0080B749;
        field<uint32_t>(esi_unk, 0x4) = 0x21;
        L_0080B5D2:;
    } else {
        if (field<uint8_t>(field<uint32_t>(esi_unk, 0xa0), 0x40) != 0) {
            t486 = field<uint32_t>(esi_unk, 0x94);
            field<uint32_t>(esi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t486) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t486) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t486) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t486) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t486), esi_unk, gmem<uint32_t>(gmem<uint32_t>(t486) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t486) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t486) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t486) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t486), 0x50 - gmem<uint32_t>(esp_after_call0 + -20 + 0x24) + (0x50 - gmem<uint32_t>(esp_after_call0 + -20 + 0x24)) * 4, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t486) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t486) + 0x510), in_edi | 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(esi_unk, 0xa0), 0x40) == 0) goto L_0080B749;
        field<uint32_t>(esi_unk, 0x4) = 0x21;
        goto L_0080B5D2;
        L_0080B699:;
        if (field<uint8_t>(field<uint32_t>(esi_unk, 0xa0), 0x40) != 0) {
            t491 = field<uint32_t>(esi_unk, 0x94);
            field<uint32_t>(esi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t491) + 0x530), esi_unk, gmem<uint32_t>(gmem<uint32_t>(t491) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t491) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t491) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t491) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t491), 0x190, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t491) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t491) + 0x510), in_edi | 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(esi_unk, 0xa0), 0x40) == 0) goto L_0080B749;
        field<uint32_t>(esi_unk, 0x4) = 0x21;
    }
    sub_004B9240(esi_unk);
    L_0080B749:;
    _fp0 = field<uint32_t>(field<uint32_t>(esp_unk, 0x38), 0x18);
    _fp0 = _fp0 + field<uint32_t>(field<uint32_t>(esp_unk, 0x38), 0x20);
    t497 = field<uint32_t>(esp_unk, 0x38);
    field<uint32_t>(esp_unk, 0xc) = _fp0;
    _fp1 = field<uint32_t>(esp_unk, 0xc);
    field<uint32_t>(t497, 0x18) = _fp1;
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(esi_unk, 0x18) = _fp1;
        _fp2 = field<uint32_t>(esi_unk, 0x1c);
    } else {
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        if (parity8((uint8_t)(((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) goto L_0080B791;
        field<uint32_t>(esi_unk, 0x18) = _fp0;
        _fp1 = field<uint32_t>(esi_unk, 0x1c);
    }
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    field<uint32_t>(esi_unk, 0x20) = _fp0;
    L_0080B791:;
    t499 = field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80);
    t500 = (field<uint32_t>(g_00EC29F4, 0x10) & 0xFFFFFF00 | (uint8_t)field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) & 0xFFFFFF00 | (uint8_t)(field<uint32_t>(g_00EC29F4, 0x10) & 0xFFFFFF00 | (uint8_t)field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) >> 5 & 0xFF;
    field<uint8_t>(esp_unk, 0x18) = (uint8_t)(eax_unk & 0xFFFFFF00 | field<uint32_t>(esi_unk, 0x14) == 0 & 0xFF);
    t501 = field<uint32_t>(esi_unk, 0x8);
    field<uint16_t>(esp_unk, 0x19) = 0x101;
    field<uint32_t>(esp_unk, 0xc) = t499;
    field<uint8_t>(esp_unk, 0x2f) = (uint8_t)(t500 & 0xFFFFFF00 | (uint8_t)t500 & 1 & 0xFF);
    if ((int32_t)t501 > 0x14) {
        if (_n % _d == 0) goto L_0080B7E1;
    }
    if ((uint8_t)edx_unk == 0) goto L_0080B800;
    L_0080B7E1:;
    do {
        field<uint32_t>(esi_unk, 0x10) += in_edi | 0xFFFFFFFF;
        if (__sf__) {
            field<uint32_t>(esi_unk, 0x10) = 2;
        }
        if (gmem<uint8_t>(esp_unk + field<uint32_t>(esi_unk, 0x10) * 1 + 0x18) == 1) goto L_0080B842;
    } while ((int32_t)(eax_unk + 1) < 3);
    goto L_0080B84D;
    L_0080B800:;
    if ((int32_t)field<uint32_t>(esi_unk, 0xc) > 0x14) {
        if (_n % _d == 0) goto L_0080B81E;
    }
    if ((uint8_t)((ecx_unk & 0xFFFFFF00 | (uint8_t)ecx_unk >> 6 & 0xFF) & 0xFFFFFF00 | (uint8_t)(ecx_unk & 0xFFFFFF00 | (uint8_t)ecx_unk >> 6 & 0xFF) & 1 & 0xFF) == 0) goto L_0080B84D;
    L_0080B81E:;
    L_0080B825:;
    ++field<uint32_t>(esi_unk, 0x10);
    if (field<uint32_t>(esi_unk, 0x10) > 2) {
        field<uint32_t>(esi_unk, 0x10) = 0;
    }
    if (gmem<uint8_t>(esp_unk + field<uint32_t>(esi_unk, 0x10) * 1 + 0x18) != 1) {
        if ((int32_t)(eax_unk + 1) < 3) goto L_0080B825;
        goto L_0080B84D;
    }
    field<uint32_t>(esi_unk, 0x18) = _fp0;
    _fp1 = field<uint32_t>(esi_unk, 0x1c);
    field<uint32_t>(esi_unk, 0x20) = _fp1;
    L_0080B84D:;
    if ((field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0x10) == 0) goto L_0080BA57;
    if ((field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0x10) != 0) {
        if (eax_unk != 1) {
            if (eax_unk - 1 != 0) goto L_0080BA57;
            if (g_00EAD0C8 == 0) goto L_0080BA57;
            if (field<uint32_t>(g_00EAD0C8, 0x38) == 0) goto L_0080BA57;
            L_0080B891:;
            if (esi_unk != field<uint32_t>(eax_unk, 0x4)) {
                if (field<uint32_t>(eax_unk, 0x10) != 0) goto L_0080B891;
    return sub_008C68A1(gmem<uint32_t>(esp_after_call0 + 12 + 0x15C0) ^ esp_after_call0 + 12);
            }
            eax_unk = 3;
    return sub_008C68A1(gmem<uint32_t>(esp_after_call0 + 12 + 0x15C0) ^ esp_after_call0 + 12);
        }
        if ((int32_t)(field<uint32_t>(esi_unk, 0x14) + 1 & 0x80000001) >= 0) goto L_0080B8DD;
        L_0080B8DD:;
        field<uint32_t>(esi_unk, 0x14) = eax_unk;
    return sub_008C68A1(gmem<uint32_t>(esp_after_call0 + 12 + 0x15C0) ^ esp_after_call0 + 12);
    }
    t508 = field<uint32_t>(g_00EC29F4, 0x10);
    ++g_00EAF02C;
    r509 = malloc(t508, 0x34);
    if (r509 == 0) {
        ChangeDisplaySettingsW(0, 0);
        sprintf(g_00EAF02C, 0xEAB8A0, 0xA10178, 0x34, g_00EAF02C);
        MessageBoxA(0, 0xEAB8A0, 0xA10168, 0x51000);
    return sub_008C68A1(gmem<uint32_t>(esp_after_call197 + 12 + 0x15C0) ^ esp_after_call197 + 12);
    }
    ++g_00EAF02C;
    esi_unk = 0xA0E14C;
    r514 = malloc(0x24);
    if (r514 != 0) {
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        ChangeDisplaySettingsW(0, 0);
        sprintf(0xEAB8A0, 0xA10178, 0x24, g_00EAF02C);
        MessageBoxA(0, 0xEAB8A0, 0xA10168, 0x51000);
        L_0080B9C2:;
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(esi_unk, 0x4) = eax_unk;
        field<uint32_t>(esi_unk, 0x8) = 0;
        field<uint32_t>(esi_unk, 0xc) = 0;
        esi_unk = 0xA0E54C;
        field<uint32_t>(esi_unk, 0x1c) = _fp0;
        field<uint32_t>(esi_unk, 0x20) = _fp1;
        field<uint32_t>(esi_unk, 0x24) = _fp1;
        if (g_00EAEC58 == 0) goto L_0080BA28;
        g_00A5CAC0 = 15;
        g_00A5CAC4 = 0x1A;
        field<uint32_t>(esi_unk, 0x28) = 0xFF;
        field<uint32_t>(esi_unk, 0x2c) = 0x208;
    } else {
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(eax_unk, 0x18) = _fp0;
        field<uint32_t>(eax_unk, 0x1c) = _fp1;
        field<uint32_t>(eax_unk, 0x20) = _fp1;
        eax_unk = 0;
        field<uint32_t>(eax_unk, 0x4) = 0;
        field<uint32_t>(eax_unk, 0x8) = 0;
        field<uint32_t>(eax_unk, 0xc) = 0;
        field<uint32_t>(eax_unk, 0x10) = 0;
        field<uint8_t>(eax_unk, 0x14) = 1;
        goto L_0080B9C2;
        L_0080BA28:;
        field<uint32_t>(esi_unk, 0x28) = g_00A5CAC0 * 8 - g_00A5CAC0;
        field<uint32_t>(esi_unk, 0x2c) = _p;
    }
    field<uint32_t>(esi_unk, 0x30) = 0xFF;
    if (g_00EAD0C8 != 0) {
        sub_00806B50(0xFF, esi_unk);
    }
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x15cc) ^ esp_after_call0 + 12);
    L_0080B129:;
    L_0080B842:;
    L_0080BA57:;
}
// 0x0080BA70 - clTestModeMenuBookkeeping__vslot3_00A0FE9C
// @lift 0080BA70
// @branches 0
// @indirect 0
// @calls 005FD3A0
uint32_t clTestModeMenuBookkeeping__vslot3_00A0FE9C()
{
    return sub_005FD3A0(field<uint32_t>(g_00EC2A08, 0x190) + 0x38, field<uint32_t>(g_00EC2A08, 0x190) + 0x38);
}
// 0x0082DAC0 - clTestModeMenuBookkeeping__vtable_init_0082DAC0
// @lift 0082DAC0
// @branches 2
// @indirect 0
// @calls 00830CA0, 008071F0, 00808390, 00806B50
uint32_t sub_0082DAC0(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r13;
    uint32_t esi_unk = guest_undefined();
    double _fp0 = guest_undefined();
    double _fp1 = guest_undefined();
    r13 = sub_00830CA0(0x30, in_esi);
    if (r13 != 0) {
        sub_008071F0(guest_undefined(), in_edi);
        esi_unk = 0xA0FE9C;
        field<uint32_t>(esi_unk, 0x18) = _fp0;
        field<uint32_t>(esi_unk, 0x1c) = _fp1;
        field<uint32_t>(esi_unk, 0x20) = _fp1;
        sub_00808390();
        if (g_00EAD0C8 != 0) {
            sub_00806B50(esi_unk);
        }
    }
    return 0;
}
    }
}
#include "mkdx/ui/clTestModeMenuTask.h"
