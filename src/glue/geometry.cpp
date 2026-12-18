// ---------------------------------------------------------------------------
// geometry.cpp - reconstructed glue sources, group "geometry" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/geometry.h"
namespace mkdx {
    namespace glue {
// 0x00872E60 - geometry_matrix_helper_00872E60
// symbol-map: likely
// Geometry/matrix helper built over the vector routines.
// @lift 00872E60
// @branches 3
// @indirect 0
// @calls 0064B2E0, 00410140, 0040F960, 0040F9C0, 00410120, 006441D0, 008C68A1
uint32_t geometry_matrix_helper_00872E60(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t fpu_top = guest_undefined();
    uint32_t v_mC8 = guest_undefined();
    uint32_t r41;
    uint32_t fpu_sw;
    uint32_t eax_unk = guest_undefined();
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t t43;
    uint32_t t44;
    uint32_t t42;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t r45;
    uint32_t v_mBC;
    uint32_t v_mB4;
    uint32_t v_mB8;
    uint32_t t47;
    uint32_t t49;
    uint32_t v_mCC = guest_undefined();
    uint32_t t48;
    uint32_t v_mC4 = guest_undefined();
    uint32_t esp_after_call25 = guest_undefined();
    uint32_t v_m8;
    uint32_t v_mA8;
    uint32_t v_mA4;
    uint32_t v_mA0;
    uint32_t v_m84;
    uint32_t v_mAC;
    uint32_t v_m90;
    uint32_t v_m8C;
    uint32_t v_m88;
    uint32_t v_m80;
    uint32_t v_mC0;
    uint32_t v_mD0;
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp5;
    double _fp6;
    double _fp4;
    double _fp7;
    double _fp8;
    (void)a3;
    (void)a1;
    v_m8 = g_00A57ABC ^ frame;
    sub_0064B2E0(in_esi, in_ebx);
    r41 = sub_00410140(in_edi, in_edi + 12);
    _ft0 = fpu_top;
    _fp0 = v_mC8;
    fpu_sw = fcompare(_fp0, g_00A176A0);
    if (((uint8_t)((r41 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) == 0) {
        _fp0 = field<uint32_t>(in_edi, 0x4);
        _fp1 = field<uint32_t>(a0, 0x4);
        fpu_sw = fcompare(_fp1, _fp0);
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = 0.0;
            t42 = field<uint32_t>(in_edi, 0x8);
            t43 = gmem<uint32_t>(in_edi);
            t44 = field<uint32_t>(in_edi, 0x4);
            v_mBC = _fp1;
            _fp2 = 1.0;
            v_mA8 = t43;
            v_mB8 = _fp2;
            v_mA4 = t44;
            v_mA0 = t42;
            v_mB4 = _fp1;
            v_m84 = _fp1;
            v_mAC = 1;
            v_m90 = _fp1;
            v_m8C = _fp2;
            v_m88 = _fp1;
            v_m80 = 1;
            goto L_0087302C;
        }
        _fp0 = field<uint32_t>(in_edi, 0x10);
        _fp1 = field<uint32_t>(a0, 0x4);
        fpu_sw = fcompare(_fp1, _fp0);
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_0087302A;
        _ft0 = _ft0 + 7 & 7;
        _fp2 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp0 = field<uint32_t>(a0, 0x4);
        _fp0 = _fp0 - field<uint32_t>(in_edi, 0x4);
        _fp1 = 1.0;
        _fp2 = _fp1 / _fp2;
        v_mAC = 1;
        _fp2 = _fp2 * _fp0;
        v_mC0 = _fp2;
        _fp3 = _fp2;
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp3);
        r45 = sub_0040F960(frame - 0xC8, a0);
        sub_0040F9C0(r45, in_edi);
        _fp0 = 0.0;
        t47 = v_mBC;
        v_mBC = _fp0;
        _fp1 = 1.0;
        t48 = v_mB4;
        t49 = v_mB8;
        v_mB8 = _fp1;
        v_mA8 = t47;
        v_mA4 = t49;
        v_mB4 = _fp0;
        _fp2 = v_mCC;
        v_mA0 = t48;
        _fp3 = v_mC8;
        _fp4 = v_mC4;
        _fp5 = _fp2;
        v_m90 = _fp0;
        _fp2 = _fp2 * _fp5;
        v_m8C = _fp1;
        _fp6 = _fp3;
        v_m88 = _fp0;
        _fp3 = _fp3 * _fp6;
        _fp3 = _fp3 + _fp2;
        _fp7 = _fp4;
        _fp4 = _fp4 * _fp7;
        _fp4 = _fp4 + _fp3;
        v_mD0 = _fp4;
        _fp8 = _fp4;
        gmem<uint32_t>(esp_after_call25 + -4) = f2u(_fp8);
        sub_00410120(_fp0, _fp0);
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp0 = _fp0 * _fp2;
        v_m80 = 1;
        v_m84 = _fp0;
    } else {
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    }
    sub_006441D0();
    return sub_008C68A1(g_00A57ABC);
    L_0087302A:;
    L_0087302C:;
}
    }
}
