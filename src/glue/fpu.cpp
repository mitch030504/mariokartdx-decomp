// ---------------------------------------------------------------------------
// fpu.cpp - reconstructed glue sources, group "fpu" (14 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/fpu.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00769E10 - fpu_transform_geometry_00769E10
// symbol-map: likely
// FPU-heavy transform/geometry routine (48 x87 operations).
// @lift 00769E10
// @this ecx
// @branches 6
// @indirect 14
// @calls 00837BC0, 00410140, 00847640, 008C69E3, 008C68A1
uint32_t fpu_transform_geometry_00769E10(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t102;
    uint32_t t103;
    uint32_t ecx_unk = guest_undefined();
    uint32_t v_m60;
    uint32_t v_m88 = guest_undefined();
    uint32_t v_m80 = guest_undefined();
    uint32_t v_m68;
    uint32_t v_m40 = guest_undefined();
    uint32_t v_m48 = guest_undefined();
    uint32_t t115;
    uint32_t esp_after_call81 = guest_undefined();
    uint32_t t119;
    uint32_t t120 = guest_undefined();
    uint32_t t118;
    uint32_t r122;
    uint32_t ebp_unk = guest_undefined();
    uint32_t v_m14;
    uint32_t g_exceptionList;
    uint32_t v_m4C;
    uint32_t v_m50;
    uint32_t v_m58;
    uint32_t v_m5C;
    uint32_t v_m54;
    uint32_t v_m8;
    uint32_t v_m70;
    uint32_t v_m6C;
    uint32_t v_m24;
    uint32_t v_m20;
    uint32_t v_m1C;
    uint32_t v_m18;
    uint32_t v_m7C;
    uint32_t v_m78;
    double _fp0;
    double _fp2;
    double _fp1;
    double _fp3;
    double _fp4;
    double _fp6;
    double _fp5;
    double _fp7;
    double _fp8;
    double _fp9;
    double _fp10;
    double _fp12;
    double _fp11;
    double _fp13;
    double _fp14;
    double _fp15;
    double _fp16;
    double _fp17;
    double _fp18;
    double _fp19;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    v_m14 = g_00A57ABC ^ frame;
    g_exceptionList = frame - 12;
    if (gmem<uint8_t>(self) != 0) {
        v_m4C = g_00EAF4B0;
        v_m50 = g_00EAF49C;
        if (g_00EABAA8 == 0) goto L_0076A07F;
        if (g_00EAF4B0 == 0) goto L_0076A07F;
        if (g_00EAF49C == 0) goto L_0076A07F;
        if (field<uint32_t>(self, 0xc) == 0) goto L_0076A07F;
        invoke(field<uint32_t>(field<uint32_t>(self, 0x5c), 0x64), field<uint32_t>(self, 0x5c), field<uint32_t>(field<uint32_t>(self, 0x4), 0x10c));
        invoke(field<uint32_t>(field<uint32_t>(self, 0x58), 0x64), field<uint32_t>(self, 0x58), field<uint32_t>(field<uint32_t>(self, 0x8), 0x10c));
        invoke(field<uint32_t>(field<uint32_t>(self, 0x68), 0x64), field<uint32_t>(self, 0x68), field<uint32_t>(g_00EAF4B0, 0xee8) + 0xF4);
        invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EABAA8) + 0x2C), g_00EABAA8, field<uint32_t>(self, 0x4c));
        t102 = gmem<uint32_t>(g_00EABAA8);
        v_m58 = field<uint32_t>(self, 0x50);
        t103 = field<uint32_t>(t102, 0x30);
        v_m5C = 0x10;
        v_m54 = 0;
        invoke(t103, g_00EABAA8, 0, 1, frame - 0x54, frame - 0x58, frame - 0x50);
        invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EABAA8) + 0x48), g_00EABAA8, 4);
        v_m4C = field<uint32_t>(g_00EAF49C, 0x14);
        if (g_00EABAA8 != 0) {
            invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EABAA8) + 0x74), g_00EABAA8, ecx_unk);
        }
        field<uint32_t>(g_00EAF49C, 0x9c) = ecx_unk;
        invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EABAA8) + 0x34), g_00EABAA8, field<uint32_t>(self, 0x54), 0x2A, 0);
        sub_00837BC0(self + 0x10, field<uint32_t>(self, 0xc));
        sub_00837BC0(self + 0x1C, field<uint32_t>(self, 0xc));
        sub_00837BC0(self + 0x34, field<uint32_t>(self, 0xc));
        v_m8 = 0;
        sub_00410140(frame - 0x44, frame - 0x38);
        sub_00410140(frame - 0x44, frame - 0x2C);
        _fp0 = v_m60;
        _fp1 = _fp0;
        _fp2 = v_m88;
        _fp3 = _fp2;
        _fp1 = _fp1 * _fp3;
        _fp4 = v_m80;
        _fp5 = _fp4;
        _fp6 = v_m68;
        _fp7 = _fp6;
        _fp5 = _fp5 * _fp7;
        _fp5 = _fp1 - _fp5;
        v_m4C = _fp5;
        _fp8 = _fp6;
        _fp8 = -_fp8;
        v_m70 = _fp8;
        _fp9 = v_m40;
        _fp10 = _fp9;
        _fp6 = _fp6 * _fp10;
        _fp11 = _fp0;
        _fp12 = v_m48;
        _fp13 = _fp12;
        _fp11 = _fp11 * _fp13;
        _fp11 = _fp6 - _fp11;
        v_m6C = _fp11;
        _fp14 = _fp4;
        _fp14 = -_fp14;
        v_m68 = _fp14;
        _fp12 = _fp12 * _fp4;
        _fp9 = _fp9 * _fp2;
        _fp12 = _fp12 - _fp9;
        v_m60 = _fp12;
        _fp15 = _fp5;
        _fp16 = _fp15;
        _fp0 = _fp0 / _fp16;
        v_m24 = _fp0;
        _fp17 = _fp8;
        _fp17 = _fp17 / _fp15;
        v_m20 = _fp17;
        _fp18 = _fp14;
        _fp18 = _fp18 / _fp15;
        v_m1C = _fp18;
        _fp2 = _fp2 / _fp15;
        v_m18 = _fp2;
        _fp19 = _fp11;
        _fp19 = _fp19 / _fp15;
        t115 = field<uint32_t>(self, 0x60);
        v_m7C = _fp19;
        _fp15 = _fp12 / _fp15;
        v_m78 = _fp15;
        invoke(gmem<uint32_t>(gmem<uint32_t>(t115) + 0x6C), field<uint32_t>(self, 0x60), frame - 0x20);
        invoke(field<uint32_t>(field<uint32_t>(self, 0x64), 0x6c), field<uint32_t>(self, 0x64), frame - 0x78);
        _fp0 = field<uint32_t>(self, 0x40);
        t118 = field<uint32_t>(self, 0x74);
        t119 = field<uint32_t>(self, 0x74);
        gmem<uint32_t>(esp_after_call81 + -4) = f2u(_fp0);
        invoke(t120, t118, field<uint32_t>(self, 0x74));
        r122 = invoke(field<uint32_t>(field<uint32_t>(self, 0x48), 0x10), field<uint32_t>(self, 0x48), 0);
        invoke(gmem<uint32_t>(gmem<uint32_t>(r122) + 0x1C), r122, 0);
        invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EABAA8) + 0x20), g_00EABAA8, 0x24, 0, 0);
        sub_00847640();
        v_m8 = 0xFFFFFFFF;
        sub_008C69E3(frame - 0x44, 12, 3, 0x625D90);
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffff0) ^ ebp_unk);
    L_0076A07F:;
}
// 0x0076D830 - fpu_leaf_0076D830
// symbol-map: likely
// x87-only helper with no call sites; operates entirely on the FPU stack
// @lift 0076D830
// @this ecx
// @branches 4
// @indirect 0
uint32_t fpu_leaf_0076D830(uint32_t in_eax, uint32_t self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    uint32_t fpu_top = guest_undefined();
    uint32_t fpu_sw;
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    double _fp0;
    double _fp2;
    double _fp1;
    double _fp3;
    double _fp4;
    double _fp5;
    (void)self;
    _ft0 = fpu_top;
    _fp0 = a0;
    _fp1 = _fp0;
    _fp2 = a4;
    _fp3 = _fp2;
    _fp1 = _fp1 + _fp3;
    _fp4 = a2;
    _fp5 = _fp4;
    _fp5 = _fp5 - _fp2;
    fpu_sw = fcompare(_fp5, _fp1);
    _fp1 = _fp4;
    if (((uint8_t)((in_eax & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
        _ft0 = _ft0 + 5 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
        _fp2 = _fp1;
        L_0076D855:;
        _ft0 = _ft0 + 2 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        L_0076D857:;
        return eax_unk & 0xFFFFFF00;
    }
    _ft0 = _ft0 + 5 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 2 & 7) * 4);
    _fp4 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
    _fp1 = _fp0;
    _fp2 = _fp2 - _fp1;
    _fp3 = _fp0;
    _fp4 = _fp4 + _fp3;
    fpu_sw = fcompare(_fp2, _fp4);
    if (((uint8_t)(((in_eax & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_0076D855;
    _ft0 = _ft0 + 2 & 7;
    _fp2 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp0 = a1;
    _fp1 = _fp0;
    _fp1 = _fp1 + _fp2;
    _fp3 = a3;
    _fp4 = _fp3;
    _fp4 = _fp4 - _fp2;
    fpu_sw = fcompare(_fp4, _fp1);
    _fp1 = _fp3;
    if (((uint8_t)((((in_eax & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
        _ft0 = _ft0 + 6 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
        _fp1 = _fp0;
        return (((in_eax & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFFFF00;
    }
    _ft0 = _ft0 + 6 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 + 2 & 7) * 4);
    _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
    _fp3 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp1 = _fp0;
    _fp2 = _fp2 - _fp1;
    _fp0 = _fp0 + _fp3;
    fpu_sw = fcompare(_fp2, _fp0);
    if (((uint8_t)(((((in_eax & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_0076D857;
    return ((((in_eax & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFFFF00 | 1;
}
// 0x0076D8B0 - fpu_transform_geometry_0076D8B0
// symbol-map: likely
// FPU-heavy transform/geometry routine (36 x87 operations).
// @lift 0076D8B0
// @this ecx
// @branches 10
// @indirect 3
// @calls 0076D830
uint32_t fpu_transform_geometry_0076D8B0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    uint32_t esp_after_call12 = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t fpu_sw;
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t esp_after_call13 = guest_undefined();
    uint32_t esp_after_call14 = guest_undefined();
    uint32_t esp_after_call15 = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t t59;
    uint32_t t60;
    uint32_t r61;
    uint32_t edx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t t62;
    uint32_t edi_unk = guest_undefined();
    uint32_t t65;
    uint32_t t64;
    uint32_t t67;
    uint32_t t70;
    uint32_t ebx_unk = guest_undefined();
    uint32_t t72;
    double _fp2;
    double _fp0;
    double _fp1;
    double _fp3;
    double _fp4;
    int64_t _n = guest_undefined();
    int32_t _d = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a5;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    gmem<uint32_t>(esp_after_call12 + -8 + 0x18) = 0;
    gmem<uint32_t>(esp_after_call12 + -8 + 0x28) = 0;
    gmem<uint32_t>(esp_after_call12 + -8 + 0x14) = 0;
    gmem<uint32_t>(esp_after_call12 + -12 + 0x10) = a0 + 0x50;
    gmem<uint32_t>(esp_after_call12 + -12 + 0x14) = a0 + 0x48;
    do {
        _fp0 = field<uint32_t>(ebp_unk, 0x18);
        _fp1 = field<uint32_t>(ebp_unk, 0x10);
        _fp2 = field<uint32_t>(esp_unk, 0x10);
        fpu_sw = fcompare(_fp2, g_00A176A0);
        if (parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41)) {
            _ft0 = _ft0 + 6 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            field<uint32_t>(esp_unk, 0x20) = f2u(_fp0);
            _fp1 = field<uint32_t>(ebp_unk, 0x14);
            field<uint32_t>(esp_unk, 0x24) = f2u(_fp1);
            field<uint32_t>(esp_unk, 0x28) = f2u(_fp2);
            field<uint32_t>(esp_unk, 0x30) = f2u(_fp2);
            _fp3 = 0.0;
            fpu_sw = fcompare(_fp3, _fp0);
            if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
                rand();
                gmem<uint32_t>(esp_after_call13 + 0x20) = _n % _d;
                _fp0 = gmem<uint32_t>(esp_after_call13 + 0x20);
                _fp0 = _fp0 * g_00A17CD8;
                gmem<uint32_t>(esp_after_call13 + 0x20) = f2u(_fp0);
            }
            _fp0 = 0.0;
            fpu_sw = fcompare(_fp0, field<uint32_t>(ebp_unk, 0x14));
            if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
                rand();
                gmem<uint32_t>(esp_after_call14 + 0x24) = _n % _d;
                _fp0 = gmem<uint32_t>(esp_after_call14 + 0x24);
                _fp0 = _fp0 * g_00A17CD8;
                gmem<uint32_t>(esp_after_call14 + 0x24) = f2u(_fp0);
            }
            _fp0 = 0.0;
            fpu_sw = fcompare(_fp0, field<uint32_t>(ebp_unk, 0x18));
            if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
                rand();
                gmem<uint32_t>(esp_after_call15 + 0x30) = _n % _d;
                _fp0 = gmem<uint32_t>(esp_after_call15 + 0x30);
                _fp0 = _fp0 * g_00A177F8;
                _fp0 = _fp0 + g_00A177D8;
                gmem<uint32_t>(esp_after_call15 + 0x28) = f2u(_fp0);
                _fp1 = gmem<uint32_t>(esp_after_call15 + 0x28);
                gmem<uint32_t>(esp_after_call15 + 0x30) = f2u(_fp1);
            }
            do {
                _fp0 = field<uint32_t>(ecx_unk, 0x18);
                fpu_sw = fcompare(_fp0, g_00A176A0);
                if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
                    _fp0 = g_009F5F20;
                    t59 = gmem<uint32_t>(ecx_unk);
                    gmem<uint32_t>(esp_unk - 12 + 8) = f2u(_fp0);
                    _fp1 = gmem<uint32_t>(esp_unk - 12 + 0x2C);
                    gmem<uint32_t>(esp_unk - 12) = t59;
                    t60 = field<uint32_t>(ecx_unk, 0x4);
                    gmem<uint32_t>(esp_unk - 12 + 0x40) = esp_unk - 12;
                    gmem<uint32_t>(esp_unk - 12 + 4) = t60;
                    gmem<uint32_t>(esp_unk - 12 - 8) = f2u(_fp1);
                    gmem<uint32_t>(esp_unk - 12 - 8 + 0x48) = esp_unk - 12 - 8;
                    _fp2 = gmem<uint32_t>(esp_unk - 12 - 8 + 0x38);
                    gmem<uint32_t>(esp_unk - 12 - 8 + 4) = f2u(_fp2);
                    r61 = sub_0076D830();
                    if ((uint8_t)r61 == 1) goto L_0076DA5A;
                }
            } while (edx_unk + 1 < 0x40);
            _fp0 = field<uint32_t>(esp_unk, 0x20);
            ++field<uint32_t>(esp_unk, 0x1c);
            field<uint32_t>(esp_unk, 0x38) = f2u(_fp0);
            _fp1 = field<uint32_t>(esp_unk, 0x24);
            t62 = field<uint32_t>(esp_unk, 0x38);
            gmem<uint32_t>(esi_unk) = field<uint32_t>(esp_unk, 0x38);
            field<uint32_t>(esp_unk, 0x3c) = f2u(_fp1);
            _fp2 = field<uint32_t>(esp_unk, 0x28);
            field<uint32_t>(esi_unk, 0x4) = field<uint32_t>(esp_unk, 0x3c);
            t64 = field<uint32_t>(esp_unk, 0x14);
            field<uint32_t>(esp_unk, 0x40) = f2u(_fp2);
            _fp3 = field<uint32_t>(esp_unk, 0x30);
            gmem<uint32_t>(edi_unk) = t62;
            field<uint32_t>(esp_unk, 0x44) = f2u(_fp3);
            _fp4 = 1.0;
            t65 = field<uint32_t>(esp_unk, 0x40);
            field<uint32_t>(edi_unk, 0x4) = field<uint32_t>(esi_unk, 0x4);
            t67 = field<uint32_t>(esp_unk, 0x44);
            gmem<uint32_t>(t64) = t65;
            field<uint32_t>(t64, 0x4) = t67;
            field<uint32_t>(esp_unk, 0x10) = f2u(_fp4);
            goto L_0076DA86;
            L_0076DA5A:;
            if (field<uint32_t>(ebp_unk, 0xc) == 1) goto L_0076DAC8;
            --field<uint32_t>(esp_unk, 0x18);
            field<uint32_t>(esp_unk, 0x14) -= 0x1C;
            field<uint32_t>(esp_unk, 0x10) -= 0x1C;
            ++field<uint32_t>(esp_unk, 0x2c);
        } else {
            _ft0 = _ft0 + 6 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = _fp0;
            L_0076DA86:;
            if (field<uint32_t>(esp_unk, 0x2c) + field<uint32_t>(esp_unk, 0x1c) >= field<uint32_t>(ebp_unk, 0xc)) goto L_0076DAD3;
        }
        t70 = field<uint32_t>(esp_unk, 0x18);
        field<uint32_t>(esp_unk, 0x14) += 0x1C;
        field<uint32_t>(esp_unk, 0x10) += 0x1C;
        field<uint32_t>(esp_unk, 0x18) = t70 + 1;
    } while ((int32_t)(t70 + 1) < 0x40);
    field<uint32_t>(ebx_unk, 0x738) += field<uint32_t>(esp_unk, 0x1c);
    L_0076DAC8:;
    return eax_unk & 0xFFFFFF00;
    L_0076DAD3:;
    t72 = field<uint32_t>(esp_unk, 0x1c);
    field<uint32_t>(ebx_unk, 0x738) += field<uint32_t>(esp_unk, 0x1c);
    return t72 & 0xFFFFFF00 | 1;
}
// 0x00800750 - fpu_leaf_00800750
// symbol-map: likely
// x87-only helper with no call sites; operates entirely on the FPU stack
// @lift 00800750
// @this ecx
// @branches 0
// @indirect 0
uint32_t fpu_leaf_00800750(uint32_t in_eax, uint32_t self)
{
    double _fp0;
    double _fp1;
    gmem<uint32_t>(in_eax) = gmem<uint32_t>(self);
    field<uint32_t>(in_eax, 0x4) = field<uint32_t>(self, 0x4);
    field<uint32_t>(in_eax, 0x8) = field<uint32_t>(self, 0x8);
    field<uint32_t>(in_eax, 0xc) = field<uint32_t>(self, 0xc);
    field<uint32_t>(in_eax, 0x10) = field<uint32_t>(self, 0x10);
    field<uint32_t>(in_eax, 0x14) = field<uint32_t>(self, 0x14);
    _fp0 = field<uint32_t>(self, 0x18);
    field<uint32_t>(in_eax, 0x18) = f2u(_fp0);
    _fp1 = field<uint32_t>(self, 0x1c);
    field<uint32_t>(in_eax, 0x1c) = f2u(_fp1);
    field<uint32_t>(in_eax, 0x20) = field<uint32_t>(self, 0x20);
    field<uint32_t>(in_eax, 0x24) = field<uint32_t>(self, 0x24);
    field<uint32_t>(in_eax, 0x28) = field<uint32_t>(self, 0x28);
    field<uint32_t>(in_eax, 0x2c) = field<uint32_t>(self, 0x2c);
    field<uint32_t>(in_eax, 0x30) = field<uint32_t>(self, 0x30);
    field<uint32_t>(in_eax, 0x34) = field<uint32_t>(self, 0x34);
    field<uint32_t>(in_eax, 0x38) = field<uint32_t>(self, 0x38);
    field<uint32_t>(in_eax, 0x3c) = field<uint32_t>(self, 0x3c);
    return in_eax;
}
// 0x008323A0 - fpu_leaf_008323A0
// symbol-map: likely
// x87-only helper with no call sites; operates entirely on the FPU stack
// @lift 008323A0
// @this ecx
// @branches 6
// @indirect 0
uint32_t fpu_leaf_008323A0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0)
{
    uint32_t fpu_top = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0;
    uint32_t ecx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t fpu_sw;
    uint32_t a0_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t __pf__ = guest_undefined();
    uint32_t v_m8;
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp4;
    (void)in_eax;
    (void)self;
    (void)in_esi;
    if (in_edi != 0) {
        gmem<uint8_t>(in_edi) = 0;
    }
    _ft0 = fpu_top;
    _fp0 = a0;
    _fp1 = _fp0;
    _fp1 = _fp1 + _fp0;
    a0 = _fp1;
    _fp2 = _fp0;
    _fp2 = -_fp2;
    v_m8 = _fp2;
    _fp3 = _fp2;
    L_008323C7:;
    _fp4 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp0 = field<uint32_t>(ecx_unk, 0xfffffffc);
    _fp0 = _fp0 * field<uint32_t>(esi_unk, 0x4);
    _fp1 = field<uint32_t>(ecx_unk, 0xfffffff8);
    _fp1 = _fp1 * gmem<uint32_t>(esi_unk);
    _fp0 = _fp0 + _fp1;
    _fp2 = field<uint32_t>(esi_unk, 0x8);
    _fp2 = _fp2 * gmem<uint32_t>(ecx_unk);
    _fp0 = _fp0 + _fp2;
    _fp0 = _fp0 + field<uint32_t>(ecx_unk, 0x4);
    v_m8 = _fp0;
    _fp3 = _fp0;
    fpu_sw = fcompare(_fp3, _fp4);
    if (parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) {
        _ft0 = _ft0 + 7 & 7;
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp0 = a0_unk;
        fpu_sw = fcompare(_fp0, _fp1);
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_008323FF;
        L_008323FF:;
        _fp0 = gmem<uint32_t>(eax_unk);
        a0 = _fp0;
        if ((int32_t)(edx_unk + 1) < 6) goto L_008323C7;
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        if (in_edi == 0) goto L_00832438;
        _ft0 = _ft0 + 1 & 7;
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        fpu_sw = fcompare(_fp0, _fp1);
        if (__pf__) goto L_0083243A;
        gmem<uint8_t>(in_edi) = 1;
        return (eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFFFF00 | 1;
    }
    _ft0 = _ft0 + 7 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
    _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 2 & 7) * 4);
    return eax_unk & 0xFFFFFF00;
    L_00832438:;
    _ft0 = _ft0 + 1 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    L_0083243A:;
    return eax_unk & 0xFFFFFF00 | 1;
}
// 0x00862510 - fpu_leaf_00862510
// symbol-map: likely
// x87-only helper with no call sites; operates entirely on the FPU stack
// @lift 00862510
// @branches 0
// @indirect 0
uint32_t fpu_leaf_00862510(uint32_t in_eax)
{
    double _fp0;
    double _fp1;
    _fp0 = 0.0;
    gmem<uint32_t>(in_eax) = 0;
    field<uint32_t>(in_eax, 0xc) = 1;
    field<uint32_t>(in_eax, 0x8) = 0;
    field<uint32_t>(in_eax, 0x48) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x44) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x40) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x3c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x34) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x30) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x2c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x28) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x20) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x18) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x14) = f2u(_fp0);
    _fp1 = 1.0;
    field<uint32_t>(in_eax, 0x4c) = f2u(_fp1);
    field<uint32_t>(in_eax, 0x38) = f2u(_fp1);
    field<uint32_t>(in_eax, 0x24) = f2u(_fp1);
    field<uint32_t>(in_eax, 0x10) = f2u(_fp1);
    field<uint32_t>(in_eax, 0x50) = 0;
    field<uint32_t>(in_eax, 0x100) = 0;
    field<uint32_t>(in_eax, 0x104) = 0;
    field<uint32_t>(in_eax, 0x108) = 0;
    field<uint32_t>(in_eax, 0xc8) = 0;
    field<uint32_t>(in_eax, 0xcc) = 0;
    field<uint32_t>(in_eax, 0xd0) = 0;
    field<uint32_t>(in_eax, 0xd4) = 0;
    field<uint32_t>(in_eax, 0xd8) = 0;
    field<uint32_t>(in_eax, 0xdc) = 0;
    field<uint32_t>(in_eax, 0xe0) = 0;
    field<uint32_t>(in_eax, 0xe4) = 0;
    field<uint32_t>(in_eax, 0xe8) = 0;
    field<uint32_t>(in_eax, 0xec) = 0;
    field<uint32_t>(in_eax, 0xf0) = 0;
    field<uint32_t>(in_eax, 0xf4) = 0;
    field<uint32_t>(in_eax, 0xf8) = 0;
    field<uint32_t>(in_eax, 0xfc) = 0;
    return in_eax;
}
// 0x00881C90 - fpu_leaf_00881C90
// symbol-map: likely
// x87-only helper with no call sites; operates entirely on the FPU stack
// @lift 00881C90
// @this ecx
// @branches 4
// @indirect 0
uint32_t fpu_leaf_00881C90(uint32_t self, uint32_t a0, uint32_t a1)
{
    uint32_t t20;
    uint32_t t19;
    uint32_t fpu_top = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0;
    uint32_t ebx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t fpu_sw;
    uint32_t edx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t t24;
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp4;
    t19 = field<uint32_t>(self, 0x1c);
    field<uint32_t>(self, 0x20) = 0;
    field<uint32_t>(self, 0x24) = 0;
    t20 = field<uint32_t>(self, 0x14);
    field<uint32_t>(self, 0x18) = field<uint32_t>(self, 0x14) + 1;
    if (t20 <= t19 - 2) {
        _ft0 = fpu_top;
        _fp0 = field<uint32_t>(self, 0x8);
        _fp0 = _fp0 * g_00A17738;
        _fp1 = a1;
        _fp1 = _fp1 * g_00A17730;
        _fp1 = _fp1 + _fp1;
        _fp0 = _fp0 / _fp1;
        a1 = _fp0;
        _fp2 = 0.0;
        _fp3 = g_00A17758;
        _fp4 = _fp0;
        L_00881CD8:;
        _fp2 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp4 = gmem<uint32_t>(cpu_st + (_ft0 + 2 & 7) * 4);
        _fp0 = gmem<uint32_t>(ebx_unk + field<uint32_t>(self, 0x18) * 4 + 4);
        _fp0 = _fp0 * field<uint32_t>(self, 0x38);
        a1 = _fp0;
        _fp1 = _fp0;
        _fp1 = _fp1 * _fp2;
        a1 = _fp1;
        _fp3 = _fp1;
        fpu_sw = fcompare(_fp3, _fp4);
        if (!parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) {
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp0 = -_fp0;
            a1 = _fp0;
            _fp1 = _fp0;
        }
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 2 & 7) * 4);
        _fp0 = _fp0 * field<uint32_t>(a0, 0x1c);
        a1 = _fp0;
        _fp1 = _fp0;
        fpu_sw = fcompare(_fp1, _fp2);
        if (((uint8_t)((a0 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            field<uint32_t>(self, 0x18) = edx_unk + 1;
            goto L_00881CD8;
        }
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
        _fp1 = _fp0;
        _fp1 = _fp2;
    }
    if ((int32_t)field<uint32_t>(self, 0x18) >= (int32_t)(esi_unk - 1)) {
        field<uint32_t>(self, 0x18) = edi_unk;
        field<uint32_t>(self, 0x14) = edi_unk;
    return guest_undefined();
    }
    t24 = field<uint32_t>(self, 0x18);
    field<uint32_t>(self, 0x14) = field<uint32_t>(self, 0x18);
    return t24;
}
// 0x0089CE70 - fpu_leaf_0089CE70
// symbol-map: likely
// x87-only helper with no call sites; operates entirely on the FPU stack
// @lift 0089CE70
// @branches 0
// @indirect 0
uint32_t fpu_leaf_0089CE70(uint32_t in_eax)
{
    double _fp0;
    double _fp1;
    double _fp2;
    _fp0 = 1.0;
    gmem<uint8_t>(in_eax) = 0;
    field<uint32_t>(in_eax, 0x4) = f2u(_fp0);
    _fp1 = g_00992374;
    field<uint32_t>(in_eax, 0x8) = f2u(_fp1);
    _fp2 = 0.0;
    field<uint32_t>(in_eax, 0x10) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x14) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x18) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x1c) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x24) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x28) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x2c) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x30) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x38) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x3c) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x40) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x44) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x4c) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x50) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x54) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x58) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x20) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x34) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x48) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x5c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x60) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x64) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x68) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x6c) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x70) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x78) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x7c) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x80) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x84) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x8c) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x90) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x94) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x98) = f2u(_fp2);
    field<uint32_t>(in_eax, 0x74) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x88) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x9c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0xa0) = 0;
    field<uint32_t>(in_eax, 0xa4) = 1;
    return in_eax;
}
// 0x0091D100 - fpu_leaf_0091D100
// symbol-map: likely
// x87-only helper with no call sites; operates entirely on the FPU stack
// @lift 0091D100
// @branches 0
// @indirect 0
uint32_t fpu_leaf_0091D100()
{
    uint32_t fpu_top = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0;
    double _fp1;
    double _fp0;
    double _fp2;
    double _fp3;
    double _fp4;
    double _fp5;
    double _fp6;
    _ft0 = fpu_top;
    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp0 = g_00A17C60;
    _fp0 = _fp1 - _fp0;
    g_00EB5A7C = f2u(_fp0);
    _fp2 = _fp1;
    _fp3 = g_00A176D8;
    _fp2 = _fp2 - _fp3;
    g_00EB5A80 = f2u(_fp2);
    _fp4 = _fp1;
    _fp5 = g_00A17AC8;
    _fp4 = _fp4 - _fp5;
    g_00EB5A84 = f2u(_fp4);
    _fp6 = _fp1;
    _fp6 = _fp6 + _fp1;
    g_00EB5A88 = f2u(_fp6);
    _fp5 = _fp5 + _fp1;
    g_00EB5A8C = f2u(_fp5);
    _fp3 = _fp3 + _fp1;
    g_00EB5A90 = f2u(_fp3);
    _fp1 = _fp1 + g_00A18810;
    g_00EB5A94 = f2u(_fp1);
    return guest_undefined();
}
// 0x00920000 - fpu_leaf_00920000
// symbol-map: likely
// x87-only helper with no call sites; operates entirely on the FPU stack
// @lift 00920000
// @branches 0
// @indirect 0
uint32_t fpu_leaf_00920000()
{
    uint32_t fpu_top = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0;
    double _fp1;
    double _fp0;
    double _fp2;
    double _fp3;
    double _fp4;
    double _fp5;
    _ft0 = fpu_top;
    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
    _fp0 = g_00A176D8;
    _fp1 = _fp1 - _fp0;
    g_00EB6800 = f2u(_fp1);
    _fp3 = _fp2;
    _fp4 = g_00A17AC8;
    _fp3 = _fp3 - _fp4;
    g_00EB6804 = f2u(_fp3);
    _fp5 = _fp2;
    _fp5 = _fp5 + _fp2;
    g_00EB6808 = f2u(_fp5);
    _fp4 = _fp4 + _fp2;
    g_00EB680C = f2u(_fp4);
    _fp0 = _fp0 + _fp2;
    g_00EB6810 = f2u(_fp0);
    _fp2 = _fp2 + g_00A18810;
    g_00EB6814 = f2u(_fp2);
    return guest_undefined();
}
// 0x00929400 - fpu_leaf_00929400
// symbol-map: likely
// x87-only helper with no call sites; operates entirely on the FPU stack
// @lift 00929400
// @branches 0
// @indirect 0
uint32_t fpu_leaf_00929400()
{
    uint32_t fpu_top = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0;
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp4;
    _ft0 = fpu_top;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
    _fp4 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp1 = _fp0;
    _fp2 = g_00A17AC8;
    _fp1 = _fp1 - _fp2;
    g_00EBA34C = f2u(_fp1);
    _fp3 = _fp0;
    _fp3 = _fp3 + _fp0;
    g_00EBA350 = f2u(_fp3);
    _fp2 = _fp2 + _fp0;
    g_00EBA354 = f2u(_fp2);
    _fp4 = _fp4 + _fp0;
    g_00EBA358 = f2u(_fp4);
    _fp0 = _fp0 + g_00A18810;
    g_00EBA35C = f2u(_fp0);
    return guest_undefined();
}
// 0x0092FF4C - fpu_leaf_0092FF4C
// symbol-map: likely
// x87-only helper with no call sites; operates entirely on the FPU stack
// @lift 0092FF4C
// @branches 0
// @indirect 0
uint32_t fpu_leaf_0092FF4C()
{
    uint32_t fpu_top = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0;
    double _fp1;
    double _fp0;
    double _fp2;
    double _fp3;
    double _fp4;
    double _fp5;
    double _fp6;
    double _fp7;
    double _fp8;
    double _fp9;
    _ft0 = fpu_top;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
    _fp0 = _fp1 - _fp0;
    g_00EBC1A8 = f2u(_fp0);
    _fp2 = g_00A178D8;
    _fp2 = _fp1 - _fp2;
    g_00EBC1AC = f2u(_fp2);
    _fp3 = g_00A17E60;
    _fp3 = _fp1 - _fp3;
    g_00EBC1B0 = f2u(_fp3);
    _fp4 = g_00A17C60;
    _fp4 = _fp1 - _fp4;
    g_00EBC1B4 = f2u(_fp4);
    _fp5 = _fp1;
    _fp6 = g_00A176D8;
    _fp5 = _fp5 - _fp6;
    g_00EBC1B8 = f2u(_fp5);
    _fp7 = _fp1;
    _fp8 = g_00A17AC8;
    _fp7 = _fp7 - _fp8;
    g_00EBC1BC = f2u(_fp7);
    _fp9 = _fp1;
    _fp9 = _fp9 + _fp1;
    g_00EBC1C0 = f2u(_fp9);
    _fp8 = _fp8 + _fp1;
    g_00EBC1C4 = f2u(_fp8);
    _fp6 = _fp6 + _fp1;
    g_00EBC1C8 = f2u(_fp6);
    _fp1 = _fp1 + g_00A18810;
    g_00EBC1CC = f2u(_fp1);
    return guest_undefined();
}
// 0x00930100 - fpu_leaf_00930100
// symbol-map: likely
// x87-only helper with no call sites; operates entirely on the FPU stack
// @lift 00930100
// @branches 0
// @indirect 0
uint32_t fpu_leaf_00930100()
{
    uint32_t fpu_top = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0;
    double _fp1;
    double _fp0;
    double _fp2;
    double _fp3;
    double _fp4;
    double _fp5;
    double _fp6;
    double _fp7;
    double _fp8;
    double _fp9;
    double _fp10;
    double _fp11;
    _ft0 = fpu_top;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
    _fp0 = _fp1 - _fp0;
    g_00EBC220 = f2u(_fp0);
    _fp2 = g_00A17C80;
    _fp2 = _fp1 - _fp2;
    g_00EBC224 = f2u(_fp2);
    _fp3 = g_00A18818;
    _fp3 = _fp1 - _fp3;
    g_00EBC228 = f2u(_fp3);
    _fp4 = g_00A178D8;
    _fp4 = _fp1 - _fp4;
    g_00EBC22C = f2u(_fp4);
    _fp5 = g_00A17E60;
    _fp5 = _fp1 - _fp5;
    g_00EBC230 = f2u(_fp5);
    _fp6 = g_00A17C60;
    _fp6 = _fp1 - _fp6;
    g_00EBC234 = f2u(_fp6);
    _fp7 = _fp1;
    _fp8 = g_00A176D8;
    _fp7 = _fp7 - _fp8;
    g_00EBC238 = f2u(_fp7);
    _fp9 = _fp1;
    _fp10 = g_00A17AC8;
    _fp9 = _fp9 - _fp10;
    g_00EBC23C = f2u(_fp9);
    _fp11 = _fp1;
    _fp11 = _fp11 + _fp1;
    g_00EBC240 = f2u(_fp11);
    _fp10 = _fp10 + _fp1;
    g_00EBC244 = f2u(_fp10);
    _fp8 = _fp8 + _fp1;
    g_00EBC248 = f2u(_fp8);
    _fp1 = _fp1 + g_00A18810;
    g_00EBC24C = f2u(_fp1);
    return guest_undefined();
}
// 0x00940000 - fpu_leaf_00940000
// symbol-map: likely
// x87-only helper with no call sites; operates entirely on the FPU stack
// @lift 00940000
// @branches 0
// @indirect 0
uint32_t fpu_leaf_00940000()
{
    uint32_t fpu_top = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0;
    double _fp1;
    double _fp0;
    double _fp2;
    double _fp3;
    double _fp4;
    double _fp5;
    double _fp6;
    _ft0 = fpu_top;
    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp0 = g_00A17C60;
    _fp0 = _fp1 - _fp0;
    g_00EC19E4 = f2u(_fp0);
    _fp2 = _fp1;
    _fp3 = g_00A176D8;
    _fp2 = _fp2 - _fp3;
    g_00EC19E8 = f2u(_fp2);
    _fp4 = _fp1;
    _fp5 = g_00A17AC8;
    _fp4 = _fp4 - _fp5;
    g_00EC19EC = f2u(_fp4);
    _fp6 = _fp1;
    _fp6 = _fp6 + _fp1;
    g_00EC19F0 = f2u(_fp6);
    _fp5 = _fp5 + _fp1;
    g_00EC19F4 = f2u(_fp5);
    _fp3 = _fp3 + _fp1;
    g_00EC19F8 = f2u(_fp3);
    _fp1 = _fp1 + g_00A18810;
    g_00EC19FC = f2u(_fp1);
    return guest_undefined();
}
    }
}
