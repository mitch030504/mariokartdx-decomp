// ---------------------------------------------------------------------------
// clTestModeMenuIO.cpp - reconstructed runtime sources, group "clTestModeMenuIO" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTestModeMenuIO.h"
namespace mkdx {
    namespace ui {
// 0x0081BE80 - clTestModeMenuIO__dtor_delete_00A0FE24
// @lift 0081BE80
// @this ecx
// @branches 0
// @indirect 0
// @calls 00807100, 00807290
uint32_t clTestModeMenuIO__dtor_delete_00A0FE24(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _p;
    uint32_t t14;
    sub_00807100(field<uint32_t>(self, 0x4), field<uint32_t>(self, 0x4), in_edi, in_esi);
    _p = 0x4EC4EC4F * field<uint32_t>(g_00EC29C0, 0x4);
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x4) = (int32_t)(((int32_t)(_p >> 0x20) >> 3 >> 0x1F) + ((int32_t)(_p >> 0x20) >> 3) - (((int32_t)(_p >> 0x20) >> 3 >> 0x1F) + ((int32_t)(_p >> 0x20) >> 3) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1;
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x8) = 2;
    sub_00807290(0x86);
    field<uint32_t>(self, 0x10) = 4;
    field<uint32_t>(self, 0x14) = 0;
    t14 = field<uint32_t>(field<uint32_t>(g_00EC2A08, 0x190), 0x34);
    field<uint32_t>(self, 0x24) = field<uint8_t>(field<uint32_t>(field<uint32_t>(g_00EC2A08, 0x190), 0x34), 0x1c);
    return t14;
}
// 0x0081BEF0 - clTestModeMenuIO__vslot2_00A0FE24
// @lift 0081BEF0
// @this ecx
// @branches 72
// @indirect 0
// @calls 00808340, 004B9240, 00849910, 008C6F7E, 00807BF0, 008C6E50, 00830CA0, 008071F0, 00806B50, 008C68A1
uint32_t clTestModeMenuIO__vslot2_00A0FE24(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_after_call129 = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t r322;
    uint32_t fpu_sw = guest_undefined();
    uint32_t edx_clobber = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t t324;
    uint32_t ebx_unk = guest_undefined();
    uint32_t t325;
    uint32_t t327;
    uint32_t esp_after_call132 = guest_undefined();
    uint32_t t333;
    uint32_t t335;
    uint32_t t336;
    uint32_t t337;
    uint32_t esp_after_call133 = guest_undefined();
    uint32_t t339;
    uint32_t esp_after_call134 = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t esp_after_call136 = guest_undefined();
    uint32_t esp_after_call137 = guest_undefined();
    uint32_t t344;
    uint32_t t347;
    uint32_t t348;
    uint32_t esp_after_call140 = guest_undefined();
    uint32_t t353;
    uint32_t t354;
    uint32_t t362;
    uint32_t _p;
    uint32_t esp_after_call142 = guest_undefined();
    uint32_t t365;
    uint32_t t366;
    uint32_t t367;
    uint32_t _jt;
    uint32_t esp_after_call144 = guest_undefined();
    uint32_t t371;
    uint32_t esp_after_call146 = guest_undefined();
    uint32_t t374;
    uint32_t t375;
    uint32_t t377;
    uint32_t t379;
    uint32_t esp_after_call148 = guest_undefined();
    uint32_t t382;
    uint32_t t383;
    uint32_t t384;
    uint32_t phi4;
    uint32_t t386;
    uint32_t t389;
    uint32_t t392;
    uint32_t t396;
    uint32_t _n = guest_undefined();
    uint32_t _d;
    uint32_t r401;
    uint32_t esp_after_call157 = guest_undefined();
    uint32_t r405;
    uint32_t esp_after_call161 = guest_undefined();
    uint32_t r409;
    uint32_t esp_after_call165 = guest_undefined();
    uint32_t r413;
    uint32_t esp_after_call169 = guest_undefined();
    double _fp0;
    double _fp2;
    double _fp3;
    double _fp1;
    double _fp4;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x394 + 0x390) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x394;
    gmem<uint32_t>(esp_after_call129 + -12 + 0x30) = self;
    if (g_00EAD0C8 == 0) goto L_0081CB68;
    if (field<uint32_t>(g_00EAD0C8, 0x70) == 0) goto L_0081CB68;
    if (field<uint8_t>(field<uint32_t>(field<uint32_t>(g_00EAD0C8, 0x70), 0xa0), 0x40) == 0) goto L_0081CB68;
    if (field<uint32_t>(field<uint32_t>(g_00EAD0C8, 0x70), 0x94) == 0) goto L_0081CB68;
    field<uint32_t>(esp_unk, 0x2c) = g_00EAF4A4;
    field<uint32_t>(esp_unk, 0x28) = g_00EC2A08;
    field<uint32_t>(esp_unk, 0x50) = 0x12C;
    field<uint32_t>(esp_unk, 0x60) = 0x12C;
    field<uint32_t>(esp_unk, 0x70) = 0x12C;
    field<uint32_t>(esp_unk, 0x80) = 0x12C;
    field<uint32_t>(esp_unk, 0x90) = 0x12C;
    gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x4C) = 0xA0F464;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x50) = 0x8A;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x58) = 0xD0;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x5C) = 0xA0F494;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x60) = 0x8B;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x68) = 0xEA;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x6C) = 0xA0F4A8;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x70) = 0x8C;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x78) = 0x104;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x7C) = 0xA0F4B8;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x80) = 0x8D;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x88) = 0x11E;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x8C) = 0xA0F4D4;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x90) = 0x8E;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x98) = 0x186;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x38) = 0xFFFFFFFF;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x3C) = 0xFFFFFFFF;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x40) = 0xFFFFFFFF;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x44) = 0xFFFFFFFF;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x48) = 0xFFFFFFFF;
    r322 = sub_00808340(self + 0x18, self + 0x18);
    if (!parity8((uint8_t)((r322 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) {
    }
    gmem<uint32_t>(esp_unk + field<uint32_t>(edx_clobber, 0x10) * 4 + 0x34) = eax_unk;
    if (field<uint32_t>(edx_clobber, 0x24) == 0) {
        field<uint32_t>(esp_unk, 0x40) = 0xFF888888;
    }
    field<uint32_t>(esp_unk, 0x24) = 0;
    do {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0081C0D4;
        if ((int32_t)eax_unk >= 0) {
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            t324 = field<uint32_t>(edi_unk, 0x94);
            t325 = gmem<uint32_t>(esp_unk + field<uint32_t>(esp_unk, 0x24) * 4 + 0x34);
            field<uint32_t>(edi_unk, 0x4) = eax_unk;
            sub_004B9240(gmem<uint32_t>(t324), edi_unk, gmem<uint32_t>(eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4))) + gmem<uint32_t>(t324) * 1 + 0x30) + (gmem<uint32_t>(gmem<uint32_t>(t324) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t324) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t324) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t324), field<uint32_t>(ebx_unk, 0xfffffffc), gmem<uint32_t>(ebx_unk), gmem<uint32_t>(gmem<uint32_t>(t324) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)))) * 1 + 0x18), gmem<uint32_t>(gmem<uint32_t>(t324) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4) + (eax_unk + eax_unk * 4 + (eax_unk + eax_unk * 4)))) * 1 + 0x10), t325, 0, 0);
        }
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        t327 = gmem<uint32_t>(esp_unk + field<uint32_t>(esp_unk, 0x24) * 4 + 0x34);
        field<uint32_t>(esp_unk, 0x20) = (uint8_t)(gmem<uint32_t>(esp_unk + field<uint32_t>(esp_unk, 0x24) * 4 + 0x34) >> 0x10);
        _fp0 = field<uint32_t>(esp_unk, 0x20);
        field<uint32_t>(esp_unk, 0x20) = (uint8_t)(t327 >> 8);
        field<uint32_t>(esp_unk, 0x10) = _fp0;
        _fp2 = field<uint32_t>(esp_unk, 0x20);
        gmem<uint32_t>(esp_after_call0 + -4 + 0x24) = (uint8_t)t327;
        gmem<uint32_t>(esp_after_call0 + -12 + 0x20) = _fp2;
        _fp3 = gmem<uint32_t>(esp_after_call0 + -16 + 0x30);
        gmem<uint32_t>(esp_after_call0 + -16 + 0x30) = t327 >> 0x18;
        gmem<uint32_t>(esp_after_call0 + -32 + 0x38) = _fp3;
        _fp4 = gmem<uint32_t>(esp_after_call0 + -32 + 0x40);
        gmem<uint32_t>(esp_after_call0 + -32 + 0x3C) = _fp1;
        WideCharToMultiByte((uint8_t)t327, 0, 0, field<uint32_t>(ebx_unk, 0xfffffff4), 0xFFFFFFFF, esp_after_call0 + -12 + 0x1A4, 0x100, 0, 0);
        t333 = gmem<uint32_t>(esp_after_call132 + 0x14);
        gmem<uint32_t>(esp_after_call132 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call132 + 0x10);
        t335 = gmem<uint32_t>(esp_after_call132 - 0x10 + 0x28);
        gmem<uint32_t>(esp_after_call132 - 0x10 + 0x4) = t333;
        t336 = gmem<uint32_t>(esp_after_call132 - 0x10 + 0x2C);
        gmem<uint32_t>(esp_after_call132 - 0x10 + 0x8) = t335;
        t337 = gmem<uint32_t>(ebx_unk);
        gmem<uint32_t>(esp_after_call132 - 0x10 + 0xC) = t336;
        sub_00849910(t337, esp_after_call132 + -4 + 0x1AC, 0);
        t339 = gmem<uint32_t>(esp_after_call133 + 0x24) + 1;
        ++gmem<uint32_t>(esp_after_call133 + 0x24);
    } while ((int32_t)t339 < 5);
    gmem<uint16_t>(esp_after_call0 + -12 + 0xA4) = 0;
    sub_008C6F7E(0, esp_after_call0 + -8 + 0xA2, 0, 0xFE);
    gmem<uint16_t>(esp_after_call134 + -12 + 0x1A4) = 0;
    sub_008C6F7E(esp_after_call134 + -8 + 0x1A2, esp_after_call134 + -8 + 0x1A2, 0, 0xFE);
    do {
    } while ((uint8_t)(edx_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF) != 0);
    mbstowcs(esp_after_call0 + -8 + 0xA0, ecx_unk, eax_unk - esi_unk);
    gmem<uint32_t>(esp_after_call136 + 12 + 0x10) = _fp0;
    gmem<uint32_t>(esp_after_call136 + -4 + 0x18) = _fp0;
    gmem<uint32_t>(esp_after_call136 + -8 + 0x20) = _fp0;
    gmem<uint32_t>(esp_after_call136 + -12 + 0x28) = _fp0;
    WideCharToMultiByte(esp_after_call136 + -20 + 0xAC, 0, 0, esp_after_call136 + -20 + 0xAC, 0xFFFFFFFF, esp_after_call136 + -12 + 0x2A4, 0x100, 0, 0);
    t344 = gmem<uint32_t>(esp_after_call137 + 0x14);
    gmem<uint32_t>(esp_after_call137 - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call137 + 0x10);
    t347 = gmem<uint32_t>(esp_after_call137 - 0x10 + 0x28);
    gmem<uint32_t>(esp_after_call137 - 0x10 + 0x4) = t344;
    t348 = gmem<uint32_t>(esp_after_call137 - 0x10 + 0x2C);
    gmem<uint32_t>(esp_after_call137 - 0x10 + 0x8) = t347;
    gmem<uint32_t>(esp_after_call137 - 0x10 + 0xC) = t348;
    sub_00849910(0x118, esp_after_call137 + -4 + 0x2AC, 0);
    do {
    } while ((uint16_t)(ecx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != 0);
    sub_00807BF0();
    if (g_00EAEC58 == 0) goto L_0081C2B0;
    L_0081C2B0:;
    if (esi_unk <= 0) goto L_0081C2F2;
    L_0081C2B6:;
    if (gmem<uint16_t>(esp_unk + eax_unk * 2 + 0x98) != (uint16_t)ecx_unk) {
        if (eax_unk + 1 < esi_unk) goto L_0081C2B6;
        goto L_0081C2F2;
    }
    gmem<uint32_t>(esp_after_call0 + -12 + 0x34) = esp_unk + (eax_unk + 1) * 2 + 0x98;
    sub_008C6E50(esp_unk + (eax_unk + 1) * 2 + 0x98, esp_after_call0 + -8 + 0x1A0, esp_unk + (eax_unk + 1) * 2 + 0x98, esi_unk - (eax_unk + 1) + (esi_unk - (eax_unk + 1)));
    gmem<uint16_t>(gmem<uint32_t>(esp_after_call140 + 0x34)) = 0;
    L_0081C2F2:;
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
        t353 = field<uint32_t>(edi_unk, 0x94);
        field<uint32_t>(edi_unk, 0x4) = 0x8F;
        t354 = gmem<uint32_t>(t353);
        field<uint32_t>(esp_unk, 0x20) = gmem<uint32_t>(gmem<uint32_t>(t353) + 0x1670);
        field<uint32_t>(esp_unk, 0x28) = field<uint32_t>(t354, 0x1668);
        if (t354 + 0x1664 != 0) {
            field<uint8_t>(esp_unk, 0xf) = 0xFF;
        } else {
            field<uint8_t>(esp_unk, 0xf) = (uint8_t)((int32_t)field<uint32_t>(esi_unk, 0x14) >> 8);
        }
        sub_004B9240(edi_unk, ecx_unk, 0x15E, 0x138, gmem<uint32_t>(esp_after_call0 + -8 + 0x28), gmem<uint32_t>(esp_after_call0 + -12 + 0x34), (((uint8_t)eax_unk | 0xFFFFFF00) << 8 | field<uint8_t>(esp_unk, 0xf)) << 8 | (uint8_t)edx_unk, 0, 0);
    }
    if (g_00EAEC58 == 0) goto L_0081C3B4;
    L_0081C3B4:;
    t362 = field<uint32_t>(ebx_unk, 0x11c04);
    field<uint32_t>(esp_unk, 0x10) = _fp0;
    field<uint32_t>(esp_unk, 0x14) = _fp0;
    field<uint32_t>(esp_unk, 0x18) = _fp0;
    field<uint32_t>(esp_unk, 0x1c) = _fp0;
    if (t362 >= 0x100) goto L_0081C486;
    if (field<uint32_t>(g_00EC29C0, 0x4) < 0x15E) goto L_0081C486;
    if ((int32_t)field<uint32_t>(g_00EC29C0, 0x8) >= 0x140) {
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(_p + ebx_unk * 1 + 0x4) = 0x15E;
        _p = field<uint32_t>(ebx_unk, 0x11c04) * 0x11C;
        gmem<uint32_t>(_p + ebx_unk * 1 + 0x8) = 0x140;
        _p = field<uint32_t>(ebx_unk, 0x11c04) * 0x11C;
        strcpy_s(_p, _p + ebx_unk * 1 + 12, 0x100, 0xA0F4DC);
        _p = field<uint32_t>(ebx_unk, 0x11c04) * 0x11C;
        t365 = gmem<uint32_t>(esp_after_call142 + 0x20);
        gmem<uint32_t>(_p + ebx_unk * 1 + 0x10C) = gmem<uint32_t>(esp_after_call142 + 0x1C);
        t366 = gmem<uint32_t>(esp_after_call142 + 0x24);
        gmem<uint32_t>(_p + ebx_unk * 1 + 0x10C + 0x4) = t365;
        t367 = gmem<uint32_t>(esp_after_call142 + 0x28);
        gmem<uint32_t>(_p + ebx_unk * 1 + 0x10C + 0x8) = t366;
        gmem<uint32_t>(_p + ebx_unk * 1 + 0x10C + 0xC) = t367;
        _p = (field<uint32_t>(ebx_unk, 0x11c04) + 1) * 0x11C;
        gmem<uint32_t>(_p + ebx_unk * 1) = 0;
        ++field<uint32_t>(ebx_unk, 0x11c04);
    }
    if (g_00EC2488 != 0) goto L_0081C5A7;
    if (g_00EC2470 > 4) goto L_0081C5A7;
    _jt = gmem<uint32_t>(g_00EC2470 * 4 + 0x81CB80);
    if (_jt != 0x81C4A8) {
        if (_jt == 0x81C5A7) goto L_0081C5A7;
        if (_jt == 0x81C9D9) goto L_0081C9D9;
        if (_jt == 0x81CA32) goto L_0081CA32;
        if (_jt == 0x81CA7A) goto L_0081CA7A;
        if (_jt == 0x81CADA) goto L_0081CADA;
        if (_jt == 0x81CB2F) goto L_0081CB2F;
    return invoke(_jt);
    }
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    sub_004B9240(esp_after_call0 + -28 + 0xB4, edi_unk, esp_after_call0 + -28 + 0xB4, 0x248, 0x138, 0, 0, 0xFFFFFFFF, esi_unk, 0);
    sub_004B9240(edi_unk, esp_after_call144 + -28 + 0x1B4, 0x248, 0x152, 0, 0, 0xFFFFFFFF, esi_unk, 0);
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
        t371 = field<uint32_t>(edi_unk, 0x94);
        field<uint32_t>(edi_unk, 0x4) = 0x87;
        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t371) + 0x1548), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t371) + 0x1548) + (gmem<uint32_t>(gmem<uint32_t>(t371) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t371) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t371) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t371), 0x248, 0x16C, gmem<uint32_t>(gmem<uint32_t>(t371) + 0x1530), gmem<uint32_t>(gmem<uint32_t>(t371) + 0x1528), 0xFF00FF00, 0, 0);
    }
    gmem<uint32_t>(esp_after_call146 + -8 + 0x3C) = _fp0;
    _fp1 = gmem<uint32_t>(esp_after_call146 + -8 + 0x3C);
    gmem<uint32_t>(esp_after_call146 + -8 + 0x28) = _fp1;
    gmem<uint32_t>(esp_unk - 0xFFFFFFF0) = gmem<uint32_t>(esp_after_call146 + -8 + 0x28);
    gmem<uint32_t>(esp_after_call146 + -8 + 0x2C) = _fp2;
    t374 = gmem<uint32_t>(esp_after_call146 + -8 + 0x2C);
    gmem<uint32_t>(esp_after_call146 + -8 + 0x34) = _fp2;
    gmem<uint32_t>(esp_unk - 0x10 + 0x4) = t374;
    t375 = gmem<uint32_t>(esp_after_call146 + -8 + 0x34);
    gmem<uint32_t>(esp_after_call146 + -8 + 0x30) = _fp1;
    gmem<uint32_t>(esp_unk - 0x10 + 0x8) = gmem<uint32_t>(esp_after_call146 + -8 + 0x30);
    gmem<uint32_t>(esp_unk - 0x10 + 0xC) = t375;
    phi4 = 0x16C;
    goto L_0081C6C0;
    L_0081C5A7:;
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        t377 = field<uint32_t>(edi_unk, 0x94);
        field<uint32_t>(edi_unk, 0x4) = 0x89;
        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t377) + 0x1598), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t377) + 0x1598) + (gmem<uint32_t>(gmem<uint32_t>(t377) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t377) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t377) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t377), 0x24A, 0x138, gmem<uint32_t>(gmem<uint32_t>(t377) + 0x1580), gmem<uint32_t>(gmem<uint32_t>(t377) + 0x1578), 0xFFFF0000, 0, 0);
    }
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        t379 = field<uint32_t>(edi_unk, 0x94);
        field<uint32_t>(edi_unk, 0x4) = 0x88;
        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t379) + 0x1570), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t379) + 0x1570) + (gmem<uint32_t>(gmem<uint32_t>(t379) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t379) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t379) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t379), 0x24A, 0x152, gmem<uint32_t>(gmem<uint32_t>(t379) + 0x1558), gmem<uint32_t>(gmem<uint32_t>(t379) + 0x1550), 0xFFFF0000, 0, 0);
    }
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    field<uint32_t>(esp_unk, 0x10) = _fp0;
    gmem<uint32_t>(esp_unk - 0xFFFFFFF0) = field<uint32_t>(esp_unk, 0x10);
    gmem<uint32_t>(esp_after_call148 + -4 + 0x38) = _fp1;
    _fp2 = gmem<uint32_t>(esp_after_call148 + -8 + 0x3C);
    gmem<uint32_t>(esp_after_call148 + -8 + 0x2C) = _fp2;
    t382 = gmem<uint32_t>(esp_after_call148 + -8 + 0x2C);
    gmem<uint32_t>(esp_after_call148 + -8 + 0x30) = _fp2;
    t383 = gmem<uint32_t>(esp_after_call148 + -8 + 0x30);
    gmem<uint32_t>(esp_unk - 0x10 + 0x4) = t382;
    gmem<uint32_t>(esp_after_call148 + -8 + 0x34) = _fp0;
    t384 = gmem<uint32_t>(esp_after_call148 + -8 + 0x34);
    gmem<uint32_t>(esp_unk - 0x10 + 0x8) = t383;
    gmem<uint32_t>(esp_unk - 0x10 + 0xC) = t384;
    phi4 = 0x152;
    L_0081C6C0:;
    sub_00849910(phi4);
    if (g_00EAEC58 == 0) goto L_0081C847;
    if (g_00EAEC58 == 3) {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t386 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t386) + 0x530), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t386) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t386) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t386) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t386) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t386), 0x163, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t386) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t386) + 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0081C8FF;
        field<uint32_t>(edi_unk, 0x4) = 0x21;
        L_0081C77E:;
    } else {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t389 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t389) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t389) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t389) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t389) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t389), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t389) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t389) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t389) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t389) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t389), 0x145, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t389) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t389) + 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0081C8FF;
        field<uint32_t>(edi_unk, 0x4) = 0x21;
        goto L_0081C77E;
        L_0081C847:;
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t392 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t392) + 0x530), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t392) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t392) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t392) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t392) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t392), 0x190, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t392) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t392) + 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0081C8FF;
        field<uint32_t>(edi_unk, 0x4) = 0x21;
    }
    sub_004B9240(edi_unk);
    L_0081C8FF:;
    t396 = field<uint32_t>(field<uint32_t>(esp_unk, 0x30), 0x8);
    field<uint8_t>(esp_unk, 0xf) = (uint8_t)(((edx_unk & 0xFFFFFF00 | (uint8_t)field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) & 0xFFFFFF00 | (uint8_t)(edx_unk & 0xFFFFFF00 | (uint8_t)field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) >> 5 & 0xFF) & 0xFFFFFF00 | (uint8_t)((edx_unk & 0xFFFFFF00 | (uint8_t)field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) & 0xFFFFFF00 | (uint8_t)(edx_unk & 0xFFFFFF00 | (uint8_t)field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) >> 5 & 0xFF) & 1 & 0xFF);
    if ((int32_t)t396 > 0x14) {
        if (_n % _d == 0) goto L_0081C93A;
    }
    if ((uint8_t)edx_unk == 0) goto L_0081C96A;
    L_0081C93A:;
    field<uint32_t>(ecx_unk, 0x18) = _fp0;
    _fp1 = field<uint32_t>(ecx_unk, 0x1c);
    field<uint32_t>(ecx_unk, 0x20) = _fp1;
    --field<uint32_t>(ecx_unk, 0x10);
    if (field<uint32_t>(ecx_unk, 0x10) != 3) goto L_0081C95B;
    if (field<uint32_t>(ecx_unk, 0x24) == 0) {
        field<uint32_t>(ecx_unk, 0x10) = 2;
    }
    if ((int32_t)field<uint32_t>(ecx_unk, 0x10) >= 0) goto L_0081C9B6;
    field<uint32_t>(ecx_unk, 0x10) = 4;
    goto L_0081C9B6;
    L_0081C96A:;
    if ((int32_t)field<uint32_t>(ecx_unk, 0xc) > 0x14) {
        if (_n % _d == 0) goto L_0081C988;
    }
    if ((uint8_t)ebx_unk == 0) goto L_0081C9B6;
    L_0081C988:;
    field<uint32_t>(ecx_unk, 0x18) = _fp0;
    _fp1 = field<uint32_t>(ecx_unk, 0x1c);
    field<uint32_t>(ecx_unk, 0x20) = _fp1;
    ++field<uint32_t>(ecx_unk, 0x10);
    if (field<uint32_t>(ecx_unk, 0x10) != 3) goto L_0081C9A9;
    if (field<uint32_t>(ecx_unk, 0x24) == 0) {
        field<uint32_t>(ecx_unk, 0x10) = 4;
    }
    if ((int32_t)field<uint32_t>(ecx_unk, 0x10) >= 5) {
        field<uint32_t>(ecx_unk, 0x10) = 0;
    }
    if ((field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0x10) == 0) goto L_0081CB68;
    if (field<uint32_t>(ecx_unk, 0x10) > 4) goto L_0081CB68;
    _jt = gmem<uint32_t>(eax_unk * 4 + 0x81CB94);
    if (_jt != 0x81C9D9) {
        if (_jt == 0x81CA32) goto L_0081CA32;
        if (_jt == 0x81CA7A) goto L_0081CA7A;
        if (_jt == 0x81CADA) goto L_0081CADA;
        if (_jt == 0x81CB2F) goto L_0081CB2F;
    return invoke(_jt);
    }
    r401 = sub_00830CA0(0x2C);
    if (r401 == 0) goto L_0081CB68;
    sub_008071F0(guest_undefined(), guest_undefined());
    esi_unk = 0xA0F518;
    field<uint32_t>(esi_unk, 0x20) = _fp0;
    field<uint32_t>(esi_unk, 0x24) = _fp1;
    field<uint32_t>(esi_unk, 0x28) = _fp1;
    if (g_00EAD0C8 == 0) goto L_0081CB68;
    sub_00806B50(esi_unk);
    return sub_008C68A1(gmem<uint32_t>(esp_after_call157 + 12 + 0x390) ^ esp_after_call157 + 12);
    L_0081CA32:;
    r405 = sub_00830CA0(0x10);
    if (r405 == 0) goto L_0081CB68;
    sub_008071F0(guest_undefined(), guest_undefined());
    esi_unk = 0xA0E480;
    if (g_00EAD0C8 == 0) goto L_0081CB68;
    sub_00806B50(esi_unk);
    return sub_008C68A1(gmem<uint32_t>(esp_after_call161 + 12 + 0x390) ^ esp_after_call161 + 12);
    L_0081CA7A:;
    r409 = sub_00830CA0(0x68);
    if (r409 == 0) goto L_0081CB68;
    sub_008071F0(guest_undefined(), guest_undefined());
    esi_unk = 0xA0F620;
    field<uint32_t>(esi_unk, 0x10) = 5;
    field<uint32_t>(esi_unk, 0x5c) = _fp0;
    field<uint32_t>(esi_unk, 0x60) = _fp1;
    field<uint32_t>(esi_unk, 0x64) = _fp1;
    if (g_00EAD0C8 == 0) goto L_0081CB68;
    sub_00806B50(esi_unk);
    return sub_008C68A1(gmem<uint32_t>(esp_after_call165 + 12 + 0x390) ^ esp_after_call165 + 12);
    L_0081CADA:;
    r413 = sub_00830CA0(0x40);
    if (r413 == 0) goto L_0081CB68;
    sub_008071F0(guest_undefined(), guest_undefined());
    esi_unk = 0xA0F530;
    field<uint32_t>(esi_unk, 0x34) = _fp0;
    field<uint32_t>(esi_unk, 0x38) = _fp1;
    field<uint32_t>(esi_unk, 0x3c) = _fp1;
    if (g_00EAD0C8 == 0) goto L_0081CB68;
    sub_00806B50(esi_unk);
    return sub_008C68A1(gmem<uint32_t>(esp_after_call169 + 12 + 0x390) ^ esp_after_call169 + 12);
    L_0081CB2F:;
    if (g_00EAD0C8 == 0) goto L_0081CB68;
    if (field<uint32_t>(g_00EAD0C8, 0x38) != 0) {
        L_0081CB41:;
        if (ecx_unk != field<uint32_t>(eax_unk, 0x4)) {
            if (field<uint32_t>(eax_unk, 0x10) != 0) goto L_0081CB41;
    return sub_008C68A1(gmem<uint32_t>(esp_after_call0 + 12 + 0x390) ^ esp_after_call0 + 12);
        }
        eax_unk = 3;
    }
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x39c) ^ esp_after_call0 + 12);
    L_0081C0D4:;
    L_0081C486:;
    L_0081C95B:;
    L_0081C9A9:;
    L_0081C9B6:;
    L_0081C9D9:;
    L_0081CB68:;
}
// 0x0082D930 - clTestModeMenuIO__vtable_init_0082D930
// @lift 0082D930
// @branches 2
// @indirect 0
// @calls 00830CA0, 008071F0, 00806B50
uint32_t sub_0082D930(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r10;
    uint32_t esi_unk = guest_undefined();
    double _fp0 = guest_undefined();
    double _fp1 = guest_undefined();
    r10 = sub_00830CA0(0x28, in_esi);
    if (r10 != 0) {
        sub_008071F0(guest_undefined(), in_edi);
        esi_unk = 0xA0FE24;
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
