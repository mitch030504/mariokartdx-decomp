// ---------------------------------------------------------------------------
// clTestModeMenuErrorLog.cpp - reconstructed runtime sources, group "clTestModeMenuErrorLog" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTestModeMenuErrorLog.h"
namespace mkdx {
    namespace ui {
// 0x0080B9C2 - clTestModeMenuErrorLog__vtable_init_0080B9C2
// @lift 0080B9C2
// @branches 2
// @indirect 0
// @calls 00806B50, 008C68A1
uint32_t sub_0080B9C2(uint32_t in_eax, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t a3)
{
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t _p = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    double _fp0 = guest_undefined();
    double _fp1;
    (void)d0;
    (void)a3;
    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    field<uint32_t>(in_esi, 0x4) = in_eax;
    field<uint32_t>(in_esi, 0x8) = in_ebx;
    field<uint32_t>(in_esi, 0xc) = in_ebx;
    in_esi = 0xA0E54C;
    field<uint32_t>(in_esi, 0x1c) = _fp0;
    field<uint32_t>(in_esi, 0x20) = _fp1;
    field<uint32_t>(in_esi, 0x24) = _fp1;
    if (g_00EAEC58 == in_ebx) {
        g_00A5CAC0 = 15;
        g_00A5CAC4 = 0x1A;
        field<uint32_t>(in_esi, 0x28) = 0xFF;
        field<uint32_t>(in_esi, 0x2c) = 0x208;
    } else {
        field<uint32_t>(in_esi, 0x28) = g_00A5CAC0 * 8 - g_00A5CAC0;
        field<uint32_t>(in_esi, 0x2c) = _p;
    }
    field<uint32_t>(in_esi, 0x30) = 0xFF;
    if (g_00EAD0C8 != in_ebx) {
        sub_00806B50(0xFF, in_esi);
    }
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x15cc) ^ esp_after_call0 + 12);
}
// 0x008126E0 - clTestModeMenuErrorLog__dtor_delete_00A0E54C
// @lift 008126E0
// @this ecx
// @branches 1
// @indirect 0
// @calls 00807100
uint32_t clTestModeMenuErrorLog__dtor_delete_00A0E54C(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _n;
    uint32_t _d = guest_undefined();
    uint32_t t12;
    (void)in_esi;
    (void)in_edi;
    if (g_00EAEC58 != 0) {
        g_00A5C904 = 15;
    }
    _n = (field<uint32_t>(g_00EC29C0, 0x4) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(g_00EC29C0, 0x4);
    sub_00807100(field<uint32_t>(self, 0x4), field<uint32_t>(self, 0x4));
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x4) = (int32_t)(_n / _d - (_n / _d & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1;
    t12 = field<uint32_t>(self, 0x4);
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x8) = 2;
    field<uint32_t>(self, 0x10) = 1;
    field<uint32_t>(self, 0x14) = 0;
    field<uint8_t>(self, 0x18) = 0;
    return t12;
}
// 0x00812740 - clTestModeMenuErrorLog__vslot2_00A0E54C
// @lift 00812740
// @this ecx
// @branches 57
// @indirect 0
// @calls 008C6F7E, 00807BF0, 004B9240, 004B91C0, 008083E0, 008C68A1
uint32_t clTestModeMenuErrorLog__vslot2_00A0E54C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_after_call92 = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t t189;
    uint32_t edi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t esp_after_call93 = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t t195;
    uint32_t t197;
    uint32_t t199;
    uint32_t _p = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t esp_after_call99 = guest_undefined();
    uint32_t esp_after_call100 = guest_undefined();
    uint32_t esp_after_call101 = guest_undefined();
    uint32_t esp_after_call104 = guest_undefined();
    uint32_t t207;
    uint32_t t208;
    uint32_t esp_after_call108 = guest_undefined();
    uint32_t esp_after_call109 = guest_undefined();
    uint32_t esp_after_call112 = guest_undefined();
    uint32_t t218;
    uint32_t esp_after_call114 = guest_undefined();
    uint32_t fpu_sw = guest_undefined();
    uint32_t phi4;
    uint32_t esi_unk = guest_undefined();
    uint32_t t222;
    uint32_t t223;
    uint32_t t225;
    uint32_t t228;
    uint32_t t231;
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t __pf__ = guest_undefined();
    uint32_t t235;
    uint32_t _n = guest_undefined();
    uint32_t _d;
    uint32_t __sf__ = guest_undefined();
    uint32_t __zf__ = guest_undefined();
    double _fp0;
    double _fp1;
    double _fp2;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x484 + 0x480) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x484;
    gmem<uint32_t>(esp_after_call92 + -12 + 0x14) = self;
    if (g_00EAD0C8 == 0) goto L_00813168;
    t189 = field<uint32_t>(g_00EAD0C8, 0x70);
    field<uint32_t>(esp_unk, 0x18) = field<uint32_t>(g_00EAD0C8, 0x74);
    if (t189 == 0) goto L_00813168;
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_00813168;
    if (field<uint32_t>(edi_unk, 0x94) == 0) goto L_00813168;
    if (eax_unk == 0) goto L_00813168;
    if (field<uint8_t>(field<uint32_t>(eax_unk, 0xa0), 0x40) == 0) goto L_00813168;
    if (field<uint32_t>(eax_unk, 0x94) == 0) goto L_00813168;
    field<uint32_t>(esp_unk, 0x20) = field<uint32_t>(field<uint32_t>(g_00EC2A08, 0x190), 0x3c);
    field<uint32_t>(esp_unk, 0x1c) = 0x18;
    if (g_00EAEC58 != 0) {
        field<uint32_t>(esp_unk, 0x1c) = 15;
    }
    gmem<uint16_t>(esp_after_call0 + -12 + 0x94) = 0;
    sub_008C6F7E(esp_after_call0 + -8 + 0x92, esp_after_call0 + -8 + 0x92, 0, 0x1FE);
    wsprintfW(esp_after_call93 + -8 + 0x90, 0xA0E494, field<uint32_t>(self, 0x14) + 1, 2);
    do {
    } while ((uint16_t)(ecx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != 0);
    sub_00807BF0();
    if (g_00EAEC58 != 0) {
        if (g_00EAEC58 - 2 <= 1) {
            if (field<uint8_t>(edx_unk, 0x40) != 0) {
                t195 = field<uint32_t>(edi_unk, 0x94);
                field<uint32_t>(edi_unk, 0x4) = 0x1C9;
                sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t195) + 0x4798) + (gmem<uint32_t>(gmem<uint32_t>(t195) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t195) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t195) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t195), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t195) + 0x4798) + (gmem<uint32_t>(gmem<uint32_t>(t195) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t195) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t195) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t195), (g_00A5C904 << 4) - g_00A5C904 + ((g_00A5C904 << 4) - g_00A5C904), 0x30, gmem<uint32_t>(gmem<uint32_t>(t195) + 0x4780), gmem<uint32_t>(gmem<uint32_t>(t195) + 0x4778), 0xFFFFFFFF, 0, 0);
            }
            goto L_008129AE;
        }
        if (field<uint8_t>(edx_unk, 0x40) != 0) {
            t197 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x1C9;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t197) + 0x4798) + (gmem<uint32_t>(gmem<uint32_t>(t197) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t197) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t197) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t197), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t197) + 0x4798) + (gmem<uint32_t>(gmem<uint32_t>(t197) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t197) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t197) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t197), (g_00A5C904 << 4) - g_00A5C904 + ((g_00A5C904 << 4) - g_00A5C904), 0x30, gmem<uint32_t>(gmem<uint32_t>(t197) + 0x4780), gmem<uint32_t>(gmem<uint32_t>(t197) + 0x4778), 0xFFFFFFFF, 0, 0);
        }
        goto L_008129AE;
    }
    if (field<uint8_t>(edx_unk, 0x40) != 0) {
        t199 = field<uint32_t>(edi_unk, 0x94);
        field<uint32_t>(edi_unk, 0x4) = 0x1C9;
        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t199) + 0x4798) + (gmem<uint32_t>(gmem<uint32_t>(t199) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t199) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t199) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t199), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t199) + 0x4798) + (gmem<uint32_t>(gmem<uint32_t>(t199) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t199) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t199) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t199), g_00A5C904 + g_00A5C904 * 4 + (g_00A5C904 + g_00A5C904 * 4) + (g_00A5C904 + g_00A5C904 * 4 + (g_00A5C904 + g_00A5C904 * 4)), 0x30, gmem<uint32_t>(gmem<uint32_t>(t199) + 0x4780), gmem<uint32_t>(gmem<uint32_t>(t199) + 0x4778), 0xFFFFFFFF, 0, 0);
    }
    L_008129AE:;
    sub_004B9240(edi_unk, esp_after_call0 + -28 + 0xA4, _p, 0x30, 0, 0, 0xFFFFFFFF, ebx_unk, 0);
    gmem<uint32_t>(esp_after_call99 + 0x10) = 0;
    gmem<uint32_t>(esp_after_call99 + 0xC) = 0x78;
    L_008129D8:;
    gmem<uint16_t>(esp_after_call0 + -12 + 0x94) = 0;
    sub_008C6F7E(0, esp_after_call0 + -8 + 0x92, 0, 0x1FE);
    gmem<uint16_t>(esp_after_call100 + -12 + 0x294) = 0;
    sub_008C6F7E(esp_after_call100 + -8 + 0x292, esp_after_call100 + -8 + 0x292, 0, 0x1FE);
    if (gmem<uint32_t>(gmem<uint32_t>(esp_after_call101 + 0x2C) + (gmem<uint32_t>(esp_after_call101 + 0x1C) + (gmem<uint32_t>(gmem<uint32_t>(esp_after_call101 + 0x20) + 0x14) + gmem<uint32_t>(gmem<uint32_t>(esp_after_call101 + 0x20) + 0x14) * 4) * 2 + (gmem<uint32_t>(esp_after_call101 + 0x1C) + (gmem<uint32_t>(gmem<uint32_t>(esp_after_call101 + 0x20) + 0x14) + gmem<uint32_t>(gmem<uint32_t>(esp_after_call101 + 0x20) + 0x14) * 4) * 2) * 4 + 10) * 8) != 0) {
        wsprintfW(esp_after_call0 + -4 + 0x8C, 0xA0EA88, eax_unk);
    } else {
        if (g_00EAEC58 != 0) {
        }
        wsprintfW(edx_unk);
    }
    goto L_00812AA0;
    L_00812AA0:;
    if ((uint16_t)(ecx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != 0) goto L_00812AA0;
    sub_00807BF0();
    t207 = field<uint32_t>(ebx_unk, 0x8);
    t208 = field<uint32_t>(ebx_unk, 0x4);
    gmem<uint32_t>(esp_after_call104 + -8 + 0x34) = g_00A5C904;
    wsprintfW(t207, esp_after_call104 + -20 + 0x29C, 0xA0EB20, t208, t207, field<uint32_t>(ebx_unk, 0xc), field<uint32_t>(ebx_unk, 0x10), field<uint32_t>(ebx_unk, 0x14));
    do {
    } while ((uint16_t)(ecx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != 0);
    sub_00807BF0();
    if (g_00EAEC58 != 0) {
        sub_004B9240(gmem<uint32_t>(esp_after_call0 + -4 + 0x34), edi_unk, esp_after_call0 + -24 + 0xA4, gmem<uint32_t>(esp_after_call0 + -4 + 0x34) + g_00A5C904 * 4, field<uint32_t>(esp_unk, 0x10), 0, 0, 0xFFFFFFFF, field<uint32_t>(esp_unk, 0x20));
        if (gmem<uint32_t>(ebx_unk) == 0) goto L_00812C57;
        sub_004B91C0(gmem<uint32_t>(ecx_unk * 4 + 0x997D68), gmem<uint32_t>(esp_after_call0 + -12 + 0x38) + g_00A5C904 * 8 + g_00A5C904, field<uint32_t>(esp_unk, 0xc), 0xFFFFFFFF, 0);
        sub_004B91C0(gmem<uint32_t>(gmem<uint32_t>(ebx_unk) * 4 + 0x997BA8), (g_00A5C904 << 4) + gmem<uint32_t>(esp_after_call108 + -12 + 0x38) + g_00A5C904, gmem<uint32_t>(esp_after_call108 + 0xC), 0xFFFFFFFF, 0);
        sub_004B9240(gmem<uint32_t>(esp_after_call109 + -20 + 0x40) + ((g_00A5C904 << 5) - g_00A5C904) * 2, edi_unk, esp_after_call109 + -28 + 0x2A4, gmem<uint32_t>(esp_after_call109 + -20 + 0x40) + ((g_00A5C904 << 5) - g_00A5C904) * 2, gmem<uint32_t>(esp_after_call109 + 0xC), 0, 0, 0xFFFFFFFF, gmem<uint32_t>(esp_after_call109 + 0x1C), 0);
        goto L_00812C57;
    }
    sub_004B9240(field<uint32_t>(esp_unk, 0x10), edi_unk, esp_after_call0 + -24 + 0xA4, field<uint32_t>(esp_unk, 0x30), field<uint32_t>(esp_unk, 0x10), 0, 0, 0xFFFFFFFF, field<uint32_t>(esp_unk, 0x20));
    if (gmem<uint32_t>(ebx_unk) != 0) {
        sub_004B91C0(gmem<uint32_t>(eax_unk * 4 + 0x997D68), field<uint32_t>(esp_unk, 0x2c) + 0x3C, field<uint32_t>(esp_unk, 0xc), 0xFFFFFFFF, 0);
        sub_004B91C0(gmem<uint32_t>(gmem<uint32_t>(ebx_unk) * 4 + 0x997BA8), gmem<uint32_t>(esp_after_call112 + 0x2C) + g_00A5C904 * 8 + g_00A5C904, gmem<uint32_t>(esp_after_call112 + 0xC), 0xFFFFFFFF, 0);
    }
    t218 = field<uint32_t>(esp_unk, 0xc);
    ++field<uint32_t>(esp_unk, 0x10);
    field<uint32_t>(esp_unk, 0xc) = t218 + 0x18;
    if ((int32_t)(t218 + 0x18) < 0x168) goto L_008129D8;
    sub_008083E0(field<uint32_t>(esp_unk, 0x14) + 0x28, field<uint32_t>(esp_unk, 0x14) + 0x28);
    gmem<uint32_t>(esp_after_call114 + 0x40) = _p;
    gmem<uint32_t>(esp_after_call114 + 0x54) = _p;
    gmem<uint32_t>(esp_after_call114 + 0x38) = 0;
    gmem<uint32_t>(esp_after_call114 + 0x4C) = 0;
    gmem<uint32_t>(esp_after_call114 + 0x50) = 0x1CC;
    gmem<uint32_t>(esp_after_call114 + 0x78) = 0x1CC;
    gmem<uint32_t>(esp_after_call114 + 0x3C) = 0x1CB;
    gmem<uint32_t>(esp_after_call114 + 0x44) = 0x180;
    gmem<uint32_t>(esp_after_call114 + 0x48) = 0xFFFFFFFF;
    gmem<uint32_t>(esp_after_call114 + 0x58) = 0x198;
    gmem<uint32_t>(esp_after_call114 + 0x5C) = ebx_unk | 0xFFFFFFFF;
    gmem<uint32_t>(esp_after_call114 + 0x60) = 0;
    gmem<uint32_t>(esp_after_call114 + 0x64) = 0x1CB;
    gmem<uint32_t>(esp_after_call114 + 0x68) = g_00A5C904 + g_00A5C904 * 4 + (g_00A5C904 + g_00A5C904 * 4) + (g_00A5C904 + g_00A5C904 * 4 + (g_00A5C904 + g_00A5C904 * 4));
    gmem<uint32_t>(esp_after_call114 + 0x6C) = 0x180;
    gmem<uint32_t>(esp_after_call114 + 0x70) = ebx_unk | 0xFFFFFFFF;
    gmem<uint32_t>(esp_after_call114 + 0x74) = 0;
    gmem<uint32_t>(esp_after_call114 + 0x7C) = g_00A5C904 + g_00A5C904 * 4 + (g_00A5C904 + g_00A5C904 * 4) + (g_00A5C904 + g_00A5C904 * 4 + (g_00A5C904 + g_00A5C904 * 4));
    gmem<uint32_t>(esp_after_call114 + 0x80) = 0x198;
    gmem<uint32_t>(esp_after_call114 + 0x84) = ebx_unk | 0xFFFFFFFF;
    if (g_00EAEC58 != 0) goto L_00812D22;
    L_00812D22:;
    if (parity8((uint8_t)((g_00A5C904 + g_00A5C904 * 4 + (g_00A5C904 + g_00A5C904 * 4) + (g_00A5C904 + g_00A5C904 * 4 + (g_00A5C904 + g_00A5C904 * 4)) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) {
        phi4 = 0xFFFF0000;
    } else {
        phi4 = g_00A5C904 | 0xFFFFFFFF;
    }
    gmem<uint32_t>(esi_unk + (field<uint32_t>(ebx_unk, 0x10) + field<uint32_t>(ebx_unk, 0x10) * 4) * 4 + 0x10) = phi4;
    field<uint32_t>(esp_unk, 0x10) = 2;
    do {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_00812DB1;
        if (eax_unk >= 0) {
            t222 = field<uint32_t>(edi_unk, 0x94);
            t223 = gmem<uint32_t>(esi_unk);
            field<uint32_t>(edi_unk, 0x4) = eax_unk;
            sub_004B9240(gmem<uint32_t>(t222), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t222) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)))) * 1 + 0x30) + (gmem<uint32_t>(gmem<uint32_t>(t222) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t222) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t222) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t222), field<uint32_t>(esi_unk, 0xfffffff8), field<uint32_t>(esi_unk, 0xfffffffc), 0, gmem<uint32_t>(gmem<uint32_t>(t222) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)))) * 1 + 0x10), t223, 0, 0);
        }
        --field<uint32_t>(esp_unk, 0x10);
    } while (field<uint32_t>(esp_unk, 0x10) != 1);
    if (g_00EAEC58 == 0) goto L_00812F3A;
    if (g_00EAEC58 == 3) {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t225 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t225) + 0x530), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t225) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t225) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t225) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t225) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t225), 0x163, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t225) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t225) + 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_00812FF2;
        field<uint32_t>(edi_unk, 0x4) = 0x21;
        L_00812E71:;
    } else {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t228 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t228) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t228) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t228) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t228) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t228), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t228) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t228) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t228) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t228) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t228), 0x145, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t228) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t228) + 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_00812FF2;
        field<uint32_t>(edi_unk, 0x4) = 0x21;
        goto L_00812E71;
        L_00812F3A:;
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t231 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t231) + 0x530), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t231) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t231) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t231) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t231) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t231), 0x190, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t231) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t231) + 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_00812FF2;
        field<uint32_t>(edi_unk, 0x4) = 0x21;
    }
    sub_004B9240(edi_unk);
    L_00812FF2:;
    _fp0 = field<uint32_t>(ebx_unk, 0x24);
    _fp0 = _fp0 + field<uint32_t>(ebx_unk, 0x1c);
    field<uint32_t>(esp_unk, 0x20) = _fp0;
    _fp1 = field<uint32_t>(esp_unk, 0x20);
    field<uint32_t>(ebx_unk, 0x1c) = _fp1;
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(ebx_unk, 0x1c) = _fp1;
        _fp2 = field<uint32_t>(ebx_unk, 0x20);
    } else {
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        if (__pf__) goto L_00813036;
        field<uint32_t>(ebx_unk, 0x1c) = _fp0;
        _fp1 = field<uint32_t>(ebx_unk, 0x20);
    }
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    field<uint32_t>(ebx_unk, 0x24) = _fp0;
    L_00813036:;
    t235 = field<uint32_t>(field<uint32_t>(esp_unk, 0x14), 0x8);
    field<uint16_t>(esp_unk, 0xc) = 0x101;
    if ((int32_t)t235 > 0x14) {
        if (_n % _d == 0) goto L_0081306F;
    }
    if ((uint8_t)ebx_unk == 0) goto L_0081309E;
    L_0081306F:;
    L_00813077:;
    field<uint32_t>(esi_unk, 0x10) += edx_unk | 0xFFFFFFFF;
    if (__sf__) {
        field<uint32_t>(esi_unk, 0x10) = 1;
    }
    if (gmem<uint8_t>(esp_unk + field<uint32_t>(esi_unk, 0x10) * 1 + 0xC) != 1) {
        if ((int32_t)(eax_unk + 1) < 2) goto L_00813077;
        goto L_008130E7;
    }
    field<uint32_t>(esi_unk, 0x1c) = _fp0;
    _fp1 = field<uint32_t>(esi_unk, 0x20);
    field<uint32_t>(esi_unk, 0x24) = _fp1;
    goto L_008130E7;
    L_0081309E:;
    if ((int32_t)field<uint32_t>(esi_unk, 0xc) > 0x14) {
        if (_n % _d == 0) goto L_008130BC;
    }
    if ((uint8_t)ecx_unk == 0) goto L_008130E2;
    L_008130BC:;
    do {
        ++field<uint32_t>(esi_unk, 0x10);
        if (field<uint32_t>(esi_unk, 0x10) > 1) {
            field<uint32_t>(esi_unk, 0x10) = 0;
        }
        if (gmem<uint8_t>(esp_unk + field<uint32_t>(esi_unk, 0x10) * 1 + 0xC) == 1) goto L_00813091;
    } while ((int32_t)(eax_unk + 1) < 2);
    goto L_008130E7;
    L_008130E2:;
    L_008130E7:;
    if ((field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0x10) == 0) goto L_00813168;
    if (field<uint32_t>(esi_unk, 0x10) != 0) {
        if (!__zf__) goto L_00813168;
        if (g_00EAD0C8 == 0) goto L_00813168;
        if (field<uint32_t>(g_00EAD0C8, 0x38) == 0) goto L_00813168;
        L_00813117:;
        if (esi_unk != field<uint32_t>(eax_unk, 0x4)) {
            if (field<uint32_t>(eax_unk, 0x10) != 0) goto L_00813117;
    return sub_008C68A1(gmem<uint32_t>(esp_after_call0 + 12 + 0x480) ^ esp_after_call0 + 12);
        }
        eax_unk = 3;
    return sub_008C68A1(gmem<uint32_t>(esp_after_call0 + 12 + 0x480) ^ esp_after_call0 + 12);
    }
    if ((int32_t)(field<uint32_t>(esi_unk, 0x14) + 1 & 0x80000001) >= 0) goto L_00813165;
    L_00813165:;
    field<uint32_t>(esi_unk, 0x14) = edx_unk;
    L_00813168:;
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x48c) ^ esp_after_call0 + 12);
    L_00812C57:;
    L_00812DB1:;
    L_00813091:;
}
    }
}
