// ---------------------------------------------------------------------------
// clTestModeMenuLamp.cpp - reconstructed runtime sources, group "clTestModeMenuLamp" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTestModeMenuLamp.h"
namespace mkdx {
    namespace ui {
// 0x0081CBB0 - clTestModeMenuLamp__dtor_delete_00A0F620
// @lift 0081CBB0
// @this ecx
// @branches 3
// @indirect 0
// @calls 00807100, 00807290
uint32_t clTestModeMenuLamp__dtor_delete_00A0F620(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _p;
    sub_00807100(field<uint32_t>(self, 0x4), field<uint32_t>(self, 0x4), in_edi, in_esi);
    _p = 0x4EC4EC4F * field<uint32_t>(g_00EC29C0, 0x4);
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x4) = (int32_t)(((int32_t)(_p >> 0x20) >> 3 >> 0x1F) + ((int32_t)(_p >> 0x20) >> 3) - (((int32_t)(_p >> 0x20) >> 3 >> 0x1F) + ((int32_t)(_p >> 0x20) >> 3) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1;
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x8) = 2;
    sub_00807290(0xB1);
    field<uint32_t>(self, 0x10) = 5;
    field<uint32_t>(self, 0x14) = 0;
    field<uint32_t>(self, 0x18) = 0;
    field<uint32_t>(self, 0x1c) = 0;
    field<uint32_t>(self, 0x20) = 0;
    field<uint32_t>(self, 0x24) = 0;
    field<uint32_t>(self, 0x28) = 0;
    field<uint32_t>(self, 0x2c) = 0;
    field<uint32_t>(self, 0x30) = 0;
    field<uint32_t>(self, 0x34) = 0;
    field<uint32_t>(self, 0x38) = 0;
    field<uint32_t>(self, 0x3c) = 0;
    field<uint32_t>(self, 0x40) = 0;
    field<uint32_t>(self, 0x44) = 2;
    field<uint32_t>(self, 0x48) = 2;
    field<uint32_t>(self, 0x4c) = 12;
    field<uint32_t>(self, 0x50) = 12;
    field<uint32_t>(self, 0x54) = 12;
    field<uint32_t>(self, 0x58) = 1;
    if (g_00EAEEB4 == 0) goto L_0081CC60;
    if (field<uint32_t>(g_00EAEEB4, 0x20) == 2) {
        if (field<uint32_t>(g_00EAEEB4, 0x24) == 2) goto L_0081CC67;
    }
    field<uint32_t>(field<uint32_t>(g_00EC2A08, 0x190), 0x48) = 14;
    L_0081CC67:;
    return 0;
    L_0081CC60:;
}
// 0x0081CC70 - clTestModeMenuLamp__vslot2_00A0F620
// @lift 0081CC70
// @this ecx
// @branches 70
// @indirect 0
// @calls 00808340, 004B9240, 00421770, 00849910, 00807BF0, 008C68A1
uint32_t clTestModeMenuLamp__vslot2_00A0F620(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_unk = guest_undefined();
    uint32_t t620;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t __pf__ = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t t623;
    uint32_t edx_clobber = guest_undefined();
    uint32_t t625;
    uint32_t t614 = guest_undefined();
    uint32_t t628;
    uint32_t t630;
    uint32_t t615 = guest_undefined();
    uint32_t phi1;
    uint32_t ecx_unk = guest_undefined();
    uint32_t esp_after_call142 = guest_undefined();
    uint32_t t636;
    uint32_t t638;
    uint32_t t639;
    uint32_t esp_after_call144 = guest_undefined();
    uint32_t t643;
    uint32_t t644;
    uint32_t t645;
    uint32_t ecx_clobber = guest_undefined();
    uint32_t esp_after_call146 = guest_undefined();
    uint32_t t649;
    uint32_t t650;
    uint32_t t651;
    uint32_t esp_after_call148 = guest_undefined();
    uint32_t t655;
    uint32_t t656;
    uint32_t t657;
    uint32_t esp_after_call150 = guest_undefined();
    uint32_t t661;
    uint32_t t662;
    uint32_t t663;
    uint32_t esp_after_call151 = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t t665;
    uint32_t t666;
    uint32_t t668;
    uint32_t t671;
    uint32_t t673;
    uint32_t esp_after_call152 = guest_undefined();
    uint32_t esp_after_call153 = guest_undefined();
    uint32_t t677;
    uint32_t t679;
    uint32_t t686;
    uint32_t esp_after_call154 = guest_undefined();
    uint32_t t688;
    uint32_t t690;
    uint32_t t691;
    uint32_t esp_after_call155 = guest_undefined();
    uint32_t t693;
    uint32_t esp_after_call156 = guest_undefined();
    uint32_t t697;
    uint32_t t699;
    uint32_t t700;
    uint32_t esp_after_call157 = guest_undefined();
    uint32_t t702;
    uint32_t t705;
    uint32_t t706;
    uint32_t t708;
    uint32_t esp_after_call158 = guest_undefined();
    uint32_t t711;
    uint32_t t714;
    uint32_t t715;
    uint32_t t717;
    uint32_t esp_after_call159 = guest_undefined();
    uint32_t t720;
    uint32_t t723;
    uint32_t t724;
    uint32_t t726;
    uint32_t esp_after_call160 = guest_undefined();
    uint32_t t729;
    uint32_t t733;
    uint32_t t735;
    uint32_t t736;
    uint32_t fpu_sw = guest_undefined();
    uint32_t t740;
    uint32_t t741;
    uint32_t t744;
    uint32_t t743;
    uint32_t t745;
    uint32_t t748;
    uint32_t t747;
    uint32_t t749;
    uint32_t t752;
    uint32_t t751;
    uint32_t t753;
    uint32_t t756;
    uint32_t t755;
    uint32_t t757;
    uint32_t esp_after_call167 = guest_undefined();
    uint32_t t762;
    uint32_t t763;
    uint32_t esi_unk = guest_undefined();
    uint32_t t766;
    uint32_t t769;
    uint32_t t773;
    uint32_t _p;
    uint32_t esp_after_call173 = guest_undefined();
    uint32_t t777;
    uint32_t t778;
    uint32_t t779;
    uint32_t edx_unk = guest_undefined();
    uint32_t t782;
    uint32_t t780;
    uint32_t _n;
    uint32_t _d;
    uint32_t t785;
    uint32_t t784;
    uint32_t t790;
    uint32_t t799;
    uint32_t esp_after_call174 = guest_undefined();
    uint32_t t801;
    uint32_t t806;
    uint32_t esp_after_call176 = guest_undefined();
    double _fp0;
    double _fp2;
    double _fp3;
    double _fp1;
    double _fp4;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x25C + 0x258) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x25C;
    if (g_00EAD0C8 == 0) goto L_0081E0A3;
    if (field<uint32_t>(g_00EAD0C8, 0x70) == 0) goto L_0081E0A3;
    if (field<uint8_t>(field<uint32_t>(field<uint32_t>(g_00EAD0C8, 0x70), 0xa0), 0x40) == 0) goto L_0081E0A3;
    if (field<uint32_t>(field<uint32_t>(g_00EAD0C8, 0x70), 0x94) == 0) goto L_0081E0A3;
    field<uint32_t>(esp_unk, 0x4c) = g_00EC2A08;
    field<uint32_t>(esp_unk, 0x40) = field<uint32_t>(g_00EC2A08, 0x190) + 0x40;
    field<uint32_t>(esp_unk, 0x48) = 0xFFFFFF00;
    field<uint32_t>(esp_unk, 0x64) = 0xFFFFFF00;
    t620 = field<uint32_t>(self, 0x10);
    field<uint32_t>(esp_unk, 0x28) = g_00EAF4A4;
    field<uint32_t>(esp_unk, 0x98) = g_00EAF4A4 | 0xFFFFFFFF;
    field<uint32_t>(esp_unk, 0x9c) = g_00EAF4A4 | 0xFFFFFFFF;
    field<uint32_t>(esp_unk, 0xa0) = g_00EAF4A4 | 0xFFFFFFFF;
    field<uint32_t>(esp_unk, 0xa4) = g_00EAF4A4 | 0xFFFFFFFF;
    field<uint32_t>(esp_unk, 0xa8) = g_00EAF4A4 | 0xFFFFFFFF;
    field<uint32_t>(esp_unk, 0xac) = g_00EAF4A4 | 0xFFFFFFFF;
    gmem<uint32_t>(esp_unk + t620 * 4 + 0x98) = 0xFFFF0000;
    field<uint32_t>(esp_unk, 0x44) = 0xFF00FF00;
    field<uint32_t>(esp_unk, 0x38) = 0xFF00FF00;
    field<uint32_t>(esp_unk, 0xc4) = 0xB7;
    field<uint32_t>(esp_unk, 0xc8) = 0xB7;
    field<uint32_t>(esp_unk, 0xcc) = 0xB7;
    field<uint32_t>(esp_unk, 0xd0) = 0xB7;
    field<uint32_t>(esp_unk, 0xd4) = 0xB7;
    field<uint32_t>(esp_unk, 0xd8) = 0xB7;
    field<uint32_t>(esp_unk, 0xdc) = 0xB7;
    field<uint32_t>(esp_unk, 0xc0) = 0xB6;
    field<uint32_t>(esp_unk, 0xec) = 0xB6;
    field<uint32_t>(esp_unk, 0x3c) = 0xFFFF0000;
    field<uint32_t>(esp_unk, 0x60) = 0xFFFF0000;
    field<uint32_t>(esp_unk, 0x58) = 0xA0EA10;
    field<uint32_t>(esp_unk, 0x5c) = 0xA0EC38;
    field<uint32_t>(esp_unk, 0x50) = 0x1F7;
    field<uint32_t>(esp_unk, 0x54) = 0x1F6;
    field<uint32_t>(esp_unk, 0x68) = 0xA0F544;
    field<uint32_t>(esp_unk, 0x6c) = 0xA0F548;
    field<uint32_t>(esp_unk, 0x70) = 0xA0F54C;
    field<uint32_t>(esp_unk, 0x74) = 0xA0F550;
    field<uint32_t>(esp_unk, 0x78) = 0xA0F554;
    field<uint32_t>(esp_unk, 0x7c) = 0xA0F558;
    field<uint32_t>(esp_unk, 0x80) = 0xA0F564;
    field<uint32_t>(esp_unk, 0x84) = 0xA0F570;
    field<uint32_t>(esp_unk, 0x88) = 0xA0F57C;
    field<uint32_t>(esp_unk, 0x8c) = 0xA0F588;
    field<uint32_t>(esp_unk, 0x90) = 0xA0F594;
    field<uint32_t>(esp_unk, 0x94) = 0xA0F5A0;
    field<uint32_t>(esp_unk, 0xb0) = 0xB2;
    field<uint32_t>(esp_unk, 0xb4) = 0xB3;
    field<uint32_t>(esp_unk, 0xb8) = 0xB4;
    field<uint32_t>(esp_unk, 0xbc) = 0xB5;
    field<uint32_t>(esp_unk, 0xe0) = 0xA0F5AC;
    field<uint32_t>(esp_unk, 0xe4) = 0xBB;
    field<uint32_t>(esp_unk, 0xe8) = 0x15E;
    field<uint32_t>(esp_unk, 0xf0) = 0xA0F5C4;
    field<uint32_t>(esp_unk, 0xf4) = 0xBC;
    field<uint32_t>(esp_unk, 0xf8) = 0x15E;
    field<uint32_t>(esp_unk, 0xfc) = 0xD0;
    field<uint32_t>(esp_unk, 0x100) = 0xA0F5D8;
    field<uint32_t>(esp_unk, 0x104) = 0xBD;
    field<uint32_t>(esp_unk, 0x108) = 0x15E;
    field<uint32_t>(esp_unk, 0x10c) = 0x104;
    field<uint32_t>(esp_unk, 0x110) = 0xA0F5E4;
    field<uint32_t>(esp_unk, 0x114) = 0xBE;
    field<uint32_t>(esp_unk, 0x118) = 0x15E;
    field<uint32_t>(esp_unk, 0x11c) = 0x11E;
    field<uint32_t>(esp_unk, 0x120) = 0xA0F5FC;
    field<uint32_t>(esp_unk, 0x124) = 0xBF;
    field<uint32_t>(esp_unk, 0x128) = 0x15E;
    field<uint32_t>(esp_unk, 0x12c) = 0x138;
    field<uint32_t>(esp_unk, 0x130) = 0xA0EC30;
    field<uint32_t>(esp_unk, 0x134) = 0xC0;
    field<uint32_t>(esp_unk, 0x138) = 0x15E;
    field<uint32_t>(esp_unk, 0x13c) = 0x1A0;
    gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
    sub_00808340(self + 0x5C, self + 0x5C);
    if (gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x14) == 0) {
        if (!__pf__) goto L_0081CF5D;
        L_0081CF5D:;
        gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x10) * 4 + 0x98) = eax_unk;
    }
    if (g_00EAEC58 == 0) {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t623 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0xB8;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t623) + 0x1CF0), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t623) + 0x1CF0) + (gmem<uint32_t>(gmem<uint32_t>(t623) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t623) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t623) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t623), 0x1A6, 0x82, gmem<uint32_t>(gmem<uint32_t>(t623) + 0x1CD8), gmem<uint32_t>(gmem<uint32_t>(t623) + 0x1CD0), edx_clobber, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t625 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0xB9;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t625) + 0x1D18), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t625) + 0x1D18) + (gmem<uint32_t>(gmem<uint32_t>(t625) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t625) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t625) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t625), 0x279, 0x82, gmem<uint32_t>(gmem<uint32_t>(t625) + 0x1D00), gmem<uint32_t>(gmem<uint32_t>(t625) + 0x1CF8), 0xFF00FF00, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0081D17E;
        field<uint32_t>(edi_unk, 0x4) = 0xBA;
        phi1 = gmem<uint32_t>(t614);
    } else {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t628 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0xB8;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t628) + 0x1CF0), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t628) + 0x1CF0) + (gmem<uint32_t>(gmem<uint32_t>(t628) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t628) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t628) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t628), 0x280, 0x82, 1, gmem<uint32_t>(gmem<uint32_t>(t628) + 0x1CD0), edx_clobber, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t630 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0xB9;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t630) + 0x1D18), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t630) + 0x1D18) + (gmem<uint32_t>(gmem<uint32_t>(t630) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t630) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t630) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t630), 0x26A, 0x82, gmem<uint32_t>(gmem<uint32_t>(t630) + 0x1D00), gmem<uint32_t>(gmem<uint32_t>(t630) + 0x1CF8), 0xFF00FF00, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0081D17E;
        field<uint32_t>(edi_unk, 0x4) = 0xBA;
        phi1 = gmem<uint32_t>(t615);
    }
    sub_004B9240(field<uint32_t>(phi1, 0x1d40), edi_unk, field<uint32_t>(phi1, 0x1d40) + (field<uint32_t>(phi1, 0x8) + (field<uint32_t>(phi1, 0x4) + field<uint32_t>(phi1, 0x4) * 4) * 2) * 4 + 12 + phi1);
    L_0081D17E:;
    sub_00421770(ecx_unk | 0xFFFFFFFF);
    t636 = gmem<uint32_t>(esp_after_call142 + 0x14);
    gmem<uint32_t>(esp_after_call142 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call142 + 0x10);
    t638 = gmem<uint32_t>(esp_after_call142 - 0x10 + 0x28);
    gmem<uint32_t>(esp_after_call142 - 0x10 + 0x4) = t636;
    t639 = gmem<uint32_t>(esp_after_call142 - 0x10 + 0x2C);
    gmem<uint32_t>(esp_after_call142 - 0x10 + 0x8) = t638;
    gmem<uint32_t>(esp_after_call142 - 0x10 + 0xC) = t639;
    sub_00849910(0x82, 0xA0EC40, 0);
    sub_00421770(0xFF00FF00);
    t643 = gmem<uint32_t>(esp_after_call144 + 0x14);
    gmem<uint32_t>(esp_after_call144 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call144 + 0x10);
    t644 = gmem<uint32_t>(esp_after_call144 - 0x10 + 0x28);
    gmem<uint32_t>(esp_after_call144 - 0x10 + 0x4) = t643;
    t645 = gmem<uint32_t>(esp_after_call144 - 0x10 + 0x2C);
    gmem<uint32_t>(esp_after_call144 - 0x10 + 0x8) = t644;
    gmem<uint32_t>(esp_after_call144 - 0x10 + 0xC) = t645;
    sub_00849910(0x82, 0xA0E980, 0);
    sub_00421770(ecx_clobber | 0xFFFFFFFF);
    t649 = gmem<uint32_t>(esp_after_call146 + 0x14);
    gmem<uint32_t>(esp_after_call146 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call146 + 0x10);
    t650 = gmem<uint32_t>(esp_after_call146 - 0x10 + 0x28);
    gmem<uint32_t>(esp_after_call146 - 0x10 + 0x4) = t649;
    t651 = gmem<uint32_t>(esp_after_call146 - 0x10 + 0x2C);
    gmem<uint32_t>(esp_after_call146 - 0x10 + 0x8) = t650;
    gmem<uint32_t>(esp_after_call146 - 0x10 + 0xC) = t651;
    sub_00849910(0x82, 0xA0F60C, 0);
    sub_00421770(0xFFFF0000);
    t655 = gmem<uint32_t>(esp_after_call148 + 0x14);
    gmem<uint32_t>(esp_after_call148 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call148 + 0x10);
    t656 = gmem<uint32_t>(esp_after_call148 - 0x10 + 0x28);
    gmem<uint32_t>(esp_after_call148 - 0x10 + 0x4) = t655;
    t657 = gmem<uint32_t>(esp_after_call148 - 0x10 + 0x2C);
    gmem<uint32_t>(esp_after_call148 - 0x10 + 0x8) = t656;
    gmem<uint32_t>(esp_after_call148 - 0x10 + 0xC) = t657;
    sub_00849910(0x82, 0xA0F614, 0);
    sub_00421770(ecx_clobber | 0xFFFFFFFF);
    t661 = gmem<uint32_t>(esp_after_call150 + 0x14);
    gmem<uint32_t>(esp_after_call150 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call150 + 0x10);
    t662 = gmem<uint32_t>(esp_after_call150 - 0x10 + 0x28);
    gmem<uint32_t>(esp_after_call150 - 0x10 + 0x4) = t661;
    t663 = gmem<uint32_t>(esp_after_call150 - 0x10 + 0x2C);
    gmem<uint32_t>(esp_after_call150 - 0x10 + 0x8) = t662;
    gmem<uint32_t>(esp_after_call150 - 0x10 + 0xC) = t663;
    sub_00849910(0x82, 0xA0EC4C, 0);
    gmem<uint32_t>(esp_after_call151 + 0x30) = 0;
    gmem<uint32_t>(esp_after_call151 + 0x2C) = esp_after_call151 + 0xEC;
    goto L_0081D2F0;
    L_0081D2F0:;
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0081D36F;
    if ((int32_t)eax_unk >= 0) {
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        t665 = field<uint32_t>(edi_unk, 0x94);
        t666 = gmem<uint32_t>(esp_unk + field<uint32_t>(esp_unk, 0x30) * 4 + 0x98);
        field<uint32_t>(edi_unk, 0x4) = eax_unk;
        sub_004B9240(gmem<uint32_t>(t665), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t665) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)))) * 1 + 0x30) + (gmem<uint32_t>(gmem<uint32_t>(t665) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t665) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t665) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t665), gmem<uint32_t>(gmem<uint32_t>(esp_after_call0 + -20 + 0x40) + 0xFFFFFFFC), gmem<uint32_t>(gmem<uint32_t>(esp_after_call0 + -20 + 0x40)), gmem<uint32_t>(gmem<uint32_t>(t665) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)))) * 1 + 0x18), gmem<uint32_t>(gmem<uint32_t>(t665) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)))) * 1 + 0x10), t666, 0, 0);
    }
    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    t668 = gmem<uint32_t>(esp_unk + field<uint32_t>(esp_unk, 0x30) * 4 + 0x98);
    field<uint32_t>(esp_unk, 0xc) = (uint8_t)(gmem<uint32_t>(esp_unk + field<uint32_t>(esp_unk, 0x30) * 4 + 0x98) >> 0x10);
    _fp0 = field<uint32_t>(esp_unk, 0xc);
    field<uint32_t>(esp_unk, 0xc) = (uint8_t)(t668 >> 8);
    field<uint32_t>(esp_unk, 0x10) = _fp0;
    _fp2 = field<uint32_t>(esp_unk, 0xc);
    t671 = field<uint32_t>(esp_unk, 0x10);
    field<uint32_t>(esp_unk, 0xc) = (uint8_t)t668;
    gmem<uint32_t>(esp_unk - 0x10 + 0x24) = _fp2;
    _fp3 = gmem<uint32_t>(esp_unk - 0x10 + 0x1C);
    t673 = gmem<uint32_t>(esp_unk - 0x10 + 0x24);
    gmem<uint32_t>(esp_unk - 0x10 + 0x1C) = t668 >> 0x18;
    gmem<uint32_t>(esp_unk - 0xFFFFFFF0) = t671;
    gmem<uint32_t>(esp_unk - 0x10 + 0x4) = t673;
    gmem<uint32_t>(esp_after_call152 + -4 + 0x2C) = _fp3;
    _fp4 = gmem<uint32_t>(esp_after_call152 + -4 + 0x20);
    gmem<uint32_t>(esp_unk - 0x10 + 0x8) = gmem<uint32_t>(esp_after_call152 + -4 + 0x2C);
    gmem<uint32_t>(esp_after_call152 + -4 + 0x30) = _fp1;
    gmem<uint32_t>(esp_unk - 0x10 + 0xC) = gmem<uint32_t>(esp_after_call152 + -4 + 0x30);
    sub_00849910(gmem<uint32_t>(gmem<uint32_t>(esp_after_call152 + -4 + 0x40)), gmem<uint32_t>(gmem<uint32_t>(esp_after_call152 + -4 + 0x40) + 0xFFFFFFF4), 0);
    t677 = gmem<uint32_t>(esp_after_call153 + 0x30);
    gmem<uint32_t>(esp_after_call153 + 0x2C) += 0x10;
    gmem<uint32_t>(esp_after_call153 + 0x30) = t677 + 1;
    if (t677 + 1 < 6) goto L_0081D2F0;
    t679 = field<uint32_t>(self, 0x30) != 0 & 0xFF;
    field<uint32_t>(esp_unk, 0x98) = gmem<uint32_t>(esp_unk + (field<uint32_t>(self, 0x2c) != 0 & 0xFF) * 4 + 0x44);
    field<uint32_t>(esp_unk, 0x9c) = gmem<uint32_t>(esp_unk + t679 * 4 + 0x44);
    field<uint32_t>(esp_unk, 0xa0) = gmem<uint32_t>(esp_unk + (field<uint32_t>(self, 0x34) != 0 & 0xFF) * 4 + 0x44);
    field<uint32_t>(esp_unk, 0xa4) = gmem<uint32_t>(esp_unk + (field<uint32_t>(self, 0x38) != 0 & 0xFF) * 4 + 0x44);
    field<uint32_t>(esp_unk, 0xa8) = gmem<uint32_t>(esp_unk + (field<uint32_t>(self, 0x3c) != 0 & 0xFF) * 4 + 0x44);
    if (gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x14) == 1) {
        if (!__pf__) {
        }
        gmem<uint32_t>(esp_unk + ecx_unk * 4 + 0x98) = eax_unk;
    }
    field<uint32_t>(esp_unk, 0xc) = (uint8_t)(eax_unk >> 0x10);
    _fp0 = field<uint32_t>(esp_unk, 0xc);
    field<uint32_t>(esp_unk, 0xc) = (uint8_t)(eax_unk >> 8);
    field<uint32_t>(esp_unk, 0x10) = _fp0;
    _fp2 = field<uint32_t>(esp_unk, 0xc);
    field<uint32_t>(esp_unk, 0xc) = (uint8_t)eax_unk;
    gmem<uint32_t>(esp_after_call0 + -12 + 0x20) = _fp2;
    _fp3 = gmem<uint32_t>(esp_after_call0 + -16 + 0x1C);
    gmem<uint32_t>(esp_after_call0 + -16 + 0x1C) = eax_unk >> 0x18;
    t686 = gmem<uint32_t>(esp_after_call0 + -16 + field<uint32_t>(self, 0x2c) * 4 + 0x68);
    gmem<uint32_t>(esp_after_call0 + -28 + 0x34) = _fp3;
    _fp4 = gmem<uint32_t>(esp_after_call0 + -32 + 0x2C);
    gmem<uint32_t>(esp_after_call0 + -32 + 0x3C) = _fp1;
    WideCharToMultiByte(t686, 0, 0, gmem<uint32_t>(esp_after_call0 + -16 + field<uint32_t>(self, 0x2c) * 4 + 0x68), 0xFFFFFFFF, esp_after_call0 + -12 + 0x16C, 0x100, 0, 0);
    t688 = gmem<uint32_t>(esp_after_call154 + 0x14);
    gmem<uint32_t>(esp_after_call154 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call154 + 0x10);
    t690 = gmem<uint32_t>(esp_after_call154 - 0x10 + 0x28);
    gmem<uint32_t>(esp_after_call154 - 0x10 + 0x4) = t688;
    t691 = gmem<uint32_t>(esp_after_call154 - 0x10 + 0x2C);
    gmem<uint32_t>(esp_after_call154 - 0x10 + 0x8) = t690;
    gmem<uint32_t>(esp_after_call154 - 0x10 + 0xC) = t691;
    sub_00849910(0xB6, esp_after_call154 + -4 + 0x174, 0);
    t693 = gmem<uint32_t>(esp_after_call155 + 0x9C);
    gmem<uint32_t>(esp_after_call155 + 0xC) = (uint8_t)(gmem<uint32_t>(esp_after_call155 + 0x9C) >> 0x10);
    _fp0 = gmem<uint32_t>(esp_after_call155 + 0xC);
    gmem<uint32_t>(esp_after_call155 + 0xC) = (uint8_t)(t693 >> 8);
    gmem<uint32_t>(esp_after_call155 + 0x10) = _fp0;
    _fp2 = gmem<uint32_t>(esp_after_call155 + 0xC);
    gmem<uint32_t>(esp_after_call155 + 0xC) = (uint8_t)t693;
    gmem<uint32_t>(esp_after_call155 + 0x14) = _fp2;
    _fp3 = gmem<uint32_t>(esp_after_call155 + 0xC);
    gmem<uint32_t>(esp_after_call155 + 0xC) = t693 >> 0x18;
    gmem<uint32_t>(esp_after_call155 + 0x18) = _fp3;
    _fp4 = gmem<uint32_t>(esp_after_call155 + 0xC);
    gmem<uint32_t>(esp_after_call155 + 0x1C) = _fp1;
    WideCharToMultiByte(gmem<uint32_t>(esp_after_call155 + field<uint32_t>(self, 0x30) * 4 + 0x58), 0, 0, gmem<uint32_t>(esp_after_call155 + field<uint32_t>(self, 0x30) * 4 + 0x58), 0xFFFFFFFF, esp_after_call155 + -12 + 0x16C, 0x100, 0, 0);
    t697 = gmem<uint32_t>(esp_after_call156 + 0x14);
    gmem<uint32_t>(esp_after_call156 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call156 + 0x10);
    t699 = gmem<uint32_t>(esp_after_call156 - 0x10 + 0x28);
    gmem<uint32_t>(esp_after_call156 - 0x10 + 0x4) = t697;
    t700 = gmem<uint32_t>(esp_after_call156 - 0x10 + 0x2C);
    gmem<uint32_t>(esp_after_call156 - 0x10 + 0x8) = t699;
    gmem<uint32_t>(esp_after_call156 - 0x10 + 0xC) = t700;
    sub_00849910(0xD0, esp_after_call156 + -4 + 0x174, 0);
    t702 = gmem<uint32_t>(esp_after_call157 + 0xA0);
    gmem<uint32_t>(esp_after_call157 + 0xC) = (uint8_t)(gmem<uint32_t>(esp_after_call157 + 0xA0) >> 0x10);
    _fp0 = gmem<uint32_t>(esp_after_call157 + 0xC);
    gmem<uint32_t>(esp_after_call157 + 0xC) = (uint8_t)(t702 >> 8);
    gmem<uint32_t>(esp_after_call157 + 0x10) = _fp0;
    _fp2 = gmem<uint32_t>(esp_after_call157 + 0xC);
    t705 = gmem<uint32_t>(esp_after_call157 + 0x10);
    gmem<uint32_t>(esp_after_call157 + 0xC) = (uint8_t)t702;
    gmem<uint32_t>(esp_after_call157 - 0x10 + 0x24) = _fp2;
    _fp3 = gmem<uint32_t>(esp_after_call157 - 0x10 + 0x1C);
    t706 = gmem<uint32_t>(esp_after_call157 - 0x10 + 0x24);
    gmem<uint32_t>(esp_after_call157 - 0x10 + 0x1C) = t702 >> 0x18;
    gmem<uint32_t>(esp_after_call157 - 0xFFFFFFF0) = t705;
    gmem<uint32_t>(esp_after_call157 - 0x10 + 0x4) = t706;
    gmem<uint32_t>(esp_after_call157 + -4 + 0x2C) = _fp3;
    _fp4 = gmem<uint32_t>(esp_after_call157 + -4 + 0x20);
    gmem<uint32_t>(esp_after_call157 - 0x10 + 0x8) = gmem<uint32_t>(esp_after_call157 + -4 + 0x2C);
    t708 = field<uint32_t>(self, 0x34);
    gmem<uint32_t>(esp_after_call157 + -4 + 0x30) = _fp1;
    gmem<uint32_t>(esp_after_call157 - 0x10 + 0xC) = gmem<uint32_t>(esp_after_call157 + -4 + 0x30);
    sub_00849910(0x104, gmem<uint32_t>(esp_after_call157 + -4 + t708 * 4 + 0x7C), 0);
    t711 = gmem<uint32_t>(esp_after_call158 + 0xA4);
    gmem<uint32_t>(esp_after_call158 + 0xC) = (uint8_t)(gmem<uint32_t>(esp_after_call158 + 0xA4) >> 0x10);
    _fp0 = gmem<uint32_t>(esp_after_call158 + 0xC);
    gmem<uint32_t>(esp_after_call158 + 0x10) = _fp0;
    gmem<uint32_t>(esp_after_call158 + 0xC) = (uint8_t)(t711 >> 8);
    _fp2 = gmem<uint32_t>(esp_after_call158 + 0xC);
    t714 = gmem<uint32_t>(esp_after_call158 + 0x10);
    gmem<uint32_t>(esp_after_call158 + 0xC) = (uint8_t)t711;
    gmem<uint32_t>(esp_after_call158 - 0x10 + 0x24) = _fp2;
    _fp3 = gmem<uint32_t>(esp_after_call158 - 0x10 + 0x1C);
    t715 = gmem<uint32_t>(esp_after_call158 - 0x10 + 0x24);
    gmem<uint32_t>(esp_after_call158 - 0x10 + 0x1C) = t711 >> 0x18;
    gmem<uint32_t>(esp_after_call158 - 0xFFFFFFF0) = t714;
    gmem<uint32_t>(esp_after_call158 - 0x10 + 0x4) = t715;
    gmem<uint32_t>(esp_after_call158 + -4 + 0x2C) = _fp3;
    _fp4 = gmem<uint32_t>(esp_after_call158 + -4 + 0x20);
    gmem<uint32_t>(esp_after_call158 - 0x10 + 0x8) = gmem<uint32_t>(esp_after_call158 + -4 + 0x2C);
    t717 = field<uint32_t>(self, 0x38);
    gmem<uint32_t>(esp_after_call158 + -4 + 0x30) = _fp1;
    gmem<uint32_t>(esp_after_call158 - 0x10 + 0xC) = gmem<uint32_t>(esp_after_call158 + -4 + 0x30);
    sub_00849910(0x11E, gmem<uint32_t>(esp_after_call158 + -4 + t717 * 4 + 0x7C), 0);
    t720 = gmem<uint32_t>(esp_after_call159 + 0xA8);
    gmem<uint32_t>(esp_after_call159 + 0xC) = (uint8_t)(gmem<uint32_t>(esp_after_call159 + 0xA8) >> 0x10);
    _fp0 = gmem<uint32_t>(esp_after_call159 + 0xC);
    gmem<uint32_t>(esp_after_call159 + 0xC) = (uint8_t)(t720 >> 8);
    gmem<uint32_t>(esp_after_call159 + 0x10) = _fp0;
    _fp2 = gmem<uint32_t>(esp_after_call159 + 0xC);
    t723 = gmem<uint32_t>(esp_after_call159 + 0x10);
    gmem<uint32_t>(esp_after_call159 + 0xC) = (uint8_t)t720;
    gmem<uint32_t>(esp_after_call159 - 0x10 + 0x24) = _fp2;
    _fp3 = gmem<uint32_t>(esp_after_call159 - 0x10 + 0x1C);
    t724 = gmem<uint32_t>(esp_after_call159 - 0x10 + 0x24);
    gmem<uint32_t>(esp_after_call159 - 0x10 + 0x1C) = t720 >> 0x18;
    gmem<uint32_t>(esp_after_call159 - 0xFFFFFFF0) = t723;
    gmem<uint32_t>(esp_after_call159 - 0x10 + 0x4) = t724;
    gmem<uint32_t>(esp_after_call159 + -4 + 0x2C) = _fp3;
    _fp4 = gmem<uint32_t>(esp_after_call159 + -4 + 0x20);
    gmem<uint32_t>(esp_after_call159 - 0x10 + 0x8) = gmem<uint32_t>(esp_after_call159 + -4 + 0x2C);
    t726 = field<uint32_t>(self, 0x3c);
    gmem<uint32_t>(esp_after_call159 + -4 + 0x30) = _fp1;
    gmem<uint32_t>(esp_after_call159 - 0x10 + 0xC) = gmem<uint32_t>(esp_after_call159 + -4 + 0x30);
    sub_00849910(0x138, gmem<uint32_t>(esp_after_call159 + -4 + t726 * 4 + 0x7C), 0);
    t729 = field<uint32_t>(self, 0x30) != 0 & 0xFF;
    gmem<uint32_t>(esp_after_call160 + 0x98) = gmem<uint32_t>(esp_after_call160 + (field<uint32_t>(self, 0x2c) != 0 & 0xFF) * 4 + 0x38);
    t733 = field<uint32_t>(self, 0x34) != 0 & 0xFF;
    gmem<uint32_t>(esp_after_call160 + 0x9C) = gmem<uint32_t>(esp_after_call160 + t729 * 4 + 0x38);
    t735 = field<uint32_t>(self, 0x38) != 0 & 0xFF;
    gmem<uint32_t>(esp_after_call160 + 0xA0) = gmem<uint32_t>(esp_after_call160 + t733 * 4 + 0x38);
    t736 = field<uint32_t>(self, 0x3c) != 0 & 0xFF;
    gmem<uint32_t>(esp_after_call160 + 0xA4) = gmem<uint32_t>(esp_after_call160 + t735 * 4 + 0x38);
    gmem<uint32_t>(esp_after_call160 + 0xA8) = gmem<uint32_t>(esp_after_call160 + t736 * 4 + 0x38);
    if (gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x14) == 1) {
        if (!parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) {
        }
        gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x10) * 4 + 0x98) = eax_unk;
    }
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0081D8D7;
    if (eax_unk >= 0) {
        t740 = field<uint32_t>(edi_unk, 0x94);
        t741 = field<uint32_t>(esp_unk, 0x98);
        field<uint32_t>(edi_unk, 0x4) = eax_unk;
        sub_004B9240(gmem<uint32_t>(t740), edi_unk, gmem<uint32_t>(eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4))) + gmem<uint32_t>(t740) * 1 + 0x30) + (gmem<uint32_t>(gmem<uint32_t>(t740) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t740) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t740) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t740), 0x2A0, 0xB6, gmem<uint32_t>(gmem<uint32_t>(t740) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)))) * 1 + 0x18), gmem<uint32_t>(gmem<uint32_t>(t740) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)))) * 1 + 0x10), t741, 0, 0);
    }
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0081D943;
    if (gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x30) * 4 + 0x50) >= 0) {
        t743 = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x30) * 4 + 0x50);
        t744 = field<uint32_t>(edi_unk, 0x94);
        t745 = field<uint32_t>(esp_unk, 0x9c);
        field<uint32_t>(edi_unk, 0x4) = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x30) * 4 + 0x50);
        sub_004B9240(gmem<uint32_t>(t744), edi_unk, gmem<uint32_t>(t743 + t743 * 4 + (t743 + t743 * 4) + (t743 + t743 * 4 + (t743 + t743 * 4)) + (t743 + t743 * 4 + (t743 + t743 * 4) + (t743 + t743 * 4 + (t743 + t743 * 4))) + gmem<uint32_t>(t744) * 1 + 0x30) + (gmem<uint32_t>(gmem<uint32_t>(t744) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t744) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t744) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t744), 0x2A0, 0xD0, gmem<uint32_t>(gmem<uint32_t>(t744) + (t743 + t743 * 4 + (t743 + t743 * 4) + (t743 + t743 * 4 + (t743 + t743 * 4)) + (t743 + t743 * 4 + (t743 + t743 * 4) + (t743 + t743 * 4 + (t743 + t743 * 4)))) * 1 + 0x18), gmem<uint32_t>(gmem<uint32_t>(t744) + (t743 + t743 * 4 + (t743 + t743 * 4) + (t743 + t743 * 4 + (t743 + t743 * 4)) + (t743 + t743 * 4 + (t743 + t743 * 4) + (t743 + t743 * 4 + (t743 + t743 * 4)))) * 1 + 0x10), t745, 0, 0);
    }
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0081D9B2;
    if (gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x34) * 4 + 0xB0) >= 0) {
        t747 = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x34) * 4 + 0xB0);
        t748 = field<uint32_t>(edi_unk, 0x94);
        t749 = field<uint32_t>(esp_unk, 0xa0);
        field<uint32_t>(edi_unk, 0x4) = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x34) * 4 + 0xB0);
        sub_004B9240(gmem<uint32_t>(t748), edi_unk, gmem<uint32_t>(t747 + t747 * 4 + (t747 + t747 * 4) + (t747 + t747 * 4 + (t747 + t747 * 4)) + (t747 + t747 * 4 + (t747 + t747 * 4) + (t747 + t747 * 4 + (t747 + t747 * 4))) + gmem<uint32_t>(t748) * 1 + 0x30) + (gmem<uint32_t>(gmem<uint32_t>(t748) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t748) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t748) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t748), 0x2A0, 0x104, gmem<uint32_t>(gmem<uint32_t>(t748) + (t747 + t747 * 4 + (t747 + t747 * 4) + (t747 + t747 * 4 + (t747 + t747 * 4)) + (t747 + t747 * 4 + (t747 + t747 * 4) + (t747 + t747 * 4 + (t747 + t747 * 4)))) * 1 + 0x18), gmem<uint32_t>(gmem<uint32_t>(t748) + (t747 + t747 * 4 + (t747 + t747 * 4) + (t747 + t747 * 4 + (t747 + t747 * 4)) + (t747 + t747 * 4 + (t747 + t747 * 4) + (t747 + t747 * 4 + (t747 + t747 * 4)))) * 1 + 0x10), t749, 0, 0);
    }
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0081DA21;
    if (gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x38) * 4 + 0xB0) >= 0) {
        t751 = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x38) * 4 + 0xB0);
        t752 = field<uint32_t>(edi_unk, 0x94);
        t753 = field<uint32_t>(esp_unk, 0xa4);
        field<uint32_t>(edi_unk, 0x4) = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x38) * 4 + 0xB0);
        sub_004B9240(gmem<uint32_t>(t752), edi_unk, gmem<uint32_t>(t751 + t751 * 4 + (t751 + t751 * 4) + (t751 + t751 * 4 + (t751 + t751 * 4)) + (t751 + t751 * 4 + (t751 + t751 * 4) + (t751 + t751 * 4 + (t751 + t751 * 4))) + gmem<uint32_t>(t752) * 1 + 0x30) + (gmem<uint32_t>(gmem<uint32_t>(t752) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t752) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t752) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t752), 0x2A0, 0x11E, gmem<uint32_t>(gmem<uint32_t>(t752) + (t751 + t751 * 4 + (t751 + t751 * 4) + (t751 + t751 * 4 + (t751 + t751 * 4)) + (t751 + t751 * 4 + (t751 + t751 * 4) + (t751 + t751 * 4 + (t751 + t751 * 4)))) * 1 + 0x18), gmem<uint32_t>(gmem<uint32_t>(t752) + (t751 + t751 * 4 + (t751 + t751 * 4) + (t751 + t751 * 4 + (t751 + t751 * 4)) + (t751 + t751 * 4 + (t751 + t751 * 4) + (t751 + t751 * 4 + (t751 + t751 * 4)))) * 1 + 0x10), t753, 0, 0);
    }
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0081DA90;
    if (gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x3c) * 4 + 0xB0) >= 0) {
        t755 = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x3c) * 4 + 0xB0);
        t756 = field<uint32_t>(edi_unk, 0x94);
        t757 = field<uint32_t>(esp_unk, 0xa8);
        field<uint32_t>(edi_unk, 0x4) = gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x3c) * 4 + 0xB0);
        sub_004B9240(gmem<uint32_t>(t756), edi_unk, gmem<uint32_t>(t755 + t755 * 4 + (t755 + t755 * 4) + (t755 + t755 * 4 + (t755 + t755 * 4)) + (t755 + t755 * 4 + (t755 + t755 * 4) + (t755 + t755 * 4 + (t755 + t755 * 4))) + gmem<uint32_t>(t756) * 1 + 0x30) + (gmem<uint32_t>(gmem<uint32_t>(t756) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t756) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t756) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t756), 0x2A0, 0x138, gmem<uint32_t>(gmem<uint32_t>(t756) + (t755 + t755 * 4 + (t755 + t755 * 4) + (t755 + t755 * 4 + (t755 + t755 * 4)) + (t755 + t755 * 4 + (t755 + t755 * 4) + (t755 + t755 * 4 + (t755 + t755 * 4)))) * 1 + 0x18), gmem<uint32_t>(gmem<uint32_t>(t756) + (t755 + t755 * 4 + (t755 + t755 * 4) + (t755 + t755 * 4 + (t755 + t755 * 4)) + (t755 + t755 * 4 + (t755 + t755 * 4) + (t755 + t755 * 4 + (t755 + t755 * 4)))) * 1 + 0x10), t757, 0, 0);
    }
    field<uint32_t>(esp_unk, 0x30) = 0x1A;
    if (g_00EAEC58 != 0) {
        field<uint32_t>(esp_unk, 0x30) = 15;
    }
    field<uint16_t>(esp_unk, 0x140) = 0;
    field<uint32_t>(esp_unk, 0x142) = 0;
    field<uint32_t>(esp_unk, 0x146) = 0;
    field<uint32_t>(esp_unk, 0x14a) = 0;
    field<uint32_t>(esp_unk, 0x14e) = 0;
    field<uint32_t>(esp_unk, 0x152) = 0;
    field<uint32_t>(esp_unk, 0x156) = 0;
    field<uint32_t>(esp_unk, 0x15a) = 0;
    field<uint16_t>(esp_unk, 0x15e) = 0;
    field<uint32_t>(esp_unk, 0x38) = esp_unk + 0x108;
    field<uint32_t>(esp_unk, 0x2c) = esp_unk + 0xA0;
    field<uint32_t>(esp_unk, 0x44) = self + 0x34;
    field<uint32_t>(esp_unk, 0xc) = 3;
    do {
        if (gmem<uint32_t>(eax_unk) >= 5) {
            swprintf_s(esp_after_call0 + -8 + 0x148, 0x10, 0x9B5AD0, eax_unk - 4);
            do {
            } while ((uint16_t)(ecx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != 0);
            sub_00807BF0();
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(esp_after_call167 + -12 + 0x44) + 0x4), edi_unk, esp_after_call167 + -28 + 0x15C, gmem<uint32_t>(gmem<uint32_t>(esp_after_call167 + -12 + 0x44)) + 0x1AA, gmem<uint32_t>(gmem<uint32_t>(esp_after_call167 + -12 + 0x44) + 0x4), 0, 0, gmem<uint32_t>(gmem<uint32_t>(esp_after_call167 + 0x2C)), gmem<uint32_t>(esp_after_call167 + 0x30), 0);
        }
        t762 = field<uint32_t>(esp_unk, 0x44);
        field<uint32_t>(esp_unk, 0x2c) += 4;
        field<uint32_t>(esp_unk, 0x38) += 0x10;
        --field<uint32_t>(esp_unk, 0xc);
        field<uint32_t>(esp_unk, 0x44) = t762 + 4;
    } while (field<uint32_t>(esp_unk, 0xc) != 1);
    if (g_00EAEC58 == 0) goto L_0081DD27;
    if (g_00EAEC58 == 3) {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t763 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t763) + 0x530), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t763) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t763) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t763) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t763) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t763), 0x190 - (esi_unk + esi_unk * 2), 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t763) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t763) + 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0081DDDF;
        field<uint32_t>(edi_unk, 0x4) = 0x21;
        L_0081DC5E:;
    } else {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t766 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t766) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t766) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t766) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t766) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t766), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t766) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t766) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t766) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t766) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t766), 0x50 - esi_unk + (0x50 - esi_unk) * 4, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t766) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t766) + 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0081DDDF;
        field<uint32_t>(edi_unk, 0x4) = 0x21;
        goto L_0081DC5E;
        L_0081DD27:;
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t769 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t769) + 0x530), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t769) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t769) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t769) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t769) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t769), 0x190, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t769) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t769) + 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0081DDDF;
        field<uint32_t>(edi_unk, 0x4) = 0x21;
    }
    sub_004B9240(edi_unk);
    L_0081DDDF:;
    t773 = field<uint32_t>(field<uint32_t>(esp_unk, 0x28), 0x11c04);
    field<uint32_t>(esp_unk, 0x10) = _fp0;
    field<uint32_t>(esp_unk, 0x14) = _fp0;
    field<uint32_t>(esp_unk, 0x18) = _fp0;
    field<uint32_t>(esp_unk, 0x1c) = _fp0;
    if ((int32_t)t773 >= 0x100) goto L_0081DEA9;
    if ((int32_t)field<uint32_t>(g_00EC29C0, 0x4) < 0x1F0) goto L_0081DEA9;
    if ((int32_t)field<uint32_t>(g_00EC29C0, 0x8) >= 0x1F0) {
        gmem<uint32_t>(_p + edi_unk * 1 + 0x4) = 0x1F0;
        _p = field<uint32_t>(edi_unk, 0x11c04) * 0x11C;
        gmem<uint32_t>(_p + edi_unk * 1 + 0x8) = 0x1F0;
        _p = field<uint32_t>(edi_unk, 0x11c04) * 0x11C;
        strcpy_s(_p, _p + edi_unk * 1 + 12, 0x100, 0xA0EE78);
        _p = field<uint32_t>(edi_unk, 0x11c04) * 0x11C;
        t777 = gmem<uint32_t>(esp_after_call173 + 0x20);
        gmem<uint32_t>(_p + edi_unk * 1 + 0x10C) = gmem<uint32_t>(esp_after_call173 + 0x1C);
        t778 = gmem<uint32_t>(esp_after_call173 + 0x24);
        gmem<uint32_t>(_p + edi_unk * 1 + 0x10C + 0x4) = t777;
        t779 = gmem<uint32_t>(esp_after_call173 + 0x28);
        gmem<uint32_t>(_p + edi_unk * 1 + 0x10C + 0x8) = t778;
        gmem<uint32_t>(_p + edi_unk * 1 + 0x10C + 0xC) = t779;
        _p = (field<uint32_t>(edi_unk, 0x11c04) + 1) * 0x11C;
        gmem<uint32_t>(_p + edi_unk * 1) = 0;
        ++field<uint32_t>(edi_unk, 0x11c04);
    }
    t780 = field<uint32_t>(self, 0x8);
    t782 = ((edx_unk & 0xFFFFFF00 | (uint8_t)field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) & 0xFFFFFF00 | (uint8_t)(edx_unk & 0xFFFFFF00 | (uint8_t)field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) >> 5 & 0xFF) & 0xFFFFFF00 | (uint8_t)((edx_unk & 0xFFFFFF00 | (uint8_t)field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) & 0xFFFFFF00 | (uint8_t)(edx_unk & 0xFFFFFF00 | (uint8_t)field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) >> 5 & 0xFF) & 1 & 0xFF;
    field<uint8_t>(esp_unk, 0x27) = 0;
    field<uint8_t>(esp_unk, 0x37) = (uint8_t)t782;
    if ((int32_t)t780 > 0x14) {
        if (_n % _d == 0) goto L_0081DEE5;
    }
    if ((uint8_t)edx_unk == 0) goto L_0081DF1D;
    L_0081DEE5:;
    field<uint32_t>(self, 0x5c) = _fp0;
    _fp1 = field<uint32_t>(self, 0x60);
    field<uint32_t>(self, 0x64) = _fp1;
    if (gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x14) != 1) goto L_0081DF6E;
    ++gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x2C);
    t784 = field<uint32_t>(self, 0x10);
    t785 = gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x2C);
    field<uint8_t>(esp_unk, 0x27) = 1;
    if (t785 < gmem<uint32_t>(self + t784 * 4 + 0x44)) goto L_0081DF8D;
    gmem<uint32_t>(self + eax_unk * 4 + 0x2C) = 0;
    goto L_0081DF8D;
    L_0081DF1D:;
    if ((int32_t)field<uint32_t>(self, 0xc) > 0x14) {
        _n = (field<uint32_t>(self, 0xc) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(self, 0xc);
        if (_n % _d == 0) goto L_0081DF3B;
    }
    if ((uint8_t)ecx_unk == 0) goto L_0081DF8D;
    L_0081DF3B:;
    field<uint32_t>(self, 0x5c) = _fp0;
    _fp1 = field<uint32_t>(self, 0x60);
    field<uint32_t>(self, 0x64) = _fp1;
    if (gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x14) != 1) goto L_0081DF7D;
    --gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x2C);
    field<uint8_t>(esp_unk, 0x27) = 1;
    if ((int32_t)gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x2C) >= 0) goto L_0081DF8D;
    gmem<uint32_t>(self + eax_unk * 4 + 0x2C) = gmem<uint32_t>(self + eax_unk * 4 + 0x44) - 1;
    goto L_0081DF8D;
    L_0081DF6E:;
    --field<uint32_t>(self, 0x10);
    if ((int32_t)gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x14) >= 0) goto L_0081DF8D;
    field<uint32_t>(self, 0x10) = 5;
    goto L_0081DF8D;
    L_0081DF7D:;
    t790 = field<uint32_t>(self, 0x10) + 1;
    ++field<uint32_t>(self, 0x10);
    if (t790 >= 6) {
        field<uint32_t>(self, 0x10) = 0;
    }
    if ((field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0x10) == 0) goto L_0081DFE4;
    if (field<uint32_t>(self, 0x10) != 5) goto L_0081DFC5;
    if (g_00EAD0C8 == 0) goto L_0081DFC5;
    if (field<uint32_t>(g_00EAD0C8, 0x38) == 0) goto L_0081DFC5;
    L_0081DFB1:;
    if (self != field<uint32_t>(eax_unk, 0x4)) {
        if (field<uint32_t>(eax_unk, 0x10) != 0) goto L_0081DFB1;
        goto L_0081DFC5;
    }
    eax_unk = 3;
    L_0081DFC5:;
    ++gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x14);
    if ((int32_t)gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x14) >= 2) {
        gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x14) = 0;
    }
    if (field<uint8_t>(esp_unk, 0x27) != 1) goto L_0081E0A3;
    if (field<uint32_t>(self, 0x10) == 0) {
        field<uint8_t>(field<uint32_t>(esp_unk, 0x4c), 0x165) = (uint8_t)(eax_unk & 0xFFFFFF00 | (int32_t)field<uint32_t>(self, 0x2c) > 0 & 0xFF);
    }
    if (field<uint32_t>(self, 0x10) == 1) {
        field<uint8_t>(field<uint32_t>(esp_unk, 0x4c), 0x164) = (uint8_t)(edx_unk & 0xFFFFFF00 | (int32_t)field<uint32_t>(self, 0x30) > 0 & 0xFF);
    }
    if (field<uint32_t>(self, 0x10) == 2) {
        t799 = field<uint32_t>(self, 0x34);
        t801 = field<uint32_t>(esp_unk, 0x40);
        gmem<uint32_t>(esp_after_call0 + -8 + 0x54) = field<uint32_t>(self, 0x34);
        WaitForSingleObject(t799, field<uint32_t>(field<uint32_t>(esp_unk, 0x40), 0x78), 0xFFFFFFFF);
        field<uint32_t>(t801, 0x68) = gmem<uint32_t>(esp_after_call174 + 0x4C);
        field<uint16_t>(t801, 0x60) = 0;
        ReleaseMutex(0, field<uint32_t>(t801, 0x78));
    }
    if (field<uint32_t>(self, 0x10) == 3) {
        t806 = field<uint32_t>(esi_unk, 0x78);
        gmem<uint32_t>(esp_after_call0 + -8 + 0x48) = field<uint32_t>(self, 0x38);
        WaitForSingleObject(t806, field<uint32_t>(esi_unk, 0x78), 0xFFFFFFFF);
        field<uint32_t>(esi_unk, 0x6c) = gmem<uint32_t>(esp_after_call176 + 0x40);
        field<uint16_t>(esi_unk, 0x62) = 0;
        ReleaseMutex(field<uint32_t>(esi_unk, 0x78), field<uint32_t>(esi_unk, 0x78));
    }
    if (field<uint32_t>(self, 0x10) == 4) {
        WaitForSingleObject(field<uint32_t>(esi_unk, 0x78), 0xFFFFFFFF);
        field<uint32_t>(esi_unk, 0x70) = field<uint32_t>(self, 0x3c);
        field<uint16_t>(esi_unk, 0x64) = 0;
        ReleaseMutex(field<uint32_t>(esi_unk, 0x78), field<uint32_t>(esi_unk, 0x78));
    }
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x264) ^ esp_after_call0 + 12);
    L_0081D36F:;
    L_0081D8D7:;
    L_0081D943:;
    L_0081D9B2:;
    L_0081DA21:;
    L_0081DA90:;
    L_0081DEA9:;
    L_0081DF8D:;
    L_0081DFE4:;
    L_0081E0A3:;
}
// 0x0081E0C0 - clTestModeMenuLamp__vslot3_00A0F620
// @lift 0081E0C0
// @branches 3
// @indirect 0
uint32_t clTestModeMenuLamp__vslot3_00A0F620(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t esi_unk = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    if (g_00EAEEB4 == 0) goto L_0081E0E7;
    if (field<uint32_t>(g_00EAEEB4, 0x20) == 2) {
        if (field<uint32_t>(g_00EAEEB4, 0x24) == 2) goto L_0081E0EE;
    }
    field<uint32_t>(field<uint32_t>(g_00EC2A08, 0x190), 0x48) = 13;
    L_0081E0EE:;
    field<uint16_t>(g_00EC2A08, 0x164) = 0;
    WaitForSingleObject(g_00EAEEB4, field<uint32_t>(esi_unk, 0xb8), 0xFFFFFFFF);
    field<uint32_t>(esi_unk, 0xa8) = 0;
    field<uint16_t>(esi_unk, 0xa0) = 0;
    ReleaseMutex(0, field<uint32_t>(esi_unk, 0xb8));
    WaitForSingleObject(field<uint32_t>(esi_unk, 0xb8), 0xFFFFFFFF);
    field<uint32_t>(esi_unk, 0xac) = 0;
    field<uint16_t>(esi_unk, 0xa2) = 0;
    ReleaseMutex(0, field<uint32_t>(esi_unk, 0xb8));
    WaitForSingleObject(field<uint32_t>(esi_unk, 0xb8), 0xFFFFFFFF);
    field<uint32_t>(esi_unk, 0xb0) = 0;
    field<uint16_t>(esi_unk, 0xa4) = 0;
    return ReleaseMutex(0, field<uint32_t>(esi_unk, 0xb8));
    L_0081E0E7:;
}
    }
}
