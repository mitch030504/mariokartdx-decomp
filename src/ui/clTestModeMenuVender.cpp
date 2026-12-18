// ---------------------------------------------------------------------------
// clTestModeMenuVender.cpp - reconstructed runtime sources, group "clTestModeMenuVender" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTestModeMenuVender.h"
namespace mkdx {
    namespace ui {
// 0x00830330 - clTestModeMenuVender__dtor_delete_00A0EEF0
// @lift 00830330
// @this ecx
// @branches 0
// @indirect 0
// @calls 00807100, 00807290
uint32_t clTestModeMenuVender__dtor_delete_00A0EEF0(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _p;
    sub_00807100(field<uint32_t>(self, 0x4), field<uint32_t>(self, 0x4), in_edi, in_esi);
    _p = 0x4EC4EC4F * field<uint32_t>(g_00EC29C0, 0x4);
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x4) = (int32_t)(((int32_t)(_p >> 0x20) >> 3 >> 0x1F) + ((int32_t)(_p >> 0x20) >> 3) - (((int32_t)(_p >> 0x20) >> 3 >> 0x1F) + ((int32_t)(_p >> 0x20) >> 3) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1;
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x8) = 2;
    sub_00807290(0x12A);
    field<uint32_t>(self, 0x20) = 0;
    field<uint32_t>(self, 0x24) = 0;
    field<uint32_t>(self, 0x28) = 2;
    field<uint32_t>(self, 0x18) = 0;
    field<uint32_t>(self, 0x14) = 0;
    field<uint8_t>(self, 0x1c) = 0;
    field<uint32_t>(self, 0x10) = 1;
    field<uint32_t>(self, 0x2c) = 1;
    field<uint32_t>(g_00EC3734, 0x4) = 6;
    field<uint8_t>(g_00EC3734, 0x108) = 0;
    field<uint8_t>(g_00EC3734, 0x110) = 0;
    field<uint16_t>(g_00EC3734, 0x115) = 0;
    field<uint32_t>(g_00EC3734, 0x117) = 0;
    field<uint16_t>(g_00EC3734, 0x11b) = 0;
    field<uint32_t>(g_00EC3734, 0x120) = 0;
    return g_00EC3734;
}
// 0x008303D0 - clTestModeMenuVender__vslot2_00A0EEF0
// @lift 008303D0
// @this ecx
// @branches 52
// @indirect 0
// @calls 00808340, 004B9240, 00421770, 00849890, 004B9110, 00601AD0, 00807380, 00806BD0, 008073B0, 00604C50
uint32_t clTestModeMenuVender__vslot2_00A0EEF0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t t234;
    uint32_t edi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t __pf__ = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t237;
    uint32_t esi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t239;
    uint32_t t246;
    uint32_t t249;
    uint32_t t252;
    uint32_t _n = guest_undefined();
    uint32_t _d = guest_undefined();
    uint32_t _jt;
    uint32_t ecx_clobber = guest_undefined();
    uint32_t t265;
    uint32_t ecx_unk = guest_undefined();
    uint32_t r271;
    uint32_t t273;
    uint32_t t277;
    uint32_t t283;
    uint32_t t285;
    uint32_t t287;
    uint32_t t290;
    uint32_t r295;
    uint32_t __sf__ = guest_undefined();
    uint32_t r301;
    uint32_t t304;
    uint32_t v_m14;
    uint32_t v_m10;
    uint32_t v_m18;
    uint32_t v_m8;
    uint32_t v_m30;
    uint32_t v_mC;
    uint32_t v_m20;
    uint32_t v_m1C;
    uint32_t _p;
    double _fp0 = guest_undefined();
    double _fp1;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    v_m14 = g_00EC2A08;
    v_m10 = g_00EAD0C8;
    if (g_00EAD0C8 == 0) goto L_00830C7F;
    t234 = field<uint32_t>(g_00EAD0C8, 0x70);
    v_m18 = field<uint32_t>(g_00EAD0C8, 0x74);
    if (t234 == 0) goto L_00830C7F;
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_00830C7F;
    if (field<uint32_t>(edi_unk, 0x94) == 0) goto L_00830C7F;
    if (eax_unk == 0) goto L_00830C7F;
    if (field<uint8_t>(field<uint32_t>(eax_unk, 0xa0), 0x40) == 0) goto L_00830C7F;
    if (field<uint32_t>(eax_unk, 0x94) == 0) goto L_00830C7F;
    v_m8 = g_00EAF4A4;
    v_m30 = _fp0;
    v_mC = g_00EC3734;
    v_m20 = edx_unk | 0xFFFFFFFF;
    v_m1C = edx_unk | 0xFFFFFFFF;
    sub_00808340(self + 0x30, self + 0x30);
    if (!__pf__) goto L_00830485;
    L_00830485:;
    gmem<uint32_t>(frame + field<uint32_t>(self, 0x10) * 4 + 0xFFFFFFE4) = eax_unk;
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
        t237 = field<uint32_t>(edi_unk, 0x94);
        field<uint32_t>(edi_unk, 0x4) = 0x133;
        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t237) + 0x3028), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t237) + 0x3028) + (gmem<uint32_t>(gmem<uint32_t>(t237) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t237) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t237) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t237), 0x130, 0x9C, gmem<uint32_t>(gmem<uint32_t>(t237) + 0x3010), gmem<uint32_t>(gmem<uint32_t>(t237) + 0x3008), esi_unk, 0, 0);
    }
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
        t239 = field<uint32_t>(edi_unk, 0x94);
        field<uint32_t>(edi_unk, 0x4) = 0x134;
        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t239) + 0x3050), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t239) + 0x3050) + (gmem<uint32_t>(gmem<uint32_t>(t239) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t239) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t239) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t239), 0x160, 0x1BA, gmem<uint32_t>(gmem<uint32_t>(t239) + 0x3038), gmem<uint32_t>(gmem<uint32_t>(t239) + 0x3030), field<uint32_t>(ebp_unk, 0xffffffe8), 0, 0);
    }
    sub_00421770(esi_unk);
    sub_00849890(0x130, 0x9C, 0xA0F24C);
    sub_00421770(field<uint32_t>(ebp_unk, 0xffffffe8));
    sub_00849890(0x160, 0x1BA, 0xA0EC30);
    if (g_00EAEC58 == 0) goto L_0083070C;
    if (g_00EAEC58 == 3) {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t246 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t246) + 0x530), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t246) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t246) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t246) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t246) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t246), 0x163, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t246) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t246) + 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_008307C4;
        field<uint32_t>(edi_unk, 0x4) = 0x21;
        L_00830643:;
    } else {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t249 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t249) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t249) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t249) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t249) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t249), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t249) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t249) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t249) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t249) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t249), 0x145, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t249) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t249) + 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_008307C4;
        field<uint32_t>(edi_unk, 0x4) = 0x21;
        goto L_00830643;
        L_0083070C:;
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
            t252 = field<uint32_t>(edi_unk, 0x94);
            field<uint32_t>(edi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t252) + 0x530), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t252) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t252) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t252) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t252) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t252), 0x190, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t252) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t252) + 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_008307C4;
        field<uint32_t>(edi_unk, 0x4) = 0x21;
    }
    sub_004B9240(edi_unk);
    L_008307C4:;
    _p = 0x2AAAAAAB * field<uint32_t>(self, 0x18);
    if (_n % _d < 7) goto L_008307E8;
    L_008307E8:;
    ++field<uint32_t>(self, 0x18);
    if (field<uint32_t>(self, 0x14) > 4) goto L_00830AA6;
    _jt = gmem<uint32_t>(field<uint32_t>(self, 0x14) * 4 + 0x830C88);
    if (_jt != 0x830802) {
        if (_jt == 0x83086A) goto L_0083086A;
        if (_jt == 0x830952) goto L_00830952;
        if (_jt == 0x8309FC) goto L_008309FC;
        if (_jt == 0x830A8E) goto L_00830A8E;
    return invoke(_jt);
    }
    sub_004B9110(0x12B, 0x130, 0x104);
    sub_00421770(ecx_clobber | 0xFFFFFFFF);
    sub_00849890(0x130, 0x104, 0xA10118);
    sub_00421770(ecx_clobber | 0xFFFFFFFF);
    sub_00849890(0x130, 0x11E, 0xA0F288);
    field<uint8_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0x210) = 1;
    goto L_00830AA6;
    L_0083086A:;
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
        t265 = field<uint32_t>(edi_unk, 0x94);
        field<uint32_t>(edi_unk, 0x4) = 0x12F;
        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t265) + 0x2F88), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t265) + 0x2F88) + (gmem<uint32_t>(gmem<uint32_t>(t265) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t265) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t265) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t265), 0x130, 0x104, gmem<uint32_t>(gmem<uint32_t>(t265) + 0x2F70), gmem<uint32_t>(gmem<uint32_t>(t265) + 0x2F68), esi_unk, 0, 0);
    }
    sub_00421770(ecx_unk | 0xFFFFFFFF);
    sub_00849890(0x130, 0x104, 0xA10140);
    sub_00421770(ecx_clobber | 0xFFFFFFFF);
    sub_00849890(0x130, 0x11E, 0xA0F364);
    if (field<uint8_t>(field<uint32_t>(ebp_unk, 0xfffffff8), 0x117) == 0) goto L_00830932;
    r271 = sub_00601AD0(3);
    if ((uint8_t)r271 != 0) {
        field<uint32_t>(self, 0x14) = 2;
        field<uint32_t>(self, 0x18) = 0;
    }
    if (field<uint32_t>(self, 0x18) <= 0x4B0) goto L_00830AA6;
    field<uint32_t>(self, 0x18) = 0;
    field<uint32_t>(self, 0x14) = 4;
    goto L_00830AA6;
    L_00830952:;
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
        t273 = field<uint32_t>(edi_unk, 0x94);
        field<uint32_t>(edi_unk, 0x4) = 0x12F;
        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t273) + 0x2F88), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t273) + 0x2F88) + (gmem<uint32_t>(gmem<uint32_t>(t273) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t273) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t273) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t273), 0x130, 0x104, gmem<uint32_t>(gmem<uint32_t>(t273) + 0x2F70), gmem<uint32_t>(gmem<uint32_t>(t273) + 0x2F68), esi_unk, 0, 0);
    }
    if (field<uint8_t>(field<uint32_t>(ebp_unk, 0xfffffff8), 0x11a) == 0) goto L_008309DC;
    if (field<uint8_t>(field<uint32_t>(ebp_unk, 0xfffffff8), 0x116) == 0x31) {
        field<uint32_t>(self, 0x14) = 3;
        field<uint32_t>(self, 0x18) = 0;
        goto L_008309DC;
    }
    sub_00601AD0(3);
    L_008309DC:;
    if (field<uint32_t>(self, 0x18) <= 0x4B0) goto L_00830AA6;
    field<uint32_t>(self, 0x18) = 0;
    field<uint32_t>(self, 0x14) = 4;
    goto L_00830AA6;
    L_008309FC:;
    field<uint32_t>(self, 0x20) = 0;
    if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) != 0) {
        t277 = field<uint32_t>(edi_unk, 0x94);
        field<uint32_t>(edi_unk, 0x4) = 0x131;
        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t277) + 0x2FD8), edi_unk, gmem<uint32_t>(gmem<uint32_t>(t277) + 0x2FD8) + (gmem<uint32_t>(gmem<uint32_t>(t277) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t277) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t277) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t277), 0x130, 0x104, gmem<uint32_t>(gmem<uint32_t>(t277) + 0x2FC0), gmem<uint32_t>(gmem<uint32_t>(t277) + 0x2FB8), esi_unk, 0, 0);
    }
    sub_00421770(ecx_unk | 0xFFFFFFFF);
    sub_00849890(0x130, 0x104, 0xA0FC74);
    field<uint8_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0x210) = 1;
    goto L_00830AA6;
    L_00830A8E:;
    t283 = field<uint32_t>(ebp_unk, 0xfffffff0);
    field<uint8_t>(self, 0x1c) = 1;
    field<uint32_t>(self, 0x18) = 0;
    field<uint32_t>(self, 0x14) = 0;
    field<uint32_t>(self, 0x20) = 0;
    field<uint8_t>(t283, 0x195) = 0;
    L_00830AA6:;
    if (field<uint8_t>(self, 0x1c) == 1) {
        if (field<uint8_t>(field<uint32_t>(field<uint32_t>(ebp_unk, 0xffffffec), 0xa0), 0x40) != 0) {
            t285 = field<uint32_t>(field<uint32_t>(ebp_unk, 0xffffffec), 0x94);
            t287 = field<uint32_t>(ebp_unk, 0xffffffec);
            field<uint32_t>(field<uint32_t>(ebp_unk, 0xffffffec), 0x4) = 0x142;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t285) + 0x3280) + (gmem<uint32_t>(gmem<uint32_t>(t285) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t285) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t285) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t285), t287, gmem<uint32_t>(gmem<uint32_t>(t285) + 0x3280) + (gmem<uint32_t>(gmem<uint32_t>(t285) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t285) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t285) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t285), 0x130, 0x152, 0, gmem<uint32_t>(gmem<uint32_t>(t285) + 0x3260), 0xFFFF0000, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(esi_unk, 0xa0), 0x40) != 0) {
            t290 = field<uint32_t>(esi_unk, 0x94);
            field<uint32_t>(esi_unk, 0x4) = 0x9E;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t290) + 0x18E0) + (gmem<uint32_t>(gmem<uint32_t>(t290) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t290) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t290) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t290), esi_unk, gmem<uint32_t>(gmem<uint32_t>(t290) + 0x18E0) + (gmem<uint32_t>(gmem<uint32_t>(t290) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t290) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t290) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t290), 0x1E0, 0x152, 0, gmem<uint32_t>(gmem<uint32_t>(t290) + 0x18C0), 0xFFFF0000, 0, 0);
        }
        sub_00421770(ecx_unk | 0xFFFFFFFF);
        sub_00849890(0x130, 0x104, 0xA0FCDC);
    }
    if (field<uint32_t>(self, 0x14) != 0) {
        if (field<uint32_t>(self, 0x14) != 3) goto L_00830C7F;
    }
    r295 = sub_00807380();
    if ((uint8_t)r295 == 0) goto L_00830C12;
    field<uint32_t>(self, 0x30) = _fp0;
    _fp1 = field<uint32_t>(self, 0x34);
    field<uint32_t>(self, 0x38) = _fp1;
    --field<uint32_t>(self, 0x10);
    if (__sf__) {
        field<uint32_t>(self, 0x10) = 1;
    }
    L_00830BBB:;
    if ((field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0x10) == 0) goto L_00830C7F;
    ++gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x20);
    if (gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x20) >= gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x28)) {
        gmem<uint32_t>(self + field<uint32_t>(self, 0x10) * 4 + 0x20) = 0;
    }
    if ((field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0x10) == 0) goto L_00830C38;
    if ((field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0x10) != 0) goto L_00830C7F;
    if (g_00EAD0C8 == 0) goto L_00830C7F;
    return sub_00806BD0(self);
    L_00830C12:;
    r301 = sub_008073B0();
    if ((uint8_t)r301 == 0) goto L_00830BB9;
    field<uint32_t>(self, 0x30) = _fp0;
    _fp1 = field<uint32_t>(self, 0x34);
    field<uint32_t>(self, 0x38) = _fp1;
    ++field<uint32_t>(self, 0x10);
    if ((int32_t)field<uint32_t>(self, 0x10) < 2) goto L_00830BB9;
    field<uint32_t>(self, 0x10) = 0;
    goto L_00830BBB;
    L_00830C38:;
    if (field<uint32_t>(self, 0x20) == 1) {
        if (field<uint32_t>(self, 0x14) != 0) {
            if (field<uint32_t>(self, 0x14) != 3) goto L_00830C7F;
        }
        sub_00604C50();
        sub_00601AD0(0);
        t304 = field<uint32_t>(ebp_unk, 0xfffffff4);
        field<uint32_t>(self, 0x14) = 1;
        field<uint32_t>(self, 0x18) = 0;
        field<uint8_t>(t304, 0x210) = 0;
        return t304;
    }
    if (field<uint32_t>(self, 0x20) == 0) {
        field<uint32_t>(self, 0x14) = 0;
    }
    return 0;
    L_00830932:;
    L_00830BB9:;
    L_00830C7F:;
}
    }
}
