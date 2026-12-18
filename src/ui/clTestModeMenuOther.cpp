// ---------------------------------------------------------------------------
// clTestModeMenuOther.cpp - reconstructed runtime sources, group "clTestModeMenuOther" (6 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTestModeMenuOther.h"
namespace mkdx {
    namespace ui {
// 0x008081F0 - helper_clTestModeMenuOther_008081F0
// @lift 008081F0
// @branches 4
// @indirect 0
// @calls 0040FFC0, 00808A20, 00469890, 00469A80, 008C6F7E, 008C6E50, 00807BF0, 008C68A1
uint32_t helper_clTestModeMenuOther_008081F0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r35;
    uint32_t eax_unk = guest_undefined();
    uint32_t r37;
    uint32_t edx_clobber = guest_undefined();
    uint32_t v_m10 = guest_undefined();
    uint32_t v_m14;
    uint32_t g_exceptionList;
    uint32_t v_m21C;
    uint32_t v_m220;
    uint32_t v_m230;
    uint32_t v_m8;
    uint32_t v_m214;
    (void)a2;
    v_m14 = g_00A57ABC ^ frame;
    g_exceptionList = frame - 12;
    v_m21C = 7;
    v_m220 = 0;
    v_m230 = 0;
    sub_0040FFC0(frame - 0x22C, 0xA0E2A0, 0x12, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx);
    v_m8 = 0;
    r35 = sub_00808A20(frame - 0x22C, frame - 0x22C, 1);
    if (r35 != 0xFFFFFFFF) {
        sub_00469890(0, eax_unk + 1, 0);
    }
    r37 = sub_00469A80(0x9B5AD8, 1);
    if (r37 != 0xFFFFFFFF) {
        sub_00469890(eax_unk, 0, 0);
    }
    v_m214 = 0;
    sub_008C6F7E(frame - 0x20E, frame - 0x20E, 0, 0x1FE);
    if (0) goto L_008082CF;
    L_008082CF:;
    sub_008C6E50(0, frame - 0x210, eax_unk, 0);
    sub_00807BF0();
    sub_008C6E50(a0, edx_clobber, 0x100);
    if (0) {
        --g_00EAF02C;
        free(0, 0);
    }
    g_exceptionList = v_m10;
    return sub_008C68A1(g_00A57ABC);
}
// 0x00808A20 - clTestModeMenuOther__helper_00808A20
// @lift 00808A20
// @this ecx
// @branches 9
// @indirect 0
uint32_t sub_00808A20(uint32_t self, uint32_t a0, uint32_t a1)
{
    uint32_t phi2;
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    (void)self;
    if (a1 <= 0) goto L_00808A82;
    if (field<uint32_t>(a0, 0x10) == 0) goto L_00808A82;
    if (field<uint32_t>(a0, 0x14) >= 8) {
    }
    if (field<uint32_t>(a0, 0x14) < 8) {
        phi2 = gmem<uint32_t>(a0);
    } else {
        phi2 = a0;
    }
    if (phi2 < eax_unk + field<uint32_t>(a0, 0x10) * 2) {
        goto L_00808A60;
        L_00808A60:;
        goto L_00808A70;
        L_00808A70:;
        if (gmem<uint16_t>(ecx_unk) == (uint16_t)gmem<uint16_t>(eax_unk)) goto L_00808A8C;
        if (edx_unk != 1) goto L_00808A70;
        if (eax_unk + 2 < eax_unk + field<uint32_t>(a0, 0x10) * 2) goto L_00808A60;
    }
    return eax_unk | 0xFFFFFFFF;
    L_00808A8C:;
    if (field<uint32_t>(a0, 0x14) >= 8) {
        return (int32_t)(eax_unk - gmem<uint32_t>(a0)) >> 1;
    }
    return (int32_t)(eax_unk - a0) >> 1;
    L_00808A82:;
}
// 0x008282A0 - clTestModeMenuOther__dtor_delete_00A0FEB4
// @lift 008282A0
// @this ecx
// @branches 0
// @indirect 0
// @calls 00807100, 00807290, 00807D40, 008081F0
uint32_t clTestModeMenuOther__dtor_delete_00A0FEB4(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _p;
    sub_00807100(field<uint32_t>(self, 0x4), field<uint32_t>(self, 0x4), in_edi, in_esi);
    _p = 0x4EC4EC4F * field<uint32_t>(g_00EC29C0, 0x4);
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x4) = (int32_t)(((int32_t)(_p >> 0x20) >> 3 >> 0x1F) + ((int32_t)(_p >> 0x20) >> 3) - (((int32_t)(_p >> 0x20) >> 3 >> 0x1F) + ((int32_t)(_p >> 0x20) >> 3) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1;
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x8) = 2;
    sub_00807290(0x1D5);
    field<uint32_t>(self, 0x10) = 3;
    field<uint32_t>(self, 0x14) = 0;
    field<uint32_t>(self, 0x18) = 0;
    field<uint32_t>(self, 0x1c) = 0;
    field<uint32_t>(self, 0x20) = 0;
    field<uint32_t>(self, 0x34) = 0;
    field<uint32_t>(self, 0x38) = 0;
    field<uint32_t>(self, 0x3c) = 0;
    field<uint32_t>(self, 0x40) = 0;
    field<uint32_t>(self, 0x2c) = 1;
    field<uint32_t>(self, 0x30) = 1;
    field<uint32_t>(self, 0x24) = 1;
    field<uint32_t>(self, 0x28) = 1;
    field<uint32_t>(self, 0x44) = 4;
    field<uint32_t>(self, 0x60) = 0x140;
    field<uint32_t>(self, 0x64) = 0xD0;
    field<uint32_t>(self, 0x68) = 1;
    sub_00807D40(self + 0x6C, self + 0x6C);
    sub_008081F0(self + 0x26C);
    field<uint32_t>(self, 0x34) = g_00EAEC58;
    field<uint8_t>(self, 0x46c) = 0;
    return g_00EAEC58;
}
// 0x00828360 - clTestModeMenuOther__vslot2_00A0FEB4
// @lift 00828360
// @branches 97
// @indirect 0
// @calls 008C70A0, 00808340, 004B9240, 00421770, 00849910, 00808940, 008C6F7E, 00807BF0, 007B62C0, 006087C0, 00608740, 008083E0, 00806760, 00807D40, 008081F0, 00600F20, 008C68A1, 00806B50
uint32_t clTestModeMenuOther__vslot2_00A0FEB4(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t esp_after_call233 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t __pf__ = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t edx_clobber = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t fpu_sw = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t t606;
    uint32_t t568 = guest_undefined();
    uint32_t t609;
    uint32_t t569 = guest_undefined();
    uint32_t phi1;
    uint32_t ecx_unk = guest_undefined();
    uint32_t esp_after_call238 = guest_undefined();
    uint32_t t615;
    uint32_t t616;
    uint32_t t617;
    uint32_t esp_after_call240 = guest_undefined();
    uint32_t t621;
    uint32_t t622;
    uint32_t t623;
    uint32_t esp_after_call241 = guest_undefined();
    uint32_t esp_after_call242 = guest_undefined();
    uint32_t esp_after_call243 = guest_undefined();
    uint32_t esp_after_call244 = guest_undefined();
    uint32_t esp_after_call245 = guest_undefined();
    uint32_t esp_after_call246 = guest_undefined();
    uint32_t esp_after_call247 = guest_undefined();
    uint32_t esp_after_call248 = guest_undefined();
    uint32_t esp_after_call249 = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t esp_after_call251 = guest_undefined();
    uint32_t esp_after_call253 = guest_undefined();
    uint32_t esp_after_call254 = guest_undefined();
    uint32_t esp_after_call255 = guest_undefined();
    uint32_t r640;
    uint32_t r641;
    uint32_t esp_after_call259 = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t t570 = guest_undefined();
    uint32_t t572 = guest_undefined();
    uint32_t phi4;
    uint32_t t651;
    uint32_t t652;
    uint32_t esp_after_call264 = guest_undefined();
    uint32_t t655;
    uint32_t esp_after_call265 = guest_undefined();
    uint32_t t657;
    uint32_t t659;
    uint32_t esp_after_call230 = guest_undefined();
    uint32_t t587 = guest_undefined();
    uint32_t t580 = guest_undefined();
    uint32_t t574 = guest_undefined();
    uint32_t t576 = guest_undefined();
    uint32_t phi5;
    uint32_t t666;
    uint32_t t667;
    uint32_t esp_after_call267 = guest_undefined();
    uint32_t t670;
    uint32_t esp_after_call268 = guest_undefined();
    uint32_t t672;
    uint32_t t674;
    uint32_t esp_after_call232 = guest_undefined();
    uint32_t t597 = guest_undefined();
    uint32_t t590 = guest_undefined();
    uint32_t phi7;
    uint32_t phi6;
    uint32_t phi9;
    uint32_t esp_after_call270 = guest_undefined();
    uint32_t t598 = guest_undefined();
    uint32_t t599 = guest_undefined();
    uint32_t phi11;
    uint32_t t684;
    uint32_t _p;
    uint32_t esi_unk = guest_undefined();
    uint32_t esp_after_call272 = guest_undefined();
    uint32_t t688;
    uint32_t t689;
    uint32_t t690;
    uint32_t t691;
    uint32_t esp_after_call273 = guest_undefined();
    uint32_t t693;
    uint32_t t695;
    uint32_t t696;
    uint32_t t699;
    uint32_t t702;
    uint32_t esp_after_call274 = guest_undefined();
    uint32_t t706;
    uint32_t t707;
    uint32_t t708;
    uint32_t t709;
    uint32_t t712;
    uint32_t t715;
    uint32_t t718;
    uint32_t t721;
    uint32_t t724;
    uint32_t t727;
    uint32_t t730;
    uint32_t t736;
    uint32_t t734;
    uint32_t _n;
    uint32_t _d;
    uint32_t t744;
    uint32_t t747;
    uint32_t esp_after_call286 = guest_undefined();
    uint32_t t753;
    uint32_t esp_after_call287 = guest_undefined();
    uint32_t r762;
    uint32_t r766;
    uint32_t r771;
    uint32_t esp_after_call301 = guest_undefined();
    uint32_t r776;
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp4;
    (void)in_esi;
    (void)in_edi;
    sub_008C70A0(a3);
    gmem<uint32_t>(esp_after_call233 + 0x1080) = g_00A57ABC ^ esp_after_call233;
    gmem<uint32_t>(esp_after_call233 + -12 + 0x38) = ecx_clobber;
    if (g_00EAD0C8 == 0) goto L_00829AAD;
    if (field<uint32_t>(g_00EAD0C8, 0x70) == 0) goto L_00829AAD;
    if (field<uint8_t>(field<uint32_t>(field<uint32_t>(g_00EAD0C8, 0x70), 0xa0), 0x40) == 0) goto L_00829AAD;
    if (field<uint32_t>(field<uint32_t>(g_00EAD0C8, 0x70), 0x94) == 0) goto L_00829AAD;
    gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x40) = g_00EAF4A4;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x6C) = in_ebx | 0xFFFFFFFF;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x70) = in_ebx | 0xFFFFFFFF;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x74) = in_ebx | 0xFFFFFFFF;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x78) = in_ebx | 0xFFFFFFFF;
    sub_00808340(ecx_clobber + 0x54, ecx_clobber + 0x54);
    if (!__pf__) goto L_008283FC;
    L_008283FC:;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    gmem<uint32_t>(esp_unk + field<uint32_t>(edx_clobber, 0x10) * 4 + 0x68) = eax_unk;
    field<uint32_t>(esp_unk, 0x2c) = 0xFFFF0000;
    if (parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) {
        field<uint32_t>(esp_unk, 0x2c) = 0xFF00FF00;
    }
    if (g_00EAEC58 == 0) {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t606 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x56;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t606) + 0xDA0), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t606) + 0xDA0) + (gmem<uint32_t>(gmem<uint32_t>(t606) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t606) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t606) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t606), 0x1FE, 0x60, gmem<uint32_t>(gmem<uint32_t>(t606) + 0xD88), gmem<uint32_t>(gmem<uint32_t>(t606) + 0xD80), in_ebx | 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0082857C;
        field<uint32_t>(edi_unk, 0x4) = 0x57;
        phi1 = gmem<uint32_t>(t568);
    } else {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t609 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x56;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t609) + 0xDA0), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t609) + 0xDA0) + (gmem<uint32_t>(gmem<uint32_t>(t609) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t609) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t609) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t609), 0x230, 0x60, gmem<uint32_t>(gmem<uint32_t>(t609) + 0xD88), gmem<uint32_t>(gmem<uint32_t>(t609) + 0xD80), in_ebx | 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0082857C;
        field<uint32_t>(edi_unk, 0x4) = 0x57;
        phi1 = gmem<uint32_t>(t569);
    }
    sub_004B9240(field<uint32_t>(phi1, 0xdc8), edi_unk, field<uint32_t>(phi1, 0xdc8) + (field<uint32_t>(phi1, 0x8) + (field<uint32_t>(phi1, 0x4) + field<uint32_t>(phi1, 0x4) * 4) * 2) * 4 + 12 + phi1);
    L_0082857C:;
    sub_00421770(ecx_unk | 0xFFFFFFFF);
    t615 = gmem<uint32_t>(esp_after_call238 + 0x5C);
    gmem<uint32_t>(esp_after_call238 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call238 + 0x58);
    t616 = gmem<uint32_t>(esp_after_call238 - 0x10 + 0x70);
    gmem<uint32_t>(esp_after_call238 - 0x10 + 0x4) = t615;
    t617 = gmem<uint32_t>(esp_after_call238 - 0x10 + 0x74);
    gmem<uint32_t>(esp_after_call238 - 0x10 + 0x8) = t616;
    gmem<uint32_t>(esp_after_call238 - 0x10 + 0xC) = t617;
    sub_00849910(0x60, 0xA0FBB0, 0);
    sub_00421770(0xFF00FF00);
    t621 = gmem<uint32_t>(esp_after_call240 + 0x5C);
    gmem<uint32_t>(esp_after_call240 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call240 + 0x58);
    t622 = gmem<uint32_t>(esp_after_call240 - 0x10 + 0x70);
    gmem<uint32_t>(esp_after_call240 - 0x10 + 0x4) = t621;
    t623 = gmem<uint32_t>(esp_after_call240 - 0x10 + 0x74);
    gmem<uint32_t>(esp_after_call240 - 0x10 + 0x8) = t622;
    gmem<uint32_t>(esp_after_call240 - 0x10 + 0xC) = t623;
    sub_00849910(0x60, 0xA0E980, 0);
    sub_00808940(g_00A7AF18 + 1, esp_after_call241 + -4 + 0x58, 1, 1);
    sub_008C6F7E(esp_after_call242 + -4 + 0x48C, esp_after_call242 + -4 + 0x48C, 0, 0xC00);
    gmem<uint16_t>(esp_after_call243 + -12 + 0x194) = 0;
    sub_008C6F7E(esp_after_call243 + -8 + 0x192, 0, 0xFE);
    gmem<uint16_t>(esp_after_call244 + -12 + 0x394) = 0;
    sub_008C6F7E(0, esp_after_call244 + -8 + 0x392, 0, 0xFE);
    gmem<uint16_t>(esp_after_call245 + -12 + 0x64) = 0;
    gmem<uint32_t>(esp_after_call245 + -12 + 0x66) = 0;
    gmem<uint32_t>(esp_after_call245 + -12 + 0x6A) = 0;
    gmem<uint32_t>(esp_after_call245 + -12 + 0x6E) = 0;
    gmem<uint16_t>(esp_after_call245 + -12 + 0x72) = 0;
    gmem<uint16_t>(esp_after_call245 + -12 + 0x154) = 0;
    sub_008C6F7E(0, esp_after_call245 + -8 + 0x152, 0, 0x3E);
    gmem<uint16_t>(esp_after_call246 + -12 + 0x144) = 0;
    gmem<uint32_t>(esp_after_call246 + -12 + 0x146) = 0;
    gmem<uint32_t>(esp_after_call246 + -12 + 0x14A) = 0;
    gmem<uint32_t>(esp_after_call246 + -12 + 0x14E) = 0;
    gmem<uint16_t>(esp_after_call246 + -12 + 0x152) = 0;
    mbstowcs(esp_after_call246 + -4 + 0x5C, esp_after_call246 + -4 + 0x5C, 0x9B4E90, 3);
    mbstowcs(esp_after_call247 + -4 + 0x14C, 0x9B4E84, 11);
    mbstowcs(esp_after_call248 + -4 + 0x13C, 0x9B4E80, 3);
    wsprintfW(esp_after_call249 + -20 + 0x19C, esp_after_call249 + -20 + 0x19C, 0xA0E2C8, esp_after_call249 + -16 + 0x68, 1, 0x12, esp_after_call249 + -4 + 0x14C, esp_after_call249 + 12 + 0x138);
    do {
    } while ((uint16_t)(edx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != 0);
    sub_00807BF0();
    wsprintfW(esp_after_call251 + -16 + 0x398, 0x9EE70C, 1, 0x12, 0x10, 0x99C71C);
    goto L_00828790;
    L_00828790:;
    if ((uint16_t)(edx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != 0) goto L_00828790;
    sub_00807BF0();
    gmem<uint32_t>(esp_after_call253 + -8 + 0x80) = 0x1DC;
    gmem<uint32_t>(esp_after_call253 + -8 + 0x84) = 0x1DE;
    gmem<uint32_t>(esp_after_call253 + -8 + 0x88) = 0x1DF;
    gmem<uint32_t>(esp_after_call253 + -8 + 0x8C) = 0x1E2;
    gmem<uint32_t>(esp_after_call253 + -8 + 0x90) = 0xFFFFFFFF;
    gmem<uint32_t>(esp_after_call253 + -8 + 0x94) = 0x1E1;
    sub_007B62C0(0xA0E32C, esp_after_call253 + 0x54);
    sub_007B62C0(esp_after_call254 + 0x190, 0xA0E32C, esp_after_call254 + 0x190);
    sub_007B62C0(0xA0FBC0, esp_after_call255 + 0x398);
    r640 = sub_006087C0();
    r641 = sub_00608740(r640);
    sub_007B62C0(0xA0FBD4, r641);
    sub_007B62C0(0xA0E32C, gmem<uint32_t>(esp_after_call259 + 0x44) + 0x6C);
    sub_007B62C0(0xA0E32C, gmem<uint32_t>(esp_after_call259 + 0x44) + 0x26C);
    L_008288A3:;
    goto L_008288B0;
    L_008288B0:;
    if ((uint16_t)(ecx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != 0) goto L_008288B0;
    sub_00807BF0();
    if (ebx_unk != 1) goto L_008288A3;
    field<uint32_t>(esp_unk, 0xf0) = esp_unk + 0x488;
    field<uint32_t>(esp_unk, 0xb4) = esp_unk + 0x688;
    field<uint32_t>(esp_unk, 0xc0) = esp_unk + 0x888;
    field<uint32_t>(esp_unk, 0xfc) = esp_unk + 0x688;
    field<uint32_t>(esp_unk, 0xa8) = esp_unk + 0x488;
    field<uint32_t>(esp_unk, 0xcc) = esp_unk + 0xA88;
    field<uint32_t>(esp_unk, 0xd8) = esp_unk + 0xC88;
    field<uint32_t>(esp_unk, 0x108) = esp_unk + 0x888;
    field<uint32_t>(esp_unk, 0xb8) = 0x240;
    field<uint32_t>(esp_unk, 0xc4) = 0x240;
    field<uint32_t>(esp_unk, 0xd0) = 0x240;
    field<uint32_t>(esp_unk, 0xd4) = 0x186;
    field<uint32_t>(esp_unk, 0xdc) = 0x240;
    field<uint32_t>(esp_unk, 0xe0) = 0x138;
    field<uint32_t>(esp_unk, 0xe4) = esp_unk + 0xE88;
    field<uint32_t>(esp_unk, 0xe8) = 0x240;
    field<uint32_t>(esp_unk, 0x100) = 0x240;
    field<uint32_t>(esp_unk, 0x10c) = 0x240;
    field<uint32_t>(esp_unk, 0x118) = 0x240;
    field<uint32_t>(esp_unk, 0x11c) = 0x186;
    field<uint32_t>(esp_unk, 0x124) = 0x240;
    field<uint32_t>(esp_unk, 0x128) = 0x138;
    field<uint32_t>(esp_unk, 0x130) = 0x240;
    field<uint32_t>(esp_unk, 0x114) = esp_unk + 0xA88;
    field<uint32_t>(esp_unk, 0xac) = 0x2F4;
    field<uint32_t>(esp_unk, 0xb0) = 0x9C;
    field<uint32_t>(esp_unk, 0xbc) = 0x104;
    field<uint32_t>(esp_unk, 0xc8) = 0x11E;
    field<uint32_t>(esp_unk, 0xec) = 0x152;
    field<uint32_t>(esp_unk, 0xf4) = 0x2C7;
    field<uint32_t>(esp_unk, 0xf8) = 0x9C;
    field<uint32_t>(esp_unk, 0x104) = 0x104;
    field<uint32_t>(esp_unk, 0x110) = 0x11E;
    field<uint32_t>(esp_unk, 0x120) = esp_unk + 0xC88;
    field<uint32_t>(esp_unk, 0x12c) = esp_unk + 0xE88;
    field<uint32_t>(esp_unk, 0x134) = 0x152;
    field<uint32_t>(esp_unk, 0x30) = g_00EAF4A4;
    do {
        if (g_00EAEC58 == 0) {
            if (eax_unk == 0xFFFFFFFF) goto L_00828B41;
            if (ebx_unk != 0) {
                if (field<uint8_t>(edx_unk, 0x40) == (uint8_t)ebx_unk) goto L_00828B41;
                field<uint32_t>(edi_unk, 0x4) = 0x1DC;
                phi4 = gmem<uint32_t>(gmem<uint32_t>(t570) + 0x4A90);
            } else {
                if (field<uint8_t>(edx_unk, 0x40) == 0) goto L_00828B41;
                if (eax_unk < 0) goto L_00828B41;
                field<uint32_t>(edi_unk, 0x4) = eax_unk;
                gmem<uint32_t>(esp_after_call0 + -8 + 0x3C) = esp_after_call0 + -8 + (ebx_unk + ebx_unk * 2) * 4 + 0xF8;
                phi4 = t572;
            }
            sub_004B9240(phi4, edi_unk, edx_unk);
            L_00828B41:;
            t651 = gmem<uint32_t>(esp_after_call0 + -16 + (ebx_unk + ebx_unk * 2) * 4 + 0x100);
            t652 = gmem<uint32_t>(esp_after_call0 + -16 + (ebx_unk + ebx_unk * 2) * 4 + 0x104);
            gmem<uint32_t>(esp_after_call0 + -24 + 0x2C) = gmem<uint32_t>(esp_after_call0 + -16 + (ebx_unk + ebx_unk * 2) * 4 + 0x104);
            gmem<uint32_t>(esp_after_call0 + -36 + 0x58) = t651;
            sub_004B9240(t652 + 0x4B, edi_unk, t651, t652 + 0x4B, gmem<uint32_t>(esp_after_call0 + -16 + (ebx_unk + ebx_unk * 2) * 4 + 0x108), 0, 0, 0xFFFFFFFF, 0, 0);
            t655 = gmem<uint32_t>(esp_after_call264 + 0x34);
            gmem<uint32_t>(esp_after_call264 + 0x40) = _fp0;
            gmem<uint32_t>(esp_after_call264 + -4 + 0x48) = _fp0;
            gmem<uint32_t>(esp_after_call264 + -8 + 0x50) = _fp0;
            gmem<uint32_t>(esp_after_call264 + -12 + 0x58) = _fp0;
            WideCharToMultiByte(t655, 0, 0, t655, 0xFFFFFFFF, esp_after_call264 + -12 + 0x294, 0x100, 0, 0);
            t657 = gmem<uint32_t>(esp_after_call265 + 0x44);
            gmem<uint32_t>(esp_after_call265 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call265 + 0x40);
            t659 = gmem<uint32_t>(esp_after_call265 - 0x10 + 0x58);
            gmem<uint32_t>(esp_after_call265 - 0x10 + 0x4) = t657;
            gmem<uint32_t>(esp_after_call265 - 0x10 + 0x8) = t659;
            phi6 = esp_after_call230 - 0x10;
            phi7 = t587;
            phi9 = t580;
        } else {
            if (eax_unk == 0xFFFFFFFF) goto L_00828CB7;
            if (ebx_unk != 0) {
                if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == (uint8_t)ebx_unk) goto L_00828CB7;
                field<uint32_t>(edi_unk, 0x4) = 0x1DC;
                phi5 = gmem<uint32_t>(gmem<uint32_t>(t574) + 0x4A90);
            } else {
                if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_00828CB7;
                if ((int32_t)eax_unk < 0) goto L_00828CB7;
                field<uint32_t>(edi_unk, 0x4) = eax_unk;
                gmem<uint32_t>(esp_after_call0 + -8 + 0x1C) = esp_after_call0 + -8 + (ebx_unk + ebx_unk * 2) * 4 + 0xB0;
                phi5 = t576;
            }
            sub_004B9240(phi5, edi_unk, edx_unk);
            L_00828CB7:;
            t666 = gmem<uint32_t>(esp_after_call0 + -16 + (ebx_unk + ebx_unk * 2) * 4 + 0xB8);
            t667 = gmem<uint32_t>(esp_after_call0 + -16 + (ebx_unk + ebx_unk * 2) * 4 + 0xBC);
            gmem<uint32_t>(esp_after_call0 + -36 + 0x58) = gmem<uint32_t>(esp_after_call0 + -16 + (ebx_unk + ebx_unk * 2) * 4 + 0xBC);
            gmem<uint32_t>(esp_after_call0 + -36 + 0x38) = t666;
            sub_004B9240(t667, edi_unk, gmem<uint32_t>(esp_after_call0 + -16 + (ebx_unk + ebx_unk * 2) * 4 + 0xB8), gmem<uint32_t>(esp_after_call0 + -16 + (ebx_unk + ebx_unk * 2) * 4 + 0xBC), gmem<uint32_t>(esp_after_call0 + -16 + (ebx_unk + ebx_unk * 2) * 4 + 0xC0), 0, 0, 0xFFFFFFFF, 0, 0);
            t670 = gmem<uint32_t>(esp_after_call267 + 0x14);
            gmem<uint32_t>(esp_after_call267 + 0x18) = _fp0;
            gmem<uint32_t>(esp_after_call267 + -4 + 0x20) = _fp0;
            gmem<uint32_t>(esp_after_call267 + -8 + 0x28) = _fp0;
            gmem<uint32_t>(esp_after_call267 + -12 + 0x30) = _fp0;
            WideCharToMultiByte(t670, 0, 0, t670, 0xFFFFFFFF, esp_after_call267 + -12 + 0x294, 0x100, 0, 0);
            t672 = gmem<uint32_t>(esp_after_call268 + 0x1C);
            gmem<uint32_t>(esp_after_call268 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call268 + 0x18);
            t674 = gmem<uint32_t>(esp_after_call268 - 0x10 + 0x30);
            gmem<uint32_t>(esp_after_call268 - 0x10 + 0x4) = t672;
            gmem<uint32_t>(esp_after_call268 - 0x10 + 0x8) = t674;
            phi6 = esp_after_call232 - 0x10;
            phi7 = t597;
            phi9 = t590;
        }
        field<uint32_t>(phi6, 0xc) = phi7;
        sub_00849910(phi9);
    } while ((int32_t)(ebx_unk + 1) < 6);
    sub_008083E0(field<uint32_t>(esp_unk, 0x38) + 0x60);
    gmem<uint32_t>(esp_after_call270 + 0x58) = 0x1D6;
    gmem<uint32_t>(esp_after_call270 + 0x5C) = 0x1D7;
    gmem<uint32_t>(esp_after_call270 + 0x60) = 0x1D8;
    gmem<uint32_t>(esp_after_call270 + 0x64) = 0x1D9;
    if (field<uint32_t>(field<uint32_t>(esp_unk, 0x38), 0x14) == 0) {
        if (eax_unk != 0) goto L_00828DB3;
        goto L_00828DB3;
    }
    if (eax_unk != 0) goto L_00828DB3;
    L_00828DB3:;
    if (g_00EAEC58 == 0) {
        if (field<uint8_t>(edx_unk, 0x40) == 0) goto L_00828E61;
        if (eax_unk < 0) goto L_00828E61;
        field<uint32_t>(edi_unk, 0x4) = eax_unk;
        phi11 = gmem<uint32_t>(t598);
    } else {
        if (field<uint8_t>(edx_unk, 0x40) == 0) goto L_00828E61;
        if (eax_unk < 0) goto L_00828E61;
        field<uint32_t>(edi_unk, 0x4) = eax_unk;
        phi11 = gmem<uint32_t>(t599);
    }
    sub_004B9240(phi11, edi_unk, gmem<uint32_t>(phi11 + eax_unk * 1 + 0x30) + (field<uint32_t>(phi11, 0x8) + (field<uint32_t>(phi11, 0x4) + field<uint32_t>(phi11, 0x4) * 4) * 2) * 4 + 12 + phi11);
    L_00828E61:;
    t684 = field<uint32_t>(field<uint32_t>(esp_unk, 0x3c), 0x11c04);
    field<uint32_t>(esp_unk, 0x18) = _fp0;
    field<uint32_t>(esp_unk, 0x1c) = _fp0;
    field<uint32_t>(esp_unk, 0x20) = _fp0;
    field<uint32_t>(esp_unk, 0x24) = _fp0;
    if (t684 >= 0x100) goto L_00828F47;
    if (field<uint32_t>(g_00EC29C0, 0x4) < 0x128) goto L_00828F47;
    if ((int32_t)field<uint32_t>(g_00EC29C0, 0x8) >= 0x1BA) {
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(_p + esi_unk * 1 + 0x4) = 0x128;
        _p = field<uint32_t>(esi_unk, 0x11c04) * 0x11C;
        gmem<uint32_t>(_p + esi_unk * 1 + 0x8) = 0x1BA;
        _p = field<uint32_t>(esi_unk, 0x11c04) * 0x11C;
        strcpy_s(_p, _p + esi_unk * 1 + 12, 0x100, 0xA0FBE8);
        _p = field<uint32_t>(esi_unk, 0x11c04) * 0x11C;
        t688 = gmem<uint32_t>(esp_after_call272 + 0x28);
        gmem<uint32_t>(_p + esi_unk * 1 + 0x10C) = gmem<uint32_t>(esp_after_call272 + 0x24);
        t689 = gmem<uint32_t>(esp_after_call272 + 0x2C);
        gmem<uint32_t>(_p + esi_unk * 1 + 0x10C + 0x4) = t688;
        t690 = gmem<uint32_t>(esp_after_call272 + 0x30);
        gmem<uint32_t>(_p + esi_unk * 1 + 0x10C + 0x8) = t689;
        gmem<uint32_t>(_p + esi_unk * 1 + 0x10C + 0xC) = t690;
        _p = (field<uint32_t>(esi_unk, 0x11c04) + 1) * 0x11C;
        gmem<uint32_t>(_p + esi_unk * 1) = 0;
        ++field<uint32_t>(esi_unk, 0x11c04);
    }
    _fp3 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    t691 = field<uint32_t>(esi_unk, 0x11c04);
    field<uint32_t>(esp_unk, 0x14) = _fp1;
    _fp2 = field<uint32_t>(esp_unk, 0x14);
    field<uint32_t>(esp_unk, 0x18) = _fp2;
    field<uint32_t>(esp_unk, 0x20) = _fp2;
    field<uint32_t>(esp_unk, 0x1c) = _fp3;
    field<uint32_t>(esp_unk, 0x24) = _fp3;
    if (t691 >= 0x100) goto L_00829035;
    if (field<uint32_t>(g_00EC29C0, 0x4) < 0x178) goto L_00829035;
    if ((int32_t)field<uint32_t>(g_00EC29C0, 0x8) >= 0x1BA) {
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(_p + esi_unk * 1 + 0x4) = 0x178;
        _p = field<uint32_t>(esi_unk, 0x11c04) * 0x11C;
        gmem<uint32_t>(_p + esi_unk * 1 + 0x8) = 0x1BA;
        _p = field<uint32_t>(esi_unk, 0x11c04) * 0x11C;
        strcpy_s(_p, _p + esi_unk * 1 + 12, 0x100, 0xA0FBF4);
        _p = field<uint32_t>(esi_unk, 0x11c04) * 0x11C;
        t693 = gmem<uint32_t>(esp_after_call273 + 0x28);
        gmem<uint32_t>(_p + esi_unk * 1 + 0x10C) = gmem<uint32_t>(esp_after_call273 + 0x24);
        t695 = gmem<uint32_t>(esp_after_call273 + 0x2C);
        gmem<uint32_t>(_p + esi_unk * 1 + 0x10C + 0x4) = t693;
        t696 = gmem<uint32_t>(esp_after_call273 + 0x30);
        gmem<uint32_t>(_p + esi_unk * 1 + 0x10C + 0x8) = t695;
        gmem<uint32_t>(_p + esi_unk * 1 + 0x10C + 0xC) = t696;
        _p = (field<uint32_t>(esi_unk, 0x11c04) + 1) * 0x11C;
        gmem<uint32_t>(_p + esi_unk * 1) = 0;
        ++field<uint32_t>(esi_unk, 0x11c04);
    }
    field<uint32_t>(esp_unk, 0x7c) = 0x128;
    field<uint32_t>(esp_unk, 0x88) = 0x128;
    field<uint32_t>(esp_unk, 0x94) = 0x128;
    field<uint32_t>(esp_unk, 0xa0) = 0x128;
    field<uint32_t>(esp_unk, 0x78) = 0xA0FBFC;
    field<uint32_t>(esp_unk, 0x98) = _p;
    field<uint32_t>(esp_unk, 0x80) = 0x1BA;
    field<uint32_t>(esp_unk, 0x84) = 0xA0FC08;
    field<uint32_t>(esp_unk, 0x8c) = 0x1EE;
    field<uint32_t>(esp_unk, 0x90) = 0xA0FC18;
    field<uint32_t>(esp_unk, 0x9c) = 0xA0F4D4;
    field<uint32_t>(esp_unk, 0xa4) = _p;
    field<uint32_t>(esp_unk, 0x2c) = 0;
    field<uint32_t>(esp_unk, 0x30) = esp_unk + 0x80;
    do {
        if (field<uint8_t>(ebx_unk, 0x46c) == 0) {
            if (eax_unk == 1) goto L_008291A1;
        }
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        t699 = gmem<uint32_t>(esp_unk + field<uint32_t>(esp_unk, 0x2c) * 4 + 0x68);
        field<uint32_t>(esp_unk, 0x14) = (uint8_t)(gmem<uint32_t>(esp_unk + field<uint32_t>(esp_unk, 0x2c) * 4 + 0x68) >> 0x10);
        _fp0 = field<uint32_t>(esp_unk, 0x14);
        t702 = field<uint32_t>(esp_unk, 0x30);
        field<uint32_t>(esp_unk, 0x14) = (uint8_t)(t699 >> 8);
        field<uint32_t>(esp_unk, 0x18) = _fp0;
        _fp2 = field<uint32_t>(esp_unk, 0x14);
        gmem<uint32_t>(esp_after_call0 + -4 + 0x18) = (uint8_t)t699;
        gmem<uint32_t>(esp_after_call0 + -12 + 0x28) = _fp2;
        _fp3 = gmem<uint32_t>(esp_after_call0 + -12 + 0x20);
        gmem<uint32_t>(esp_after_call0 + -16 + 0x24) = t699 >> 0x18;
        gmem<uint32_t>(esp_after_call0 + -28 + 0x3C) = _fp3;
        _fp4 = gmem<uint32_t>(esp_after_call0 + -32 + 0x34);
        gmem<uint32_t>(esp_after_call0 + -32 + 0x44) = _fp1;
        WideCharToMultiByte((uint8_t)t699, 0, 0, field<uint32_t>(t702, 0xfffffff8), 0xFFFFFFFF, esp_after_call0 + -12 + 0x294, 0x100, 0, 0);
        t706 = gmem<uint32_t>(esp_after_call274 + 0x1C);
        gmem<uint32_t>(esp_after_call274 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call274 + 0x18);
        t707 = gmem<uint32_t>(esp_after_call274 - 0x10 + 0x30);
        gmem<uint32_t>(esp_after_call274 - 0x10 + 0x4) = t706;
        t708 = gmem<uint32_t>(esp_after_call274 - 0x10 + 0x34);
        gmem<uint32_t>(esp_after_call274 - 0x10 + 0x8) = t707;
        t709 = gmem<uint32_t>(t702);
        gmem<uint32_t>(esp_after_call274 - 0x10 + 0xC) = t708;
        sub_00849910(t709, esp_after_call274 + -4 + 0x29C, 0);
        L_008291A1:;
        field<uint32_t>(esp_unk, 0x30) += 12;
        field<uint32_t>(esp_unk, 0x2c) = eax_unk + 1;
    } while (eax_unk + 1 < 4);
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    if (gmem<uint32_t>(ebx_unk + field<uint32_t>(ebx_unk, 0x10) * 4 + 0x14) == 1) {
        gmem<uint32_t>(esp_unk + field<uint32_t>(ebx_unk, 0x10) * 4 + 0x68) = 0xFFFF0000;
    }
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
        t712 = field<uint32_t>(edi_unk, 0x94);
        field<uint32_t>(edi_unk, 0x4) = 0x1E4;
        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t712) + 0x4BD0) + (gmem<uint32_t>(gmem<uint32_t>(t712) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t712) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t712) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t712), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t712) + 0x4BD0) + (gmem<uint32_t>(gmem<uint32_t>(t712) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t712) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t712) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t712), 0x128, gmem<uint32_t>(esp_after_call0 + -16 + 0xA8), gmem<uint32_t>(gmem<uint32_t>(t712) + 0x4BB8), gmem<uint32_t>(gmem<uint32_t>(t712) + 0x4BB0), field<uint32_t>(esp_unk, 0x70), 0, 0);
    }
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
        t715 = field<uint32_t>(edi_unk, 0x94);
        field<uint32_t>(edi_unk, 0x4) = 0x1E5;
        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t715) + 0x4BF8) + (gmem<uint32_t>(gmem<uint32_t>(t715) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t715) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t715) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t715), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t715) + 0x4BF8) + (gmem<uint32_t>(gmem<uint32_t>(t715) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t715) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t715) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t715), 0x128, gmem<uint32_t>(esp_after_call0 + -16 + 0xB4), gmem<uint32_t>(gmem<uint32_t>(t715) + 0x4BE0), gmem<uint32_t>(gmem<uint32_t>(t715) + 0x4BD8), field<uint32_t>(esp_unk, 0x74), 0, 0);
    }
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
        t718 = field<uint32_t>(edi_unk, 0x94);
        field<uint32_t>(edi_unk, 0x4) = 0x1E3;
        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t718) + 0x4BA8), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t718) + 0x4BA8) + (gmem<uint32_t>(gmem<uint32_t>(t718) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t718) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t718) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t718), 0x128, 0x1BA, gmem<uint32_t>(gmem<uint32_t>(t718) + 0x4B90), gmem<uint32_t>(gmem<uint32_t>(t718) + 0x4B88), field<uint32_t>(esp_unk, 0x68), 0, 0);
    }
    if (field<uint8_t>(ebx_unk, 0x46c) == 0) goto L_00829353;
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
        t721 = field<uint32_t>(edi_unk, 0x94);
        field<uint32_t>(edi_unk, 0x4) = 0x1E6;
        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t721) + 0x4C20), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t721) + 0x4C20) + (gmem<uint32_t>(gmem<uint32_t>(t721) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t721) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t721) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t721), 0x128, 0x1EE, gmem<uint32_t>(gmem<uint32_t>(t721) + 0x4C08), gmem<uint32_t>(gmem<uint32_t>(t721) + 0x4C00), field<uint32_t>(esp_unk, 0x6c), 0, 0);
    }
    if (g_00EAEC58 == 0) goto L_008294D3;
    if (g_00EAEC58 == 3) {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t724 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t724) + 0x530), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t724) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t724) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t724) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t724) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t724), 0x163, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t724) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t724) + 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0082958B;
        field<uint32_t>(edi_unk, 0x4) = 0x21;
        L_0082940A:;
    } else {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t727 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t727) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t727) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t727) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t727) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t727), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t727) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t727) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t727) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t727) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t727), 0x145, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t727) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t727) + 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0082958B;
        field<uint32_t>(edi_unk, 0x4) = 0x21;
        goto L_0082940A;
        L_008294D3:;
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t730 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t730) + 0x530), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t730) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t730) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t730) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t730) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t730), 0x190, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t730) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t730) + 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0082958B;
        field<uint32_t>(edi_unk, 0x4) = 0x21;
    }
    sub_004B9240(edi_unk);
    L_0082958B:;
    t734 = field<uint32_t>(ebx_unk, 0x8);
    t736 = ((edx_unk & 0xFFFFFF00 | (uint8_t)field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) & 0xFFFFFF00 | (uint8_t)(edx_unk & 0xFFFFFF00 | (uint8_t)field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) >> 5 & 0xFF) & 0xFFFFFF00 | (uint8_t)((edx_unk & 0xFFFFFF00 | (uint8_t)field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) & 0xFFFFFF00 | (uint8_t)(edx_unk & 0xFFFFFF00 | (uint8_t)field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) >> 5 & 0xFF) & 1 & 0xFF;
    field<uint8_t>(esp_unk, 0x12) = 0;
    field<uint8_t>(esp_unk, 0x11) = 0;
    field<uint8_t>(esp_unk, 0x13) = (uint8_t)t736;
    if ((int32_t)t734 > 0x14) {
        if (_n % _d == 0) goto L_008295CC;
    }
    if ((uint8_t)edx_unk == 0) {
        L_008295CC:;
        field<uint32_t>(ebx_unk, 0x54) = _fp0;
        _fp1 = field<uint32_t>(ebx_unk, 0x58);
        field<uint32_t>(ebx_unk, 0x5c) = _fp1;
    } else {
        if ((int32_t)field<uint32_t>(ebx_unk, 0xc) > 0x14) {
            _n = (field<uint32_t>(ebx_unk, 0xc) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(ebx_unk, 0xc);
            if (_n % _d == 0) goto L_008295F9;
        }
        if ((uint8_t)ecx_unk == 0) goto L_00829609;
        L_008295F9:;
        field<uint8_t>(esp_unk, 0x11) = 1;
        field<uint32_t>(ebx_unk, 0x54) = _fp0;
        _fp1 = field<uint32_t>(ebx_unk, 0x58);
        field<uint32_t>(ebx_unk, 0x5c) = _fp1;
        L_00829609:;
    }
    if (gmem<uint32_t>(ebx_unk + field<uint32_t>(ebx_unk, 0x10) * 4 + 0x14) == 1) {
        if ((uint8_t)ecx_unk == 0) goto L_00829638;
        ++gmem<uint32_t>(ebx_unk + field<uint32_t>(ebx_unk, 0x10) * 4 + 0x34);
        if (gmem<uint32_t>(ebx_unk + field<uint32_t>(ebx_unk, 0x10) * 4 + 0x34) >= gmem<uint32_t>(ebx_unk + field<uint32_t>(ebx_unk, 0x10) * 4 + 0x44)) {
            gmem<uint32_t>(ebx_unk + field<uint32_t>(ebx_unk, 0x10) * 4 + 0x34) = 0;
        }
        if (field<uint8_t>(esp_unk, 0x11) == 0) goto L_008296C8;
        --gmem<uint32_t>(ebx_unk + field<uint32_t>(ebx_unk, 0x10) * 4 + 0x34);
        if ((int32_t)gmem<uint32_t>(ebx_unk + field<uint32_t>(ebx_unk, 0x10) * 4 + 0x34) >= 0) goto L_008296C8;
        gmem<uint32_t>(ebx_unk + field<uint32_t>(ebx_unk, 0x10) * 4 + 0x34) = gmem<uint32_t>(ebx_unk + field<uint32_t>(ebx_unk, 0x10) * 4 + 0x44) - 1;
        goto L_008296C8;
    }
    if ((uint8_t)ecx_unk == 0) goto L_00829695;
    t744 = ecx_unk & 0xFFFFFF00 | field<uint8_t>(ebx_unk, 0x46c) & 0xFF;
    --field<uint32_t>(ebx_unk, 0x10);
    if ((uint8_t)t744 != 0) goto L_00829681;
    if (eax_unk == 1) {
        field<uint32_t>(ebx_unk, 0x10) = 0;
    }
    if (field<uint32_t>(ebx_unk, 0x10) < ((uint8_t)ecx_unk == 0 & 0xFF) + 1) {
        field<uint32_t>(ebx_unk, 0x10) = 3;
    }
    if (field<uint8_t>(esp_unk, 0x11) == 0) goto L_008296C8;
    ++field<uint32_t>(ebx_unk, 0x10);
    if ((uint8_t)(eax_unk & 0xFFFFFF00 | field<uint8_t>(ebx_unk, 0x46c) & 0xFF) != 0) goto L_008296B7;
    if (field<uint32_t>(ebx_unk, 0x10) == 1) {
        field<uint32_t>(ebx_unk, 0x10) = 2;
    }
    if ((int32_t)field<uint32_t>(ebx_unk, 0x10) >= 4) {
        field<uint32_t>(ebx_unk, 0x10) = ((uint8_t)eax_unk == 0 & 0xFF) + 1;
    }
    if ((field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0x10) == 0) goto L_00829AAD;
    if (field<uint32_t>(ebx_unk, 0x14) == 1) {
        t747 = field<uint32_t>(ebx_unk, 0x34);
        g_00EAEC58 = field<uint32_t>(ebx_unk, 0x34);
        g_00EAD0F4 = t747;
        g_00EAFA00 = t747;
        sub_00806760(g_00EAD0C8);
        field<uint32_t>(ebx_unk, 0x14) = 0;
        sub_00807D40(ebx_unk + 0x6C);
        sub_008081F0(ebx_unk + 0x26C);
        t753 = ebx_unk & 0xFFFFFF00 | field<uint8_t>(ebx_unk, 0x34) & 0xFF;
        gmem<uint8_t>(esp_after_call286 + 4 + 0x11) = 3;
        gmem<uint8_t>(esp_after_call286 + 4 + 0x13) = (uint8_t)t753;
        gmem<uint8_t>(esp_after_call286 + 4 + 0x12) = 0;
        if ((uint8_t)t753 != 0) goto L_00829749;
        L_00829749:;
        if (gmem<uint8_t>(edx_unk) <= 3) goto L_00829752;
        L_00829752:;
        field<uint8_t>(field<uint32_t>(eax_unk, 0x34), 0x17) = (uint8_t)(edx_unk & 0xFFFFFF00 | gmem<uint8_t>(edx_unk) & 0xFF);
        sub_00600F20(field<uint32_t>(g_00EC2A08, 0x190) + 0x30);
    return sub_008C68A1(gmem<uint32_t>(esp_after_call287 + 12 + 0x1080) ^ esp_after_call287 + 12);
    }
    ++gmem<uint32_t>(ebx_unk + field<uint32_t>(ebx_unk, 0x10) * 4 + 0x14);
    if (gmem<uint32_t>(ebx_unk + field<uint32_t>(ebx_unk, 0x10) * 4 + 0x14) >= gmem<uint32_t>(ebx_unk + field<uint32_t>(ebx_unk, 0x10) * 4 + 0x24)) {
        gmem<uint32_t>(ebx_unk + field<uint32_t>(ebx_unk, 0x10) * 4 + 0x14) = 0;
    }
    if (field<uint32_t>(ebx_unk, 0x10) != 3) goto L_008297C9;
    if (g_00EAD0C8 == 0) goto L_008297C9;
    if (field<uint32_t>(g_00EAD0C8, 0x38) == 0) goto L_008297C9;
    L_008297B5:;
    if (ebx_unk != field<uint32_t>(eax_unk, 0x4)) {
        if (field<uint32_t>(eax_unk, 0x10) != 0) goto L_008297B5;
        goto L_008297C9;
    }
    eax_unk = 3;
    L_008297C9:;
    if (field<uint32_t>(ebx_unk, 0x10) != 2) goto L_00829938;
    ++g_00EAF02C;
    r762 = malloc(0x5C);
    if (r762 == 0) {
        ChangeDisplaySettingsW(eax_unk, eax_unk);
        sprintf(g_00EAF02C, 0xEAB8A0, 0xA10178, 0x5C, g_00EAF02C);
        MessageBoxA(esi_unk, 0xEAB8A0, 0xA10168, 0x51000);
        goto L_00829938;
    }
    ++g_00EAF02C;
    esi_unk = 0xA0E14C;
    r766 = malloc(0x24);
    if (r766 != 0) {
        ChangeDisplaySettingsW(eax_unk, eax_unk);
        sprintf(0xEAB8A0, 0xA10178, 0x24, g_00EAF02C);
        MessageBoxA(0, 0xEAB8A0, 0xA10168, 0x51000);
        L_0082988B:;
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(esi_unk, 0x4) = eax_unk;
        field<uint32_t>(esi_unk, 0x8) = 0;
        field<uint32_t>(esi_unk, 0xc) = 0;
        esi_unk = 0xA0F450;
        field<uint32_t>(esi_unk, 0x10) = 2;
        field<uint32_t>(esi_unk, 0x38) = _fp0;
        field<uint32_t>(esi_unk, 0x3c) = _fp1;
        field<uint32_t>(esi_unk, 0x40) = _fp1;
        if (g_00EAEC58 == 0) goto L_008298FF;
        g_00A5CAC0 = 15;
        g_00A5CAC4 = 0x1A;
        field<uint32_t>(esi_unk, 0x44) = 0xFF;
        field<uint32_t>(esi_unk, 0x48) = 0x208;
    } else {
        field<uint32_t>(eax_unk, 0x18) = _fp0;
        field<uint32_t>(eax_unk, 0x1c) = _fp1;
        field<uint32_t>(eax_unk, 0x20) = _fp1;
        eax_unk = 0;
        field<uint32_t>(eax_unk, 0x4) = 0;
        field<uint32_t>(eax_unk, 0x8) = 0;
        field<uint32_t>(eax_unk, 0xc) = 0;
        field<uint32_t>(eax_unk, 0x10) = 0;
        field<uint8_t>(eax_unk, 0x14) = 1;
        goto L_0082988B;
        L_008298FF:;
        field<uint32_t>(esi_unk, 0x44) = g_00A5CAC0 * 8 - g_00A5CAC0;
        field<uint32_t>(esi_unk, 0x48) = _p;
    }
    field<uint32_t>(esi_unk, 0x4c) = 0xFF;
    field<uint32_t>(esi_unk, 0x54) = 0;
    field<uint32_t>(esi_unk, 0x58) = 0;
    if (g_00EAD0C8 != 0) {
        sub_00806B50(0, esi_unk);
    }
    if (field<uint32_t>(ebx_unk, 0x10) != 1) goto L_00829AAD;
    ++g_00EAF02C;
    r771 = malloc(0xA0);
    if (r771 == 0) {
        ChangeDisplaySettingsW(0, 0);
        sprintf(g_00EAF02C, 0xEAB8A0, 0xA10178, 0xA0, g_00EAF02C);
        MessageBoxA(0, 0xEAB8A0, 0xA10168, 0x51000);
    return sub_008C68A1(gmem<uint32_t>(esp_after_call301 + 12 + 0x1080) ^ esp_after_call301 + 12);
    }
    ++g_00EAF02C;
    esi_unk = 0xA0E14C;
    r776 = malloc(0x24);
    if (r776 != 0) {
        ChangeDisplaySettingsW(0, 0);
        sprintf(0xEAB8A0, 0xA10178, 0x24, g_00EAF02C);
        MessageBoxA(0, 0xEAB8A0, 0xA10168, 0x51000);
        L_00829A0F:;
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(esi_unk, 0x4) = eax_unk;
        field<uint32_t>(esi_unk, 0x8) = 0;
        field<uint32_t>(esi_unk, 0xc) = 0;
        esi_unk = 0xA0FC30;
        field<uint32_t>(esi_unk, 0x50) = _fp0;
        field<uint32_t>(esi_unk, 0x54) = _fp1;
        field<uint32_t>(esi_unk, 0x58) = _fp1;
        if (g_00EAEC58 == 0) goto L_00829A7A;
        g_00A5CAC0 = 15;
        g_00A5CAC4 = 0x1A;
        field<uint32_t>(esi_unk, 0x5c) = 0xFF;
        field<uint32_t>(esi_unk, 0x60) = 0x208;
    } else {
        field<uint32_t>(eax_unk, 0x18) = _fp0;
        field<uint32_t>(eax_unk, 0x1c) = _fp1;
        field<uint32_t>(eax_unk, 0x20) = _fp1;
        eax_unk = 0;
        field<uint32_t>(eax_unk, 0x4) = 0;
        field<uint32_t>(eax_unk, 0x8) = 0;
        field<uint32_t>(eax_unk, 0xc) = 0;
        field<uint32_t>(eax_unk, 0x10) = 0;
        field<uint8_t>(eax_unk, 0x14) = 1;
        goto L_00829A0F;
        L_00829A7A:;
        field<uint32_t>(esi_unk, 0x5c) = g_00A5CAC0 * 8 - g_00A5CAC0;
        field<uint32_t>(esi_unk, 0x60) = _p;
    }
    field<uint32_t>(esi_unk, 0x64) = 0xFF;
    if (g_00EAD0C8 != 0) {
        sub_00806B50(esi_unk);
    }
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x108c) ^ esp_after_call0 + 12);
    L_00828F47:;
    L_00829035:;
    L_00829353:;
    L_00829638:;
    L_00829681:;
    L_00829695:;
    L_008296B7:;
    L_008296C8:;
    L_00829938:;
    L_00829AAD:;
}
// 0x00829AD0 - clTestModeMenuOther__vslot3_00A0FEB4
// @lift 00829AD0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00600F20
uint32_t clTestModeMenuOther__vslot3_00A0FEB4(uint32_t self, uint32_t a1)
{
    uint32_t t16;
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t v_m5;
    uint32_t v_m7;
    uint32_t v_m6;
    (void)a1;
    t16 = field<uint32_t>(self, 0x34);
    g_00EAEC58 = field<uint32_t>(self, 0x34);
    g_00EAD0F4 = t16;
    g_00EAFA00 = t16;
    v_m5 = (uint8_t)t16;
    v_m7 = 3;
    v_m6 = 0;
    if ((uint8_t)t16 != 0) goto L_00829B07;
    L_00829B07:;
    if (gmem<uint8_t>(eax_unk) <= 3) goto L_00829B0F;
    L_00829B0F:;
    field<uint8_t>(field<uint32_t>(ecx_unk, 0x34), 0x17) = (uint8_t)(eax_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF);
    return sub_00600F20(field<uint32_t>(g_00EC2A08, 0x190) + 0x30);
}
// 0x0082DB10 - clTestModeMenuOther__vtable_init_0082DB10
// @lift 0082DB10
// @branches 2
// @indirect 0
// @calls 00830CA0, 008071F0, 00808390, 00806B50
uint32_t sub_0082DB10(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r13;
    uint32_t esi_unk = guest_undefined();
    double _fp0 = guest_undefined();
    double _fp1 = guest_undefined();
    r13 = sub_00830CA0(0x470, in_esi);
    if (r13 != 0) {
        sub_008071F0(guest_undefined(), in_edi);
        esi_unk = 0xA0FEB4;
        field<uint32_t>(esi_unk, 0x54) = _fp0;
        field<uint32_t>(esi_unk, 0x58) = _fp1;
        field<uint32_t>(esi_unk, 0x5c) = _fp1;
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
