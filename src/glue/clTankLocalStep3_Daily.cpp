// ---------------------------------------------------------------------------
// clTankLocalStep3_Daily.cpp - reconstructed glue sources, group "clTankLocalStep3_Daily" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clTankLocalStep3_Daily.h"
#include "mkdx/glue/clTankLocalStep.h"
namespace mkdx {
    namespace glue {
// 0x006392C0 - clTankLocalStep3_Daily__vslot2_009BDB84
// symbol-map: class clTankLocalStep3_Daily, confirmed, thiscall, 4 args
// vtable slot 2 of clTankLocalStep3_Daily (RTTI vftable 0x9bdb84)
// @lift 006392C0
// @this ecx
// @branches 28
// @indirect 5
// @calls 00832FB0, 008F1BFA, 0065E8F0, 00690760, 006696F0, 0076A420, 0063B1A0
uint32_t clTankLocalStep3_Daily__vslot2_009BDB84(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t fpu_top = guest_undefined();
    uint32_t esp_after_call51 = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t t147;
    uint32_t t149;
    uint32_t ecx_unk = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t __pf__ = guest_undefined();
    uint32_t esp_after_call54 = guest_undefined();
    uint32_t t154;
    uint32_t fpu_sw;
    uint32_t t157;
    uint32_t t160;
    uint32_t t162;
    uint32_t t163;
    uint32_t r166;
    uint32_t esp_after_call60 = guest_undefined();
    uint32_t r175;
    uint32_t esi_unk = guest_undefined();
    uint32_t t182;
    uint32_t r184;
    uint32_t c = guest_undefined();
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp5;
    double _fp4;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    _ft0 = fpu_top;
    _fp0 = field<uint32_t>(field<uint32_t>(self, 0x18), 0x28);
    _fp0 = _fp0 - field<uint32_t>(field<uint32_t>(self, 0x18), 0x8);
    gmem<uint32_t>(esp_after_call51 + -12 + 0x18) = f2u(_fp0);
    _fp1 = 0.0;
    if (field<uint32_t>(self, 0x10) == 0) {
        if (field<uint32_t>(self, 0x10) != 0) {
            if (eax_unk != 1) goto L_006396EB;
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            t147 = field<uint32_t>(self, 0x1c);
            field<uint32_t>(field<uint32_t>(self, 0x1c), 0x550) = f2u(_fp0);
            field<uint32_t>(t147, 0x558) = 0;
            field<uint32_t>(t147, 0x54c) = f2u(_fp0);
            field<uint32_t>(t147, 0x548) = f2u(_fp0);
            field<uint32_t>(t147, 0x544) = f2u(_fp0);
            field<uint32_t>(t147, 0x53c) = f2u(_fp0);
            field<uint32_t>(t147, 0x538) = f2u(_fp0);
            field<uint32_t>(t147, 0x534) = f2u(_fp0);
            field<uint32_t>(t147, 0x530) = f2u(_fp0);
            field<uint32_t>(t147, 0x528) = f2u(_fp0);
            field<uint32_t>(t147, 0x524) = f2u(_fp0);
            field<uint32_t>(t147, 0x520) = f2u(_fp0);
            field<uint32_t>(t147, 0x51c) = f2u(_fp0);
            _fp1 = 1.0;
            field<uint32_t>(t147, 0x554) = f2u(_fp1);
            field<uint32_t>(t147, 0x540) = f2u(_fp1);
            field<uint32_t>(t147, 0x52c) = f2u(_fp1);
            field<uint32_t>(t147, 0x518) = f2u(_fp1);
            field<uint32_t>(field<uint32_t>(self, 0x1c), 0x844) &= 0xFFFFFFFD;
            t149 = field<uint32_t>(self, 0x1c);
            field<uint32_t>(field<uint32_t>(self, 0x1c), 0x594) = f2u(_fp0);
            field<uint32_t>(t149, 0x590) = f2u(_fp0);
            field<uint32_t>(t149, 0x58c) = f2u(_fp0);
            field<uint32_t>(t149, 0x588) = f2u(_fp0);
            field<uint32_t>(t149, 0x580) = f2u(_fp0);
            field<uint32_t>(t149, 0x57c) = f2u(_fp0);
            field<uint32_t>(t149, 0x578) = f2u(_fp0);
            field<uint32_t>(t149, 0x574) = f2u(_fp0);
            field<uint32_t>(t149, 0x56c) = f2u(_fp0);
            field<uint32_t>(t149, 0x568) = f2u(_fp0);
            field<uint32_t>(t149, 0x564) = f2u(_fp0);
            field<uint32_t>(t149, 0x560) = f2u(_fp0);
            field<uint32_t>(t149, 0x598) = f2u(_fp1);
            field<uint32_t>(t149, 0x584) = f2u(_fp1);
            field<uint32_t>(t149, 0x570) = f2u(_fp1);
            field<uint32_t>(t149, 0x55c) = f2u(_fp1);
            ++field<uint32_t>(self, 0x10);
            goto L_006396EB;
        }
        _fp0 = field<uint32_t>(ecx_unk, 0x8);
        _fp0 = _fp0 - field<uint32_t>(self, 0x14);
        field<uint32_t>(esp_unk, 0x14) = f2u(_fp0);
        if ((field<uint32_t>(field<uint32_t>(self, 0x1c), 0x810) & 0x200) != 0) {
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = field<uint32_t>(eax_unk, 0x548);
            fpu_sw = fcompare(_fp1, g_00A176A0);
            if (__pf__) {
                sub_00832FB0();
            } else {
                sub_00832FB0();
            }
            _ft0 = _ft0 + 1 & 7;
            _fp0 = field<uint32_t>(esp_unk, 0x14);
            field<uint32_t>(esp_unk, 0x10) = eax_unk;
            _fp0 = _fp0 * g_00A17730;
            _fp0 = _fp0 / g_00A17910;
            field<uint32_t>(esp_unk, 0x1c) = f2u(_fp0);
            _fp1 = field<uint32_t>(esp_unk, 0x1c);
            sub_008F1BFA();
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            gmem<uint32_t>(esp_after_call54 + 0x1C) = f2u(_fp0);
            _fp1 = gmem<uint32_t>(esp_after_call54 + 0x1C);
            _fp1 = _fp1 * g_00A17CD8;
            _fp2 = gmem<uint32_t>(esp_after_call54 + 0x10);
            _fp2 = _fp2 * _fp1;
            t154 = field<uint32_t>(self, 0x1c);
            gmem<uint32_t>(esp_after_call54 + 0x1C) = f2u(_fp2);
            _fp3 = gmem<uint32_t>(esp_after_call54 + 0x1C);
            field<uint32_t>(t154, 0x548) = f2u(_fp3);
            _fp4 = field<uint32_t>(field<uint32_t>(self, 0x1c), 0x54c);
            _fp5 = 0.0;
            fpu_sw = fcompare(_fp5, _fp4);
            _fp4 = _fp5;
            if (((uint8_t)((t154 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                sub_00832FB0(field<uint32_t>(self, 0x1c));
            } else {
                sub_00832FB0(field<uint32_t>(self, 0x1c));
            }
            _ft0 = _ft0 + 7 & 7;
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            _fp4 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            t157 = field<uint32_t>(self, 0x1c);
            field<uint32_t>(esp_unk, 0x10) = eax_unk;
            _fp0 = field<uint32_t>(esp_unk, 0x10);
            _fp0 = _fp0 * _fp1;
            field<uint32_t>(esp_unk, 0x1c) = f2u(_fp0);
            _fp2 = field<uint32_t>(esp_unk, 0x1c);
            field<uint32_t>(t157, 0x54c) = f2u(_fp2);
            _fp3 = field<uint32_t>(field<uint32_t>(self, 0x1c), 0x550);
            fpu_sw = fcompare(_fp3, _fp4);
            if (__pf__) {
                sub_00832FB0();
            } else {
                sub_00832FB0();
            }
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            t160 = field<uint32_t>(self, 0x1c);
            field<uint32_t>(esp_unk, 0x10) = eax_unk;
            _fp0 = _fp0 * field<uint32_t>(esp_unk, 0x10);
            field<uint32_t>(esp_unk, 0x1c) = f2u(_fp0);
            _fp1 = field<uint32_t>(esp_unk, 0x1c);
            field<uint32_t>(t160, 0x550) = f2u(_fp1);
            _fp2 = 0.0;
        }
        _fp0 = g_00990F70;
        fpu_sw = fcompare(_fp0, field<uint32_t>(esp_unk, 0x14));
        if (parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) goto L_006396EB;
        ++field<uint32_t>(self, 0x10);
    } else {
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(field<uint32_t>(self, 0x1c), 0x844) |= 2;
        t162 = field<uint32_t>(self, 0x1c);
        field<uint32_t>(field<uint32_t>(self, 0x1c), 0x594) = f2u(_fp0);
        field<uint32_t>(t162, 0x590) = f2u(_fp0);
        field<uint32_t>(t162, 0x58c) = f2u(_fp0);
        field<uint32_t>(t162, 0x588) = f2u(_fp0);
        field<uint32_t>(t162, 0x580) = f2u(_fp0);
        field<uint32_t>(t162, 0x57c) = f2u(_fp0);
        field<uint32_t>(t162, 0x578) = f2u(_fp0);
        field<uint32_t>(t162, 0x574) = f2u(_fp0);
        field<uint32_t>(t162, 0x56c) = f2u(_fp0);
        field<uint32_t>(t162, 0x568) = f2u(_fp0);
        field<uint32_t>(t162, 0x564) = f2u(_fp0);
        field<uint32_t>(t162, 0x560) = f2u(_fp0);
        _fp1 = 1.0;
        field<uint32_t>(t162, 0x598) = f2u(_fp1);
        field<uint32_t>(t162, 0x584) = f2u(_fp1);
        field<uint32_t>(t162, 0x570) = f2u(_fp1);
        field<uint32_t>(t162, 0x55c) = f2u(_fp1);
        t163 = field<uint32_t>(self, 0x1c);
        field<uint32_t>(field<uint32_t>(self, 0x1c), 0x550) = f2u(_fp0);
        field<uint32_t>(t163, 0x558) = 0;
        field<uint32_t>(t163, 0x54c) = f2u(_fp0);
        field<uint32_t>(t163, 0x548) = f2u(_fp0);
        field<uint32_t>(t163, 0x544) = f2u(_fp0);
        field<uint32_t>(t163, 0x53c) = f2u(_fp0);
        field<uint32_t>(t163, 0x538) = f2u(_fp0);
        field<uint32_t>(t163, 0x534) = f2u(_fp0);
        field<uint32_t>(t163, 0x530) = f2u(_fp0);
        field<uint32_t>(t163, 0x528) = f2u(_fp0);
        field<uint32_t>(t163, 0x524) = f2u(_fp0);
        field<uint32_t>(t163, 0x520) = f2u(_fp0);
        field<uint32_t>(t163, 0x51c) = f2u(_fp0);
        field<uint32_t>(t163, 0x554) = f2u(_fp1);
        field<uint32_t>(t163, 0x540) = f2u(_fp1);
        field<uint32_t>(t163, 0x52c) = f2u(_fp1);
        field<uint32_t>(t163, 0x518) = f2u(_fp1);
        if (field<uint8_t>(field<uint32_t>(self, 0x1c), 0x348) != 0) {
            if (field<uint32_t>(g_00EAEEB8, 0x27c) >= 0xFF) goto L_0063960E;
            ++field<uint32_t>(g_00EAEEB8, 0x27c);
        }
        if ((field<uint32_t>(field<uint32_t>(self, 0x1c), 0x810) & 0x200) != 0) {
            if (field<uint32_t>(field<uint32_t>(self, 0x1c), 0xd0) == 0) {
                if (field<uint32_t>(field<uint32_t>(self, 0x1c), 0xc3c) != 5) goto L_00639679;
                sub_0065E8F0(field<uint32_t>(self, 0x1c));
                if (gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x1c), 0xd0), 0x4), 0xc) + field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x1c), 0xd0), 0x4), 0xc), 0x8a4) * 4 + 0x894) + 0x108)) != 0) {
                    r166 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x1c), 0xd0), 0x4), 0xc) + field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x1c), 0xd0), 0x4), 0xc), 0x8a4) * 4 + 0x894) + 0x108))) + 0x70), eax_unk);
                    gmem<uint32_t>(esp_after_call60 + 0x14) = r166;
                    goto L_0063967D;
                }
                field<uint32_t>(esp_unk, 0x14) = 0;
            } else {
                field<uint32_t>(esp_unk, 0x14) = 0;
            }
            if (g_00EAEE68 != 0) {
                r175 = sub_00690760();
                if ((uint8_t)r175 != 0) goto L_006396BA;
                sub_006696F0(field<uint32_t>(esi_unk, 0xf8) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(esi_unk, 0xf8), 0x348) & 0xFF, field<uint32_t>(esi_unk, 0xf8), esi_unk + 0x6D8, field<uint32_t>(esp_unk, 0x14), 1);
            }
            sub_0076A420(field<uint32_t>(self, 0x1c) + 0xB08, 0x1B, 4);
        }
        invoke(field<uint32_t>(field<uint32_t>(self, 0x18), 0x70), field<uint32_t>(self, 0x1c));
        _ft0 = _ft0 + 1 & 7;
        _fp0 = field<uint32_t>(field<uint32_t>(self, 0x18), 0x8);
        ++field<uint32_t>(self, 0x10);
        field<uint32_t>(self, 0x14) = f2u(_fp0);
        _fp1 = 0.0;
    }
    if (field<uint8_t>(self, 0x24) == 0) {
        _fp0 = g_00996E80;
        fpu_sw = fcompare(_fp0, field<uint32_t>(esp_unk, 0x18));
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) {
            if (field<uint8_t>(self, 0xc) == 0) goto L_0063974D;
        }
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        if (field<uint8_t>(self, 0xc) == 0) {
            invoke(field<uint32_t>(field<uint32_t>(self, 0x18), 0x6c), field<uint32_t>(self, 0x1c));
        } else {
            invoke(field<uint32_t>(field<uint32_t>(self, 0x18), 0x68), field<uint32_t>(self, 0x1c));
        }
        _ft0 = _ft0 + 1 & 7;
        t182 = field<uint32_t>(self, 0x18);
        field<uint8_t>(self, 0x24) = 1;
        _fp0 = field<uint32_t>(t182, 0x28);
        _fp0 = _fp0 - g_00A17AC0;
        field<uint32_t>(t182, 0x8) = f2u(_fp0);
        field<uint32_t>(field<uint32_t>(self, 0x1c), 0x9e4) &= 0xFFFFDFFF;
        _fp1 = 0.0;
    }
    if (field<uint8_t>(field<uint32_t>(self, 0x1c), 0x348) != 0) {
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        r184 = invoke(field<uint32_t>(field<uint32_t>(self, 0x18), 0x74));
        if ((uint8_t)r184 != 0) {
            if (field<uint32_t>(self, 0x20) == 8) {
                if (((uint8_t)(c >> field<uint32_t>(field<uint32_t>(self, 0x1c), 0x810)) & 1) == 0) goto L_0063978D;
                field<uint32_t>(self, 0x20) = 8;
            } else {
                if (field<uint32_t>(self, 0x20) == 7) goto L_006397B4;
                if (((uint8_t)(c >> field<uint32_t>(field<uint32_t>(self, 0x1c), 0x810)) & 1) != 0) goto L_006397B4;
                field<uint32_t>(self, 0x20) = 7;
            }
            sub_0063B1A0(field<uint32_t>(self, 0x18), guest_undefined(), guest_undefined(), guest_undefined());
        }
        _ft0 = _ft0 + 1 & 7;
        _fp0 = 0.0;
    }
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    fpu_sw = fcompare(_fp0, field<uint32_t>(esp_unk, 0x18));
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) == 0) {
        if (field<uint8_t>(field<uint32_t>(self, 0x18), 0x2e) != 0) goto L_006397D1;
        field<uint8_t>(field<uint32_t>(self, 0x18), 0xf0) = 1;
    }
    return eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF;
    L_0063960E:;
    L_00639679:;
    L_0063967D:;
    L_006396BA:;
    L_006396EB:;
    L_0063974D:;
    L_0063978D:;
    L_006397B4:;
    L_006397D1:;
}
    }
}
