// ---------------------------------------------------------------------------
// clTestModeMenuAnalog.cpp - reconstructed runtime sources, group "clTestModeMenuAnalog" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTestModeMenuAnalog.h"
namespace mkdx {
    namespace ui {
// 0x00807290 - clTestModeMenuAnalog__destroy
// @lift 00807290
// @this ecx
// @branches 3
// @indirect 0
// @calls 00830CA0
uint32_t clTestModeMenuAnalog__destroy(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t r21;
    uint32_t r16 = guest_undefined();
    uint32_t r23;
    uint32_t r18 = guest_undefined();
    uint32_t phi1;
    (void)self;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    if (field<uint32_t>(in_eax, 0x4) == 0) {
        if (field<uint32_t>(field<uint32_t>(in_eax, 0x4), 0x14) != 0) {
            do {
            } while (field<uint32_t>(field<uint32_t>(esi_unk, 0x14), 0x14) != 0);
        }
        r21 = sub_00830CA0(0x18);
        field<uint32_t>(esi_unk, 0x14) = r21;
        phi1 = r16;
    } else {
        r23 = sub_00830CA0(0x18);
        field<uint32_t>(in_eax, 0x4) = r23;
        phi1 = r18;
    }
    phi1 = 1;
    field<uint32_t>(phi1, 0x8) = 0;
    field<uint32_t>(phi1, 0xc) = a0;
    field<uint32_t>(phi1, 0x10) = 0;
    field<uint32_t>(phi1, 0x14) = 0;
    field<uint32_t>(phi1, 0x4) = 0xFFFFFFFF;
    return phi1;
}
// 0x00808AB0 - clTestModeMenuAnalog__dtor_delete_00A0F518
// @lift 00808AB0
// @this ecx
// @branches 0
// @indirect 0
// @calls 00807100, 00807290
uint32_t clTestModeMenuAnalog__dtor_delete_00A0F518(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _p;
    uint32_t t14;
    uint32_t t16;
    sub_00807100(field<uint32_t>(self, 0x4), field<uint32_t>(self, 0x4), in_edi, in_esi);
    _p = 0x4EC4EC4F * field<uint32_t>(g_00EC29C0, 0x4);
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x4) = (int32_t)(((int32_t)(_p >> 0x20) >> 3 >> 0x1F) + ((int32_t)(_p >> 0x20) >> 3) - (((int32_t)(_p >> 0x20) >> 3 >> 0x1F) + ((int32_t)(_p >> 0x20) >> 3) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1;
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x8) = 2;
    sub_00807290(0x92);
    field<uint32_t>(self, 0x10) = 0;
    t14 = field<uint32_t>(g_00EC2A08, 0x190);
    field<uint32_t>(self, 0x14) = field<uint32_t>(field<uint32_t>(field<uint32_t>(g_00EC2A08, 0x190), 0x34), 0x30);
    t16 = field<uint32_t>(field<uint32_t>(t14, 0x34), 0x38);
    field<uint32_t>(self, 0x18) = field<uint32_t>(field<uint32_t>(t14, 0x34), 0x38);
    field<uint32_t>(self, 0x1c) = 0;
    return t16;
}
// 0x00808B20 - clTestModeMenuAnalog__vslot2_00A0F518
// @lift 00808B20
// @this ecx
// @branches 57
// @indirect 0
// @calls 00808340, 00849910, 004B9240, 004B9110, 00808940, 00806BD0, 00830CA0, 008071F0, 00806B50, 008C68A1, 0084F5E0, 00600F20
uint32_t clTestModeMenuAnalog__vslot2_00A0F518(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_after_call144 = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t esp_after_call145 = guest_undefined();
    uint32_t r483;
    uint32_t fpu_sw = guest_undefined();
    uint32_t edx_clobber = guest_undefined();
    uint32_t t486;
    uint32_t t487;
    uint32_t t488;
    uint32_t t485;
    uint32_t t494;
    uint32_t t496;
    uint32_t ebx_unk = guest_undefined();
    uint32_t t497;
    uint32_t t498;
    uint32_t esp_after_call146 = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t t501;
    uint32_t edx_unk = guest_undefined();
    uint32_t esp_after_call148 = guest_undefined();
    uint32_t esp_after_call149 = guest_undefined();
    uint32_t esp_after_call150 = guest_undefined();
    uint32_t t509;
    uint32_t esp_after_call151 = guest_undefined();
    uint32_t esp_after_call152 = guest_undefined();
    uint32_t t515;
    uint32_t esp_after_call153 = guest_undefined();
    uint32_t esp_after_call154 = guest_undefined();
    uint32_t esp_after_call155 = guest_undefined();
    uint32_t esp_after_call156 = guest_undefined();
    uint32_t t511;
    uint32_t esp_after_call157 = guest_undefined();
    uint32_t _p;
    uint32_t esp_after_call159 = guest_undefined();
    uint32_t t526;
    uint32_t t527;
    uint32_t esp_after_call160 = guest_undefined();
    uint32_t esp_after_call162 = guest_undefined();
    uint32_t t532;
    uint32_t t533;
    uint32_t t534;
    uint32_t esp_after_call163 = guest_undefined();
    uint32_t esp_after_call165 = guest_undefined();
    uint32_t t539;
    uint32_t t540;
    uint32_t t541;
    uint32_t esp_after_call166 = guest_undefined();
    uint32_t t544;
    uint32_t t545;
    uint32_t t546;
    uint32_t t547;
    uint32_t esp_after_call167 = guest_undefined();
    uint32_t t550;
    uint32_t t551;
    uint32_t t552;
    uint32_t t553;
    uint32_t esp_after_call141 = guest_undefined();
    uint32_t esp_after_call142 = guest_undefined();
    uint32_t phi7;
    uint32_t t557;
    uint32_t phi6;
    uint32_t t558;
    uint32_t t559;
    uint32_t t560;
    uint32_t esp_after_call143 = guest_undefined();
    uint32_t phi9;
    uint32_t t564;
    uint32_t phi8;
    uint32_t t565;
    uint32_t t566;
    uint32_t t567;
    uint32_t esp_after_call175 = guest_undefined();
    uint32_t t571;
    uint32_t t572;
    uint32_t t573;
    uint32_t t574;
    uint32_t t576;
    uint32_t t578;
    uint32_t t579;
    uint32_t t581;
    uint32_t t582;
    uint32_t t583;
    uint32_t t584;
    uint32_t esp_after_call179 = guest_undefined();
    uint32_t t586;
    uint32_t t587;
    uint32_t esp_after_call181 = guest_undefined();
    uint32_t t592;
    uint32_t esp_after_call182 = guest_undefined();
    uint32_t t595;
    uint32_t t596;
    uint32_t t597;
    uint32_t t600;
    uint32_t r602;
    uint32_t esi_unk = guest_undefined();
    uint32_t esp_after_call186 = guest_undefined();
    uint32_t t610;
    uint32_t t608;
    uint32_t t609;
    uint32_t t606;
    uint32_t t611;
    uint32_t t612;
    uint32_t esp_after_call188 = guest_undefined();
    uint32_t t621;
    uint32_t t624;
    uint32_t t627;
    uint32_t t628;
    double _fp0;
    double _fp2;
    double _fp3;
    double _fp1 = guest_undefined();
    double _fp4;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x2FC + 0x2F8) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x2FC;
    gmem<uint32_t>(esp_after_call144 + -12 + 0x24) = self;
    if (g_00EAD0C8 == 0) goto L_00809B8B;
    if (field<uint32_t>(g_00EAD0C8, 0x70) == 0) goto L_00809B8B;
    if (field<uint8_t>(field<uint32_t>(field<uint32_t>(g_00EAD0C8, 0x70), 0xa0), 0x40) == 0) goto L_00809B8B;
    if (field<uint32_t>(field<uint32_t>(g_00EAD0C8, 0x70), 0x94) == 0) goto L_00809B8B;
    field<uint32_t>(esp_unk, 0x44) = g_00EC2A08 + 0x190;
    field<uint32_t>(esp_unk, 0x1c) = field<uint32_t>(g_00EC2A08, 0x190) + 0x30;
    field<uint32_t>(esp_unk, 0xb0) = 0x258;
    field<uint32_t>(esp_unk, 0xbc) = 0x258;
    field<uint32_t>(esp_unk, 0xc8) = 0x258;
    field<uint32_t>(esp_unk, 0x4c) = 0x258;
    field<uint32_t>(esp_unk, 0x58) = 0x258;
    field<uint32_t>(esp_unk, 0x64) = 0x258;
    field<uint32_t>(esp_unk, 0x10) = g_00EC2A08;
    field<uint32_t>(esp_unk, 0xac) = 0xA0E36C;
    field<uint32_t>(esp_unk, 0xb4) = 0xD0;
    field<uint32_t>(esp_unk, 0xb8) = 0xA0E378;
    field<uint32_t>(esp_unk, 0xc0) = 0xEA;
    field<uint32_t>(esp_unk, 0xc4) = 0xA0E384;
    field<uint32_t>(esp_unk, 0xcc) = 0x104;
    field<uint32_t>(esp_unk, 0xd0) = 0xA0E390;
    field<uint32_t>(esp_unk, 0xd4) = 0x190;
    field<uint32_t>(esp_unk, 0xd8) = 0x138;
    field<uint32_t>(esp_unk, 0xdc) = 0xA0E3B0;
    field<uint32_t>(esp_unk, 0xe0) = 0x190;
    field<uint32_t>(esp_unk, 0xe4) = 0x16C;
    field<uint32_t>(esp_unk, 0x48) = 0x93;
    field<uint32_t>(esp_unk, 0x50) = 0xD0;
    field<uint32_t>(esp_unk, 0x54) = 0x94;
    field<uint32_t>(esp_unk, 0x5c) = 0xEA;
    field<uint32_t>(esp_unk, 0x60) = 0x95;
    field<uint32_t>(esp_unk, 0x68) = 0x104;
    field<uint32_t>(esp_unk, 0x6c) = 0x96;
    field<uint32_t>(esp_unk, 0x70) = 0x190;
    field<uint32_t>(esp_unk, 0x74) = 0x138;
    field<uint32_t>(esp_unk, 0x78) = 0x93;
    field<uint32_t>(esp_unk, 0x7c) = 0x20D;
    field<uint32_t>(esp_unk, 0x80) = 0xD0;
    field<uint32_t>(esp_unk, 0x84) = 0x94;
    field<uint32_t>(esp_unk, 0x88) = 0x20D;
    field<uint32_t>(esp_unk, 0x8c) = 0xEA;
    field<uint32_t>(esp_unk, 0x90) = 0x95;
    field<uint32_t>(esp_unk, 0x94) = 0x20D;
    field<uint32_t>(esp_unk, 0x98) = 0x104;
    field<uint32_t>(esp_unk, 0x9c) = 0x96;
    field<uint32_t>(esp_unk, 0xa0) = 0x190;
    field<uint32_t>(esp_unk, 0xa4) = 0x138;
    if (g_00EAEC58 == 0) {
        field<uint32_t>(esp_unk, 0xc) = esp_unk + 0x78;
    } else {
        field<uint32_t>(esp_unk, 0xc) = esp_unk + 0x48;
    }
    gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
    r483 = sub_00808340(self + 0x20, ecx_unk);
    gmem<uint32_t>(esp_after_call145 + 0x40) = 0xFFFF0000;
    if (parity8((uint8_t)((r483 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) {
        field<uint32_t>(esp_unk, 0x40) = 0xFFFFFFFF;
    }
    t485 = field<uint32_t>(g_00EC29F4, 0x10);
    field<uint32_t>(esp_unk, 0x20) = field<uint32_t>(edx_clobber, 0x124);
    t486 = field<uint32_t>(edx_clobber, 0x128);
    t487 = field<uint32_t>(edx_clobber, 0x12c);
    field<uint32_t>(esp_unk, 0x14) = field<uint32_t>(edx_clobber, 0x128);
    t488 = t486 - field<uint32_t>(self, 0x14);
    field<uint32_t>(esp_unk, 0x30) = t487;
    field<uint32_t>(esp_unk, 0x34) = ((int32_t)(t488 + ((t488 & 0x80000000 ? 0xFFFFFFFF : 0) & 0x7F)) >> 7) + ((int32_t)(t488 + ((t488 & 0x80000000 ? 0xFFFFFFFF : 0) & 0x7F)) >> 7);
    field<uint32_t>(esp_unk, 0x28) = ((int32_t)(field<uint32_t>(esp_unk, 0x30) - field<uint32_t>(self, 0x18) + ((field<uint32_t>(esp_unk, 0x30) - field<uint32_t>(self, 0x18) & 0x80000000 ? 0xFFFFFFFF : 0) & 0x7F)) >> 7) + ((int32_t)(field<uint32_t>(esp_unk, 0x30) - field<uint32_t>(self, 0x18) + ((field<uint32_t>(esp_unk, 0x30) - field<uint32_t>(self, 0x18) & 0x80000000 ? 0xFFFFFFFF : 0) & 0x7F)) >> 7);
    field<uint32_t>(esp_unk, 0x3c) = ((int32_t)(field<uint32_t>(esp_unk, 0x20) - ((int32_t)(field<uint32_t>(t485, 0x60) + field<uint32_t>(t485, 0x50) - (field<uint32_t>(t485, 0x60) + field<uint32_t>(t485, 0x50) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1) + ((field<uint32_t>(esp_unk, 0x20) - ((int32_t)(field<uint32_t>(t485, 0x60) + field<uint32_t>(t485, 0x50) - (field<uint32_t>(t485, 0x60) + field<uint32_t>(t485, 0x50) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1) & 0x80000000 ? 0xFFFFFFFF : 0) & 0x7F)) >> 7) + ((int32_t)(field<uint32_t>(esp_unk, 0x20) - ((int32_t)(field<uint32_t>(t485, 0x60) + field<uint32_t>(t485, 0x50) - (field<uint32_t>(t485, 0x60) + field<uint32_t>(t485, 0x50) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1) + ((field<uint32_t>(esp_unk, 0x20) - ((int32_t)(field<uint32_t>(t485, 0x60) + field<uint32_t>(t485, 0x50) - (field<uint32_t>(t485, 0x60) + field<uint32_t>(t485, 0x50) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1) & 0x80000000 ? 0xFFFFFFFF : 0) & 0x7F)) >> 7);
    if (field<uint32_t>(self, 0x1c) != 2) {
        field<uint32_t>(esp_unk, 0xe8) = _fp0;
        field<uint32_t>(esp_unk, 0x18) = 5;
        field<uint32_t>(esp_unk, 0xec) = _fp0;
        field<uint32_t>(esp_unk, 0xf0) = _fp0;
        field<uint32_t>(esp_unk, 0xf4) = _fp0;
        goto L_00808DF0;
        L_00808DF0:;
        t494 = field<uint32_t>(esp_unk, 0xec);
        gmem<uint32_t>(esp_unk - 0xFFFFFFF0) = field<uint32_t>(esp_unk, 0xe8);
        t496 = gmem<uint32_t>(esp_unk - 0x10 + 0x100);
        gmem<uint32_t>(esp_unk - 0x10 + 0x4) = t494;
        t497 = gmem<uint32_t>(esp_unk - 0x10 + 0x104);
        gmem<uint32_t>(esp_unk - 0x10 + 0x8) = t496;
        t498 = field<uint32_t>(ebx_unk, 0xfffffff8);
        gmem<uint32_t>(esp_unk - 0x10 + 0xC) = t497;
        sub_00849910(gmem<uint32_t>(ebx_unk), t498, 0);
        --gmem<uint32_t>(esp_after_call146 + 0x18);
        if (gmem<uint32_t>(esp_after_call146 + 0x18) != 1) goto L_00808DF0;
        if (g_00EAEC58 == 0) {
            field<uint32_t>(esp_unk, 0x18) = field<uint32_t>(esp_unk, 0xc) + 4;
            field<uint32_t>(esp_unk, 0xc) = 4;
            do {
                if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_00808EB3;
                if (eax_unk >= 0) {
                    t501 = field<uint32_t>(edi_unk, 0x94);
                    field<uint32_t>(edi_unk, 0x4) = eax_unk;
                    sub_004B9240(gmem<uint32_t>(t501), edi_unk, gmem<uint32_t>(eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4))) + gmem<uint32_t>(t501) * 1 + 0x30) + (gmem<uint32_t>(gmem<uint32_t>(t501) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t501) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t501) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t501), gmem<uint32_t>(edx_unk), field<uint32_t>(edx_unk, 0x4), 0, gmem<uint32_t>(eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4))) + gmem<uint32_t>(t501) * 1 + 0x10), 0xFFFFFFFF, 0, 0);
                }
                --field<uint32_t>(esp_unk, 0xc);
                field<uint32_t>(esp_unk, 0x18) = edx_unk + 12;
            } while (field<uint32_t>(esp_unk, 0xc) != 1);
        } else {
            field<uint32_t>(esp_unk, 0x18) = 4;
            do {
                sub_004B9110(field<uint32_t>(ebx_unk, 0xfffffffc), gmem<uint32_t>(ebx_unk), field<uint32_t>(ebx_unk, 0x4));
                --gmem<uint32_t>(esp_after_call148 + 0x18);
            } while (gmem<uint32_t>(esp_after_call148 + 0x18) - 1 != 0);
        }
        field<uint32_t>(esp_unk, 0xc) = 0x1A;
        if (g_00EAEC58 != 0) {
            field<uint32_t>(esp_unk, 0xc) = 15;
        }
        if (field<uint32_t>(field<uint32_t>(esp_unk, 0x24), 0x1c) == 1) {
            field<uint32_t>(esp_unk, 0x3c) = 0;
            field<uint32_t>(esp_unk, 0x34) = 0;
            field<uint32_t>(esp_unk, 0x28) = 0;
        }
        sub_00808940((field<uint32_t>(esp_unk, 0x3c) ^ (field<uint32_t>(esp_unk, 0x3c) & 0x80000000 ? 0xFFFFFFFF : 0)) - (field<uint32_t>(esp_unk, 0x3c) & 0x80000000 ? 0xFFFFFFFF : 0), esp_after_call0 + -4 + 0xFC, 3, 1);
        sub_004B9240(gmem<uint32_t>(esp_after_call149 + 0x18), edi_unk, esp_after_call149 + -28 + 0x114, 0x2D8, 0xD0, 0, 0, 0xFFFFFFFF, gmem<uint32_t>(esp_after_call149 + 0x18), 0);
        t509 = (gmem<uint32_t>(esp_after_call150 + 0x34) ^ (gmem<uint32_t>(esp_after_call150 + 0x34) & 0x80000000 ? 0xFFFFFFFF : 0)) - (gmem<uint32_t>(esp_after_call150 + 0x34) & 0x80000000 ? 0xFFFFFFFF : 0);
        t511 = (field<uint32_t>(esp_unk, 0x3c) ^ (field<uint32_t>(esp_unk, 0x3c) & 0x80000000 ? 0xFFFFFFFF : 0)) - (field<uint32_t>(esp_unk, 0x3c) & 0x80000000 ? 0xFFFFFFFF : 0);
        gmem<uint32_t>(esp_after_call150 + -12 + 0x24) = (gmem<uint32_t>(esp_after_call150 + 0x34) ^ (gmem<uint32_t>(esp_after_call150 + 0x34) & 0x80000000 ? 0xFFFFFFFF : 0)) - (gmem<uint32_t>(esp_after_call150 + 0x34) & 0x80000000 ? 0xFFFFFFFF : 0);
        sub_00808940(t509, esp_after_call150 + -4 + 0xFC, 3, 1);
        sub_004B9240(edi_unk, esp_after_call151 + -28 + 0x114, 0x2D8, 0xEA, 0, 0, 0xFFFFFFFF, gmem<uint32_t>(esp_after_call151 + 0x18), 0);
        t515 = (gmem<uint32_t>(esp_after_call152 + 0x28) ^ (gmem<uint32_t>(esp_after_call152 + 0x28) & 0x80000000 ? 0xFFFFFFFF : 0)) - (gmem<uint32_t>(esp_after_call152 + 0x28) & 0x80000000 ? 0xFFFFFFFF : 0);
        gmem<uint32_t>(esp_after_call152 + -12 + 0x104) = (gmem<uint32_t>(esp_after_call152 + 0x28) ^ (gmem<uint32_t>(esp_after_call152 + 0x28) & 0x80000000 ? 0xFFFFFFFF : 0)) - (gmem<uint32_t>(esp_after_call152 + 0x28) & 0x80000000 ? 0xFFFFFFFF : 0);
        sub_00808940(t515, esp_after_call152 + -4 + 0xEC, 3, 1);
        sub_004B9240(edi_unk, esp_after_call153 + -28 + 0x104, 0x2D8, 0x104, 0, 0, 0xFFFFFFFF, gmem<uint32_t>(esp_after_call153 + 0x18), 0);
        swprintf_s(esp_after_call154 + -4 + 0x30, esp_after_call154 + -4 + 0x30, 2, 0x9FC090);
        swprintf_s(esp_after_call155 + -8 + 0x40, 2, 0x9FC08C);
        swprintf_s(esp_after_call156 + -8 + 0x108, 0x80, 0xA0E404, t511);
        gmem<uint32_t>(esp_after_call157 + 0xF8) = _fp0;
        gmem<uint32_t>(esp_after_call157 + 0x10 + 0xEC) = _fp0;
        gmem<uint32_t>(esp_after_call157 + -4 + 0xF4) = _fp0;
        gmem<uint32_t>(esp_after_call157 + -8 + 0xFC) = _fp0;
        WideCharToMultiByte(esp_after_call157 + -12 + 0x20C, 0, 0, esp_after_call157 + -20 + 0x114, 0xFFFFFFFF, esp_after_call157 + -12 + 0x20C, 0x100, 0, 0);
        if ((int32_t)field<uint32_t>(g_00EAF4A4, 0x11c04) >= 0x100) goto L_0080914D;
        if ((int32_t)field<uint32_t>(g_00EC29C0, 0x4) < 0x2D0) goto L_0080914D;
        if ((int32_t)field<uint32_t>(g_00EC29C0, 0x8) >= 0xD0) {
            _p = field<uint32_t>(g_00EAF4A4, 0x11c04) * 0x11C;
            gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x4) = 0x2D0;
            _p = field<uint32_t>(g_00EAF4A4, 0x11c04) * 0x11C;
            gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x8) = 0xD0;
            _p = field<uint32_t>(g_00EAF4A4, 0x11c04) * 0x11C;
            strcpy_s(esp_unk + 0x200, _p + g_00EAF4A4 * 1 + 12, 0x100, esp_unk + 0x200);
            _p = field<uint32_t>(g_00EAF4A4, 0x11c04) * 0x11C;
            gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x10C) = gmem<uint32_t>(esp_after_call159 + 0xF4);
            t526 = gmem<uint32_t>(esp_after_call159 + 0xFC);
            gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x10C + 0x4) = gmem<uint32_t>(esp_after_call159 + 0xF8);
            t527 = gmem<uint32_t>(esp_after_call159 + 0x100);
            gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x10C + 0x8) = t526;
            gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x10C + 0xC) = t527;
            _p = (field<uint32_t>(g_00EAF4A4, 0x11c04) + 1) * 0x11C;
            gmem<uint32_t>(_p + g_00EAF4A4 * 1) = 0;
            ++field<uint32_t>(g_00EAF4A4, 0x11c04);
        }
        swprintf_s(esp_after_call0 + -8 + 0x108, esp_after_call0 + -8 + 0x108, 0x80, 0xA0E404, field<uint32_t>(esp_unk, 0x18));
        gmem<uint32_t>(esp_after_call160 + 0x10 + 0xE8) = _fp0;
        gmem<uint32_t>(esp_after_call160 + -4 + 0xF0) = _fp0;
        gmem<uint32_t>(esp_after_call160 + -8 + 0xF8) = _fp0;
        gmem<uint32_t>(esp_after_call160 + -12 + 0x100) = _fp0;
        WideCharToMultiByte(0, 0, esp_after_call160 + -20 + 0x114, 0xFFFFFFFF, esp_after_call160 + -12 + 0x20C, 0x100, 0, 0);
        if ((int32_t)field<uint32_t>(g_00EAF4A4, 0x11c04) >= 0x100) goto L_00809277;
        if ((int32_t)field<uint32_t>(g_00EC29C0, 0x4) < 0x2D0) goto L_00809277;
        if ((int32_t)field<uint32_t>(g_00EC29C0, 0x8) >= 0xEA) {
            _p = field<uint32_t>(g_00EAF4A4, 0x11c04) * 0x11C;
            gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x4) = 0x2D0;
            _p = field<uint32_t>(g_00EAF4A4, 0x11c04) * 0x11C;
            gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x8) = 0xEA;
            _p = field<uint32_t>(g_00EAF4A4, 0x11c04) * 0x11C;
            strcpy_s(_p, _p + g_00EAF4A4 * 1 + 12, 0x100, esp_unk + 0x200);
            _p = field<uint32_t>(g_00EAF4A4, 0x11c04) * 0x11C;
            t532 = gmem<uint32_t>(esp_after_call162 + 0xF8);
            gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x10C) = gmem<uint32_t>(esp_after_call162 + 0xF4);
            t533 = gmem<uint32_t>(esp_after_call162 + 0xFC);
            gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x10C + 0x4) = t532;
            t534 = gmem<uint32_t>(esp_after_call162 + 0x100);
            gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x10C + 0x8) = t533;
            gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x10C + 0xC) = t534;
            _p = (field<uint32_t>(g_00EAF4A4, 0x11c04) + 1) * 0x11C;
            gmem<uint32_t>(_p + g_00EAF4A4 * 1) = 0;
            ++field<uint32_t>(g_00EAF4A4, 0x11c04);
        }
        swprintf_s(field<uint32_t>(esp_unk, 0xf8), esp_after_call0 + -8 + 0x108, 0x80, 0xA0E404, field<uint32_t>(esp_unk, 0xf8));
        gmem<uint32_t>(esp_after_call163 + 0x10 + 0xE8) = _fp0;
        gmem<uint32_t>(esp_after_call163 + -4 + 0xF0) = _fp0;
        gmem<uint32_t>(esp_after_call163 + -8 + 0xF8) = _fp0;
        gmem<uint32_t>(esp_after_call163 + -12 + 0x100) = _fp0;
        WideCharToMultiByte(esp_after_call163 + -20 + 0x114, 0, 0, esp_after_call163 + -20 + 0x114, 0xFFFFFFFF, esp_after_call163 + -12 + 0x20C, 0x100, 0, 0);
        if ((int32_t)field<uint32_t>(g_00EAF4A4, 0x11c04) >= 0x100) goto L_008093A1;
        if ((int32_t)field<uint32_t>(g_00EC29C0, 0x4) < 0x2D0) goto L_008093A1;
        if ((int32_t)field<uint32_t>(g_00EC29C0, 0x8) >= 0x104) {
            _p = field<uint32_t>(g_00EAF4A4, 0x11c04) * 0x11C;
            gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x4) = 0x2D0;
            _p = field<uint32_t>(g_00EAF4A4, 0x11c04) * 0x11C;
            gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x8) = 0x104;
            _p = field<uint32_t>(g_00EAF4A4, 0x11c04) * 0x11C;
            strcpy_s(_p, _p + g_00EAF4A4 * 1 + 12, 0x100, esp_unk + 0x200);
            _p = field<uint32_t>(g_00EAF4A4, 0x11c04) * 0x11C;
            t539 = gmem<uint32_t>(esp_after_call165 + 0xF8);
            gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x10C) = gmem<uint32_t>(esp_after_call165 + 0xF4);
            t540 = gmem<uint32_t>(esp_after_call165 + 0xFC);
            gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x10C + 0x4) = t539;
            t541 = gmem<uint32_t>(esp_after_call165 + 0x100);
            gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x10C + 0x8) = t540;
            gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x10C + 0xC) = t541;
            _p = (field<uint32_t>(g_00EAF4A4, 0x11c04) + 1) * 0x11C;
            gmem<uint32_t>(_p + g_00EAF4A4 * 1) = 0;
            ++field<uint32_t>(g_00EAF4A4, 0x11c04);
        }
        if ((int32_t)field<uint32_t>(esp_unk, 0x3c) <= 0) {
            sub_004B9240(esp_after_call0 + -28 + 0x48, edi_unk, esp_after_call0 + -28 + 0x48, 0x2BE, 0xD0, 0, 0, 0xFFFFFFFF, field<uint32_t>(esp_unk, 0xc), 0);
            gmem<uint32_t>(esp_after_call166 - 0x10 + 0xF8) = _fp0;
            t544 = gmem<uint32_t>(esp_after_call166 - 0x10 + 0xF8);
            gmem<uint32_t>(esp_after_call166 - 0x10 + 0xFC) = _fp0;
            t545 = gmem<uint32_t>(esp_after_call166 - 0x10 + 0xFC);
            gmem<uint32_t>(esp_after_call166 - 0x10 + 0x100) = _fp0;
            gmem<uint32_t>(esp_after_call166 - 0x10 + 0x104) = _fp0;
            gmem<uint32_t>(esp_after_call166 - 0xFFFFFFF0) = t544;
            t546 = gmem<uint32_t>(esp_after_call166 - 0x10 + 0x100);
            gmem<uint32_t>(esp_after_call166 - 0x10 + 0x4) = t545;
            t547 = gmem<uint32_t>(esp_after_call166 - 0x10 + 0x104);
            gmem<uint32_t>(esp_after_call166 - 0x10 + 0x8) = t546;
            gmem<uint32_t>(esp_after_call166 - 0x10 + 0xC) = t547;
        } else {
            if ((int32_t)field<uint32_t>(esp_unk, 0x3c) >= 0) goto L_008094A2;
            sub_004B9240(edi_unk, esp_after_call0 + -28 + 0x54, 0x2BE, 0xD0, 0, 0, 0xFFFFFFFF, field<uint32_t>(esp_unk, 0xc), 0);
            gmem<uint32_t>(esp_after_call167 - 0x10 + 0xF8) = _fp0;
            t550 = gmem<uint32_t>(esp_after_call167 - 0x10 + 0xF8);
            gmem<uint32_t>(esp_after_call167 - 0x10 + 0xFC) = _fp0;
            t551 = gmem<uint32_t>(esp_after_call167 - 0x10 + 0xFC);
            gmem<uint32_t>(esp_after_call167 - 0x10 + 0x100) = _fp0;
            gmem<uint32_t>(esp_after_call167 - 0x10 + 0x104) = _fp0;
            gmem<uint32_t>(esp_after_call167 - 0xFFFFFFF0) = t550;
            t552 = gmem<uint32_t>(esp_after_call167 - 0x10 + 0x100);
            gmem<uint32_t>(esp_after_call167 - 0x10 + 0x4) = t551;
            t553 = gmem<uint32_t>(esp_after_call167 - 0x10 + 0x104);
            gmem<uint32_t>(esp_after_call167 - 0x10 + 0x8) = t552;
            gmem<uint32_t>(esp_after_call167 - 0x10 + 0xC) = t553;
        }
        sub_00849910(0xD0);
        L_008094A2:;
        if ((int32_t)field<uint32_t>(esp_unk, 0x34) <= 0) {
            sub_004B9240(edi_unk, esp_after_call0 + -28 + 0x48, 0x2BE, 0xEA, 0, 0, 0xFFFFFFFF, ebx_unk, 0);
            phi6 = esp_after_call141 - 0x10;
            phi7 = esp_after_call141 + -8;
        } else {
            if ((int32_t)field<uint32_t>(esp_unk, 0x34) >= 0) goto L_0080955A;
            sub_004B9240(edi_unk, esp_after_call0 + -28 + 0x54, 0x2BE, 0xEA, 0, 0, 0xFFFFFFFF, ebx_unk, 0);
            phi6 = esp_after_call142 - 0x10;
            phi7 = esp_after_call142 + -8;
        }
        field<uint32_t>(phi7, 0x100) = _fp0;
        t557 = field<uint32_t>(phi7, 0x100);
        field<uint32_t>(phi7, 0x104) = _fp0;
        t558 = field<uint32_t>(phi7, 0x104);
        field<uint32_t>(phi7, 0x108) = _fp0;
        phi6 = t557;
        field<uint32_t>(phi7, 0x10c) = _fp0;
        t559 = field<uint32_t>(phi7, 0x108);
        field<uint32_t>(phi6, 0x4) = t558;
        t560 = field<uint32_t>(phi7, 0x10c);
        field<uint32_t>(phi6, 0x8) = t559;
        field<uint32_t>(phi6, 0xc) = t560;
        sub_00849910(0xEA);
        L_0080955A:;
        if ((int32_t)field<uint32_t>(esp_unk, 0x28) <= 0) {
            sub_004B9240(edi_unk, esp_after_call0 + -28 + 0x48, 0x2BE, 0x104, 0, 0, 0xFFFFFFFF, ebx_unk, 0);
            phi8 = esp_after_call143 - 0x10;
            phi9 = esp_after_call143 + -8;
        } else {
            if ((int32_t)field<uint32_t>(esp_unk, 0x28) >= 0) goto L_00809612;
            sub_004B9240(edi_unk, esp_after_call0 + -28 + 0x54, 0x2BE, 0x104, 0, 0, 0xFFFFFFFF, ebx_unk, 0);
            phi8 = esp_after_call144 - 0x10;
            phi9 = esp_after_call144 + -8;
        }
        field<uint32_t>(phi9, 0x100) = _fp0;
        t564 = field<uint32_t>(phi9, 0x100);
        field<uint32_t>(phi9, 0x104) = _fp0;
        t565 = field<uint32_t>(phi9, 0x104);
        field<uint32_t>(phi9, 0x108) = _fp0;
        phi8 = t564;
        field<uint32_t>(phi9, 0x10c) = _fp0;
        t566 = field<uint32_t>(phi9, 0x108);
        field<uint32_t>(phi8, 0x4) = t565;
        t567 = field<uint32_t>(phi9, 0x10c);
        field<uint32_t>(phi8, 0x8) = t566;
        field<uint32_t>(phi8, 0xc) = t567;
        sub_00849910(0x104);
        L_00809612:;
        if (field<uint32_t>(field<uint32_t>(esp_unk, 0x24), 0x1c) == 0) {
            sub_004B9110(0x98, 0x12C, 0x208);
            gmem<uint32_t>(esp_after_call175 - 0x10 + 0xF8) = _fp0;
            t571 = gmem<uint32_t>(esp_after_call175 - 0x10 + 0xF8);
            gmem<uint32_t>(esp_after_call175 - 0x10 + 0xFC) = _fp0;
            t572 = gmem<uint32_t>(esp_after_call175 - 0x10 + 0xFC);
            gmem<uint32_t>(esp_after_call175 - 0x10 + 0x100) = _fp0;
            gmem<uint32_t>(esp_after_call175 - 0x10 + 0x104) = _fp0;
            gmem<uint32_t>(esp_after_call175 - 0xFFFFFFF0) = t571;
            t573 = gmem<uint32_t>(esp_after_call175 - 0x10 + 0x100);
            gmem<uint32_t>(esp_after_call175 - 0x10 + 0x4) = t572;
            t574 = gmem<uint32_t>(esp_after_call175 - 0x10 + 0x104);
            gmem<uint32_t>(esp_after_call175 - 0x10 + 0x8) = t573;
            gmem<uint32_t>(esp_after_call175 - 0x10 + 0xC) = t574;
            sub_00849910(0x208, 0xA0E41C, 0);
        }
        if (field<uint32_t>(ebx_unk, 0x1c) == 1) {
            if (!parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) {
            }
            if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
                t576 = field<uint32_t>(edi_unk, 0x94);
                field<uint32_t>(edi_unk, 0x4) = 0x97;
                sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t576) + 0x17C8), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t576) + 0x17C8) + (gmem<uint32_t>(gmem<uint32_t>(t576) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t576) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t576) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t576), 0x190, 0x1D4, gmem<uint32_t>(gmem<uint32_t>(t576) + 0x17B0), gmem<uint32_t>(gmem<uint32_t>(t576) + 0x17A8), edx_unk, 0, 0);
            }
            if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
                t578 = field<uint32_t>(edi_unk, 0x94);
                t579 = field<uint32_t>(esp_unk, 0x40);
                field<uint32_t>(edi_unk, 0x4) = 0x98;
                sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t578) + 0x17F0), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t578) + 0x17F0) + (gmem<uint32_t>(gmem<uint32_t>(t578) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t578) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t578) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t578), 0x12C, 0x208, gmem<uint32_t>(gmem<uint32_t>(t578) + 0x17D8), gmem<uint32_t>(gmem<uint32_t>(t578) + 0x17D0), t579, 0, 0);
            }
            gmem<uint32_t>(esp_unk - 0x10 + 0xF8) = _fp0;
            t581 = gmem<uint32_t>(esp_unk - 0x10 + 0xF8);
            gmem<uint32_t>(esp_unk - 0x10 + 0xFC) = _fp0;
            t582 = gmem<uint32_t>(esp_unk - 0x10 + 0xFC);
            gmem<uint32_t>(esp_unk - 0x10 + 0x100) = _fp0;
            gmem<uint32_t>(esp_unk - 0xFFFFFFF0) = t581;
            gmem<uint32_t>(esp_unk - 0x10 + 0x104) = _fp0;
            t583 = gmem<uint32_t>(esp_unk - 0x10 + 0x100);
            gmem<uint32_t>(esp_unk - 0x10 + 0x4) = t582;
            t584 = gmem<uint32_t>(esp_unk - 0x10 + 0x104);
            gmem<uint32_t>(esp_unk - 0x10 + 0x8) = t583;
            gmem<uint32_t>(esp_unk - 0x10 + 0xC) = t584;
            sub_00849910(0x1D4, 0xA0E434, 0);
            gmem<uint32_t>(esp_after_call179 + 0xF8) = (uint8_t)(ebx_unk >> 0x10);
            _fp0 = gmem<uint32_t>(esp_after_call179 + 0xF8);
            gmem<uint32_t>(esp_after_call179 + 0xF8) = (uint8_t)(ebx_unk >> 8);
            gmem<uint32_t>(esp_after_call179 + 0xE8) = _fp0;
            _fp2 = gmem<uint32_t>(esp_after_call179 + 0xF8);
            t586 = gmem<uint32_t>(esp_after_call179 + 0xE8);
            gmem<uint32_t>(esp_after_call179 + 0xF8) = (uint8_t)ebx_unk;
            gmem<uint32_t>(esp_after_call179 - 0x10 + 0xFC) = _fp2;
            _fp3 = gmem<uint32_t>(esp_after_call179 - 0x10 + 0x108);
            t587 = gmem<uint32_t>(esp_after_call179 - 0x10 + 0xFC);
            gmem<uint32_t>(esp_after_call179 - 0x10 + 0x108) = ebx_unk >> 0x18;
            gmem<uint32_t>(esp_after_call179 - 0xFFFFFFF0) = t586;
            gmem<uint32_t>(esp_after_call179 - 0x10 + 0x4) = t587;
            gmem<uint32_t>(esp_after_call179 + -8 + 0x108) = _fp3;
            _fp4 = gmem<uint32_t>(esp_after_call179 + -8 + 0x110);
            gmem<uint32_t>(esp_after_call179 - 0x10 + 0x8) = gmem<uint32_t>(esp_after_call179 + -8 + 0x108);
            gmem<uint32_t>(esp_after_call179 + -8 + 0x10C) = _fp1;
            gmem<uint32_t>(esp_after_call179 - 0x10 + 0xC) = gmem<uint32_t>(esp_after_call179 + -8 + 0x10C);
            sub_00849910(0x208, 0xA0E41C, 0);
        }
        if (g_00EAEC58 != 0) {
        }
        sub_004B9110(0x91);
        t592 = field<uint32_t>(g_00EAF4A4, 0x11c04);
        gmem<uint32_t>(esp_after_call181 + 0xE8) = _fp0;
        gmem<uint32_t>(esp_after_call181 + 0xEC) = _fp0;
        gmem<uint32_t>(esp_after_call181 + 0xF0) = _fp0;
        gmem<uint32_t>(esp_after_call181 + 0xF4) = _fp0;
        if ((int32_t)t592 >= 0x100) goto L_00809996;
        if ((int32_t)field<uint32_t>(g_00EC29C0, 0x4) < 0x210) goto L_00809996;
        if ((int32_t)field<uint32_t>(g_00EC29C0, 0x8) < 0x1F0) goto L_00809996;
        gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x4) = 0x210;
        _p = field<uint32_t>(g_00EAF4A4, 0x11c04) * 0x11C;
        gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x8) = 0x1F0;
        _p = field<uint32_t>(g_00EAF4A4, 0x11c04) * 0x11C;
        strcpy_s(_p + g_00EAF4A4 * 1 + 12, _p + g_00EAF4A4 * 1 + 12, 0x100, 0xA0E45C);
        _p = field<uint32_t>(g_00EAF4A4, 0x11c04) * 0x11C;
        t595 = gmem<uint32_t>(esp_after_call182 + 0xF8);
        gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x10C) = gmem<uint32_t>(esp_after_call182 + 0xF4);
        t596 = gmem<uint32_t>(esp_after_call182 + 0xFC);
        gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x10C + 0x4) = t595;
        t597 = gmem<uint32_t>(esp_after_call182 + 0x100);
        gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x10C + 0x8) = t596;
        gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x10C + 0xC) = t597;
        _p = (field<uint32_t>(g_00EAF4A4, 0x11c04) + 1) * 0x11C;
        gmem<uint32_t>(_p + g_00EAF4A4 * 1) = 0;
        ++field<uint32_t>(g_00EAF4A4, 0x11c04);
        goto L_00809996;
    }
    if (g_00EAD0C8 != 0) {
        sub_00806BD0(self);
    }
    if ((field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0x10) == 0) goto L_00809B8B;
    if (field<uint32_t>(field<uint32_t>(esp_unk, 0x24), 0x1c) != 0) {
        if (field<uint32_t>(field<uint32_t>(esp_unk, 0x24), 0x1c) != 0) goto L_00809B8B;
        t600 = field<uint32_t>(field<uint32_t>(esp_unk, 0x24), 0x1c) - 1;
        field<uint32_t>(field<uint32_t>(esp_unk, 0x24), 0x1c) = 2;
        r602 = sub_00830CA0(t600, 0x10);
        if (r602 == 0) goto L_00809B8B;
        sub_008071F0(guest_undefined(), guest_undefined());
        esi_unk = 0xA0E480;
        if (g_00EAD0C8 == 0) goto L_00809B8B;
        sub_00806B50(esi_unk);
    return sub_008C68A1(gmem<uint32_t>(esp_after_call186 + 12 + 0x2F8) ^ esp_after_call186 + 12);
    }
    t606 = field<uint32_t>(esp_unk, 0x24);
    t608 = field<uint32_t>(esp_unk, 0x10);
    t609 = field<uint32_t>(esp_unk, 0x14);
    t610 = field<uint32_t>(esp_unk, 0x20);
    field<uint32_t>(field<uint32_t>(esp_unk, 0x24), 0x1c) = 1;
    field<uint16_t>(t608, 0x132) = (uint16_t)((int32_t)t610 >> 6);
    t611 = field<uint32_t>(esp_unk, 0x30);
    field<uint32_t>(t606, 0x14) = t609;
    field<uint32_t>(t606, 0x18) = t611;
    gmem<uint32_t>(esp_after_call0 + -16 + 0x28) = t611 + 0x5000;
    t612 = field<uint32_t>(g_00EC29F4, 0x10);
    gmem<uint32_t>(esp_after_call0 + -28 + 0x3C) = t609 + 0x5000;
    sub_0084F5E0(t612, field<uint32_t>(g_00EC29F4, 0x10), t609, t609 + 0x5000, t611, t611 + 0x5000, t610, t610 + 0x6000);
    gmem<uint32_t>(esp_after_call188 + 0x14) = t610;
    gmem<uint32_t>(esp_after_call188 + 0xF8) = 0x3B9ACA00;
    gmem<uint32_t>(esp_after_call188 + 0x10) = 0xC4653600;
    if (t610 > 0xC4653600) goto L_00809A8D;
    L_00809A8D:;
    if (gmem<uint32_t>(eax_unk) <= 0x3B9ACA00) goto L_00809A98;
    L_00809A98:;
    field<uint32_t>(field<uint32_t>(field<uint32_t>(esp_unk, 0x1c), 0x4), 0x28) = gmem<uint32_t>(eax_unk);
    field<uint32_t>(esp_unk, 0x1c) = edi_unk;
    field<uint32_t>(esp_unk, 0x10) = 0x3B9ACA00;
    field<uint32_t>(esp_unk, 0x14) = 0xC4653600;
    if (edi_unk > 0xC4653600) goto L_00809AC1;
    L_00809AC1:;
    if (gmem<uint32_t>(ecx_unk) <= 0x3B9ACA00) goto L_00809AC9;
    L_00809AC9:;
    field<uint32_t>(field<uint32_t>(eax_unk, 0x4), 0x2c) = gmem<uint32_t>(ecx_unk);
    field<uint32_t>(esp_unk, 0x1c) = ebx_unk;
    field<uint32_t>(esp_unk, 0x10) = 0x3B9ACA00;
    field<uint32_t>(esp_unk, 0x14) = 0xC4653600;
    if (ebx_unk > 0xC4653600) goto L_00809AE9;
    L_00809AE9:;
    if (gmem<uint32_t>(ecx_unk) <= 0x3B9ACA00) goto L_00809AF1;
    L_00809AF1:;
    field<uint32_t>(field<uint32_t>(eax_unk, 0x4), 0x30) = gmem<uint32_t>(ecx_unk);
    t621 = field<uint32_t>(esp_unk, 0x20);
    field<uint32_t>(esp_unk, 0x1c) = field<uint32_t>(esp_unk, 0x20);
    field<uint32_t>(esp_unk, 0x10) = 0x3B9ACA00;
    field<uint32_t>(esp_unk, 0x14) = 0xC4653600;
    if ((int32_t)t621 > 0xC4653600) goto L_00809B15;
    L_00809B15:;
    if (gmem<uint32_t>(ecx_unk) <= 0x3B9ACA00) goto L_00809B1D;
    L_00809B1D:;
    field<uint32_t>(field<uint32_t>(eax_unk, 0x4), 0x34) = gmem<uint32_t>(ecx_unk);
    t624 = field<uint32_t>(esp_unk, 0x30);
    field<uint32_t>(esp_unk, 0x1c) = field<uint32_t>(esp_unk, 0x30);
    field<uint32_t>(esp_unk, 0x10) = 0x3B9ACA00;
    field<uint32_t>(esp_unk, 0x14) = 0xC4653600;
    if ((int32_t)t624 > 0xC4653600) goto L_00809B41;
    L_00809B41:;
    if (gmem<uint32_t>(ecx_unk) <= 0x3B9ACA00) goto L_00809B49;
    L_00809B49:;
    field<uint32_t>(field<uint32_t>(eax_unk, 0x4), 0x38) = gmem<uint32_t>(ecx_unk);
    t627 = field<uint32_t>(esp_unk, 0x18);
    field<uint32_t>(esp_unk, 0x1c) = field<uint32_t>(esp_unk, 0x18);
    field<uint32_t>(esp_unk, 0x10) = 0x3B9ACA00;
    field<uint32_t>(esp_unk, 0x14) = 0xC4653600;
    if ((int32_t)t627 > 0xC4653600) goto L_00809B6D;
    L_00809B6D:;
    if (gmem<uint32_t>(ecx_unk) <= 0x3B9ACA00) goto L_00809B75;
    L_00809B75:;
    t628 = field<uint32_t>(esp_unk, 0x44);
    field<uint32_t>(field<uint32_t>(eax_unk, 0x4), 0x3c) = gmem<uint32_t>(ecx_unk);
    sub_00600F20(gmem<uint32_t>(t628) + 0x30);
    L_00809B8B:;
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x304) ^ esp_after_call0 + 12);
    L_00808EB3:;
    L_0080914D:;
    L_00809277:;
    L_008093A1:;
    L_00809996:;
}
    }
}
#include "mkdx/ui/clTestModeMenu.h"
#include "mkdx/ui/clTestModeMenuTask.h"
