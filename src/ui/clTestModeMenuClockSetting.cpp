// ---------------------------------------------------------------------------
// clTestModeMenuClockSetting.cpp - reconstructed runtime sources, group "clTestModeMenuClockSetting" (7 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTestModeMenuClockSetting.h"
namespace mkdx {
    namespace ui {
// 0x0080BA90 - helper_clTestModeMenuClockSetting_0080BA90
// @lift 0080BA90
// @this ecx
// @branches 2
// @indirect 0
// @calls 004B9240, 00849910
uint32_t helper_clTestModeMenuClockSetting_0080BA90(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t29;
    uint32_t t28;
    uint32_t ebp_unk = guest_undefined();
    uint32_t t31;
    uint32_t esp_unk = guest_undefined();
    uint32_t t33;
    double _fp0;
    double _fp2;
    double _fp3;
    double _fp1 = guest_undefined();
    double _fp4;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    (void)a0;
    if (field<uint8_t>(field<uint32_t>(d0, 0xa0), 0x40) == 0) goto L_0080BB03;
    if ((int32_t)gmem<uint32_t>(a1 * 4 + 0xA5CA8C) >= 0) {
        t28 = gmem<uint32_t>(a1 * 4 + 0xA5CA8C);
        t29 = field<uint32_t>(d0, 0x94);
        field<uint32_t>(d0, 0x4) = gmem<uint32_t>(a1 * 4 + 0xA5CA8C);
        sub_004B9240(gmem<uint32_t>(t29), d0, gmem<uint32_t>(t28 + t28 * 4 + (t28 + t28 * 4) + (t28 + t28 * 4 + (t28 + t28 * 4)) + (t28 + t28 * 4 + (t28 + t28 * 4) + (t28 + t28 * 4 + (t28 + t28 * 4))) + gmem<uint32_t>(t29) * 1 + 0x30) + (gmem<uint32_t>(gmem<uint32_t>(t29) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t29) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t29) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t29), 0x138, a2, gmem<uint32_t>(gmem<uint32_t>(t29) + (t28 + t28 * 4 + (t28 + t28 * 4) + (t28 + t28 * 4 + (t28 + t28 * 4)) + (t28 + t28 * 4 + (t28 + t28 * 4) + (t28 + t28 * 4 + (t28 + t28 * 4)))) * 1 + 0x18), gmem<uint32_t>(gmem<uint32_t>(t29) + (t28 + t28 * 4 + (t28 + t28 * 4) + (t28 + t28 * 4 + (t28 + t28 * 4)) + (t28 + t28 * 4 + (t28 + t28 * 4) + (t28 + t28 * 4 + (t28 + t28 * 4)))) * 1 + 0x10), a3, 0, 0);
    }
    field<uint32_t>(ebp_unk, 0x14) = (uint8_t)(a3 >> 0x10);
    _fp0 = field<uint32_t>(ebp_unk, 0x14);
    field<uint32_t>(ebp_unk, 0x14) = (uint8_t)(a3 >> 8);
    field<uint32_t>(ebp_unk, 0xfffffff0) = _fp0;
    _fp2 = field<uint32_t>(ebp_unk, 0x14);
    t31 = field<uint32_t>(ebp_unk, 0xfffffff0);
    field<uint32_t>(ebp_unk, 0x14) = (uint8_t)a3;
    field<uint32_t>(ebp_unk, 0xfffffff4) = _fp2;
    _fp3 = field<uint32_t>(ebp_unk, 0x14);
    t33 = field<uint32_t>(ebp_unk, 0xfffffff4);
    field<uint32_t>(ebp_unk, 0x14) = a3 >> 0x18;
    gmem<uint32_t>(esp_unk - 0xFFFFFFF0) = t31;
    gmem<uint32_t>(esp_unk - 0x10 + 0x4) = t33;
    field<uint32_t>(ebp_unk, 0xfffffff8) = _fp3;
    _fp4 = field<uint32_t>(ebp_unk, 0x14);
    gmem<uint32_t>(esp_unk - 0x10 + 0x8) = field<uint32_t>(ebp_unk, 0xfffffff8);
    field<uint32_t>(ebp_unk, 0xfffffffc) = _fp1;
    gmem<uint32_t>(esp_unk - 0x10 + 0xC) = field<uint32_t>(ebp_unk, 0xfffffffc);
    return sub_00849910(field<uint32_t>(ebp_unk, 0x10), gmem<uint32_t>(field<uint32_t>(ebp_unk, 0xc) * 4 + 0xA5CAA0), 0);
    L_0080BB03:;
}
// 0x0080BB90 - helper_clTestModeMenuClockSetting_0080BB90
// @lift 0080BB90
// @this ecx
// @branches 2
// @indirect 0
uint32_t helper_clTestModeMenuClockSetting_0080BB90(uint32_t in_eax, uint32_t self)
{
    uint32_t _p = guest_undefined();
    if (in_eax == 2) {
        if (gmem<uint8_t>(self - _p + 0x98A878) != 0) goto L_0080BBC4;
    }
    L_0080BBC4:;
    return 0;
}
// 0x0080BBD0 - clTestModeMenuClockSetting__dtor_delete_00A0FC30
// @lift 0080BBD0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00807100, 00807290, 0080C950
uint32_t clTestModeMenuClockSetting__dtor_delete_00A0FC30(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _p;
    uint32_t _n;
    uint32_t t28;
    uint32_t _d = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    sub_00807100(field<uint32_t>(self, 0x4), field<uint32_t>(self, 0x4), in_edi, in_esi, in_ebx);
    _p = 0x4EC4EC4F * field<uint32_t>(g_00EC29C0, 0x4);
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x4) = (int32_t)(((int32_t)(_p >> 0x20) >> 3 >> 0x1F) + ((int32_t)(_p >> 0x20) >> 3) - (((int32_t)(_p >> 0x20) >> 3 >> 0x1F) + ((int32_t)(_p >> 0x20) >> 3) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1;
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x8) = 2;
    sub_00807290(g_00A5CA8C, g_00A5CA8C);
    field<uint32_t>(self, 0x5c) = 0x186;
    field<uint32_t>(self, 0x60) = 0xD0;
    field<uint32_t>(self, 0x64) = 1;
    field<uint32_t>(self, 0x48) = 6;
    sub_0080C950();
    guest_rep_movs(self + 0x2C, self + 0x10, _n, 0, 4);
    t28 = field<uint32_t>(self, 0x14);
    field<uint32_t>(self, 0x68) = 0x7D0;
    field<uint32_t>(self, 0x84) = 0x833;
    field<uint32_t>(self, 0x6c) = 1;
    field<uint32_t>(self, 0x88) = 12;
    field<uint32_t>(self, 0x70) = 1;
    if (t28 != 2) goto L_0080BC99;
    _n = (field<uint32_t>(self, 0x10) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(self, 0x10);
    if (gmem<uint8_t>(_n % _d + 0x98A878) == 0) goto L_0080BC99;
    L_0080BC99:;
    field<uint32_t>(self, 0x8c) = esi_unk;
    field<uint32_t>(self, 0x74) = 0;
    field<uint32_t>(self, 0x90) = 0x17;
    field<uint32_t>(self, 0x78) = 0;
    field<uint32_t>(self, 0x94) = 0x3B;
    field<uint16_t>(self, 0x4c) = 0;
    return 0;
}
// 0x0080BCD0 - clTestModeMenuClockSetting__vslot2_00A0FC30
// @lift 0080BCD0
// @this ecx
// @branches 53
// @indirect 0
// @calls 0080C950, 00808340, 0080BA90, 00808940, 004B9240, 008073B0, 0080BB90, 0080C9B0, 008544C0, 00854890, 006FB080, 006FB760, 00806BD0, 008C68A1
uint32_t clTestModeMenuClockSetting__vslot2_00A0FC30(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t esp_after_call166 = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t t277;
    uint32_t edi_unk = guest_undefined();
    uint32_t _n;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t esp_after_call168 = guest_undefined();
    uint32_t r279;
    uint32_t fpu_sw = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t t280;
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t __pf__ = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t esp_after_call169 = guest_undefined();
    uint32_t t283;
    uint32_t esp_after_call170 = guest_undefined();
    uint32_t esp_after_call171 = guest_undefined();
    uint32_t esp_after_call172 = guest_undefined();
    uint32_t esp_after_call173 = guest_undefined();
    uint32_t esp_after_call174 = guest_undefined();
    uint32_t esp_after_call175 = guest_undefined();
    uint32_t esp_after_call176 = guest_undefined();
    uint32_t esp_after_call177 = guest_undefined();
    uint32_t esp_after_call178 = guest_undefined();
    uint32_t t293;
    uint32_t esp_after_call179 = guest_undefined();
    uint32_t esp_after_call180 = guest_undefined();
    uint32_t esp_after_call181 = guest_undefined();
    uint32_t esp_after_call182 = guest_undefined();
    uint32_t esp_after_call183 = guest_undefined();
    uint32_t esp_after_call184 = guest_undefined();
    uint32_t esp_after_call186 = guest_undefined();
    uint32_t esp_after_call187 = guest_undefined();
    uint32_t esp_after_call188 = guest_undefined();
    uint32_t esp_after_call190 = guest_undefined();
    uint32_t esp_after_call191 = guest_undefined();
    uint32_t esp_after_call192 = guest_undefined();
    uint32_t esp_after_call194 = guest_undefined();
    uint32_t esp_after_call195 = guest_undefined();
    uint32_t esp_after_call196 = guest_undefined();
    uint32_t esp_after_call198 = guest_undefined();
    uint32_t esp_after_call199 = guest_undefined();
    uint32_t esp_after_call200 = guest_undefined();
    uint32_t esp_after_call202 = guest_undefined();
    uint32_t esp_after_call204 = guest_undefined();
    uint32_t t322;
    uint32_t t272 = guest_undefined();
    uint32_t t327;
    uint32_t t274 = guest_undefined();
    uint32_t t331;
    uint32_t t276 = guest_undefined();
    uint32_t phi1;
    uint32_t t336;
    uint32_t _d;
    uint32_t r339;
    uint32_t eax_unk = guest_undefined();
    uint32_t t340;
    uint32_t t341;
    uint32_t r343;
    uint32_t r344;
    uint32_t __sf__ = guest_undefined();
    uint32_t t347;
    uint32_t r348;
    uint32_t t349;
    uint32_t r353;
    uint32_t esp_after_call217 = guest_undefined();
    uint32_t t358;
    uint32_t t359;
    uint32_t g_exceptionList;
    double _fp0;
    double _fp1;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    gmem<uint32_t>(esp_after_call166 + -12 - 0x290 + 0x288) = g_00A57ABC ^ esp_after_call166 + -12 - 0x290;
    g_exceptionList = esp_after_call166 + -16 + 0x2A0;
    if (g_00EAD0C8 == 0) goto L_0080C92B;
    t277 = field<uint32_t>(g_00EAD0C8, 0x70);
    field<uint32_t>(esp_unk, 0x20) = field<uint32_t>(g_00EAD0C8, 0x70);
    if (t277 == 0) goto L_0080C92B;
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0080C92B;
    if (field<uint32_t>(edi_unk, 0x94) == 0) goto L_0080C92B;
    field<uint32_t>(esp_unk, 0x24) = g_00EAF4A4;
    field<uint32_t>(esp_unk, 0x18) = 0x1A;
    if (g_00EAEC58 != 0) {
        field<uint32_t>(esp_unk, 0x18) = 15;
    }
    if (field<uint8_t>(self, 0x4d) == 0) {
        sub_0080C950(g_00EAF4A4);
        guest_rep_movs(self + 0x2C, self + 0x10, _n, 0, 4);
    }
    gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
    r279 = sub_00808340(self + 0x50, self + 0x50);
    gmem<uint32_t>(esp_after_call168 + 0x3C) = esi_unk | 0xFFFFFFFF;
    gmem<uint32_t>(esp_after_call168 + 0x40) = esi_unk | 0xFFFFFFFF;
    gmem<uint32_t>(esp_after_call168 + 0x44) = esi_unk | 0xFFFFFFFF;
    gmem<uint32_t>(esp_after_call168 + 0x48) = esi_unk | 0xFFFFFFFF;
    gmem<uint32_t>(esp_after_call168 + 0x4C) = esi_unk | 0xFFFFFFFF;
    gmem<uint32_t>(esp_after_call168 + 0x50) = esi_unk | 0xFFFFFFFF;
    gmem<uint32_t>(esp_after_call168 + 0x54) = esi_unk | 0xFFFFFFFF;
    if (!parity8((uint8_t)((r279 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) goto L_0080BDCC;
    L_0080BDCC:;
    t280 = field<uint32_t>(self, 0x48);
    gmem<uint32_t>(esp_unk + field<uint32_t>(self, 0x48) * 4 + 0x3C) = ecx_unk;
    if ((int32_t)t280 >= 5) {
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        if (__pf__) goto L_0080BDFD;
        L_0080BDFD:;
        edx_unk = ecx_unk;
    } else {
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    }
    sub_0080BA90(field<uint32_t>(esp_unk, 0x24), 1, 0x68, esi_unk | 0xFFFFFFFF);
    t283 = field<uint32_t>(self, 0x10);
    gmem<uint32_t>(esp_after_call169 + -12 + 0x54) = self + 0x10;
    sub_00808940(t283, esp_after_call169 + -4 + 0x84, 4, 1);
    sub_00808940(field<uint32_t>(self, 0x14), esp_after_call170 + -4 + 0x64, 2, 1);
    sub_00808940(field<uint32_t>(self, 0x18), esp_after_call171 + -4 + 0x6C, 2, 1);
    sub_00808940(field<uint32_t>(self, 0x1c), esp_after_call172 + -4 + 0x80, 2, 1);
    sub_00808940(field<uint32_t>(self, 0x20), esp_after_call173 + -4 + 0x88, 2, 1);
    sub_00808940(field<uint32_t>(self, 0x24), esp_after_call174 + -4 + 0x90, 2, 1);
    wsprintfW(esp_after_call175 + -20 + 0x74, esp_after_call175 + -32 + 0xB4, 0xA0E5A0, esp_after_call175 + -24 + 0x88, esp_after_call175 + -20 + 0x74, esp_after_call175 + -16 + 0x78, gmem<uint32_t>(field<uint32_t>(edi_unk, 0x94) + (gmem<uint32_t>(field<uint32_t>(self, 0x28) * 4 + 0x98BEC0) + gmem<uint32_t>(field<uint32_t>(self, 0x28) * 4 + 0x98BEC0) * 4) * 8 + 12 + 0x24) + (field<uint32_t>(edi_unk, 0x94) + ((field<uint32_t>(field<uint32_t>(edi_unk, 0x94), 0x8) + (field<uint32_t>(field<uint32_t>(edi_unk, 0x94), 0x4) + field<uint32_t>(field<uint32_t>(edi_unk, 0x94), 0x4) * 4) * 2) * 4 + 12)), esp_after_call175 + -8 + 0x84, esp_after_call175 + -4 + 0x88, esp_after_call175 + 12 + 0x8C);
    sub_004B9240(gmem<uint32_t>(esp_after_call176 + 0x3C), edi_unk, esp_after_call176 + -28 + 0xB0, 0x16C, 0x82, 0, 0, 0xFF00FF00, gmem<uint32_t>(esp_after_call176 + 0x3C), 0);
    sub_0080BA90(gmem<uint32_t>(esp_after_call177 + 0x24), 2, 0xB6, 0xFFFFFFFF);
    t293 = field<uint32_t>(self, 0x2c);
    gmem<uint32_t>(esp_after_call178 + -12 + 0x3C) = self + 0x2C;
    sub_00808940(t293, esp_after_call178 + -4 + 0x84, 4, 1);
    sub_00808940(field<uint32_t>(self, 0x30), esp_after_call179 + -4 + 0x64, 2, 1);
    sub_00808940(field<uint32_t>(self, 0x34), esp_after_call180 + -4 + 0x6C, 2, 1);
    sub_00808940(field<uint32_t>(self, 0x38), esp_after_call181 + -4 + 0x80, 2, 1);
    sub_00808940(field<uint32_t>(self, 0x3c), esp_after_call182 + -4 + 0x88, 2, 1);
    wsprintfW(esp_after_call183 + -24 + 0xAC, esp_after_call183 + -24 + 0xAC, 0xA0E5E8, esp_after_call183 + -20 + 0x84, esp_after_call183 + -16 + 0x70, esp_after_call183 + -12 + 0x74, gmem<uint32_t>(field<uint32_t>(edi_unk, 0x94) + (gmem<uint32_t>(field<uint32_t>(self, 0x44) * 4 + 0x98BEC0) + gmem<uint32_t>(field<uint32_t>(self, 0x44) * 4 + 0x98BEC0) * 4) * 8 + 0x30) + (field<uint32_t>(edi_unk, 0x94) + ((field<uint32_t>(field<uint32_t>(edi_unk, 0x94), 0x8) + (field<uint32_t>(field<uint32_t>(edi_unk, 0x94), 0x4) + field<uint32_t>(field<uint32_t>(edi_unk, 0x94), 0x4) * 4) * 2) * 4 + 12)), esp_after_call183 + -4 + 0x80, esp_after_call183 + 12 + 0x84);
    sub_004B9240(edi_unk, esp_after_call184 + -28 + 0xB0, 0x16C, 0xD0, 0, 0, 0xFF00FF00, gmem<uint32_t>(esp_after_call184 + 0x38), 0);
    if (field<uint32_t>(self, 0x48) == 4) {
        wsprintfW(esp_after_call0 + -16 + 0x70, esp_after_call0 + -24 + 0xAC, 0xA0E5E8, esp_after_call0 + -20 + 0x84, esp_after_call0 + -16 + 0x70, esp_after_call0 + -12 + 0x74, gmem<uint32_t>(field<uint32_t>(edi_unk, 0x94) + (gmem<uint32_t>(field<uint32_t>(self, 0x44) * 4 + 0x98BEC0) + gmem<uint32_t>(field<uint32_t>(self, 0x44) * 4 + 0x98BEC0) * 4) * 8 + 0x30) + (field<uint32_t>(edi_unk, 0x94) + ((field<uint32_t>(field<uint32_t>(edi_unk, 0x94), 0x8) + (field<uint32_t>(field<uint32_t>(edi_unk, 0x94), 0x4) + field<uint32_t>(field<uint32_t>(edi_unk, 0x94), 0x4) * 4) * 2) * 4 + 12)), esp_after_call0 + -4 + 0x80, esp_unk + 0x84);
        sub_004B9240(gmem<uint32_t>(esp_after_call186 + 0x38), edi_unk, esp_after_call186 + -28 + 0xB0, 0x16C, 0xD0, 0, 0, gmem<uint32_t>(esp_after_call186 + 0x6C), gmem<uint32_t>(esp_after_call186 + 0x38), 0);
        wsprintfW(esp_after_call187 + -16 + 0x80, esp_after_call187 + -20 + 0xA8, 0xA0E624, esp_after_call187 + -16 + 0x80, esp_after_call187 + -12 + 0x6C, esp_after_call187 + -8 + 0x70, gmem<uint32_t>(field<uint32_t>(edi_unk, 0x94) + (gmem<uint32_t>(field<uint32_t>(self, 0x44) * 4 + 0x98BEC0) + gmem<uint32_t>(field<uint32_t>(self, 0x44) * 4 + 0x98BEC0) * 4) * 8 + 0x30) + (field<uint32_t>(edi_unk, 0x94) + ((field<uint32_t>(field<uint32_t>(edi_unk, 0x94), 0x8) + (field<uint32_t>(field<uint32_t>(edi_unk, 0x94), 0x4) + field<uint32_t>(field<uint32_t>(edi_unk, 0x94), 0x4) * 4) * 2) * 4 + 12)), esp_after_call187 + 0x7C);
        sub_004B9240(gmem<uint32_t>(esp_after_call188 + 0x34), edi_unk, esp_after_call188 + -28 + 0xB0, 0x16C, 0xD0, 0, 0, 0xFF00FF00, gmem<uint32_t>(esp_after_call188 + 0x34), 0);
    }
    if (field<uint32_t>(self, 0x48) != 3) {
        wsprintfW(esp_after_call0 + -20 + 0xA8, esp_after_call0 + -20 + 0xA8, 0xA0E658, esp_after_call0 + -16 + 0x80, esp_after_call0 + -12 + 0x6C, esp_after_call0 + -8 + 0x70, gmem<uint32_t>(field<uint32_t>(edi_unk, 0x94) + (gmem<uint32_t>(field<uint32_t>(self, 0x44) * 4 + 0x98BEC0) + gmem<uint32_t>(field<uint32_t>(self, 0x44) * 4 + 0x98BEC0) * 4) * 8 + 0x30) + (field<uint32_t>(edi_unk, 0x94) + ((field<uint32_t>(field<uint32_t>(edi_unk, 0x94), 0x8) + (field<uint32_t>(field<uint32_t>(edi_unk, 0x94), 0x4) + field<uint32_t>(field<uint32_t>(edi_unk, 0x94), 0x4) * 4) * 2) * 4 + 12)), esp_unk + 0x7C);
        sub_004B9240(esp_after_call190 + -28 + 0xB0, edi_unk, esp_after_call190 + -28 + 0xB0, 0x16C, 0xD0, 0, 0, gmem<uint32_t>(esp_after_call190 + 0x64), gmem<uint32_t>(esp_after_call190 + 0x34), 0);
        wsprintfW(esp_after_call191 + -12 + 0x7C, esp_after_call191 + -16 + 0xA4, 0xA0E68C, esp_after_call191 + -12 + 0x7C, esp_after_call191 + -8 + 0x68, esp_after_call191 + -4 + 0x6C, gmem<uint32_t>(field<uint32_t>(edi_unk, 0x94) + (gmem<uint32_t>(field<uint32_t>(self, 0x44) * 4 + 0x98BEC0) + gmem<uint32_t>(field<uint32_t>(self, 0x44) * 4 + 0x98BEC0) * 4) * 8 + 0x30) + (field<uint32_t>(edi_unk, 0x94) + ((field<uint32_t>(field<uint32_t>(edi_unk, 0x94), 0x8) + (field<uint32_t>(field<uint32_t>(edi_unk, 0x94), 0x4) + field<uint32_t>(field<uint32_t>(edi_unk, 0x94), 0x4) * 4) * 2) * 4 + 12)));
        sub_004B9240(gmem<uint32_t>(esp_after_call192 + 0x30), edi_unk, esp_after_call192 + -28 + 0xB0, 0x16C, 0xD0, 0, 0, 0xFF00FF00, gmem<uint32_t>(esp_after_call192 + 0x30), 0);
    }
    if (field<uint32_t>(self, 0x48) == 2) {
        wsprintfW(esp_after_call0 + -4 + 0x64, esp_after_call0 + -12 + 0xA0, 0xA0E6B8, esp_after_call0 + -8 + 0x78, esp_after_call0 + -4 + 0x64, esp_unk + 0x68);
        sub_004B9240(gmem<uint32_t>(esp_after_call194 + 0x2C), edi_unk, esp_after_call194 + -28 + 0xB0, 0x16C, 0xD0, 0, 0, gmem<uint32_t>(esp_after_call194 + 0x58), gmem<uint32_t>(esp_after_call194 + 0x2C), 0);
        wsprintfW(esp_after_call195 + 0x60, esp_after_call195 + -8 + 0x9C, 0xA0E6D8, esp_after_call195 + -4 + 0x74, esp_after_call195 + 0x60);
        sub_004B9240(gmem<uint32_t>(esp_after_call196 + 0x28), edi_unk, esp_after_call196 + -28 + 0xB0, 0x16C, 0xD0, 0, 0, 0xFF00FF00, gmem<uint32_t>(esp_after_call196 + 0x28), 0);
    }
    if (field<uint32_t>(self, 0x48) == 1) {
        wsprintfW(esp_after_call0 + -4 + 0x74, esp_after_call0 + -8 + 0x9C, 0xA0E6F0, esp_after_call0 + -4 + 0x74, esp_unk + 0x60);
        sub_004B9240(gmem<uint32_t>(esp_after_call198 + 0x50), edi_unk, esp_after_call198 + -28 + 0xB0, 0x16C, 0xD0, 0, 0, gmem<uint32_t>(esp_after_call198 + 0x50), gmem<uint32_t>(esp_after_call198 + 0x28), 0);
        wsprintfW(esp_after_call199 + -4 + 0x98, esp_after_call199 + -4 + 0x98, 0xA0E708, esp_after_call199 + 0x70);
        sub_004B9240(edi_unk, esp_after_call200 + -28 + 0xB0, 0x16C, 0xD0, 0, 0, 0xFF00FF00, gmem<uint32_t>(esp_after_call200 + 0x24), 0);
    }
    if (field<uint32_t>(self, 0x48) == 0) {
        wsprintfW(esp_unk + 0x70, esp_after_call0 + -4 + 0x98, 0xA0E718, esp_unk + 0x70);
        sub_004B9240(gmem<uint32_t>(esp_after_call202 + 0x48), edi_unk, esp_after_call202 + -28 + 0xB0, 0x16C, 0xD0, 0, 0, gmem<uint32_t>(esp_after_call202 + 0x48), gmem<uint32_t>(esp_after_call202 + 0x24), 0);
    }
    sub_0080BA90(field<uint32_t>(esp_unk, 0x24), 3, 0x208, field<uint32_t>(esp_unk, 0x50));
    sub_0080BA90(gmem<uint32_t>(esp_after_call204 + 0x64), field<uint32_t>(esp_unk, 0x24), 4, 0x23C, gmem<uint32_t>(esp_after_call204 + 0x64));
    if (g_00EAEC58 != 0) {
        if (g_00EAEC58 != 3) {
            if ((uint8_t)(field<uint32_t>(edi_unk, 0xa0) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) & 0xFF) != 0) {
                t322 = field<uint32_t>(edi_unk, 0x94);
                field<uint32_t>(edi_unk, 0x4) = 0x20;
                sub_004B9240(0x163, edi_unk, gmem<uint32_t>(gmem<uint32_t>(t322) + 0x530) + ((gmem<uint32_t>(gmem<uint32_t>(t322) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t322) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t322) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t322)), 0x163, 0x2A4, field<uint32_t>(field<uint32_t>(edi_unk, 0x94), 0x518), field<uint32_t>(field<uint32_t>(edi_unk, 0x94), 0x510), 0xFFFFFFFF, 0, 0);
            }
            if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0080C64D;
            field<uint32_t>(edi_unk, 0x4) = 0x21;
            phi1 = gmem<uint32_t>(gmem<uint32_t>(t272) + 0x558) + ((gmem<uint32_t>(gmem<uint32_t>(t272) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t272) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t272) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t272));
            goto L_0080C646;
        }
        if ((uint8_t)(field<uint32_t>(edi_unk, 0xa0) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) & 0xFF) != 0) {
            t327 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x20;
            sub_004B9240(0x41, edi_unk, gmem<uint32_t>(gmem<uint32_t>(t327) + 0x530) + ((gmem<uint32_t>(gmem<uint32_t>(t327) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t327) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t327) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t327)), 0x145, 0x2A4, field<uint32_t>(field<uint32_t>(edi_unk, 0x94), 0x518), field<uint32_t>(field<uint32_t>(edi_unk, 0x94), 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0080C64D;
        field<uint32_t>(edi_unk, 0x4) = 0x21;
        phi1 = gmem<uint32_t>(gmem<uint32_t>(t274) + 0x558) + ((gmem<uint32_t>(gmem<uint32_t>(t274) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t274) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t274) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t274));
        goto L_0080C646;
    }
    if ((uint8_t)(field<uint32_t>(edi_unk, 0xa0) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) & 0xFF) != 0) {
        t331 = field<uint32_t>(edi_unk, 0x94);
        field<uint32_t>(edi_unk, 0x4) = 0x20;
        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t331) + 0x518), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t331) + 0x530) + ((gmem<uint32_t>(gmem<uint32_t>(t331) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t331) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t331) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t331)), 0x190, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t331) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t331) + 0x510), 0xFFFFFFFF, 0, 0);
    }
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_0080C64D;
    field<uint32_t>(edi_unk, 0x4) = 0x21;
    phi1 = gmem<uint32_t>(gmem<uint32_t>(t276) + 0x558) + ((gmem<uint32_t>(gmem<uint32_t>(t276) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t276) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t276) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t276));
    L_0080C646:;
    sub_004B9240(edi_unk, phi1);
    L_0080C64D:;
    t336 = field<uint32_t>(self, 0x8);
    field<uint8_t>(esp_unk, 0x1f) = 0;
    field<uint8_t>(esp_unk, 0x17) = 0;
    if ((int32_t)t336 > 0x14) {
        if (_n % _d == 0) goto L_0080C686;
    }
    if ((uint8_t)ecx_unk == 0) {
        L_0080C686:;
    } else {
        r339 = sub_008073B0();
        if ((uint8_t)r339 == 0) goto L_0080C6A9;
        field<uint8_t>(esp_unk, 0x17) = 1;
    }
    field<uint32_t>(self, 0x50) = _fp0;
    _fp1 = field<uint32_t>(self, 0x54);
    field<uint32_t>(self, 0x58) = _fp1;
    L_0080C6A9:;
    if (field<uint8_t>(self, 0x4c) != 0) {
        if ((uint8_t)eax_unk != 0) {
            t340 = field<uint32_t>(self, 0x48);
            ++gmem<uint32_t>(self + field<uint32_t>(self, 0x48) * 4 + 0x2C);
            if ((int32_t)gmem<uint32_t>(self + t340 * 4 + 0x84) >= (int32_t)gmem<uint32_t>(self + t340 * 4 + 0x2C)) goto L_0080C71E;
            t341 = field<uint32_t>(esp_unk, 0x20);
            gmem<uint32_t>(self + esi_unk * 4 + 0x2C) = gmem<uint32_t>(self + esi_unk * 4 + 0x68);
            r343 = sub_0080BB90(gmem<uint32_t>(t341));
            field<uint32_t>(self, 0x8c) = r343;
            if ((int32_t)(esi_unk - 1) < 0) goto L_0080C71E;
            L_0080C6F6:;
            esi_unk = gmem<uint32_t>(esi_unk) + 1;
            r344 = sub_0080BB90(field<uint32_t>(esp_unk, 0x20));
            field<uint32_t>(self, 0x8c) = r344;
            if (field<uint32_t>(esi_unk, 0x58) < gmem<uint32_t>(esi_unk)) {
                esi_unk = field<uint32_t>(esi_unk, 0x3c);
                if (!__sf__) goto L_0080C6F6;
            }
            if (field<uint32_t>(self, 0x30) != 2) goto L_0080C745;
            _n = (field<uint32_t>(esp_unk, 0x20) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(esp_unk, 0x20);
            if (gmem<uint8_t>(_n % _d + 0x98A878) == 0) goto L_0080C745;
            L_0080C745:;
            field<uint32_t>(self, 0x8c) = ecx_unk;
            if ((int32_t)ecx_unk < (int32_t)field<uint32_t>(self, 0x34)) goto L_0080C755;
            L_0080C755:;
            t347 = field<uint32_t>(esp_unk, 0x20);
            field<uint32_t>(self, 0x34) = gmem<uint32_t>(eax_unk);
            r348 = sub_0080C9B0(t347, guest_undefined(), field<uint32_t>(esp_unk, 0x20));
            field<uint32_t>(self, 0x44) = r348;
            goto L_0080C92B;
        }
        if (field<uint8_t>(esp_unk, 0x17) != 0) {
            t349 = field<uint32_t>(self, 0x48);
            --gmem<uint32_t>(self + field<uint32_t>(self, 0x48) * 4 + 0x2C);
            if ((int32_t)gmem<uint32_t>(self + t349 * 4 + 0x68) <= (int32_t)gmem<uint32_t>(self + t349 * 4 + 0x2C)) goto L_0080C71E;
            gmem<uint32_t>(self + esi_unk * 4 + 0x2C) = gmem<uint32_t>(self + esi_unk * 4 + 0x84);
            field<uint8_t>(esp_unk, 0x17) = 0;
            if ((int32_t)(esi_unk - 1) < 0) goto L_0080C7CB;
            L_0080C7A0:;
            eax_unk = gmem<uint32_t>(eax_unk) - 1;
            if (field<uint8_t>(esp_unk, 0x17) == 0) {
                field<uint8_t>(esp_unk, 0x17) = 0;
                if (edi_unk > 1) goto L_0080C7BB;
            }
            field<uint8_t>(esp_unk, 0x17) = 1;
            L_0080C7BB:;
            if ((int32_t)field<uint32_t>(eax_unk, 0x3c) > (int32_t)ecx_unk) {
                eax_unk = field<uint32_t>(eax_unk, 0x58);
                if (!__sf__) goto L_0080C7A0;
            }
            r353 = sub_0080BB90(field<uint32_t>(esp_unk, 0x20));
            field<uint32_t>(self, 0x8c) = r353;
            if (esi_unk < 2) goto L_0080C71E;
            if (field<uint8_t>(esp_unk, 0x17) == 0) goto L_0080C71E;
            field<uint32_t>(self, 0x34) = eax_unk;
            goto L_0080C71E;
        }
        if ((field<uint8_t>(edi_unk, 0x80) & 0x10) == 0) goto L_0080C92B;
        field<uint8_t>(self, 0x4c) = 0;
        goto L_0080C92B;
    }
    if ((uint8_t)eax_unk != 0) {
        _n = (field<uint32_t>(self, 0x48) + 6 & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(self, 0x48) + 6;
        field<uint32_t>(self, 0x48) = _n % _d;
        goto L_0080C92B;
    }
    if (field<uint8_t>(esp_unk, 0x17) != 0) {
        _n = (field<uint32_t>(self, 0x48) + 8 & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(self, 0x48) + 8;
        field<uint32_t>(self, 0x48) = _n % _d;
        goto L_0080C92B;
    }
    if ((field<uint32_t>(edi_unk, 0x80) >> 4 & 1) == 0) goto L_0080C92B;
    if (field<uint32_t>(self, 0x48) == 5) {
        if (field<uint8_t>(self, 0x4d) == 0) goto L_0080C92B;
        sub_008544C0(field<uint32_t>(self, 0x30), field<uint32_t>(self, 0x30), field<uint32_t>(self, 0x34), field<uint32_t>(self, 0x38), field<uint32_t>(self, 0x3c), field<uint32_t>(self, 0x40));
        sub_00854890(esp_after_call0 + -20 + 0x38);
        if (g_00EC373C != 0) {
            field<uint16_t>(esp_unk, 0x2d) = 0;
            field<uint8_t>(esp_unk, 0x2f) = 0;
            field<uint8_t>(esp_unk, 0x2c) = 1;
            sub_006FB080();
            gmem<uint32_t>(esp_after_call217 + 0x2A8) = 0;
            t358 = gmem<uint32_t>(esp_after_call217 + 0x2C);
            t359 = gmem<uint32_t>(esp_after_call217 + 0x30);
            gmem<uint32_t>(esp_after_call217 + -4 + 0x50) = 0;
            gmem<uint32_t>(esp_after_call217 + -4 + 0x54) = 0;
            gmem<uint32_t>(esp_after_call217 + -4 + 0x58) = t358;
            gmem<uint32_t>(esp_after_call217 + -4 + 0x5C) = t359;
            gmem<uint32_t>(esp_after_call217 + -4 + 0x44) = 0x10;
            sub_006FB760(t358, g_00EC373C);
        }
        guest_rep_movs(field<uint32_t>(esp_unk, 0x38), field<uint32_t>(esp_unk, 0x20), _n, 0, 4);
        goto L_0080C92B;
    }
    if (field<uint32_t>(self, 0x48) == 6) {
        if (g_00EAD0C8 == 0) goto L_0080C92B;
        sub_00806BD0(self);
        goto L_0080C92B;
    }
    field<uint16_t>(self, 0x4c) = 0x101;
    field<uint32_t>(self, 0x40) = 0;
    L_0080C92B:;
    g_exceptionList = field<uint32_t>(esp_unk, 0x2a0);
    return sub_008C68A1(gmem<uint32_t>(esp_after_call0 + 16 + 0x288) ^ esp_after_call0 + 16);
    L_0080C71E:;
    L_0080C7CB:;
}
// 0x0080C950 - helper_clTestModeMenuClockSetting_0080C950
// @lift 0080C950
// @this ecx
// @branches 0
// @indirect 0
// @calls 00854810, 00854600
uint32_t helper_clTestModeMenuClockSetting_0080C950(uint32_t self, uint32_t in_esi, uint32_t a1)
{
    uint32_t esp_after_call2 = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_after_call4 = guest_undefined();
    uint32_t t14;
    uint32_t t12;
    uint32_t t15;
    uint32_t t16;
    uint32_t t17;
    uint32_t t18;
    (void)self;
    sub_00854810(esp_after_call2 + -8 + 8, (frame - 4 & 0xFFFFFFF8) - 0x30 + 12, 0, a1);
    sub_00854600();
    t12 = gmem<uint32_t>(esp_after_call4 + 0x18);
    t14 = gmem<uint32_t>(esp_after_call4 + 0x1C);
    in_esi = gmem<uint32_t>(esp_after_call4 + 0x20) + 0x76C;
    t15 = gmem<uint32_t>(esp_after_call4 + 0x24);
    field<uint32_t>(in_esi, 0x4) = t14 + 1;
    t16 = gmem<uint32_t>(esp_after_call4 + 0x14);
    field<uint32_t>(in_esi, 0x8) = t12;
    t17 = gmem<uint32_t>(esp_after_call4 + 0x10);
    field<uint32_t>(in_esi, 0x18) = t15;
    t18 = gmem<uint32_t>(esp_after_call4 + 0xC);
    field<uint32_t>(in_esi, 0xc) = t16;
    field<uint32_t>(in_esi, 0x10) = t17;
    field<uint32_t>(in_esi, 0x14) = t18;
    return t17;
}
// 0x0080C9B0 - clTestModeMenuClockSetting__helper_0080C9B0
// @lift 0080C9B0
// @this ecx
// @branches 1
// @indirect 0
// @calls 008C68A1
uint32_t sub_0080C9B0(uint32_t self, uint32_t a1, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t19;
    uint32_t t21;
    uint32_t r22;
    uint32_t edx_clobber = guest_undefined();
    uint32_t v_m8;
    uint32_t v_m18;
    uint32_t v_m20;
    uint32_t v_m1C;
    uint32_t v_m24;
    uint32_t v_m28;
    uint32_t v_m2C;
    uint32_t v_mC;
    (void)self;
    (void)a1;
    v_m8 = g_00A57ABC ^ frame;
    t19 = field<uint32_t>(a0, 0x8);
    t21 = field<uint32_t>(a0, 0x4);
    v_m18 = gmem<uint32_t>(a0) - 0x76C;
    v_m20 = t19;
    v_m1C = t21 - 1;
    v_m24 = 0;
    v_m28 = 0;
    v_m2C = 0;
    v_mC = 0xFFFFFFFF;
    r22 = _mktime64(frame - 0x28, frame - 0x28);
    if ((r22 & edx_clobber) == 0xFFFFFFFF) {
    return sub_008C68A1(g_00A57ABC);
    }
    return sub_008C68A1(g_00A57ABC);
}
// 0x00829A0F - clTestModeMenuClockSetting__vtable_init_00829A0F
// @lift 00829A0F
// @this ecx
// @branches 2
// @indirect 0
// @calls 00806B50, 008C68A1
uint32_t sub_00829A0F(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t a3)
{
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t _p = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    double _fp0 = guest_undefined();
    double _fp1;
    (void)self;
    (void)a3;
    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    field<uint32_t>(in_esi, 0x4) = in_eax;
    field<uint32_t>(in_esi, 0x8) = in_ebx;
    field<uint32_t>(in_esi, 0xc) = in_ebx;
    in_esi = 0xA0FC30;
    field<uint32_t>(in_esi, 0x50) = _fp0;
    field<uint32_t>(in_esi, 0x54) = _fp1;
    field<uint32_t>(in_esi, 0x58) = _fp1;
    if (g_00EAEC58 == in_ebx) {
        g_00A5CAC0 = 15;
        g_00A5CAC4 = 0x1A;
        field<uint32_t>(in_esi, 0x5c) = 0xFF;
        field<uint32_t>(in_esi, 0x60) = 0x208;
    } else {
        field<uint32_t>(in_esi, 0x5c) = g_00A5CAC0 * 8 - g_00A5CAC0;
        field<uint32_t>(in_esi, 0x60) = _p;
    }
    field<uint32_t>(in_esi, 0x64) = 0xFF;
    if (g_00EAD0C8 != in_ebx) {
        sub_00806B50(in_esi);
    }
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x108c) ^ esp_after_call0 + 12);
}
    }
}
