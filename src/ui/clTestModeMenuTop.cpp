// ---------------------------------------------------------------------------
// clTestModeMenuTop.cpp - reconstructed runtime sources, group "clTestModeMenuTop" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTestModeMenuTop.h"
namespace mkdx {
    namespace ui {
// 0x00807150 - clTestModeMenuTop__helper_00807150
// @lift 00807150
// @this ecx
// @branches 5
// @indirect 0
// @calls 00830CA0
uint32_t sub_00807150(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t r16;
    uint32_t r13 = guest_undefined();
    uint32_t r17;
    uint32_t r14 = guest_undefined();
    uint32_t phi1;
    uint32_t __zf__ = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)a4;
    if (gmem<uint32_t>(in_edi) == 0) {
        if (gmem<uint32_t>(gmem<uint32_t>(in_edi) + 0x14) != 0) {
            do {
            } while (field<uint32_t>(field<uint32_t>(esi_unk, 0x14), 0x14) != 0);
        }
        r16 = sub_00830CA0(0x18);
        field<uint32_t>(esi_unk, 0x14) = r16;
        phi1 = r13;
    } else {
        r17 = sub_00830CA0(0x18);
        in_edi = r17;
        phi1 = r14;
    }
    field<uint32_t>(phi1, 0x8) = 0;
    field<uint32_t>(phi1, 0x14) = 0;
    field<uint32_t>(phi1, 0xc) = a1;
    phi1 = a0;
    field<uint32_t>(phi1, 0x10) = a2;
    if (__zf__) goto L_008071B4;
    if (a0 - 4 != 2) {
        field<uint32_t>(eax_unk, 0x4) = 0xFFFFFFFF;
    return 0;
    }
    field<uint32_t>(eax_unk, 0x4) = field<uint32_t>(in_edi, 0x10);
    ++field<uint32_t>(in_edi, 0x10);
    return 0;
    L_008071B4:;
}
// 0x00807300 - helper_clTestModeMenuTop_00807300
// @lift 00807300
// @this ecx
// @branches 4
// @indirect 0
// @calls 00807150, 00830CA0
uint32_t helper_clTestModeMenuTop_00807300(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t r25;
    uint32_t r19 = guest_undefined();
    uint32_t r27;
    uint32_t r21 = guest_undefined();
    uint32_t phi1;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    if (in_eax != 0) {
    return sub_00807150(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), 4, a0, in_eax);
    }
    if (field<uint32_t>(self, 0x4) == 0) {
        if (field<uint32_t>(field<uint32_t>(self, 0x4), 0x14) != 0) {
            do {
            } while (field<uint32_t>(field<uint32_t>(esi_unk, 0x14), 0x14) != 0);
        }
        r25 = sub_00830CA0(self, 0x18);
        field<uint32_t>(esi_unk, 0x14) = r25;
        phi1 = r19;
    } else {
        r27 = sub_00830CA0(self, 0x18);
        field<uint32_t>(self, 0x4) = r27;
        phi1 = r21;
    }
    phi1 = 5;
    field<uint32_t>(phi1, 0x8) = 0;
    field<uint32_t>(phi1, 0xc) = a0;
    field<uint32_t>(phi1, 0x10) = 0;
    field<uint32_t>(phi1, 0x14) = 0;
    field<uint32_t>(phi1, 0x4) = 0xFFFFFFFF;
    return phi1;
}
// 0x0082DC30 - clTestModeMenuTop__dtor_delete_00A0DF68
// @lift 0082DC30
// @this ecx
// @branches 32
// @indirect 0
// @calls 008038F0, 008F0EE0, 008ECDF0, 00807100, 00807300, 005FD3A0
uint32_t clTestModeMenuTop__dtor_delete_00A0DF68(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t edi_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t _ct;
    uint32_t r145;
    uint32_t r146;
    uint32_t ebp_unk = guest_undefined();
    uint32_t t153;
    uint32_t r154;
    uint32_t eax_unk = guest_undefined();
    uint32_t r158;
    uint32_t ecx_clobber = guest_undefined();
    uint32_t r178;
    uint32_t _p = guest_undefined();
    uint32_t t184;
    uint32_t r189;
    uint32_t g_exceptionList;
    double _fp0 = guest_undefined();
    double _fp1 = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    g_exceptionList = frame - 12;
    if ((uint8_t)(g_00EC29C8 & 0xFFFFFF00 | field<uint8_t>(g_00EC29C8, 0x35) & 0xFF) == 0) goto L_0082DC96;
    if (g_00EC2A04 != 0) {
        if (gmem<uint8_t>(gmem<uint32_t>(g_00EC2A04) + 0xCDC) != 0) goto L_0082DC96;
    }
    if (g_00EC29FC == 0) goto L_0082DC96;
    if ((uint8_t)(g_00EC2A04 & 0xFFFFFF00 | g_00EC2A10 != 0 & 0xFF) != 0) {
        sub_008038F0();
    }
    if (g_00EC2A18 != 0) {
        gmem<uint8_t>(gmem<uint32_t>(g_00EC2A18) + 0x395) = 0;
    }
    do {
        if (g_00EC2A34 == 0) goto L_0082DD1B;
        if (gmem<uint32_t>(edi_unk + g_00EC2A34 * 1 + 0x684) != 0x876500) goto L_0082DD1B;
        if (g_00EAF507 == 0) goto L_0082DD1B;
        if (field<uint32_t>(esi_unk, 0x680) != g_00EAFA0C) goto L_0082DD1B;
        if (field<uint8_t>(esi_unk, 0x688) != 0) goto L_0082DD1B;
        if (field<uint32_t>(esi_unk, 0x67c) == 0) goto L_0082DD1B;
        _ct = field<uint32_t>(field<uint32_t>(esi_unk, 0x67c), 0x8);
        r145 = invoke(_ct);
        if ((uint8_t)r145 != 0) goto L_0082DD1B;
        _ct = field<uint32_t>(field<uint32_t>(esi_unk, 0x67c), 0x2c);
        r146 = invoke(_ct);
        if ((uint8_t)r146 != 0) {
            sub_008F0EE0(0);
        }
    } while (edi_unk + 0x14 < 0x64);
    if (g_00EC2A34 == 0) goto L_0082DD68;
    if (g_00EAF506 != 0) goto L_0082DD68;
    if (g_00EAF505 != 0) {
        field<uint32_t>(ebp_unk, 0xffffffdc) = 0x666F796B;
        field<uint32_t>(ebp_unk, 0xffffffe0) = 4;
        field<uint32_t>(ebp_unk, 0xffffffe4) = g_00EAFABC;
        field<uint32_t>(ebp_unk, 0xffffffec) = 0;
        sub_008ECDF0(0x14);
    }
    sub_00807100(field<uint32_t>(self, 0x4), field<uint32_t>(self, 0x4));
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x4) = 3;
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x8) = 2;
    t153 = field<uint32_t>(self, 0x4);
    field<uint32_t>(ebp_unk, 0xfffffff0) = field<uint32_t>(self, 0x4);
    if (t153 == 0) {
        if (field<uint32_t>(edi_unk, 0x14) != 0) {
            do {
            } while (field<uint32_t>(field<uint32_t>(edi_unk, 0x14), 0x14) != 0);
        }
        ++g_00EAF02C;
        r154 = malloc(0x18);
        if (r154 == 0) {
            ChangeDisplaySettingsW(eax_unk, eax_unk);
            sprintf(g_00EAF02C, 0xEAB8A0, 0xA10178, 0x18, g_00EAF02C);
            MessageBoxA(esi_unk, 0xEAB8A0, 0xA10168, 0x51000);
        }
        field<uint32_t>(edi_unk, 0x14) = esi_unk;
    } else {
        ++g_00EAF02C;
        r158 = malloc(0x18);
        if (r158 == 0) {
            ChangeDisplaySettingsW(eax_unk, eax_unk);
            sprintf(0xEAB8A0, 0xA10178, 0x18, g_00EAF02C);
            MessageBoxA(esi_unk, 0xEAB8A0, 0xA10168, 0x51000);
        }
        field<uint32_t>(ebp_unk, 0xfffffff0) = esi_unk;
    }
    field<uint32_t>(esi_unk, 0xc) = ecx_clobber | 0xFFFFFFFF;
    field<uint32_t>(esi_unk, 0x4) = ecx_clobber | 0xFFFFFFFF;
    esi_unk = 3;
    field<uint32_t>(esi_unk, 0x8) = 0;
    field<uint32_t>(esi_unk, 0x10) = 0;
    field<uint32_t>(esi_unk, 0x14) = 0;
    sub_00807300(self, 0x23);
    sub_00807300(self, 0x24);
    sub_00807300(self, 0x25);
    sub_00807300(self, 0x26);
    sub_00807300(self, 0x27);
    sub_00807300(self, 0x28);
    sub_00807300(self, 0x29);
    sub_00807300(self, 0x2A);
    sub_00807300(self, 0x2B);
    sub_00807300(self, 0x2C);
    sub_00807300(self, 0x3F);
    sub_00807300(self, 0x40);
    sub_00807300(self, 0x41);
    sub_00807300(self, 0x2D);
    field<uint8_t>(g_00EC2A08, 0x198) = 1;
    if (g_00EAEEB4 == 0) goto L_0082DF5A;
    if (field<uint32_t>(g_00EAEEB4, 0x20) == 2) {
        if (field<uint32_t>(g_00EAEEB4, 0x24) == 2) goto L_0082DF61;
    }
    field<uint32_t>(eax_unk, 0x48) = 14;
    L_0082DF61:;
    ++g_00EAF02C;
    field<uint32_t>(g_00EC2A08, 0x154) = _fp0;
    field<uint32_t>(g_00EC2A08, 0x158) = _fp1;
    field<uint16_t>(g_00EC2A08, 0x164) = 0;
    field<uint8_t>(g_00EC2A08, 0x138) = 0x2D;
    field<uint8_t>(g_00EC2A08, 0x13a) = 0x19;
    field<uint16_t>(g_00EC2A08, 0x136) = 0;
    field<uint16_t>(g_00EC2A08, 0x13c) = 0;
    field<uint32_t>(g_00EC2A08, 0x140) = 0;
    field<uint32_t>(g_00EC2A08, 0x144) = 0;
    field<uint8_t>(g_00EC2A08, 0x148) = 0;
    field<uint32_t>(g_00EC2A08, 0x14c) = 0;
    r178 = malloc(0, 12);
    if (r178 == 0) {
        ChangeDisplaySettingsW(0, 0, 0);
        sprintf(0xEAB8A0, 0xA10178, 12, g_00EAF02C);
        MessageBoxA(0, 0xEAB8A0, 0xA10168, 0x51000);
    }
    field<uint32_t>(ebp_unk, 0xfffffff0) = edi_unk;
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0;
    if (edi_unk != 0) {
        if (g_00EAEC58 != 0) {
            g_00A5CAC0 = 15;
            g_00A5CAC4 = 0x1A;
            edi_unk = 0xFF;
            field<uint32_t>(edi_unk, 0x4) = 0x208;
            field<uint32_t>(edi_unk, 0x8) = 0xFF;
            goto L_0082E070;
        }
        edi_unk = g_00A5CAC0 * 8 - g_00A5CAC0;
        field<uint32_t>(edi_unk, 0x4) = _p;
        field<uint32_t>(edi_unk, 0x8) = 0xFF;
        goto L_0082E070;
    }
    L_0082E070:;
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    field<uint32_t>(self, 0x10) = edi_unk;
    if (field<uint32_t>(g_00EC3738, 0xfc) < 2) {
        field<uint32_t>(g_00EC3738, 0xf0) = 10;
    }
    if (g_00EAF4BC == 0) goto L_0082E0C3;
    if (field<uint8_t>(g_00EAF4BC, 0x18) != 0) {
        field<uint16_t>(g_00EAF4BC, 0x18) = 0x101;
        field<uint32_t>(g_00EAF4BC, 0x10) = _fp0;
        field<uint8_t>(g_00EAF4BC, 0x1a) = 0;
        field<uint32_t>(g_00EAF4BC, 0x14) = _fp1;
    }
    field<uint8_t>(self, 0x14) = 0;
    gmem<uint8_t>(gmem<uint32_t>(g_00AAAC3C) + 0x58) = 0;
    t184 = field<uint32_t>(g_00EC2A08, 0x190);
    field<uint32_t>(field<uint32_t>(g_00EC2A08, 0x4), 0x20) = 0;
    field<uint32_t>(field<uint32_t>(g_00EC2A08, 0x4), 0x1c) = 0;
    field<uint32_t>(field<uint32_t>(g_00EC2A08, 0x4), 0x24) = 0;
    field<uint32_t>(field<uint32_t>(g_00EC2A08, 0x4), 0x2c) = 0;
    _ct = gmem<uint32_t>(gmem<uint32_t>(g_00EC2A08) + 0x14);
    invoke(_ct);
    r189 = sub_005FD3A0(t184 + 0x38);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r189;
    L_0082DC96:;
    L_0082DD1B:;
    L_0082DD68:;
    L_0082DF5A:;
    L_0082E0C3:;
}
// 0x0082E120 - clTestModeMenuTop__vslot2_00A0DF68
// @lift 0082E120
// @this ecx
// @branches 45
// @indirect 0
// @calls 004B9240, 00808340, 008C6F7E, 00421770, 008499E0, 004B9C60, 004B91C0, 00807BF0, 004B9110, 008083E0, 008C68A1
uint32_t clTestModeMenuTop__vslot2_00A0DF68(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_after_call189 = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t t322;
    uint32_t edi_unk = guest_undefined();
    uint32_t fpu_sw = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t phi1;
    uint32_t t327;
    uint32_t ebx_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t esp_after_call192 = guest_undefined();
    uint32_t esp_after_call193 = guest_undefined();
    uint32_t esp_after_call194 = guest_undefined();
    uint32_t t332;
    uint32_t t334;
    uint32_t t335;
    uint32_t esp_after_call195 = guest_undefined();
    uint32_t r337;
    uint32_t t340;
    uint32_t esp_after_call199 = guest_undefined();
    uint32_t t342;
    uint32_t eax_unk = guest_undefined();
    uint32_t esp_after_call201 = guest_undefined();
    uint32_t esp_after_call203 = guest_undefined();
    uint32_t esp_after_call205 = guest_undefined();
    uint32_t esp_after_call207 = guest_undefined();
    uint32_t esp_after_call209 = guest_undefined();
    uint32_t t355;
    uint32_t esp_after_call213 = guest_undefined();
    uint32_t t359;
    uint32_t _p = guest_undefined();
    uint32_t t362;
    uint32_t t365;
    uint32_t t368;
    uint32_t esp_after_call222 = guest_undefined();
    uint32_t t372;
    uint32_t t375;
    uint32_t esp_after_call227 = guest_undefined();
    uint32_t t379;
    uint32_t t381;
    uint32_t esp_after_call231 = guest_undefined();
    uint32_t t385;
    uint32_t esp_after_call236 = guest_undefined();
    uint32_t t391;
    uint32_t t394;
    uint32_t t397;
    uint32_t esp_after_call243 = guest_undefined();
    uint32_t t402;
    uint32_t t405;
    uint32_t t408;
    uint32_t t415;
    double _fp0 = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x354 + 0x350) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x354;
    gmem<uint32_t>(esp_after_call189 + -8 + 0xC) = g_00EAF4A4;
    gmem<uint32_t>(esp_after_call189 + -12 + 0x30) = self;
    if (g_00EAD0C8 == 0) goto L_0082F124;
    t322 = field<uint32_t>(g_00EAD0C8, 0x70);
    field<uint32_t>(esp_unk, 0x24) = field<uint32_t>(g_00EAD0C8, 0x74);
    if (t322 == 0) goto L_0082F124;
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0082F124;
    if (field<uint32_t>(edi_unk, 0x94) == 0) goto L_0082F124;
    if (g_00EAEC58 == 0) goto L_0082E19E;
    L_0082E19E:;
    field<uint32_t>(esp_unk, 0x34) = g_00EAD0C8 + 0x204;
    if (field<uint8_t>(g_00EAD0C8, 0x204) != 0) {
        if (parity8((uint8_t)((g_00EAD0C8 + 0x204 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) {
            phi1 = self | 0xFFFFFFFF;
        } else {
            phi1 = 0;
        }
        field<uint32_t>(edi_unk, 0x4) = 0x3A;
        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(edx_unk) + 0x940), edi_unk, gmem<uint32_t>(gmem<uint32_t>(edx_unk) + 0x940) + (gmem<uint32_t>(gmem<uint32_t>(edx_unk) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(edx_unk) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(edx_unk) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(edx_unk), 0x320, 0xEA, gmem<uint32_t>(gmem<uint32_t>(edx_unk) + 0x928), gmem<uint32_t>(gmem<uint32_t>(edx_unk) + 0x920), phi1, 0, 0);
    }
    field<uint32_t>(esp_unk, 0x1c) = field<uint32_t>(field<uint32_t>(g_00EC2A08, 0x190), 0x3c);
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
        t327 = field<uint32_t>(edi_unk, 0x94);
        field<uint32_t>(edi_unk, 0x4) = 0x22;
        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t327) + 0x580) + (gmem<uint32_t>(gmem<uint32_t>(t327) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t327) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t327) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t327), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t327) + 0x580) + (gmem<uint32_t>(gmem<uint32_t>(t327) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t327) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t327) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t327), ebx_unk * 4, 0x1A, gmem<uint32_t>(gmem<uint32_t>(t327) + 0x568), gmem<uint32_t>(gmem<uint32_t>(t327) + 0x560), 0xFFFFFFFF, 0, 0);
    }
    gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
    sub_00808340(esi_unk + 0x18, ecx_unk);
    sub_008C6F7E(esp_after_call192 + -4 + 0x15C, 0, 0x200);
    gmem<uint32_t>(esp_after_call193 + 12 + 0x2C) = g_00AAAC3C;
    gmem<uint32_t>(esp_after_call193 + 12 + 0x18) = 0;
    gmem<uint32_t>(esp_after_call193 + 12 + 0x20) = 0x50;
    gmem<uint32_t>(esp_after_call193 + 12 + 0x14) = 0x3C;
    do {
        if (field<uint32_t>(esp_unk, 0x18) <= 4) {
        }
        field<uint32_t>(esp_unk, 0x28) = esi_unk;
        if (esi_unk - 1 > 0x6D) goto L_0082E3A0;
        sub_00421770(esi_unk - 1 | 0xFFFFFFFF);
        t332 = gmem<uint32_t>(esp_after_call194 + 0x3C);
        gmem<uint32_t>(esp_after_call194 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call194 + 0x38);
        t334 = gmem<uint32_t>(esp_after_call194 - 0x10 + 0x50);
        gmem<uint32_t>(esp_after_call194 - 0x10 + 0x4) = t332;
        t335 = gmem<uint32_t>(esp_after_call194 - 0x10 + 0x54);
        gmem<uint32_t>(esp_after_call194 - 0x10 + 0x8) = t334;
        gmem<uint32_t>(esp_after_call194 - 0x10 + 0xC) = t335;
        sub_008499E0(gmem<uint32_t>(esp_after_call194 - 0x10 + 0x20), 0x2BC, gmem<uint32_t>(esp_after_call194 - 0x10 + 0x30), esp_after_call194 - 0x10 + 0x168);
        if (gmem<uint32_t>(esp_after_call195 + 0x24) == 0) goto L_0082E3A0;
        r337 = sub_004B9C60();
        if ((uint8_t)r337 == 0) goto L_0082E3A0;
        if (gmem<uint32_t>(esi_unk * 4 + 0x997D68) != 0) {
            sub_004B91C0(gmem<uint32_t>(esi_unk * 4 + 0x997D68), 0x2BC, field<uint32_t>(esp_unk, 0x20), 0xFFFFFFFF, 0);
        }
        if (gmem<uint32_t>(esi_unk * 4 + 0x997F28) != 0) {
            sub_004B91C0(gmem<uint32_t>(field<uint32_t>(esp_unk, 0x28) * 4 + 0x9980E8), (ebx_unk + 0x64) * 8 - (ebx_unk + 0x64), field<uint32_t>(esp_unk, 0x20), 0xFFFFFFFF, 0);
        }
        t340 = field<uint32_t>(esp_unk, 0x14);
        ++field<uint32_t>(esp_unk, 0x18);
        field<uint32_t>(esp_unk, 0x20) += 0x16;
        field<uint32_t>(esp_unk, 0x14) = t340 + 4;
    } while ((int32_t)(t340 + 4) < 0x50);
    gmem<uint16_t>(esp_after_call0 + -4 + 0x3C) = 0;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x3E) = 0;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x42) = 0;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x46) = 0;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x4A) = 0;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x4E) = 0;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x52) = 0;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x56) = 0;
    gmem<uint16_t>(esp_after_call0 + -4 + 0x5A) = 0;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x9E) = 0;
    gmem<uint32_t>(esp_after_call0 + -4 + 0xA2) = 0;
    gmem<uint32_t>(esp_after_call0 + -4 + 0xA6) = 0;
    gmem<uint32_t>(esp_after_call0 + -4 + 0xAA) = 0;
    gmem<uint32_t>(esp_after_call0 + -4 + 0xAE) = 0;
    gmem<uint32_t>(esp_after_call0 + -4 + 0xB2) = 0;
    gmem<uint32_t>(esp_after_call0 + -4 + 0xB6) = 0;
    gmem<uint16_t>(esp_after_call0 + -4 + 0xBA) = 0;
    gmem<uint16_t>(esp_after_call0 + -12 + 0xA4) = 0;
    gmem<uint16_t>(esp_after_call0 + -12 + 0xE4) = 0;
    sub_008C6F7E(0, esp_after_call0 + -8 + 0xE2, 0, 0x7E);
    gmem<uint16_t>(esp_after_call199 + 0x84) = 0;
    t342 = gmem<uint32_t>(esp_after_call199 + 0x28) + 0x778;
    gmem<uint16_t>(esp_after_call199 + -8 + 0x60) = 0;
    gmem<uint32_t>(esp_after_call199 + -16 + 0x8A) = 0;
    gmem<uint32_t>(esp_after_call199 + -16 + 0x8E) = 0;
    gmem<uint32_t>(esp_after_call199 + -16 + 0x92) = 0;
    gmem<uint32_t>(esp_after_call199 + -16 + 0x96) = 0;
    gmem<uint32_t>(esp_after_call199 + -16 + 0x9A) = 0;
    gmem<uint32_t>(esp_after_call199 + -16 + 0x9E) = 0;
    gmem<uint32_t>(esp_after_call199 + -16 + 0xA2) = 0;
    gmem<uint16_t>(esp_after_call199 + -16 + 0xA6) = 0;
    gmem<uint32_t>(esp_after_call199 + -16 + 0x6A) = 0;
    gmem<uint32_t>(esp_after_call199 + -16 + 0x6E) = 0;
    gmem<uint32_t>(esp_after_call199 + -16 + 0x72) = 0;
    gmem<uint32_t>(esp_after_call199 + -16 + 0x76) = 0;
    gmem<uint32_t>(esp_after_call199 + -16 + 0x7A) = 0;
    gmem<uint32_t>(esp_after_call199 + -16 + 0x7E) = 0;
    gmem<uint32_t>(esp_after_call199 + -16 + 0x82) = 0;
    gmem<uint16_t>(esp_after_call199 + -16 + 0x86) = 0;
    gmem<uint16_t>(esp_after_call199 + -16 + 0xC8) = 0;
    gmem<uint32_t>(esp_after_call199 + -16 + 0xCA) = 0;
    gmem<uint32_t>(esp_after_call199 + -16 + 0xCE) = 0;
    gmem<uint32_t>(esp_after_call199 + -16 + 0xD2) = 0;
    gmem<uint32_t>(esp_after_call199 + -16 + 0xD6) = 0;
    gmem<uint32_t>(esp_after_call199 + -16 + 0xDA) = 0;
    gmem<uint32_t>(esp_after_call199 + -16 + 0xDE) = 0;
    gmem<uint32_t>(esp_after_call199 + -16 + 0xE2) = 0;
    gmem<uint16_t>(esp_after_call199 + -16 + 0xE6) = 0;
    swprintf_s(t342, esp_after_call199 + -8 + 0xE0, 0x40, 0xA0E32C, gmem<uint32_t>(esp_after_call199 + 0x28) + 0x778);
    do {
    } while ((uint16_t)(ecx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != 0);
    sub_00807BF0();
    swprintf_s(gmem<uint32_t>(gmem<uint32_t>(esp_after_call201 + 0x1C) + 0x79C), esp_after_call201 + -8 + 0x40, 0x10, 0xA0FDE8, gmem<uint32_t>(gmem<uint32_t>(esp_after_call201 + 0x1C) + 0x79C));
    do {
    } while ((uint16_t)(ecx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != 0);
    sub_00807BF0();
    swprintf_s(gmem<uint32_t>(gmem<uint32_t>(esp_after_call203 + 0x1C) + 0x7A0), esp_after_call203 + -8 + 0xA0, 0x10, 0xA0FDE8, gmem<uint32_t>(gmem<uint32_t>(esp_after_call203 + 0x1C) + 0x7A0));
    do {
    } while ((uint16_t)(ecx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != 0);
    sub_00807BF0();
    swprintf_s(gmem<uint32_t>(gmem<uint32_t>(esp_after_call205 + 0x1C) + 0x7A4), esp_after_call205 + -8 + 0x80, 0x10, 0xA0FDE8, gmem<uint32_t>(gmem<uint32_t>(esp_after_call205 + 0x1C) + 0x7A4));
    do {
    } while ((uint16_t)(ecx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != 0);
    sub_00807BF0();
    swprintf_s(gmem<uint32_t>(gmem<uint32_t>(esp_after_call207 + 0x1C) + 0x7A8), esp_after_call207 + -8 + 0x60, 0x10, 0xA0FDE8, gmem<uint32_t>(gmem<uint32_t>(esp_after_call207 + 0x1C) + 0x7A8));
    do {
    } while ((uint16_t)(ecx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != 0);
    sub_00807BF0();
    swprintf_s(gmem<uint32_t>(gmem<uint32_t>(esp_after_call209 + 0x1C) + 0x7AC), esp_after_call209 + -8 + 0xC0, 0x10, 0xA0FDE8, gmem<uint32_t>(gmem<uint32_t>(esp_after_call209 + 0x1C) + 0x7AC));
    do {
    } while ((uint16_t)(ecx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != 0);
    sub_00807BF0();
    if (g_00EAEC58 != 0) {
        if (g_00EAEC58 != 2) {
            if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
                t355 = field<uint32_t>(edi_unk, 0x94);
                field<uint32_t>(edi_unk, 0x4) = 0x2E;
                sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t355) + 0x760), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t355) + 0x760) + (gmem<uint32_t>(gmem<uint32_t>(t355) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t355) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t355) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t355), ebx_unk + ebx_unk * 4 + 0xB6, 0x1C2, gmem<uint32_t>(gmem<uint32_t>(t355) + 0x748), gmem<uint32_t>(gmem<uint32_t>(t355) + 0x740), 0xFFFFFFFF, 0, 0);
            }
            gmem<uint32_t>(esp_after_call0 + -36 + 0x38) = ebx_unk + ebx_unk * 4 + 0xB6 + (ebx_unk * 8 - ebx_unk) * 4;
            sub_004B9240(esp_after_call0 + -28 + 0x54, edi_unk, esp_after_call0 + -28 + 0x54, ebx_unk + ebx_unk * 4 + 0xB6 + (ebx_unk * 8 - ebx_unk) * 4, 0x1C2, 0, 0, 0xFFFFFFFF, ebx_unk, 0);
            gmem<uint32_t>(esp_after_call213 + -36 + 0x3C) = (ebx_unk << 5) + (ebx_unk + ebx_unk * 4 + 0xB6);
            sub_004B9240(edi_unk, 0x9B2A38, (ebx_unk << 5) + (ebx_unk + ebx_unk * 4 + 0xB6), 0x1C2, 0, ebx_unk, 0xFFFFFFFF, ebx_unk, 0);
            if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
                t359 = field<uint32_t>(edi_unk, 0x94);
                field<uint32_t>(edi_unk, 0x4) = 0x2F;
                sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t359) + 0x788) + (gmem<uint32_t>(gmem<uint32_t>(t359) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t359) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t359) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t359), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t359) + 0x788) + (gmem<uint32_t>(gmem<uint32_t>(t359) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t359) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t359) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t359), (ebx_unk << 5) + (ebx_unk + ebx_unk * 4 + 0xB6) + ebx_unk, 0x1C2, gmem<uint32_t>(gmem<uint32_t>(t359) + 0x770), gmem<uint32_t>(gmem<uint32_t>(t359) + 0x768), 0xFFFFFFFF, 0, 0);
            }
            gmem<uint32_t>(esp_after_call0 + -28 + 0x2C) = _p + (ebx_unk + ebx_unk * 4 + 0xB6);
            sub_004B9240(edi_unk, esp_after_call0 + -28 + 0xB4, _p + (ebx_unk + ebx_unk * 4 + 0xB6), 0x1C2, 0, 0, 0xFFFFFFFF, ebx_unk, 0);
            if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
                t362 = field<uint32_t>(edi_unk, 0x94);
                field<uint32_t>(edi_unk, 0x4) = 0x32;
                sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t362) + 0x800) + (gmem<uint32_t>(gmem<uint32_t>(t362) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t362) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t362) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t362), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t362) + 0x800) + (gmem<uint32_t>(gmem<uint32_t>(t362) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t362) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t362) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t362), (ebx_unk << 4) - ebx_unk + (ebx_unk + ebx_unk * 4 + 0xB6), 0x1FE, gmem<uint32_t>(gmem<uint32_t>(t362) + 0x7E8), gmem<uint32_t>(gmem<uint32_t>(t362) + 0x7E0), 0xFFFFFFFF, 0, 0);
            }
            sub_004B9240(edi_unk, esp_after_call0 + -28 + 0x94, field<uint32_t>(esp_unk, 0x14), 0x1FE, 0, 0, 0xFFFFFFFF, ebx_unk, 0);
            if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
                t365 = field<uint32_t>(edi_unk, 0x94);
                field<uint32_t>(edi_unk, 0x4) = 0x33;
                sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t365) + 0x828) + (gmem<uint32_t>(gmem<uint32_t>(t365) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t365) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t365) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t365), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t365) + 0x828) + (gmem<uint32_t>(gmem<uint32_t>(t365) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t365) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t365) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t365), (ebx_unk << 5) + (ebx_unk + ebx_unk * 4 + 0xB6) + ebx_unk, 0x1FE, gmem<uint32_t>(gmem<uint32_t>(t365) + 0x810), gmem<uint32_t>(gmem<uint32_t>(t365) + 0x808), 0xFFFFFFFF, 0, 0);
            }
            sub_004B9240(edi_unk, esp_after_call0 + -28 + 0x74, field<uint32_t>(esp_unk, 0x10), 0x1FE, 0, 0, 0xFFFFFFFF, ebx_unk, 0);
            goto L_0082EEBC;
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t368 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x2E;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t368) + 0x760), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t368) + 0x760) + (gmem<uint32_t>(gmem<uint32_t>(t368) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t368) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t368) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t368), ebx_unk + ebx_unk * 4 + 0xB6, 0x1C2, gmem<uint32_t>(gmem<uint32_t>(t368) + 0x748), gmem<uint32_t>(gmem<uint32_t>(t368) + 0x740), 0xFFFFFFFF, 0, 0);
        }
        gmem<uint32_t>(esp_after_call0 + -36 + 0x38) = ebx_unk + ebx_unk * 4 + 0xB6 + (ebx_unk * 8 - ebx_unk) * 4;
        sub_004B9240(esp_after_call0 + -28 + 0x54, edi_unk, esp_after_call0 + -28 + 0x54, ebx_unk + ebx_unk * 4 + 0xB6 + (ebx_unk * 8 - ebx_unk) * 4, 0x1C2, 0, 0, 0xFFFFFFFF, ebx_unk, 0);
        gmem<uint32_t>(esp_after_call222 + -36 + 0x3C) = (ebx_unk << 5) + (ebx_unk + ebx_unk * 4 + 0xB6);
        sub_004B9240(edi_unk, 0x9B2A38, (ebx_unk << 5) + (ebx_unk + ebx_unk * 4 + 0xB6), 0x1C2, 0, ebx_unk, 0xFFFFFFFF, ebx_unk, 0);
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t372 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x2F;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t372) + 0x788) + (gmem<uint32_t>(gmem<uint32_t>(t372) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t372) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t372) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t372), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t372) + 0x788) + (gmem<uint32_t>(gmem<uint32_t>(t372) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t372) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t372) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t372), (ebx_unk << 5) + (ebx_unk + ebx_unk * 4 + 0xB6) + ebx_unk, 0x1C2, gmem<uint32_t>(gmem<uint32_t>(t372) + 0x770), gmem<uint32_t>(gmem<uint32_t>(t372) + 0x768), 0xFFFFFFFF, 0, 0);
        }
        gmem<uint32_t>(esp_after_call0 + -28 + 0x2C) = _p + (ebx_unk + ebx_unk * 4 + 0xB6);
        sub_004B9240(edi_unk, esp_after_call0 + -28 + 0xB4, _p + (ebx_unk + ebx_unk * 4 + 0xB6), 0x1C2, 0, 0, 0xFFFFFFFF, ebx_unk, 0);
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t375 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x32;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t375) + 0x800) + (gmem<uint32_t>(gmem<uint32_t>(t375) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t375) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t375) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t375), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t375) + 0x800) + (gmem<uint32_t>(gmem<uint32_t>(t375) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t375) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t375) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t375), _p + (ebx_unk + ebx_unk * 4 + 0xB6), 0x1FE, gmem<uint32_t>(gmem<uint32_t>(t375) + 0x7E8), gmem<uint32_t>(gmem<uint32_t>(t375) + 0x7E0), 0xFFFFFFFF, 0, 0);
        }
        sub_004B9240(edi_unk, esp_after_call0 + -28 + 0x94, field<uint32_t>(esp_unk, 0x14), 0x1FE, 0, 0, 0xFFFFFFFF, ebx_unk, 0);
        sub_004B9240(gmem<uint32_t>(esp_after_call227 + 0x18), edi_unk, 0x9B2A38, gmem<uint32_t>(esp_after_call227 + 0x18), 0x1FE, 0, ebx_unk, 0xFFFFFFFF, ebx_unk, 0);
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t379 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x33;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t379) + 0x828) + (gmem<uint32_t>(gmem<uint32_t>(t379) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t379) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t379) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t379), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t379) + 0x828) + (gmem<uint32_t>(gmem<uint32_t>(t379) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t379) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t379) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t379), (ebx_unk << 5) + (ebx_unk + ebx_unk * 4 + 0xB6) + ebx_unk, 0x1FE, gmem<uint32_t>(gmem<uint32_t>(t379) + 0x810), gmem<uint32_t>(gmem<uint32_t>(t379) + 0x808), 0xFFFFFFFF, 0, 0);
        }
        goto L_0082EEBC;
    }
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
        t381 = field<uint32_t>(edi_unk, 0x94);
        field<uint32_t>(edi_unk, 0x4) = 0x2E;
        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t381) + 0x760) + (gmem<uint32_t>(gmem<uint32_t>(t381) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t381) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t381) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t381), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t381) + 0x760) + (gmem<uint32_t>(gmem<uint32_t>(t381) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t381) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t381) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t381), 0x5B - ebx_unk + (0x5B - ebx_unk), 0x1C2, gmem<uint32_t>(gmem<uint32_t>(t381) + 0x748), gmem<uint32_t>(gmem<uint32_t>(t381) + 0x740), 0xFFFFFFFF, 0, 0);
    }
    gmem<uint32_t>(esp_after_call0 + -28 + 0x2C) = ebx_unk + (ebx_unk + ebx_unk) * 8 + 0xB6;
    sub_004B9240(edi_unk, esp_after_call0 + -28 + 0x54, ebx_unk + (ebx_unk + ebx_unk) * 8 + 0xB6, 0x1C2, 0, 0, 0xFFFFFFFF, ebx_unk, 0);
    gmem<uint32_t>(esp_after_call231 + -36 + 0x50) = _p + 0xB6;
    sub_004B9240(edi_unk, 0x9B5A94, _p + 0xB6, 0x1C2, 0, ebx_unk, 0xFFFFFFFF, ebx_unk, 0);
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
        t385 = field<uint32_t>(edi_unk, 0x94);
        field<uint32_t>(edi_unk, 0x4) = 0x2F;
        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t385) + 0x788), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t385) + 0x788) + (gmem<uint32_t>(gmem<uint32_t>(t385) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t385) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t385) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t385), (ebx_unk + ebx_unk * 4) * 4 + 0xB6, 0x1C2, gmem<uint32_t>(gmem<uint32_t>(t385) + 0x770), gmem<uint32_t>(gmem<uint32_t>(t385) + 0x768), 0xFFFFFFFF, 0, 0);
    }
    sub_004B9240(edi_unk, esp_after_call0 + -28 + 0xB4, (ebx_unk * 8 - ebx_unk) * 4 + 0xB6, 0x1C2, 0, 0, 0xFFFFFFFF, ebx_unk, 0);
    sub_004B9110(0x30, 0x5B - ebx_unk + (0x5B - ebx_unk), 0x1E0);
    sub_004B9110(0x31, 0x1A0 - ebx_unk, 0x1E0);
    sub_004B9240(esp_after_call236 + -28 + 0xF4, edi_unk, esp_after_call236 + -28 + 0xF4, 0x1EE - ebx_unk, 0x1E0, 0, 0, 0xFFFFFFFF, ebx_unk, 0);
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
        t391 = field<uint32_t>(edi_unk, 0x94);
        field<uint32_t>(edi_unk, 0x4) = 0x32;
        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t391) + 0x800) + (gmem<uint32_t>(gmem<uint32_t>(t391) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t391) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t391) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t391), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t391) + 0x800) + (gmem<uint32_t>(gmem<uint32_t>(t391) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t391) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t391) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t391), ebx_unk * 8 + 0xB6, 0x1FE, gmem<uint32_t>(gmem<uint32_t>(t391) + 0x7E8), gmem<uint32_t>(gmem<uint32_t>(t391) + 0x7E0), 0xFFFFFFFF, 0, 0);
    }
    sub_004B9240(edi_unk, esp_after_call0 + -28 + 0x94, field<uint32_t>(esp_unk, 0x10), 0x1FE, 0, 0, 0xFFFFFFFF, ebx_unk, 0);
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
        t394 = field<uint32_t>(edi_unk, 0x94);
        field<uint32_t>(edi_unk, 0x4) = 0x33;
        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t394) + 0x828), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t394) + 0x828) + (gmem<uint32_t>(gmem<uint32_t>(t394) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t394) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t394) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t394), (ebx_unk + ebx_unk * 4) * 4 + 0xB6, 0x1FE, gmem<uint32_t>(gmem<uint32_t>(t394) + 0x810), gmem<uint32_t>(gmem<uint32_t>(t394) + 0x808), 0xFFFFFFFF, 0, 0);
    }
    sub_004B9240(edi_unk, esp_after_call0 + -28 + 0x74, (ebx_unk * 8 - ebx_unk) * 4 + 0xB6, 0x1FE, 0, 0, 0xFFFFFFFF, ebx_unk, 0);
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
        t397 = field<uint32_t>(edi_unk, 0x94);
        field<uint32_t>(edi_unk, 0x4) = 0x34;
        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t397) + 0x850) + (gmem<uint32_t>(gmem<uint32_t>(t397) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t397) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t397) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t397), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t397) + 0x850) + (gmem<uint32_t>(gmem<uint32_t>(t397) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t397) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t397) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t397), (ebx_unk << 5) - ebx_unk + 0xB6, 0x1FE, gmem<uint32_t>(gmem<uint32_t>(t397) + 0x838), gmem<uint32_t>(gmem<uint32_t>(t397) + 0x830), 0xFFFFFFFF, 0, 0);
    }
    sub_004B9240(edi_unk, esp_after_call0 + -28 + 0xD4, _p + 0xB6, 0x1FE, 0, 0, 0xFFFFFFFF, ebx_unk, 0);
    sub_004B9240(gmem<uint32_t>(esp_after_call243 + 0x2C), edi_unk, 0x9B5A94, gmem<uint32_t>(esp_after_call243 + 0x2C), 0x1FE, 0, ebx_unk, 0xFFFFFFFF, ebx_unk, 0);
    L_0082EEBC:;
    sub_004B9240(edi_unk);
    if (g_00EAEC58 == 0) goto L_0082F042;
    if (g_00EAEC58 == 3) {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t402 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t402) + 0x530), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t402) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t402) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t402) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t402) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t402), 0x163, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t402) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t402) + 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0082F0FA;
        field<uint32_t>(edi_unk, 0x4) = 0x21;
        L_0082EF79:;
    } else {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t405 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t405) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t405) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t405) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t405) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t405), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t405) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t405) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t405) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t405) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t405), 0x145, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t405) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t405) + 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0082F0FA;
        field<uint32_t>(edi_unk, 0x4) = 0x21;
        goto L_0082EF79;
        L_0082F042:;
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t408 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t408) + 0x530), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t408) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t408) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t408) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t408) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t408), 0x190, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t408) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t408) + 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0082F0FA;
        field<uint32_t>(edi_unk, 0x4) = 0x21;
    }
    sub_004B9240(edi_unk);
    L_0082F0FA:;
    sub_008083E0(field<uint32_t>(field<uint32_t>(esp_unk, 0x30), 0x10));
    if ((field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0x10) != 0) {
        t415 = field<uint32_t>(esp_unk, 0x30);
        field<uint8_t>(esp_unk, 0x34) = 0;
        field<uint8_t>(t415, 0x14) = 1;
    }
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x35c) ^ esp_after_call0 + 12);
    L_0082E3A0:;
    L_0082F124:;
}
// 0x0082F140 - clTestModeMenuTop__vslot3_00A0DF68
// @lift 0082F140
// @this ecx
// @branches 6
// @indirect 0
// @calls 004B7D00, 00608DA0, 008C6F7E, 00600140, 005FD3A0
uint32_t clTestModeMenuTop__vslot3_00A0DF68(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t t29;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    if (g_00EC2A34 != 0) {
        sub_004B7D00(g_00EC2A34, 0);
    }
    field<uint8_t>(g_00EC2A08, 0x198) = 1;
    if (g_00EAEEB4 == 0) goto L_0082F184;
    if (field<uint32_t>(g_00EAEEB4, 0x20) == 2) {
        if (field<uint32_t>(g_00EAEEB4, 0x24) == 2) goto L_0082F187;
    }
    field<uint32_t>(field<uint32_t>(g_00EC2A08, 0x190), 0x48) = 0;
    L_0082F187:;
    sub_00608DA0(g_00EAEEB4);
    if (field<uint32_t>(g_00EC3738, 0xfc) < 2) {
        field<uint32_t>(g_00EC3738, 0xf0) = 10;
    }
    sub_008C6F7E(g_00EC3738 + 0x20, 0, 0xD0);
    field<uint32_t>(g_00EC3734, 0x4) = 6;
    field<uint8_t>(g_00EC3734, 0x108) = 0;
    field<uint8_t>(g_00EC3734, 0x110) = 0;
    field<uint16_t>(g_00EC3734, 0x115) = 0;
    field<uint32_t>(g_00EC3734, 0x117) = 0;
    field<uint16_t>(g_00EC3734, 0x11b) = 0;
    field<uint32_t>(g_00EC3734, 0x120) = 0;
    if (field<uint32_t>(self, 0x10) != 0) {
        t29 = field<uint32_t>(self, 0x10);
        --g_00EAF02C;
        free(0, t29);
        field<uint32_t>(self, 0x10) = 0;
    }
    sub_00600140();
    return sub_005FD3A0(field<uint32_t>(g_00EC2A08, 0x190) + 0x38);
    L_0082F184:;
}
    }
}
