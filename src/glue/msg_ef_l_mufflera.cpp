// ---------------------------------------------------------------------------
// msg_ef_l_mufflera.cpp - reconstructed glue sources, group "msg_ef_l_mufflera" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/msg_ef_l_mufflera.h"
namespace mkdx {
    namespace glue {
// 0x00669D00 - msg_ef_l_mufflera__helper_00669D00
// symbol-map: likely
// Muffler effect message helper over fields +0x6C..+0xCC.
// @lift 00669D00
// @branches 4
// @indirect 0
uint32_t sub_00669D00(uint32_t in_eax)
{
    uint32_t fpu_top = guest_undefined();
    uint32_t t16;
    uint32_t t19;
    uint32_t t18;
    uint32_t fpu_sw;
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t v_m18_unk = guest_undefined();
    uint32_t __pf__ = guest_undefined();
    uint32_t v_m8;
    uint32_t v_mC;
    uint32_t v_m18;
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp4;
    double _fp5;
    double _fp6;
    double _fp8;
    double _fp7;
    double _fp9;
    _ft0 = fpu_top;
    _fp0 = u2f(g_00EAFF48);
    t16 = gmem<uint32_t>(gmem<uint32_t>(in_eax) + 0xCC);
    v_m8 = _fp0;
    _fp1 = _fp0;
    _fp2 = gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(t16) + 0x74) + 4);
    _fp2 = _fp1 - _fp2;
    _fp1 = _fp1 / _fp2;
    t18 = gmem<uint32_t>(t16);
    t19 = gmem<uint32_t>(gmem<uint32_t>(t16) + 0x6C);
    v_mC = _fp1;
    _fp3 = field<uint32_t>(t19, 0x4e0);
    _fp3 = _fp3 * field<uint32_t>(t18, 0x72c);
    v_m8 = _fp3;
    _fp4 = _fp3;
    _fp4 = _fp4 / g_00A17CB0;
    _fp5 = 1.0;
    _fp4 = _fp5 - _fp4;
    v_m8 = _fp4;
    _fp6 = _fp4;
    _fp6 = _fp6 * g_00A177D8;
    v_m8 = _fp6;
    _fp7 = 1.0;
    _fp8 = _fp6;
    fpu_sw = fcompare(_fp8, _fp7);
    _fp9 = 0.0;
    if (((uint8_t)((t18 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
        _ft0 = _ft0 + 5 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 2 & 7) * 4);
        _fp1 = _fp0;
        v_m18 = _fp2;
    } else {
        _ft0 = _ft0 + 5 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
        fpu_sw = fcompare(_fp0, _fp1);
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
            _ft0 = _ft0 + 5 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = _fp0;
            v_m18 = _fp1;
        } else {
            _ft0 = _ft0 + 5 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            v_m18 = _fp1;
        }
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
    }
    _ft0 = _ft0 + 1 & 7;
    _fp2 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp0 = v_m18_unk;
    _fp0 = _fp0 * _fp1;
    v_mC = _fp0;
    _fp1 = _fp0;
    fpu_sw = fcompare(_fp1, _fp2);
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        L_00669D9E:;
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp1 = _fp0;
        v_m18 = _fp1;
        _fp2 = _fp1;
    return guest_undefined();
    }
    _ft0 = _ft0 + 7 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 2 & 7) * 4);
    _fp1 = _fp0;
    fpu_sw = fcompare(_fp1, _fp2);
    if (__pf__) goto L_00669D9E;
    _ft0 = _ft0 + 1 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
    v_m18 = _fp1;
    _fp2 = _fp1;
    return (eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF;
}
    }
}
