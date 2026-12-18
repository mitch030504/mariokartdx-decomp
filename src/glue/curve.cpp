// ---------------------------------------------------------------------------
// curve.cpp - reconstructed glue sources, group "curve" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/curve.h"
namespace mkdx {
    namespace glue {
// 0x00882B70 - curve_table_lerp_00882B70
// symbol-map: likely
// Samples a piecewise-linear float curve: clamps an index into the 0x28-entry float-pair table
//   at esi, interpolates between neighbours, and falls back to (0x28-index)*3.0 outside;
//   converts with __ftol2.
// @lift 00882B70
// @branches 3
// @indirect 0
// @calls 008F1A20
uint32_t curve_table_lerp_00882B70(uint32_t in_eax, uint32_t in_esi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t fpu_top = guest_undefined();
    uint32_t __pf__ = guest_undefined();
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t r4;
    uint32_t fpu_sw;
    uint32_t a2_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t v_mC;
    uint32_t v_m8;
    double _fp0;
    double _fp2;
    double _fp3;
    double _fp1;
    double _fp4;
    double _fp5;
    (void)in_eax;
    (void)a5;
    _ft0 = fpu_top;
    _fp0 = a2;
    _fp1 = _fp0;
    _fp2 = 0.0;
    _fp3 = _fp2;
    fpu_sw = fcompare(_fp3, _fp1);
    _fp1 = _fp2;
    _fp4 = a1;
    _fp5 = 0.0;
    if (__pf__) {
        _ft0 = _ft0 + 4 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp1 = _fp0;
    } else {
        _ft0 = _ft0 + 4 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
        _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 3 & 7) * 4);
        _fp1 = _fp0;
        _fp1 = _fp1 / _fp2;
    }
    r4 = sub_008F1A20();
    _ft0 = _ft0 + 7 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 + 3 & 7) * 4);
    _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 2 & 7) * 4);
    _fp3 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp1 = _fp0;
    fpu_sw = fcompare(_fp1, _fp2);
    a2 = r4;
    _fp2 = _fp3;
    if (parity8((uint8_t)((r4 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x44)) {
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
        _fp1 = _fp0;
        _fp1 = _fp2;
    } else {
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp3 = gmem<uint32_t>(cpu_st + (_ft0 + 2 & 7) * 4);
        _fp1 = _fp0;
        _fp2 = a2_unk;
        _fp2 = _fp2 * _fp3;
        _fp1 = _fp1 - _fp2;
        _fp3 = _fp1 / _fp3;
    }
    _ft0 = _ft0 + 2 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    a2 = _fp0;
    _fp1 = field<uint32_t>(a0, 0x20);
    a1 = _fp1;
    if ((int32_t)ecx_unk >= 0x28) {
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(in_esi + ecx_unk * 8);
        v_mC = _fp0;
        _fp1 = gmem<uint32_t>(in_esi + ecx_unk * 8 + 8);
        v_m8 = _fp1;
        _fp2 = _fp1;
        _fp3 = _fp0;
        _fp4 = _fp3;
        _fp2 = _fp2 - _fp4;
        _fp5 = _fp0;
        _fp2 = _fp2 * _fp5;
        _fp2 = _fp2 + _fp3;
    } else {
        _ft0 = _ft0 + 1 & 7;
        a2 = 0x28 - ecx_unk;
        _fp0 = 0x28 - ecx_unk;
        _fp0 = _fp0 * g_00A176D8;
    }
    _ft0 = _ft0 + 7 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    a2 = _fp0;
    _fp1 = _fp1 * _fp0;
    a2 = _fp1;
    _fp2 = _fp1;
    return a0;
}
    }
}
