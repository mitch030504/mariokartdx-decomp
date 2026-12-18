// ---------------------------------------------------------------------------
// alias_of_clTestModeMenuUpDateCheck.cpp - reconstructed runtime sources, group "alias_of_clTestModeMenuUpDateCheck" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/alias_of_clTestModeMenuUpDateCheck.h"
namespace mkdx {
    namespace ui {
// 0x0082FD48 - alias_of_clTestModeMenuUpDateCheck__member_0082FA54_0082FD48
// @lift 0082FD48
// @branches 23
// @indirect 0
// @calls 004B9240, 0082FA54, 00849910, 008083E0, 008C68A1
uint32_t alias_of_clTestModeMenuUpDateCheck__member_0082FA54_0082FD48(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a6, uint32_t a2, uint32_t a8, uint32_t a89)
{
    // Offsets reached by the lift but folded away by the flattened
    // call-argument reconstruction:
    //   [ecx+0x4EF8], [ecx+0x4F00], [ecx+0x4228], [ecx+0x4230],
    //   [ecx+0x538], [ecx+0x540], [eax+0x558]
    // Static data: 0x9B5874 (wide string compared at 0x0082FD4F),
    //   0xA17920 (double constant loaded at 0x0082FF1A).
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t phi1;
    uint32_t t146 = guest_undefined();
    uint32_t phi3;
    uint32_t phi4;
    uint32_t esp_unk = guest_undefined();
    uint32_t t159;
    uint32_t esp_after_call38 = guest_undefined();
    uint32_t t164;
    uint32_t t166;
    uint32_t t167;
    uint32_t esp_after_call39 = guest_undefined();
    uint32_t t171;
    uint32_t t172;
    uint32_t t173;
    uint32_t t174;
    uint32_t edi_unk = guest_undefined();
    uint32_t t148 = guest_undefined();
    uint32_t t151 = guest_undefined();
    uint32_t phi6;
    uint32_t t183;
    uint32_t t188;
    uint32_t t193;
    uint32_t esp_after_call0 = guest_undefined();
    double _fp0;
    double _fp2;
    double _fp3;
    double _fp1 = guest_undefined();
    double _fp4;
    (void)d0;
    (void)in_ebx;
    (void)in_esi;
    (void)a6;
    (void)a2;
    (void)a8;
    L_0082FD54:;
    if ((uint16_t)(edx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != gmem<uint16_t>(ecx_unk)) goto L_0082FD7A;
    if ((uint16_t)edx_unk != 0) {
        if ((uint16_t)(edx_unk & 0xFFFF0000 | field<uint16_t>(eax_unk, 0x2) & 0xFFFF) != field<uint16_t>(ecx_unk, 0x2)) goto L_0082FD7A;
        if ((uint16_t)edx_unk != 0) goto L_0082FD54;
    }
    phi1 = 0;
    goto L_0082FD7F;
    L_0082FD7A:;
    phi1 = -4294967295;
    L_0082FD7F:;
    if (phi1 != 0) {
        if (field<uint8_t>(field<uint32_t>(in_edi, 0xa0), 0x40) == 0) goto L_0082FEEC;
        field<uint32_t>(in_edi, 0x4) = 0x1F9;
        phi3 = gmem<uint32_t>(gmem<uint32_t>(t146) + 0x4F18) + (gmem<uint32_t>(gmem<uint32_t>(t146) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t146) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t146) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t146);
        phi4 = in_edi;
    } else {
        goto L_0082FED0;
        L_0082FED0:;
        phi3 = a89;
        phi4 = in_edi;
    }
    sub_004B9240(phi3, phi4, phi3);
    L_0082FEEC:;
    t159 = field<uint32_t>(esp_unk, 0x18) + 1;
    ++field<uint32_t>(esp_unk, 0x18);
    if ((int32_t)t159 < 7) {
    return sub_0082FA54();
    }
    t164 = gmem<uint32_t>(esp_after_call38 + 0x10);
    gmem<uint32_t>(esp_after_call38 + 0x10) = (uint8_t)(gmem<uint32_t>(esp_after_call38 + 0x10) >> 0x10);
    _fp0 = gmem<uint32_t>(esp_after_call38 + 0x10);
    gmem<uint32_t>(esp_after_call38 + 0x10) = (uint8_t)(t164 >> 8);
    gmem<uint32_t>(esp_after_call38 + 0x28) = _fp0;
    _fp2 = gmem<uint32_t>(esp_after_call38 + 0x10);
    t166 = gmem<uint32_t>(esp_after_call38 + 0x28);
    gmem<uint32_t>(esp_after_call38 + 0x10) = (uint8_t)t164;
    gmem<uint32_t>(esp_after_call38 - 0x10 + 0x3C) = _fp2;
    _fp3 = gmem<uint32_t>(esp_after_call38 - 0x10 + 0x20);
    gmem<uint32_t>(esp_after_call38 - 0x10 + 0x20) = t164 >> 0x18;
    t167 = gmem<uint32_t>(esp_after_call38 - 0x10 + 0x3C);
    gmem<uint32_t>(esp_after_call38 - 0xFFFFFFF0) = t166;
    gmem<uint32_t>(esp_after_call38 - 0x10 + 0x4) = t167;
    gmem<uint32_t>(esp_after_call38 + -8 + 0x48) = _fp3;
    _fp4 = gmem<uint32_t>(esp_after_call38 + -8 + 0x28);
    gmem<uint32_t>(esp_after_call38 - 0x10 + 0x8) = gmem<uint32_t>(esp_after_call38 + -8 + 0x48);
    gmem<uint32_t>(esp_after_call38 + -8 + 0x4C) = _fp1;
    gmem<uint32_t>(esp_after_call38 - 0x10 + 0xC) = gmem<uint32_t>(esp_after_call38 + -8 + 0x4C);
    sub_00849910(0x23C, 0xA0EC30, 0);
    gmem<uint32_t>(esp_after_call39 - 0x10 + 0x38) = _fp0;
    t171 = gmem<uint32_t>(esp_after_call39 - 0x10 + 0x38);
    gmem<uint32_t>(esp_after_call39 - 0x10 + 0x3C) = _fp0;
    t172 = gmem<uint32_t>(esp_after_call39 - 0x10 + 0x3C);
    gmem<uint32_t>(esp_after_call39 - 0x10 + 0x40) = _fp0;
    gmem<uint32_t>(esp_after_call39 - 0x10 + 0x44) = _fp0;
    gmem<uint32_t>(esp_after_call39 - 0xFFFFFFF0) = t171;
    t173 = gmem<uint32_t>(esp_after_call39 - 0x10 + 0x40);
    gmem<uint32_t>(esp_after_call39 - 0x10 + 0x4) = t172;
    t174 = gmem<uint32_t>(esp_after_call39 - 0x10 + 0x44);
    gmem<uint32_t>(esp_after_call39 - 0x10 + 0x8) = t173;
    gmem<uint32_t>(esp_after_call39 - 0x10 + 0xC) = t174;
    sub_00849910(0x1F0, 0xA0EE78, 0);
    if (g_00EAEC58 == 0) {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_00830084;
        field<uint32_t>(edi_unk, 0x4) = 0x1A7;
        phi6 = gmem<uint32_t>(t148);
    } else {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_00830084;
        field<uint32_t>(edi_unk, 0x4) = 0x1A7;
        phi6 = gmem<uint32_t>(t151);
    }
    sub_004B9240(field<uint32_t>(phi6, 0x4248), edi_unk, field<uint32_t>(phi6, 0x4248) + (field<uint32_t>(phi6, 0x8) + (field<uint32_t>(phi6, 0x4) + field<uint32_t>(phi6, 0x4) * 4) * 2) * 4 + 12 + phi6);
    L_00830084:;
    if (g_00EAEC58 == 0) goto L_008301FF;
    if (g_00EAEC58 == 3) {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t183 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t183) + 0x530), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t183) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t183) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t183) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t183) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t183), 0x163, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t183) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t183) + 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_008302B7;
        field<uint32_t>(edi_unk, 0x4) = 0x21;
        L_00830136:;
    } else {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t188 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t188) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t188) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t188) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t188) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t188), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t188) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t188) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t188) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t188) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t188), 0x145, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t188) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t188) + 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_008302B7;
        field<uint32_t>(edi_unk, 0x4) = 0x21;
        goto L_00830136;
        L_008301FF:;
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t193 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t193) + 0x530), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t193) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t193) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t193) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t193) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t193), 0x190, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t193) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t193) + 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_008302B7;
        field<uint32_t>(edi_unk, 0x4) = 0x21;
    }
    sub_004B9240(edi_unk);
    L_008302B7:;
    sub_008083E0(field<uint32_t>(esp_unk, 0x3c) + 0x1C);
    if ((field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0x10) == 0) goto L_0083030F;
    if (g_00EAD0C8 == 0) goto L_0083030F;
    if (field<uint32_t>(g_00EAD0C8, 0x38) != 0) {
        L_008302E8:;
        if (field<uint32_t>(esp_unk, 0x3c) != field<uint32_t>(eax_unk, 0x4)) {
            if (field<uint32_t>(eax_unk, 0x10) != 0) goto L_008302E8;
    return sub_008C68A1(gmem<uint32_t>(esp_after_call0 + 12 + 0x1068) ^ esp_after_call0 + 12);
        }
        eax_unk = 3;
    }
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x1074) ^ esp_after_call0 + 12);
    L_0083030F:;
}
    }
}
