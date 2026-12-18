// ---------------------------------------------------------------------------
// field.cpp - reconstructed glue sources, group "field" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/field.h"
namespace mkdx {
    namespace glue {
// 0x0061A680 - field_0x3BC_is_nan_0061A680
// symbol-map: likely
// Returns 1 when the float at +0x3BC is NaN.
// @lift 0061A680
// @branches 1
// @indirect 0
uint32_t field_0x3BC_is_nan_0061A680(uint32_t in_eax)
{
    double _fp1;
    double _fp0;
    uint32_t __pf__ = guest_undefined();
    uint32_t fpu_sw;
    _fp0 = field<uint32_t>(in_eax, 0x3bc);
    _fp1 = 0.0;
    fpu_sw = fcompare(_fp1, _fp0);
    if (__pf__) {
        return 1;
    }
    return 0;
}
// 0x00649160 - field_0x8_lt_0xC_00649160
// symbol-map: likely
// Returns 1 when the float at +8 is below the float at +0xC.
// @lift 00649160
// @branches 1
// @indirect 0
uint32_t field_0x8_lt_0xC_00649160(uint32_t in_eax)
{
    double _fp1;
    double _fp0;
    uint32_t fpu_sw;
    _fp0 = field<uint32_t>(in_eax, 0xc);
    _fp1 = field<uint32_t>(in_eax, 0x8);
    fpu_sw = fcompare(_fp1, _fp0);
    if (((uint8_t)((in_eax & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) {
        return 1;
    }
    return 0;
}
    }
}
