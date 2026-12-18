// ---------------------------------------------------------------------------
// clTestModeMenuLicense.cpp - reconstructed runtime sources, group "clTestModeMenuLicense" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTestModeMenuLicense.h"
namespace mkdx {
    namespace ui {
// 0x0081E180 - clTestModeMenuLicense__vtable_init_0081E180
// @lift 0081E180
// @branches 2
// @indirect 0
// @calls 008071F0
uint32_t sub_0081E180(uint32_t in_eax, uint32_t in_esi)
{
    double _fp0 = guest_undefined();
    double _fp1 = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    sub_008071F0(guest_undefined(), in_esi);
    in_eax = 0xA0F648;
    field<uint32_t>(in_eax, 0x10) = 0;
    field<uint32_t>(in_eax, 0x14) = 0;
    field<uint32_t>(in_eax, 0x18) = 0;
    field<uint32_t>(in_eax, 0x1c) = 0;
    field<uint32_t>(in_eax, 0x20) = 0;
    field<uint32_t>(in_eax, 0x24) = 0;
    field<uint32_t>(in_eax, 0x28) = 0;
    field<uint32_t>(in_eax, 0x2c) = 0;
    field<uint32_t>(in_eax, 0xb0) = 2;
    field<uint32_t>(in_eax, 0xb4) = _fp0;
    field<uint32_t>(in_eax, 0xb8) = _fp1;
    field<uint32_t>(in_eax, 0xbc) = _fp1;
    if (in_eax + 0x30 != in_eax + 0xB0) {
        do {
            eax_unk = 0;
        } while (eax_unk + 4 != in_eax + 0xB0);
    }
    return in_eax;
}
// 0x0081E1F0 - clTestModeMenuLicense__dtor_delete_00A0F648
// @lift 0081E1F0
// @this ecx
// @branches 1
// @indirect 0
// @calls 00807100, 00807290
uint32_t clTestModeMenuLicense__dtor_delete_00A0F648(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _p;
    uint32_t t30;
    uint32_t t31;
    uint32_t t32;
    sub_00807100(field<uint32_t>(self, 0x4), field<uint32_t>(self, 0x4), in_edi, in_esi);
    _p = 0x4EC4EC4F * field<uint32_t>(g_00EC29C0, 0x4);
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x4) = (int32_t)(((int32_t)(_p >> 0x20) >> 3 >> 0x1F) + ((int32_t)(_p >> 0x20) >> 3) - (((int32_t)(_p >> 0x20) >> 3 >> 0x1F) + ((int32_t)(_p >> 0x20) >> 3) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1;
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x8) = 2;
    sub_00807290(0x1F1);
    if (g_00EAD0C8 != 0) {
        t30 = field<uint32_t>(g_00EAD0C8, 0x48);
        field<uint32_t>(self, 0x10) = field<uint32_t>(g_00EAD0C8, 0x48);
        t31 = field<uint32_t>(t30, 0x8);
        field<uint32_t>(self, 0x20) = t30 + 12;
        field<uint32_t>(self, 0x18) = t31;
        t32 = gmem<uint32_t>(t30 + 12 + t31 * 4);
        field<uint32_t>(self, 0x24) = t30 + 12 + t31 * 4 + 4;
        field<uint32_t>(self, 0x1c) = t32;
        field<uint32_t>(self, 0x28) = t30 + 12 + t31 * 4 + 4 + t32 * 4;
    }
    field<uint32_t>(self, 0x2c) = 0;
    return 0;
}
// 0x0081E270 - clTestModeMenuLicense__vslot2_00A0F648
// @lift 0081E270
// @this ecx
// @branches 44
// @indirect 0
// @calls 004B9240, 008F1A20, 0081EA60, 004B9780, 00806BD0, 008C68A1
uint32_t clTestModeMenuLicense__vslot2_00A0F648(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_unk = guest_undefined();
    uint32_t t108;
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t t104 = guest_undefined();
    uint32_t t106 = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t105 = guest_undefined();
    uint32_t phi1;
    uint32_t phi7;
    uint32_t ebx_unk = guest_undefined();
    uint32_t fpu_sw = guest_undefined();
    uint32_t t117;
    uint32_t r119;
    uint32_t esp_after_call51 = guest_undefined();
    uint32_t esp_after_call52 = guest_undefined();
    uint32_t esp_after_call53 = guest_undefined();
    uint32_t esp_after_call54 = guest_undefined();
    uint32_t t126;
    uint32_t t125;
    uint32_t edx_unk = guest_undefined();
    uint32_t phi10;
    uint32_t esp_after_call56 = guest_undefined();
    uint32_t r128;
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t _n;
    uint32_t _d;
    double _fp0;
    double _fp1;
    double _fp2;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x24 + 0x20) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x24;
    if (g_00EAD0C8 == 0) goto L_0081E87F;
    t108 = field<uint32_t>(g_00EAD0C8, 0x70);
    field<uint32_t>(esp_unk, 0x14) = field<uint32_t>(g_00EAD0C8, 0x78);
    if (t108 == 0) goto L_0081E87F;
    if (field<uint8_t>(field<uint32_t>(esi_unk, 0xa0), 0x40) == 0) goto L_0081E87F;
    if (field<uint32_t>(esi_unk, 0x94) == 0) goto L_0081E87F;
    if (ecx_unk == 0) goto L_0081E87F;
    if (field<uint8_t>(field<uint32_t>(ecx_unk, 0xa0), 0x40) == 0) goto L_0081E87F;
    if (field<uint32_t>(ecx_unk, 0x94) == 0) goto L_0081E87F;
    field<uint32_t>(esi_unk, 0x4) = 0x1EF;
    if (g_00EAEC58 == 0) {
        if (g_00EAEC58 != 3) {
            sub_004B9240(field<uint32_t>(eax_unk, 0x4d88) + (field<uint32_t>(eax_unk, 0x8) + (field<uint32_t>(eax_unk, 0x4) + field<uint32_t>(eax_unk, 0x4) * 4) * 2) * 4 + 12 + eax_unk, esi_unk, field<uint32_t>(eax_unk, 0x4d88) + (field<uint32_t>(eax_unk, 0x8) + (field<uint32_t>(eax_unk, 0x4) + field<uint32_t>(eax_unk, 0x4) * 4) * 2) * 4 + 12 + eax_unk, 0x163);
            if (field<uint8_t>(field<uint32_t>(esi_unk, 0xa0), 0x40) == 0) goto L_0081E4C5;
            field<uint32_t>(esi_unk, 0x4) = 0x1F0;
            phi1 = gmem<uint32_t>(t104);
            goto L_0081E4A6;
        }
        sub_004B9240(field<uint32_t>(eax_unk, 0x4d88) + (field<uint32_t>(eax_unk, 0x8) + (field<uint32_t>(eax_unk, 0x4) + field<uint32_t>(eax_unk, 0x4) * 4) * 2) * 4 + 12 + eax_unk, esi_unk, field<uint32_t>(eax_unk, 0x4d88) + (field<uint32_t>(eax_unk, 0x8) + (field<uint32_t>(eax_unk, 0x4) + field<uint32_t>(eax_unk, 0x4) * 4) * 2) * 4 + 12 + eax_unk, 0x145);
        if (field<uint8_t>(field<uint32_t>(esi_unk, 0xa0), 0x40) == 0) goto L_0081E4C5;
        field<uint32_t>(esi_unk, 0x4) = 0x1F0;
        phi7 = gmem<uint32_t>(gmem<uint32_t>(t106) + 0x4DB0) + (gmem<uint32_t>(gmem<uint32_t>(t106) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t106) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t106) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t106);
    } else {
        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(eax_unk) + 0x4D88), esi_unk, gmem<uint32_t>(gmem<uint32_t>(eax_unk) + 0x4D88) + (gmem<uint32_t>(gmem<uint32_t>(eax_unk) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(eax_unk) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(eax_unk) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(eax_unk), 0x190, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(eax_unk) + 0x4D70), gmem<uint32_t>(gmem<uint32_t>(eax_unk) + 0x4D68));
        if (field<uint8_t>(field<uint32_t>(esi_unk, 0xa0), 0x40) == 0) goto L_0081E4C5;
        field<uint32_t>(esi_unk, 0x4) = 0x1F0;
        phi1 = gmem<uint32_t>(t105);
        L_0081E4A6:;
        phi7 = field<uint32_t>(phi1, 0x4db0);
    }
    sub_004B9240(phi7, esi_unk);
    L_0081E4C5:;
    field<uint32_t>(esp_unk, 0x1c) = 0x1F2;
    field<uint32_t>(esp_unk, 0x20) = 0x1F3;
    field<uint32_t>(esp_unk, 0x24) = 0x1F4;
    field<uint32_t>(esp_unk, 0xc) = 0x256;
    field<uint32_t>(esp_unk, 0x10) = 0;
    do {
        field<uint32_t>(esp_unk, 0x18) = 0xFFFFFFFF;
        if (ebx_unk == field<uint32_t>(self, 0xb0)) {
            if (!parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) {
            }
            field<uint32_t>(esp_unk, 0x18) = eax_unk;
        }
        if (field<uint8_t>(field<uint32_t>(esi_unk, 0xa0), 0x40) == 0) goto L_0081E583;
        if ((int32_t)ecx_unk >= 0) {
            t117 = field<uint32_t>(esi_unk, 0x94);
            field<uint32_t>(esi_unk, 0x4) = ecx_unk;
            sub_004B9240(gmem<uint32_t>(t117), esi_unk, gmem<uint32_t>(ecx_unk + ecx_unk * 4 + (ecx_unk + ecx_unk * 4) + (ecx_unk + ecx_unk * 4 + (ecx_unk + ecx_unk * 4)) + (ecx_unk + ecx_unk * 4 + (ecx_unk + ecx_unk * 4) + (ecx_unk + ecx_unk * 4 + (ecx_unk + ecx_unk * 4))) + gmem<uint32_t>(t117) * 1 + 0x30) + (gmem<uint32_t>(gmem<uint32_t>(t117) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t117) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t117) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t117), 0x104, gmem<uint32_t>(esp_after_call0 + -20 + 0x20), gmem<uint32_t>(gmem<uint32_t>(t117) + (ecx_unk + ecx_unk * 4 + (ecx_unk + ecx_unk * 4) + (ecx_unk + ecx_unk * 4 + (ecx_unk + ecx_unk * 4)) + (ecx_unk + ecx_unk * 4 + (ecx_unk + ecx_unk * 4) + (ecx_unk + ecx_unk * 4 + (ecx_unk + ecx_unk * 4)))) * 1 + 0x18), gmem<uint32_t>(gmem<uint32_t>(t117) + (ecx_unk + ecx_unk * 4 + (ecx_unk + ecx_unk * 4) + (ecx_unk + ecx_unk * 4 + (ecx_unk + ecx_unk * 4)) + (ecx_unk + ecx_unk * 4 + (ecx_unk + ecx_unk * 4) + (ecx_unk + ecx_unk * 4 + (ecx_unk + ecx_unk * 4)))) * 1 + 0x10), gmem<uint32_t>(esp_after_call0 + -4 + 0x1C), 0, 0);
        }
        _fp0 = field<uint32_t>(esp_unk, 0xc);
        r119 = sub_008F1A20();
        gmem<uint32_t>(esp_after_call51 + 0xC) = r119;
        gmem<uint32_t>(esp_after_call51 + 0x10) = ebx_unk + 1;
    } while ((int32_t)(ebx_unk + 1) < 3);
    sub_0081EA60(esp_after_call0 + -4 + 0x20, esp_after_call0 + -4 + 0x20, 0xA0F634, field<uint32_t>(self, 0x14) + 1);
    sub_004B9240(esi_unk, esp_after_call52 + -28 + 0x38, 0x25C, 0x34, 0, 0, 0xFFFFFFFF, 0, 0);
    sub_0081EA60(esp_after_call53 + -4 + 0x20, esp_after_call53 + -4 + 0x20, 0xA0F634, field<uint32_t>(self, 0x18));
    sub_004B9240(esi_unk, esp_after_call54 + -28 + 0x38, 0x28E, 0x34, 0, 0, 0xFFFFFFFF, 0, 0);
    field<uint32_t>(self, 0x2c) = 0;
    if (field<uint32_t>(self, 0x10) == 0) goto L_0081E6E3;
    t125 = gmem<uint32_t>(field<uint32_t>(self, 0x20) + field<uint32_t>(self, 0x14) * 4 + 0x4);
    t126 = gmem<uint32_t>(field<uint32_t>(self, 0x20) + field<uint32_t>(self, 0x14) * 4);
    field<uint32_t>(esp_unk, 0x10) = gmem<uint32_t>(field<uint32_t>(self, 0x20) + field<uint32_t>(self, 0x14) * 4 + 0x4);
    field<uint32_t>(esp_unk, 0xc) = 0;
    if ((int32_t)t126 < (int32_t)t125) {
        L_0081E647:;
        L_0081E660:;
        if ((uint16_t)(edx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != gmem<uint16_t>(ecx_unk)) goto L_0081E686;
        if ((uint16_t)edx_unk != 0) {
            if ((uint16_t)(edx_unk & 0xFFFF0000 | field<uint16_t>(eax_unk, 0x2) & 0xFFFF) != field<uint16_t>(ecx_unk, 0x2)) goto L_0081E686;
            if ((uint16_t)edx_unk != 0) goto L_0081E660;
        }
        phi10 = 0;
        goto L_0081E68B;
        L_0081E686:;
        phi10 = -4294967295;
        L_0081E68B:;
        if (phi10 == 0) {
            if (field<uint32_t>(esp_unk, 0xc) == 0) goto L_0081E6D3;
            if (eax_unk >= g_00EC1D40 - 1) goto L_0081E6D3;
            gmem<uint32_t>(self + field<uint32_t>(self, 0x2c) * 4 + 0x30) = eax_unk;
            ++field<uint32_t>(self, 0x2c);
            goto L_0081E6D3;
        }
        _fp0 = field<uint32_t>(esp_unk, 0xc);
        r128 = sub_008F1A20();
        sub_004B9780(gmem<uint32_t>(esp_after_call56 + 0x14), esi_unk, r128);
        L_0081E6D3:;
        field<uint32_t>(esp_unk, 0xc) = eax_unk + 1;
        if ((int32_t)(ebx_unk + 1) < (int32_t)field<uint32_t>(esp_unk, 0x10)) goto L_0081E647;
    }
    _fp0 = field<uint32_t>(self, 0xbc);
    _fp0 = _fp0 + field<uint32_t>(self, 0xb4);
    field<uint32_t>(esp_unk, 0x14) = _fp0;
    _fp1 = field<uint32_t>(esp_unk, 0x14);
    field<uint32_t>(self, 0xb4) = _fp1;
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_0081E75D;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    field<uint32_t>(self, 0xb4) = _fp1;
    _fp2 = field<uint32_t>(self, 0xb8);
    field<uint32_t>(self, 0xbc) = _fp2;
    L_0081E722:;
    L_0081E724:;
    if ((field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0x10) == 0) goto L_0081E7C7;
    if ((field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0x10) == 0) goto L_0081E7A3;
    if (field<uint32_t>(self, 0xb0) == 1) goto L_0081E780;
    if (field<uint32_t>(self, 0xb0) != 1) goto L_0081E7C7;
    if (g_00EAD0C8 == 0) goto L_0081E7C7;
    sub_00806BD0(self);
    goto L_0081E7C7;
    L_0081E75D:;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    if (parity8((uint8_t)(((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) goto L_0081E722;
    field<uint32_t>(self, 0xb4) = _fp0;
    _fp1 = field<uint32_t>(self, 0xb8);
    field<uint32_t>(self, 0xbc) = _fp1;
    goto L_0081E724;
    L_0081E780:;
    if (field<uint32_t>(self, 0x14) == 0) {
        field<uint32_t>(self, 0x14) = field<uint32_t>(self, 0x18);
    }
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    --field<uint32_t>(self, 0x14);
    field<uint32_t>(self, 0xb4) = _fp0;
    _fp1 = field<uint32_t>(self, 0xb8);
    field<uint32_t>(self, 0xbc) = _fp1;
    goto L_0081E7C7;
    L_0081E7A3:;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    ++field<uint32_t>(self, 0x14);
    field<uint32_t>(self, 0xb4) = _fp0;
    _fp1 = field<uint32_t>(self, 0xb8);
    field<uint32_t>(self, 0xbc) = _fp1;
    if (field<uint32_t>(self, 0x14) == field<uint32_t>(self, 0x18)) {
        field<uint32_t>(self, 0x14) = 0;
    }
    if ((int32_t)field<uint32_t>(self, 0x8) > 0x14) {
        _n = (field<uint32_t>(self, 0x8) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(self, 0x8);
        if (_n % _d == 0) goto L_0081E7EE;
    }
    if ((uint8_t)(((ecx_unk & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) & 0xFFFFFF00 | (uint8_t)(ecx_unk & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) >> 5 & 0xFF) & 0xFFFFFF00 | (uint8_t)((ecx_unk & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) & 0xFFFFFF00 | (uint8_t)(ecx_unk & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) >> 5 & 0xFF) & 1 & 0xFF) == 0) goto L_0081E819;
    L_0081E7EE:;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    --field<uint32_t>(self, 0xb0);
    field<uint32_t>(self, 0xb4) = _fp0;
    _fp1 = field<uint32_t>(self, 0xb8);
    field<uint32_t>(self, 0xbc) = _fp1;
    if ((int32_t)field<uint32_t>(self, 0xb0) < 0) {
        field<uint32_t>(self, 0xb0) = 2;
    }
    if ((int32_t)field<uint32_t>(self, 0xc) > 0x14) {
        _n = (field<uint32_t>(self, 0xc) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(self, 0xc);
        if (_n % _d == 0) goto L_0081E840;
    }
    if ((uint8_t)(((field<uint32_t>(g_00EC29F4, 0x10) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) & 0xFFFFFF00 | (uint8_t)(field<uint32_t>(g_00EC29F4, 0x10) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) >> 6 & 0xFF) & 0xFFFFFF00 | (uint8_t)((field<uint32_t>(g_00EC29F4, 0x10) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) & 0xFFFFFF00 | (uint8_t)(field<uint32_t>(g_00EC29F4, 0x10) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) >> 6 & 0xFF) & 1 & 0xFF) == 0) goto L_0081E87D;
    L_0081E840:;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    ++field<uint32_t>(self, 0xb0);
    field<uint32_t>(self, 0xb4) = _fp0;
    _fp1 = field<uint32_t>(self, 0xb8);
    field<uint32_t>(self, 0xbc) = _fp1;
    if ((int32_t)field<uint32_t>(self, 0xb0) < 3) goto L_0081E87F;
    field<uint32_t>(self, 0xb0) = 0;
    return sub_008C68A1(gmem<uint32_t>(esp_after_call0 + 12 + 0x20) ^ esp_after_call0 + 12);
    L_0081E87D:;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    L_0081E87F:;
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x2c) ^ esp_after_call0 + 12);
    L_0081E583:;
    L_0081E6E3:;
    L_0081E7C7:;
    L_0081E819:;
}
// 0x0081E8A0 - clTestModeMenuLicense__vslot3_00A0F648
// @lift 0081E8A0
// @this ecx
// @branches 0
// @indirect 0
uint32_t clTestModeMenuLicense__vslot3_00A0F648(uint32_t self)
{
    field<uint32_t>(self, 0x10) = 0;
    return 0;
}
// 0x0081E8B0 - clTestModeMenuLicense__vslot4_00A0F648
// @lift 0081E8B0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00836240, 008C69E3, 008C68A1
uint32_t clTestModeMenuLicense__vslot4_00A0F648(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t esp_after_call15 = guest_undefined();
    uint32_t esp_after_call16 = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t esp_after_call17 = guest_undefined();
    uint32_t esp_after_call18 = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t g_exceptionList;
    double _fp0;
    double _fp1 = guest_undefined();
    double _fp2;
    double _fp3 = guest_undefined();
    gmem<uint32_t>(esp_after_call15 + -12 - 0x48 + 0x40) = g_00A57ABC ^ esp_after_call15 + -12 - 0x48;
    g_exceptionList = esp_after_call15 + -16 + 0x58;
    gmem<uint32_t>(esp_after_call15 + -16 + 0x28) = _fp0;
    gmem<uint32_t>(esp_after_call15 + -16 + 0x2C) = _fp1;
    gmem<uint32_t>(esp_after_call15 + -16 + 0x30) = _fp2;
    gmem<uint32_t>(esp_after_call15 + -16 + 0x38) = _fp2;
    gmem<uint32_t>(esp_after_call15 + -16 + 0x34) = _fp1;
    gmem<uint32_t>(esp_after_call15 + -16 + 0x3C) = _fp3;
    gmem<uint32_t>(esp_after_call15 + -16 + 0x44) = _fp3;
    gmem<uint32_t>(esp_after_call15 + -16 + 0x40) = _fp1;
    gmem<uint32_t>(esp_after_call15 + -16 + 0x48) = _fp1;
    gmem<uint32_t>(esp_after_call15 + -16 + 0x4C) = _fp1;
    gmem<uint32_t>(esp_after_call15 + -16 - 0x10 + 0x70) = 0;
    gmem<uint32_t>(esp_after_call15 + -16 - 0xFFFFFFF0) = g_00A9F374;
    gmem<uint32_t>(esp_after_call15 + -16 - 0x10 + 0x4) = g_00A9F378;
    gmem<uint32_t>(esp_after_call15 + -16 - 0x10 + 0x8) = g_00A9F37C;
    gmem<uint32_t>(esp_after_call15 + -16 - 0x10 + 0xC) = g_00A9F380;
    sub_00836240(g_00EAF4A8, g_00EAF4A8, esp_after_call15 + -4 + 0x3C, 5, g_00A57ABC ^ esp_after_call15 + -12, in_edi, in_esi, in_ebx, g_exceptionList, 0x8F4BD6, 0xFFFFFFFF, a2);
    gmem<uint32_t>(esp_after_call16 + -16 + 0x70) = 0xFFFFFFFF;
    sub_008C69E3(esp_after_call16 + -12 + 0x34, 8, 5, 0x625D90);
    if ((int32_t)field<uint32_t>(self, 0x2c) > 0) {
        do {
            _fp0 = gmem<uint32_t>(edi_unk);
            field<uint32_t>(esp_unk, 0x14) = _fp0;
            field<uint32_t>(esp_unk, 0x18) = _fp1;
            _fp2 = field<uint32_t>(esp_unk, 0x14);
            field<uint32_t>(esp_unk, 0x1c) = _fp2;
            field<uint32_t>(esp_unk, 0x20) = _fp3;
            field<uint32_t>(esp_unk, 0x24) = _fp2;
            field<uint32_t>(esp_unk, 0x60) = 1;
            gmem<uint32_t>(esp_unk - 0xFFFFFFF0) = g_00A9F374;
            gmem<uint32_t>(esp_unk - 0x10 + 0x4) = g_00A9F378;
            gmem<uint32_t>(esp_unk - 0x10 + 0x8) = g_00A9F37C;
            gmem<uint32_t>(esp_unk - 0x10 + 0xC) = g_00A9F380;
            sub_00836240(g_00EAF4A8, g_00EAF4A8, esp_after_call17 + -4 + 0x2C, 2);
            gmem<uint32_t>(esp_after_call18 + -16 + 0x70) = 0xFFFFFFFF;
            sub_008C69E3(esp_after_call18 + -12 + 0x24, 8, 2, 0x625D90);
        } while ((int32_t)(esi_unk + 1) < (int32_t)field<uint32_t>(self, 0x2c));
    }
    g_exceptionList = field<uint32_t>(esp_unk, 0x58);
    return sub_008C68A1(gmem<uint32_t>(esp_after_call0 + 16 + 0x40) ^ esp_after_call0 + 16);
}
    }
}
#include "mkdx/ui/clTestModeMenuTask.h"
