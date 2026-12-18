// ---------------------------------------------------------------------------
// clTestModeMenuClosingTime.cpp - reconstructed runtime sources, group "clTestModeMenuClosingTime" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTestModeMenuClosingTime.h"
namespace mkdx {
    namespace ui {
// 0x0080CA30 - clTestModeMenuClosingTime__dtor_delete_00A0FECC
// @lift 0080CA30
// @this ecx
// @branches 0
// @indirect 0
// @calls 00807100, 00807290, 008C6F7E
uint32_t clTestModeMenuClosingTime__dtor_delete_00A0FECC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _p;
    uint32_t t47;
    uint32_t t65;
    uint32_t _n;
    uint32_t _d = guest_undefined();
    uint32_t t82;
    sub_00807100(field<uint32_t>(self, 0x4), field<uint32_t>(self, 0x4), in_edi, in_esi, in_ebx);
    _p = 0x4EC4EC4F * field<uint32_t>(g_00EC29C0, 0x4);
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x4) = (int32_t)(((int32_t)(_p >> 0x20) >> 3 >> 0x1F) + ((int32_t)(_p >> 0x20) >> 3) - (((int32_t)(_p >> 0x20) >> 3 >> 0x1F) + ((int32_t)(_p >> 0x20) >> 3) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1;
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x8) = 2;
    sub_00807290(g_00A5C920, g_00A5C920);
    field<uint32_t>(self, 0xa0) = 0x186;
    field<uint32_t>(self, 0xa4) = 0xD0;
    field<uint32_t>(self, 0xa8) = 1;
    t47 = field<uint32_t>(g_00EC2A08, 0x190);
    field<uint32_t>(self, 0x74) = 1;
    field<uint32_t>(self, 0x78) = 0;
    field<uint32_t>(self, 0x7c) = 0;
    field<uint32_t>(self, 0x80) = 0;
    field<uint32_t>(self, 0x8c) = 2;
    field<uint32_t>(self, 0x84) = 1;
    field<uint32_t>(self, 0x88) = 14;
    field<uint32_t>(self, 0x10) = field<uint32_t>(field<uint32_t>(t47, 0x34), 0x48);
    field<uint32_t>(self, 0x14) = field<uint32_t>(field<uint32_t>(t47, 0x34), 0x50);
    field<uint32_t>(self, 0x18) = field<uint32_t>(field<uint32_t>(t47, 0x34), 0x54);
    field<uint32_t>(self, 0x1c) = field<uint32_t>(field<uint32_t>(t47, 0x34), 0x58);
    field<uint32_t>(self, 0x20) = field<uint32_t>(field<uint32_t>(t47, 0x34), 0x5c);
    field<uint32_t>(self, 0x24) = field<uint32_t>(field<uint32_t>(t47, 0x34), 0x60);
    field<uint32_t>(self, 0x28) = field<uint32_t>(field<uint32_t>(t47, 0x34), 0x64);
    field<uint32_t>(self, 0x2c) = field<uint32_t>(field<uint32_t>(t47, 0x34), 0x68);
    t65 = field<uint32_t>(field<uint32_t>(t47, 0x34), 0x4c);
    field<uint32_t>(self, 0x30) = field<uint32_t>(field<uint32_t>(t47, 0x34), 0x4c);
    sub_008C6F7E(t65, self + 0x34, 0, 0x38);
    _p = 0x88888889 * field<uint32_t>(self, 0x14);
    field<uint32_t>(self, 0x34) = ((int32_t)((_p >> 0x20) + field<uint32_t>(self, 0x14)) >> 5 >> 0x1F) + ((int32_t)((_p >> 0x20) + field<uint32_t>(self, 0x14)) >> 5);
    _n = (field<uint32_t>(self, 0x14) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(self, 0x14);
    field<uint32_t>(self, 0x38) = ((int32_t)((_p >> 0x20) + _n % _d) >> 3 >> 0x1F) + ((int32_t)((_p >> 0x20) + _n % _d) >> 3);
    _p = 0x88888889 * field<uint32_t>(self, 0x18);
    field<uint32_t>(self, 0x3c) = ((int32_t)((_p >> 0x20) + field<uint32_t>(self, 0x18)) >> 5 >> 0x1F) + ((int32_t)((_p >> 0x20) + field<uint32_t>(self, 0x18)) >> 5);
    _n = (field<uint32_t>(self, 0x18) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(self, 0x18);
    field<uint32_t>(self, 0x40) = ((int32_t)((_p >> 0x20) + _n % _d) >> 3 >> 0x1F) + ((int32_t)((_p >> 0x20) + _n % _d) >> 3);
    _p = 0x88888889 * field<uint32_t>(self, 0x1c);
    field<uint32_t>(self, 0x44) = ((int32_t)((_p >> 0x20) + field<uint32_t>(self, 0x1c)) >> 5 >> 0x1F) + ((int32_t)((_p >> 0x20) + field<uint32_t>(self, 0x1c)) >> 5);
    _n = (field<uint32_t>(self, 0x1c) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(self, 0x1c);
    field<uint32_t>(self, 0x48) = ((int32_t)((_p >> 0x20) + _n % _d) >> 3 >> 0x1F) + ((int32_t)((_p >> 0x20) + _n % _d) >> 3);
    _p = 0x88888889 * field<uint32_t>(self, 0x20);
    field<uint32_t>(self, 0x4c) = ((int32_t)((_p >> 0x20) + field<uint32_t>(self, 0x20)) >> 5 >> 0x1F) + ((int32_t)((_p >> 0x20) + field<uint32_t>(self, 0x20)) >> 5);
    _n = (field<uint32_t>(self, 0x20) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(self, 0x20);
    field<uint32_t>(self, 0x50) = ((int32_t)((_p >> 0x20) + _n % _d) >> 3 >> 0x1F) + ((int32_t)((_p >> 0x20) + _n % _d) >> 3);
    _p = 0x88888889 * field<uint32_t>(self, 0x24);
    field<uint32_t>(self, 0x54) = ((int32_t)((_p >> 0x20) + field<uint32_t>(self, 0x24)) >> 5 >> 0x1F) + ((int32_t)((_p >> 0x20) + field<uint32_t>(self, 0x24)) >> 5);
    _n = (field<uint32_t>(self, 0x24) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(self, 0x24);
    field<uint32_t>(self, 0x58) = ((int32_t)((_p >> 0x20) + _n % _d) >> 3 >> 0x1F) + ((int32_t)((_p >> 0x20) + _n % _d) >> 3);
    _p = 0x88888889 * field<uint32_t>(self, 0x28);
    field<uint32_t>(self, 0x5c) = ((int32_t)((_p >> 0x20) + field<uint32_t>(self, 0x28)) >> 5 >> 0x1F) + ((int32_t)((_p >> 0x20) + field<uint32_t>(self, 0x28)) >> 5);
    _n = (field<uint32_t>(self, 0x28) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(self, 0x28);
    field<uint32_t>(self, 0x60) = ((int32_t)((_p >> 0x20) + _n % _d) >> 3 >> 0x1F) + ((int32_t)((_p >> 0x20) + _n % _d) >> 3);
    _p = 0x88888889 * field<uint32_t>(self, 0x2c);
    field<uint32_t>(self, 0x64) = ((int32_t)((_p >> 0x20) + field<uint32_t>(self, 0x2c)) >> 5 >> 0x1F) + ((int32_t)((_p >> 0x20) + field<uint32_t>(self, 0x2c)) >> 5);
    _n = (field<uint32_t>(self, 0x2c) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(self, 0x2c);
    field<uint32_t>(self, 0x68) = ((int32_t)((_p >> 0x20) + _n % _d) >> 3 >> 0x1F) + ((int32_t)((_p >> 0x20) + _n % _d) >> 3);
    _n = (field<uint32_t>(self, 0x30) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(self, 0x30);
    field<uint32_t>(self, 0x6c) = _n / _d;
    field<uint32_t>(self, 0x70) = ((int32_t)((_p >> 0x20) + _n % _d) >> 3 >> 0x1F) + ((int32_t)((_p >> 0x20) + _n % _d) >> 3);
    field<uint32_t>(self, 0xac) = 0;
    field<uint32_t>(self, 0xb0) = 0;
    field<uint32_t>(self, 0xb4) = 0;
    field<uint32_t>(self, 0xb8) = 0;
    t82 = field<uint32_t>(self, 0x10);
    field<uint32_t>(self, 0xc0) = 1;
    field<uint32_t>(self, 0xbc) = 3;
    field<uint8_t>(self, 0x90) = 0;
    field<uint32_t>(self, 0xb4) = t82;
    return 0;
}
// 0x0080E4F0 - clTestModeMenuClosingTime__vslot2_00A0FECC
// @lift 0080E4F0
// @this ecx
// @branches 67
// @indirect 0
// @calls 00808340, 004B9240, 00421770, 00849910, 008083E0, 0080F280, 00806BD0, 00600F20
uint32_t clTestModeMenuClosingTime__vslot2_00A0FECC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t454;
    uint32_t t453;
    uint32_t __pf__ = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t t458;
    uint32_t edx_clobber = guest_undefined();
    uint32_t t446 = guest_undefined();
    uint32_t t461;
    uint32_t t447 = guest_undefined();
    uint32_t phi1;
    uint32_t ebp_unk = guest_undefined();
    uint32_t t465;
    uint32_t t466;
    uint32_t t468;
    uint32_t t469;
    uint32_t esp_after_call82 = guest_undefined();
    uint32_t t473;
    uint32_t t475;
    uint32_t t476;
    uint32_t esp_after_call84 = guest_undefined();
    uint32_t t480;
    uint32_t t481;
    uint32_t t482;
    uint32_t esp_after_call86 = guest_undefined();
    uint32_t t486;
    uint32_t t487;
    uint32_t t488;
    uint32_t esp_after_call88 = guest_undefined();
    uint32_t t492;
    uint32_t t493;
    uint32_t t494;
    uint32_t fpu_sw = guest_undefined();
    uint32_t t448 = guest_undefined();
    uint32_t t449 = guest_undefined();
    uint32_t t450 = guest_undefined();
    uint32_t t451 = guest_undefined();
    uint32_t phi7;
    uint32_t phi4;
    uint32_t t503;
    uint32_t t506;
    uint32_t t509;
    uint32_t t513;
    uint32_t t516;
    uint32_t esp_unk = guest_undefined();
    uint32_t t518;
    uint32_t t520;
    uint32_t _ct;
    uint32_t t525;
    uint32_t _n;
    uint32_t _d;
    uint32_t t535;
    uint32_t r538;
    uint32_t r542;
    uint32_t t546;
    uint32_t t569;
    uint32_t t573;
    uint32_t edx_unk = guest_undefined();
    uint32_t t576;
    uint32_t t579;
    uint32_t t582;
    uint32_t t585;
    uint32_t t588;
    uint32_t t591;
    uint32_t v_mC;
    uint32_t v_m20;
    uint32_t v_m1C;
    uint32_t v_m48;
    uint32_t v_m10;
    uint32_t v_m18;
    uint32_t v_m14;
    double _fp0;
    double _fp2;
    double _fp3;
    double _fp1;
    double _fp4;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    if (g_00EAD0C8 == 0) goto L_0080F054;
    if (field<uint32_t>(g_00EAD0C8, 0x70) == 0) goto L_0080F054;
    if (field<uint8_t>(field<uint32_t>(field<uint32_t>(g_00EAD0C8, 0x70), 0xa0), 0x40) == 0) goto L_0080F054;
    if (field<uint32_t>(field<uint32_t>(g_00EAD0C8, 0x70), 0x94) != 0) {
        t453 = field<uint32_t>(g_00EC2A08, 0x190);
        t454 = field<uint32_t>(self, 0x74);
        v_mC = g_00EAF4A4;
        v_m20 = g_00EAF4A4 | 0xFFFFFFFF;
        v_m1C = g_00EAF4A4 | 0xFFFFFFFF;
        gmem<uint32_t>(frame + t454 * 4 + 0xFFFFFFE4) = 0xFFFF0000;
        v_m48 = _fp0;
        v_m10 = t453 + 0x30;
        v_m18 = 0xFF00FF00;
        v_m14 = 0xFFFFFF00;
        sub_00808340(self + 0x94, self + 0x94);
        if (gmem<uint32_t>(self + field<uint32_t>(self, 0x74) * 4 + 0xAC) == 0) {
            if (!__pf__) goto L_0080E5A2;
            L_0080E5A2:;
            gmem<uint32_t>(frame + field<uint32_t>(self, 0x74) * 4 + 0xFFFFFFE4) = eax_unk;
        }
        if (g_00EAEC58 == 0) {
            if (field<uint8_t>(ecx_unk, 0x40) != 0) {
                t458 = field<uint32_t>(ebx_unk, 0x94);
                field<uint32_t>(ebx_unk, 0x4) = 0x56;
                sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t458) + 0xDA0), ebx_unk, gmem<uint32_t>(gmem<uint32_t>(t458) + 0xDA0) + (gmem<uint32_t>(gmem<uint32_t>(t458) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t458) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t458) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t458), 0x1FE, 0x60, gmem<uint32_t>(gmem<uint32_t>(t458) + 0xD88), gmem<uint32_t>(gmem<uint32_t>(t458) + 0xD80), edx_clobber, 0, 0);
            }
            if (field<uint8_t>(field<uint32_t>(ebx_unk, 0xa0), 0x40) == 0) goto L_0080E6FD;
            field<uint32_t>(ebx_unk, 0x4) = 0x57;
            phi1 = gmem<uint32_t>(t446);
        } else {
            if (field<uint8_t>(ecx_unk, 0x40) != 0) {
                t461 = field<uint32_t>(ebx_unk, 0x94);
                field<uint32_t>(ebx_unk, 0x4) = 0x56;
                sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t461) + 0xDA0), ebx_unk, gmem<uint32_t>(gmem<uint32_t>(t461) + 0xDA0) + (gmem<uint32_t>(gmem<uint32_t>(t461) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t461) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t461) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t461), 0x230, 0x60, gmem<uint32_t>(gmem<uint32_t>(t461) + 0xD88), gmem<uint32_t>(gmem<uint32_t>(t461) + 0xD80), edx_clobber, 0, 0);
            }
            if (field<uint8_t>(field<uint32_t>(ebx_unk, 0xa0), 0x40) == 0) goto L_0080E6FD;
            field<uint32_t>(ebx_unk, 0x4) = 0x57;
            phi1 = gmem<uint32_t>(t447);
        }
        sub_004B9240(field<uint32_t>(phi1, 0xdc8), ebx_unk, field<uint32_t>(phi1, 0xdc8) + (field<uint32_t>(phi1, 0x8) + (field<uint32_t>(phi1, 0x4) + field<uint32_t>(phi1, 0x4) * 4) * 2) * 4 + 12 + phi1);
        L_0080E6FD:;
        if (field<uint8_t>(field<uint32_t>(ebx_unk, 0xa0), 0x40) == 0) goto L_0080E763;
        if (g_00A5C92C >= 0) {
            t465 = field<uint32_t>(ebx_unk, 0x94);
            t466 = field<uint32_t>(ebp_unk, 0xffffffe4);
            field<uint32_t>(ebx_unk, 0x4) = g_00A5C92C;
            sub_004B9240(gmem<uint32_t>(t465), ebx_unk, gmem<uint32_t>(gmem<uint32_t>(t465) + (g_00A5C92C + g_00A5C92C * 4 + (g_00A5C92C + g_00A5C92C * 4) + (g_00A5C92C + g_00A5C92C * 4 + (g_00A5C92C + g_00A5C92C * 4)) + (g_00A5C92C + g_00A5C92C * 4 + (g_00A5C92C + g_00A5C92C * 4) + (g_00A5C92C + g_00A5C92C * 4 + (g_00A5C92C + g_00A5C92C * 4)))) * 1 + 0x30) + (gmem<uint32_t>(gmem<uint32_t>(t465) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t465) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t465) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t465), 0xEA, 0x11E, gmem<uint32_t>(gmem<uint32_t>(t465) + (g_00A5C92C + g_00A5C92C * 4 + (g_00A5C92C + g_00A5C92C * 4) + (g_00A5C92C + g_00A5C92C * 4 + (g_00A5C92C + g_00A5C92C * 4)) + (g_00A5C92C + g_00A5C92C * 4 + (g_00A5C92C + g_00A5C92C * 4) + (g_00A5C92C + g_00A5C92C * 4 + (g_00A5C92C + g_00A5C92C * 4)))) * 1 + 0x18), gmem<uint32_t>(gmem<uint32_t>(t465) + (g_00A5C92C + g_00A5C92C * 4 + (g_00A5C92C + g_00A5C92C * 4) + (g_00A5C92C + g_00A5C92C * 4 + (g_00A5C92C + g_00A5C92C * 4)) + (g_00A5C92C + g_00A5C92C * 4 + (g_00A5C92C + g_00A5C92C * 4) + (g_00A5C92C + g_00A5C92C * 4 + (g_00A5C92C + g_00A5C92C * 4)))) * 1 + 0x10), t466, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(ebx_unk, 0xa0), 0x40) == 0) goto L_0080E7C9;
        if (g_00A5C944 >= 0) {
            t468 = field<uint32_t>(ebx_unk, 0x94);
            t469 = field<uint32_t>(ebp_unk, 0xffffffe8);
            field<uint32_t>(ebx_unk, 0x4) = g_00A5C944;
            sub_004B9240(gmem<uint32_t>(t468), ebx_unk, gmem<uint32_t>(gmem<uint32_t>(t468) + (g_00A5C944 + g_00A5C944 * 4 + (g_00A5C944 + g_00A5C944 * 4) + (g_00A5C944 + g_00A5C944 * 4 + (g_00A5C944 + g_00A5C944 * 4)) + (g_00A5C944 + g_00A5C944 * 4 + (g_00A5C944 + g_00A5C944 * 4) + (g_00A5C944 + g_00A5C944 * 4 + (g_00A5C944 + g_00A5C944 * 4)))) * 1 + 0x30) + (gmem<uint32_t>(gmem<uint32_t>(t468) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t468) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t468) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t468), 0xEA, 0x23C, gmem<uint32_t>(gmem<uint32_t>(t468) + (g_00A5C944 + g_00A5C944 * 4 + (g_00A5C944 + g_00A5C944 * 4) + (g_00A5C944 + g_00A5C944 * 4 + (g_00A5C944 + g_00A5C944 * 4)) + (g_00A5C944 + g_00A5C944 * 4 + (g_00A5C944 + g_00A5C944 * 4) + (g_00A5C944 + g_00A5C944 * 4 + (g_00A5C944 + g_00A5C944 * 4)))) * 1 + 0x18), gmem<uint32_t>(gmem<uint32_t>(t468) + (g_00A5C944 + g_00A5C944 * 4 + (g_00A5C944 + g_00A5C944 * 4) + (g_00A5C944 + g_00A5C944 * 4 + (g_00A5C944 + g_00A5C944 * 4)) + (g_00A5C944 + g_00A5C944 * 4 + (g_00A5C944 + g_00A5C944 * 4) + (g_00A5C944 + g_00A5C944 * 4 + (g_00A5C944 + g_00A5C944 * 4)))) * 1 + 0x10), t469, 0, 0);
        }
        sub_00421770(ecx_unk | 0xFFFFFFFF);
        t473 = field<uint32_t>(ebp_unk, 0xffffffd0);
        gmem<uint32_t>(esp_after_call82 - 0xFFFFFFF0) = field<uint32_t>(ebp_unk, 0xffffffcc);
        t475 = field<uint32_t>(ebp_unk, 0xffffffd4);
        gmem<uint32_t>(esp_after_call82 - 0x10 + 0x4) = t473;
        t476 = field<uint32_t>(ebp_unk, 0xffffffd8);
        gmem<uint32_t>(esp_after_call82 - 0x10 + 0x8) = t475;
        gmem<uint32_t>(esp_after_call82 - 0x10 + 0xC) = t476;
        sub_00849910(0x60, g_00A5C974, 0);
        sub_00421770(0xFF00FF00);
        t480 = field<uint32_t>(ebp_unk, 0xffffffd0);
        gmem<uint32_t>(esp_after_call84 - 0xFFFFFFF0) = field<uint32_t>(ebp_unk, 0xffffffcc);
        t481 = field<uint32_t>(ebp_unk, 0xffffffd4);
        gmem<uint32_t>(esp_after_call84 - 0x10 + 0x4) = t480;
        t482 = field<uint32_t>(ebp_unk, 0xffffffd8);
        gmem<uint32_t>(esp_after_call84 - 0x10 + 0x8) = t481;
        gmem<uint32_t>(esp_after_call84 - 0x10 + 0xC) = t482;
        sub_00849910(0x60, g_00A5C978, 0);
        sub_00421770(field<uint32_t>(ebp_unk, 0xffffffe4));
        t486 = field<uint32_t>(ebp_unk, 0xffffffd0);
        gmem<uint32_t>(esp_after_call86 - 0xFFFFFFF0) = field<uint32_t>(ebp_unk, 0xffffffcc);
        t487 = field<uint32_t>(ebp_unk, 0xffffffd4);
        gmem<uint32_t>(esp_after_call86 - 0x10 + 0x4) = t486;
        t488 = field<uint32_t>(ebp_unk, 0xffffffd8);
        gmem<uint32_t>(esp_after_call86 - 0x10 + 0x8) = t487;
        gmem<uint32_t>(esp_after_call86 - 0x10 + 0xC) = t488;
        sub_00849910(0x11E, g_00A5C97C, 0);
        sub_00421770(field<uint32_t>(ebp_unk, 0xffffffe8));
        t492 = field<uint32_t>(ebp_unk, 0xffffffd0);
        gmem<uint32_t>(esp_after_call88 - 0xFFFFFFF0) = field<uint32_t>(ebp_unk, 0xffffffcc);
        t493 = field<uint32_t>(ebp_unk, 0xffffffd4);
        gmem<uint32_t>(esp_after_call88 - 0x10 + 0x4) = t492;
        t494 = field<uint32_t>(ebp_unk, 0xffffffd8);
        gmem<uint32_t>(esp_after_call88 - 0x10 + 0x8) = t493;
        gmem<uint32_t>(esp_after_call88 - 0x10 + 0xC) = t494;
        sub_00849910(0x23C, g_00A5C994, 0);
        field<uint32_t>(ebp_unk, 0xffffffe4) = gmem<uint32_t>(ebp_unk + (field<uint32_t>(self, 0xb4) != 0 & 0xFF) * 4 + 0xFFFFFFEC);
        if (gmem<uint32_t>(self + field<uint32_t>(self, 0x74) * 4 + 0xAC) == 1) {
            if (!parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) {
            }
            gmem<uint32_t>(ebp_unk + ecx_unk * 4 + 0xFFFFFFE4) = eax_unk;
        }
        if (g_00EAEC58 == 0) {
            if (field<uint8_t>(field<uint32_t>(ebx_unk, 0xa0), 0x40) == 0) goto L_0080E9D4;
            if (gmem<uint32_t>(field<uint32_t>(self, 0x10) * 4 + 0xA5C930) < 0) goto L_0080E9D4;
            field<uint32_t>(ebx_unk, 0x4) = gmem<uint32_t>(field<uint32_t>(self, 0x10) * 4 + 0xA5C930);
            phi4 = t448 + t448 * 4 + (t448 + t448 * 4) + (t448 + t448 * 4 + (t448 + t448 * 4)) + (t448 + t448 * 4 + (t448 + t448 * 4) + (t448 + t448 * 4 + (t448 + t448 * 4)));
            phi7 = gmem<uint32_t>(t449);
        } else {
            if (field<uint8_t>(field<uint32_t>(ebx_unk, 0xa0), 0x40) == 0) goto L_0080E9D4;
            if (gmem<uint32_t>(field<uint32_t>(self, 0x10) * 4 + 0xA5C930) < 0) goto L_0080E9D4;
            field<uint32_t>(ebx_unk, 0x4) = gmem<uint32_t>(field<uint32_t>(self, 0x10) * 4 + 0xA5C930);
            phi4 = t450 + t450 * 4 + (t450 + t450 * 4) + (t450 + t450 * 4 + (t450 + t450 * 4)) + (t450 + t450 * 4 + (t450 + t450 * 4) + (t450 + t450 * 4 + (t450 + t450 * 4)));
            phi7 = gmem<uint32_t>(t451);
        }
        sub_004B9240(field<uint32_t>(phi7, 0x8) + (field<uint32_t>(phi7, 0x4) + field<uint32_t>(phi7, 0x4) * 4) * 2, ebx_unk, gmem<uint32_t>(phi4 + phi7 * 1 + 0x30) + (field<uint32_t>(phi7, 0x8) + (field<uint32_t>(phi7, 0x4) + field<uint32_t>(phi7, 0x4) * 4) * 2) * 4 + 12 + phi7);
        L_0080E9D4:;
        if (g_00EAEC58 == 0) goto L_0080EB4F;
        if (g_00EAEC58 == 3) {
            if (field<uint8_t>(field<uint32_t>(ebx_unk, 0xa0), 0x40) != 0) {
                t503 = field<uint32_t>(ebx_unk, 0x94);
                field<uint32_t>(ebx_unk, 0x4) = 0x20;
                sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t503) + 0x530), ebx_unk, gmem<uint32_t>(gmem<uint32_t>(t503) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t503) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t503) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t503) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t503), 0x163, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t503) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t503) + 0x510), 0xFFFFFFFF, 0, 0);
            }
            if (field<uint8_t>(field<uint32_t>(ebx_unk, 0xa0), 0x40) == 0) goto L_0080EC07;
            field<uint32_t>(ebx_unk, 0x4) = 0x21;
            L_0080EA86:;
        } else {
            if (field<uint8_t>(field<uint32_t>(ebx_unk, 0xa0), 0x40) != 0) {
                t506 = field<uint32_t>(ebx_unk, 0x94);
                field<uint32_t>(ebx_unk, 0x4) = 0x20;
                sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t506) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t506) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t506) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t506) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t506), ebx_unk, gmem<uint32_t>(gmem<uint32_t>(t506) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t506) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t506) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t506) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t506), 0x145, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t506) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t506) + 0x510), 0xFFFFFFFF, 0, 0);
            }
            if (field<uint8_t>(field<uint32_t>(ebx_unk, 0xa0), 0x40) == 0) goto L_0080EC07;
            field<uint32_t>(ebx_unk, 0x4) = 0x21;
            goto L_0080EA86;
            L_0080EB4F:;
            if (field<uint8_t>(field<uint32_t>(ebx_unk, 0xa0), 0x40) != 0) {
                t509 = field<uint32_t>(ebx_unk, 0x94);
                field<uint32_t>(ebx_unk, 0x4) = 0x20;
                sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t509) + 0x530), ebx_unk, gmem<uint32_t>(gmem<uint32_t>(t509) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t509) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t509) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t509) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t509), 0x190, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t509) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t509) + 0x510), 0xFFFFFFFF, 0, 0);
            }
            if (field<uint8_t>(field<uint32_t>(ebx_unk, 0xa0), 0x40) == 0) goto L_0080EC07;
            field<uint32_t>(ebx_unk, 0x4) = 0x21;
        }
        sub_004B9240(ebx_unk);
        L_0080EC07:;
        t513 = field<uint32_t>(ebp_unk, 0xffffffe4);
        field<uint32_t>(ebp_unk, 0xfffffff0) = (uint8_t)(field<uint32_t>(ebp_unk, 0xffffffe4) >> 0x10);
        _fp0 = field<uint32_t>(ebp_unk, 0xfffffff0);
        field<uint32_t>(ebp_unk, 0xfffffff0) = (uint8_t)(t513 >> 8);
        field<uint32_t>(ebp_unk, 0xffffffdc) = _fp0;
        _fp2 = field<uint32_t>(ebp_unk, 0xfffffff0);
        t516 = field<uint32_t>(ebp_unk, 0xffffffdc);
        field<uint32_t>(ebp_unk, 0xfffffff0) = (uint8_t)t513;
        field<uint32_t>(ebp_unk, 0xffffffe0) = _fp2;
        _fp3 = field<uint32_t>(ebp_unk, 0xfffffff0);
        t518 = field<uint32_t>(ebp_unk, 0xffffffe0);
        field<uint32_t>(ebp_unk, 0xfffffff0) = t513 >> 0x18;
        gmem<uint32_t>(esp_unk - 0xFFFFFFF0) = t516;
        gmem<uint32_t>(esp_unk - 0x10 + 0x4) = t518;
        field<uint32_t>(ebp_unk, 0xffffffe4) = _fp3;
        _fp4 = field<uint32_t>(ebp_unk, 0xfffffff0);
        gmem<uint32_t>(esp_unk - 0x10 + 0x8) = field<uint32_t>(ebp_unk, 0xffffffe4);
        t520 = field<uint32_t>(self, 0x10);
        field<uint32_t>(ebp_unk, 0xffffffe8) = _fp1;
        gmem<uint32_t>(esp_unk - 0x10 + 0xC) = field<uint32_t>(ebp_unk, 0xffffffe8);
        sub_00849910(0x11E, gmem<uint32_t>(t520 * 4 + 0xA5C980), 0);
        _ct = gmem<uint32_t>(field<uint32_t>(self, 0x10) * 4 + 0xA5CA80);
        invoke(_ct);
        sub_008083E0(self + 0xA0, self + 0xA0);
        t525 = field<uint32_t>(self, 0x8);
        field<uint8_t>(ebp_unk, 0xffffffff) = 0;
        field<uint8_t>(ebp_unk, 0xfffffffe) = 0;
        if ((int32_t)t525 > 0x14) {
            if (_n % _d == 0) goto L_0080ECDE;
        }
        if ((uint8_t)ecx_unk == 0) {
            L_0080ECDE:;
            field<uint8_t>(ebp_unk, 0xffffffff) = 1;
        } else {
            if ((int32_t)field<uint32_t>(self, 0xc) > 0x14) {
                _n = (field<uint32_t>(self, 0xc) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(self, 0xc);
                if (_n % _d == 0) goto L_0080ED02;
            }
            if ((uint8_t)ebx_unk == 0) goto L_0080ED1A;
            L_0080ED02:;
            field<uint8_t>(ebp_unk, 0xfffffffe) = 1;
        }
        field<uint32_t>(self, 0x94) = _fp0;
        _fp1 = field<uint32_t>(self, 0x98);
        field<uint32_t>(self, 0x9c) = _fp1;
        L_0080ED1A:;
        if (field<uint8_t>(self, 0x90) == 0) {
            if (field<uint8_t>(ebp_unk, 0xffffffff) == 0) goto L_0080ED6E;
            if (gmem<uint32_t>(self + field<uint32_t>(self, 0x74) * 4 + 0xAC) == 1) {
                ++gmem<uint32_t>(self + field<uint32_t>(self, 0x74) * 4 + 0xB4);
                if (gmem<uint32_t>(self + field<uint32_t>(self, 0x74) * 4 + 0xB4) < gmem<uint32_t>(self + field<uint32_t>(self, 0x74) * 4 + 0xBC)) goto L_0080ED6E;
                gmem<uint32_t>(self + field<uint32_t>(self, 0x74) * 4 + 0xB4) = 0;
                goto L_0080ED6E;
            }
            --field<uint32_t>(self, 0x74);
            if ((int32_t)gmem<uint32_t>(self + field<uint32_t>(self, 0x74) * 4 + 0xAC) < 0) {
                field<uint32_t>(self, 0x74) = 1;
            }
            if (field<uint8_t>(ebp_unk, 0xfffffffe) == 0) goto L_0080EDB6;
            if (gmem<uint32_t>(self + field<uint32_t>(self, 0x74) * 4 + 0xAC) == 1) {
                --gmem<uint32_t>(self + field<uint32_t>(self, 0x74) * 4 + 0xB4);
                if ((int32_t)gmem<uint32_t>(self + field<uint32_t>(self, 0x74) * 4 + 0xB4) >= 0) goto L_0080EDB6;
                gmem<uint32_t>(self + field<uint32_t>(self, 0x74) * 4 + 0xB4) = gmem<uint32_t>(self + field<uint32_t>(self, 0x74) * 4 + 0xBC) - 1;
                goto L_0080EDB6;
            }
            t535 = field<uint32_t>(self, 0x74) + 1;
            ++field<uint32_t>(self, 0x74);
            if ((int32_t)t535 >= 2) {
                field<uint32_t>(self, 0x74) = 0;
            }
            if ((field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0x10) == 0) goto L_0080F04B;
            ++gmem<uint32_t>(self + field<uint32_t>(self, 0x74) * 4 + 0xAC);
            if ((int32_t)gmem<uint32_t>(self + field<uint32_t>(self, 0x74) * 4 + 0xAC) < 2) goto L_0080EE18;
            if (field<uint32_t>(self, 0x74) == 0) {
                r538 = sub_0080F280(guest_undefined(), field<uint32_t>(self, 0x10));
                field<uint32_t>(field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0x4), 0x48) = gmem<uint32_t>(r538);
                field<uint8_t>(self, 0x90) = 1;
                goto L_0080EE18;
            }
            gmem<uint32_t>(self + field<uint32_t>(self, 0x74) * 4 + 0xAC) = 0;
            L_0080EE18:;
            if (field<uint32_t>(self, 0x74) != 1) goto L_0080F04B;
            if (g_00EAD0C8 == 0) goto L_0080F04B;
            r542 = sub_00806BD0(self);
            field<uint32_t>(self, 0x10) = field<uint32_t>(self, 0xb4);
            return r542;
        }
        if ((int32_t)gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x78) >= (int32_t)gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x84)) {
            t546 = field<uint32_t>(self, 0x74);
            field<uint8_t>(self, 0x90) = 0;
            gmem<uint32_t>(self + t546 * 4 + 0xAC) = 0;
            gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x78) = 0;
            field<uint32_t>(self, 0x14) = (field<uint32_t>(self, 0x38) + field<uint32_t>(self, 0x34) * 4 << 4) - (field<uint32_t>(self, 0x38) + field<uint32_t>(self, 0x34) * 4);
            field<uint32_t>(self, 0x18) = (field<uint32_t>(self, 0x40) + field<uint32_t>(self, 0x3c) * 4 << 4) - (field<uint32_t>(self, 0x40) + field<uint32_t>(self, 0x3c) * 4);
            field<uint32_t>(self, 0x1c) = (field<uint32_t>(self, 0x48) + field<uint32_t>(self, 0x44) * 4 << 4) - (field<uint32_t>(self, 0x48) + field<uint32_t>(self, 0x44) * 4);
            field<uint32_t>(self, 0x20) = (field<uint32_t>(self, 0x50) + field<uint32_t>(self, 0x4c) * 4 << 4) - (field<uint32_t>(self, 0x50) + field<uint32_t>(self, 0x4c) * 4);
            field<uint32_t>(self, 0x24) = (field<uint32_t>(self, 0x58) + field<uint32_t>(self, 0x54) * 4 << 4) - (field<uint32_t>(self, 0x58) + field<uint32_t>(self, 0x54) * 4);
            field<uint32_t>(self, 0x28) = (field<uint32_t>(self, 0x60) + field<uint32_t>(self, 0x5c) * 4 << 4) - (field<uint32_t>(self, 0x60) + field<uint32_t>(self, 0x5c) * 4);
            field<uint32_t>(self, 0x2c) = (field<uint32_t>(self, 0x68) + field<uint32_t>(self, 0x64) * 4 << 4) - (field<uint32_t>(self, 0x68) + field<uint32_t>(self, 0x64) * 4);
            t569 = field<uint32_t>(self, 0x14);
            field<uint32_t>(ebp_unk, 0xfffffff0) = field<uint32_t>(self, 0x14);
            field<uint32_t>(ebp_unk, 0xffffffe8) = 0x5A0;
            field<uint32_t>(ebp_unk, 0xfffffff8) = 0;
            if ((int32_t)t569 > 0) goto L_0080EF13;
            L_0080EF13:;
            if (gmem<uint32_t>(eax_unk) <= 0x5A0) goto L_0080EF1A;
            L_0080EF1A:;
            field<uint32_t>(field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0x4), 0x50) = gmem<uint32_t>(eax_unk);
            t573 = field<uint32_t>(self, 0x18);
            field<uint32_t>(ebp_unk, 0xffffffe8) = field<uint32_t>(self, 0x18);
            field<uint32_t>(ebp_unk, 0xfffffff4) = 0x5A0;
            field<uint32_t>(ebp_unk, 0xfffffff0) = 0;
            if ((int32_t)t573 > 0) goto L_0080EF3B;
            L_0080EF3B:;
            if (gmem<uint32_t>(eax_unk) <= 0x5A0) goto L_0080EF42;
            L_0080EF42:;
            field<uint32_t>(field<uint32_t>(edx_unk, 0x4), 0x54) = gmem<uint32_t>(eax_unk);
            t576 = field<uint32_t>(self, 0x1c);
            field<uint32_t>(ebp_unk, 0xffffffe8) = field<uint32_t>(self, 0x1c);
            field<uint32_t>(ebp_unk, 0xfffffff4) = 0x5A0;
            field<uint32_t>(ebp_unk, 0xfffffff0) = 0;
            if ((int32_t)t576 > 0) goto L_0080EF60;
            L_0080EF60:;
            if (gmem<uint32_t>(eax_unk) <= 0x5A0) goto L_0080EF67;
            L_0080EF67:;
            field<uint32_t>(field<uint32_t>(edx_unk, 0x4), 0x58) = gmem<uint32_t>(eax_unk);
            t579 = field<uint32_t>(self, 0x20);
            field<uint32_t>(ebp_unk, 0xffffffe8) = field<uint32_t>(self, 0x20);
            field<uint32_t>(ebp_unk, 0xfffffff4) = 0x5A0;
            field<uint32_t>(ebp_unk, 0xfffffff0) = 0;
            if ((int32_t)t579 > 0) goto L_0080EF85;
            L_0080EF85:;
            if (gmem<uint32_t>(eax_unk) <= 0x5A0) goto L_0080EF8C;
            L_0080EF8C:;
            field<uint32_t>(field<uint32_t>(edx_unk, 0x4), 0x5c) = gmem<uint32_t>(eax_unk);
            t582 = field<uint32_t>(self, 0x24);
            field<uint32_t>(ebp_unk, 0xffffffe8) = field<uint32_t>(self, 0x24);
            field<uint32_t>(ebp_unk, 0xfffffff4) = 0x5A0;
            field<uint32_t>(ebp_unk, 0xfffffff0) = 0;
            if ((int32_t)t582 > 0) goto L_0080EFAA;
            L_0080EFAA:;
            if (gmem<uint32_t>(eax_unk) <= 0x5A0) goto L_0080EFB1;
            L_0080EFB1:;
            field<uint32_t>(field<uint32_t>(edx_unk, 0x4), 0x60) = gmem<uint32_t>(eax_unk);
            t585 = field<uint32_t>(self, 0x28);
            field<uint32_t>(ebp_unk, 0xffffffe8) = field<uint32_t>(self, 0x28);
            field<uint32_t>(ebp_unk, 0xfffffff4) = 0x5A0;
            field<uint32_t>(ebp_unk, 0xfffffff0) = 0;
            if ((int32_t)t585 > 0) goto L_0080EFCF;
            L_0080EFCF:;
            if (gmem<uint32_t>(eax_unk) <= 0x5A0) goto L_0080EFD6;
            L_0080EFD6:;
            field<uint32_t>(field<uint32_t>(edx_unk, 0x4), 0x64) = gmem<uint32_t>(eax_unk);
            t588 = field<uint32_t>(self, 0x2c);
            field<uint32_t>(ebp_unk, 0xffffffe8) = field<uint32_t>(self, 0x2c);
            field<uint32_t>(ebp_unk, 0xfffffff4) = 0x5A0;
            field<uint32_t>(ebp_unk, 0xfffffff0) = 0;
            if ((int32_t)t588 > 0) goto L_0080EFF4;
            L_0080EFF4:;
            if ((int32_t)gmem<uint32_t>(eax_unk) <= 0x5A0) goto L_0080EFFB;
            L_0080EFFB:;
            field<uint32_t>(field<uint32_t>(edx_unk, 0x4), 0x68) = gmem<uint32_t>(eax_unk);
            t591 = (field<uint32_t>(self, 0x70) + field<uint32_t>(self, 0x6c) * 4 << 4) - (field<uint32_t>(self, 0x70) + field<uint32_t>(self, 0x6c) * 4);
            field<uint32_t>(self, 0x30) = (field<uint32_t>(self, 0x70) + field<uint32_t>(self, 0x6c) * 4 << 4) - (field<uint32_t>(self, 0x70) + field<uint32_t>(self, 0x6c) * 4);
            field<uint32_t>(ebp_unk, 0xffffffe8) = t591;
            field<uint32_t>(ebp_unk, 0xfffffff4) = 0x5A0;
            field<uint32_t>(ebp_unk, 0xfffffff0) = 0;
            if ((int32_t)t591 > 0) goto L_0080F029;
            L_0080F029:;
            if (gmem<uint32_t>(eax_unk) <= 0x5A0) goto L_0080F030;
            L_0080F030:;
            field<uint32_t>(field<uint32_t>(edx_unk, 0x4), 0x4c) = gmem<uint32_t>(eax_unk);
            sub_00600F20(field<uint32_t>(g_00EC2A08, 0x190) + 0x30);
        }
        field<uint32_t>(self, 0x10) = field<uint32_t>(self, 0xb4);
    }
    return 0;
    L_0080E763:;
    L_0080E7C9:;
    L_0080ED6E:;
    L_0080EDB6:;
    L_0080F04B:;
    L_0080F054:;
}
// 0x0080F060 - clTestModeMenuClosingTime__vslot3_00A0FECC
// @lift 0080F060
// @this ecx
// @branches 18
// @indirect 0
// @calls 00600F20
uint32_t clTestModeMenuClosingTime__vslot3_00A0FECC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t t134;
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t t151;
    uint32_t t154;
    uint32_t t157;
    uint32_t t160;
    uint32_t t163;
    uint32_t t166;
    uint32_t t169;
    uint32_t t172;
    uint32_t ecx_unk = guest_undefined();
    uint32_t v_m8;
    uint32_t v_m10;
    uint32_t v_mC;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    t134 = field<uint32_t>(self, 0x10);
    v_m8 = field<uint32_t>(self, 0x10);
    v_m10 = 2;
    v_mC = 0;
    if ((int32_t)t134 > 0) goto L_0080F090;
    L_0080F090:;
    if ((int32_t)gmem<uint32_t>(edx_unk) <= 2) goto L_0080F098;
    L_0080F098:;
    field<uint32_t>(field<uint32_t>(eax_unk, 0x34), 0x48) = gmem<uint32_t>(edx_unk);
    field<uint32_t>(self, 0x14) = (field<uint32_t>(self, 0x38) + field<uint32_t>(self, 0x34) * 4 << 4) - (field<uint32_t>(self, 0x38) + field<uint32_t>(self, 0x34) * 4);
    field<uint32_t>(self, 0x18) = (field<uint32_t>(self, 0x40) + field<uint32_t>(self, 0x3c) * 4 << 4) - (field<uint32_t>(self, 0x40) + field<uint32_t>(self, 0x3c) * 4);
    field<uint32_t>(self, 0x1c) = (field<uint32_t>(self, 0x48) + field<uint32_t>(self, 0x44) * 4 << 4) - (field<uint32_t>(self, 0x48) + field<uint32_t>(self, 0x44) * 4);
    field<uint32_t>(self, 0x20) = (field<uint32_t>(self, 0x50) + field<uint32_t>(self, 0x4c) * 4 << 4) - (field<uint32_t>(self, 0x50) + field<uint32_t>(self, 0x4c) * 4);
    field<uint32_t>(self, 0x24) = (field<uint32_t>(self, 0x58) + field<uint32_t>(self, 0x54) * 4 << 4) - (field<uint32_t>(self, 0x58) + field<uint32_t>(self, 0x54) * 4);
    field<uint32_t>(self, 0x28) = (field<uint32_t>(self, 0x60) + field<uint32_t>(self, 0x5c) * 4 << 4) - (field<uint32_t>(self, 0x60) + field<uint32_t>(self, 0x5c) * 4);
    field<uint32_t>(self, 0x2c) = (field<uint32_t>(self, 0x68) + field<uint32_t>(self, 0x64) * 4 << 4) - (field<uint32_t>(self, 0x68) + field<uint32_t>(self, 0x64) * 4);
    t151 = field<uint32_t>(self, 0x14);
    v_m10 = field<uint32_t>(self, 0x14);
    v_m8 = 0x5A0;
    v_mC = 0;
    if ((int32_t)t151 > 0) goto L_0080F140;
    L_0080F140:;
    if (gmem<uint32_t>(edx_unk) <= 0x5A0) goto L_0080F147;
    L_0080F147:;
    field<uint32_t>(field<uint32_t>(eax_unk, 0x34), 0x50) = gmem<uint32_t>(edx_unk);
    t154 = field<uint32_t>(self, 0x18);
    v_m10 = field<uint32_t>(self, 0x18);
    v_m8 = 0x5A0;
    v_mC = 0;
    if ((int32_t)t154 > 0) goto L_0080F165;
    L_0080F165:;
    if (gmem<uint32_t>(edx_unk) <= 0x5A0) goto L_0080F16C;
    L_0080F16C:;
    field<uint32_t>(field<uint32_t>(eax_unk, 0x34), 0x54) = gmem<uint32_t>(edx_unk);
    t157 = field<uint32_t>(self, 0x1c);
    v_m10 = field<uint32_t>(self, 0x1c);
    v_m8 = 0x5A0;
    v_mC = 0;
    if ((int32_t)t157 > 0) goto L_0080F18A;
    L_0080F18A:;
    if (gmem<uint32_t>(edx_unk) <= 0x5A0) goto L_0080F191;
    L_0080F191:;
    field<uint32_t>(field<uint32_t>(eax_unk, 0x34), 0x58) = gmem<uint32_t>(edx_unk);
    t160 = field<uint32_t>(self, 0x20);
    v_m10 = field<uint32_t>(self, 0x20);
    v_m8 = 0x5A0;
    v_mC = 0;
    if ((int32_t)t160 > 0) goto L_0080F1AF;
    L_0080F1AF:;
    if (gmem<uint32_t>(edx_unk) <= 0x5A0) goto L_0080F1B6;
    L_0080F1B6:;
    field<uint32_t>(field<uint32_t>(eax_unk, 0x34), 0x5c) = gmem<uint32_t>(edx_unk);
    t163 = field<uint32_t>(self, 0x24);
    v_m10 = field<uint32_t>(self, 0x24);
    v_m8 = 0x5A0;
    v_mC = 0;
    if ((int32_t)t163 > 0) goto L_0080F1D4;
    L_0080F1D4:;
    if (gmem<uint32_t>(edx_unk) <= 0x5A0) goto L_0080F1DB;
    L_0080F1DB:;
    field<uint32_t>(field<uint32_t>(eax_unk, 0x34), 0x60) = gmem<uint32_t>(edx_unk);
    t166 = field<uint32_t>(self, 0x28);
    v_m10 = field<uint32_t>(self, 0x28);
    v_m8 = 0x5A0;
    v_mC = 0;
    if ((int32_t)t166 > 0) goto L_0080F1F9;
    L_0080F1F9:;
    if (gmem<uint32_t>(edx_unk) <= 0x5A0) goto L_0080F200;
    L_0080F200:;
    field<uint32_t>(field<uint32_t>(eax_unk, 0x34), 0x64) = gmem<uint32_t>(edx_unk);
    t169 = field<uint32_t>(self, 0x2c);
    v_m10 = field<uint32_t>(self, 0x2c);
    v_m8 = 0x5A0;
    v_mC = 0;
    if ((int32_t)t169 > 0) goto L_0080F21E;
    L_0080F21E:;
    if ((int32_t)gmem<uint32_t>(edx_unk) <= 0x5A0) goto L_0080F225;
    L_0080F225:;
    field<uint32_t>(field<uint32_t>(eax_unk, 0x34), 0x68) = gmem<uint32_t>(edx_unk);
    t172 = (field<uint32_t>(self, 0x70) + field<uint32_t>(self, 0x6c) * 4 << 4) - (field<uint32_t>(self, 0x70) + field<uint32_t>(self, 0x6c) * 4);
    field<uint32_t>(self, 0x30) = (field<uint32_t>(self, 0x70) + field<uint32_t>(self, 0x6c) * 4 << 4) - (field<uint32_t>(self, 0x70) + field<uint32_t>(self, 0x6c) * 4);
    v_m10 = t172;
    v_m8 = 0x5A0;
    v_mC = 0;
    if (t172 > 0) goto L_0080F253;
    L_0080F253:;
    if ((int32_t)gmem<uint32_t>(ecx_unk) <= 0x5A0) goto L_0080F25D;
    L_0080F25D:;
    field<uint32_t>(field<uint32_t>(eax_unk, 0x34), 0x4c) = gmem<uint32_t>(ecx_unk);
    return sub_00600F20(field<uint32_t>(g_00EC2A08, 0x190) + 0x30);
}
// 0x0080F280 - clTestModeMenuClosingTime__helper_0080F280
// @lift 0080F280
// @this ecx
// @branches 2
// @indirect 0
uint32_t sub_0080F280(uint32_t in_eax, uint32_t self)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t v_m8;
    uint32_t v_m10;
    uint32_t v_mC;
    v_m8 = self;
    v_m10 = 2;
    v_mC = 0;
    if ((int32_t)self > 0) goto L_0080F2A1;
    L_0080F2A1:;
    if ((int32_t)gmem<uint32_t>(ecx_unk) <= 2) goto L_0080F2A9;
    L_0080F2A9:;
    in_eax = gmem<uint32_t>(ecx_unk);
    return in_eax;
}
// 0x0082D880 - clTestModeMenuClosingTime__vtable_init_0082D880
// @lift 0082D880
// @branches 2
// @indirect 0
// @calls 00830CA0, 008071F0, 00808390, 00806B50
uint32_t sub_0082D880(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r13;
    uint32_t esi_unk = guest_undefined();
    double _fp0 = guest_undefined();
    double _fp1 = guest_undefined();
    r13 = sub_00830CA0(0xC4, in_esi);
    if (r13 != 0) {
        sub_008071F0(guest_undefined(), in_edi);
        esi_unk = 0xA0FECC;
        field<uint32_t>(esi_unk, 0x94) = _fp0;
        field<uint32_t>(esi_unk, 0x98) = _fp1;
        field<uint32_t>(esi_unk, 0x9c) = _fp1;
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
