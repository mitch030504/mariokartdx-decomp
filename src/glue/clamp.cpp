// ---------------------------------------------------------------------------
// clamp.cpp - reconstructed glue sources, group "clamp" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clamp.h"
namespace mkdx {
    namespace glue {
// 0x006A0A30 - clamp_time_ms_006A0A30
// symbol-map: likely
// Clamps a millisecond value into [min,max] and stores it with a flag cleared.
// @lift 006A0A30
// @this ecx
// @branches 2
// @indirect 0
uint32_t clamp_time_ms_006A0A30(uint32_t in_eax, uint32_t self)
{
    int64_t _p = guest_undefined();
    (void)self;
    if ((int32_t)_p > (int32_t)field<uint32_t>(in_eax, 0x8)) {
        gmem<uint32_t>(in_eax) = field<uint32_t>(in_eax, 0x8);
        field<uint8_t>(in_eax, 0xc) = 0;
        return in_eax;
    }
    if ((int32_t)_p < (int32_t)field<uint32_t>(in_eax, 0x4)) {
        gmem<uint32_t>(in_eax) = field<uint32_t>(in_eax, 0x4);
        field<uint8_t>(in_eax, 0xc) = 0;
        return in_eax;
    }
    gmem<uint32_t>(in_eax) = _p;
    field<uint8_t>(in_eax, 0xc) = 0;
    return in_eax;
}
    }
}
