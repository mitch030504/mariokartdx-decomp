// ---------------------------------------------------------------------------
// timer.cpp - reconstructed glue sources, group "timer" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/timer.h"
namespace mkdx {
    namespace glue {
// 0x0060AF30 - timer_init_from_seconds_0060AF30
// symbol-map: likely
// initialises a 0x1C-byte timer from a duration in seconds: stores 4 context dwords, converts
//   seconds to 60 Hz ticks at +0x10, sets remaining +0xC=1.0 (forced when duration <= 0) and
//   state +0x18=1
// @lift 0060AF30
// @this ecx
// @branches 1
// @indirect 0
uint32_t timer_init_from_seconds_0060AF30(uint32_t self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    double _fp1;
    double _fp0;
    double _fp2;
    uint32_t fpu_sw;
    _fp0 = a0;
    _fp1 = g_00A17738;
    _fp1 = _fp1 * _fp0;
    gmem<uint32_t>(self) = a1;
    field<uint32_t>(self, 0x4) = a2;
    field<uint32_t>(self, 0x10) = f2u(_fp1);
    _fp2 = 0.0;
    field<uint32_t>(self, 0x8) = a3;
    field<uint32_t>(self, 0x14) = f2u(_fp2);
    field<uint32_t>(self, 0xc) = a4;
    fpu_sw = fcompare(_fp2, _fp0);
    field<uint16_t>(self, 0x18) = 1;
    field<uint8_t>(self, 0x1a) = (uint8_t)(a4 & 0xFFFFFF00);
    if (((uint8_t)((a3 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) == 0) {
        _fp0 = 1.0;
        field<uint32_t>(self, 0xc) = f2u(_fp0);
    }
    return a3 & 0xFFFF0000 | fpu_sw & 0xFFFF;
}
    }
}
