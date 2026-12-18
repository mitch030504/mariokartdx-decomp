// ---------------------------------------------------------------------------
// alias_of_ParameterAccessorConditional.cpp - reconstructed glue sources, group "alias_of_ParameterAccessorConditional" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/alias_of_ParameterAccessorConditional.h"
namespace mkdx {
    namespace glue {
// 0x0088D4B0 - alias_of_ParameterAccessorConditional__helper_00886CD0_0088D4B0
// symbol-map: confirmed, thiscall
// single-call wrapper around ParameterAccessorConditional__helper_00886CD0
// @lift 0088D4B0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00886CD0
uint32_t sub_0088D4B0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t a3)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t14;
    uint32_t eax_unk = guest_undefined();
    uint32_t v_mC;
    uint32_t v_m8;
    (void)a3;
    if (in_eax >= field<uint32_t>(self, 0x34)) {
        v_mC = 0;
        v_m8 = 0;
        gmem<uint32_t>(in_esi) = 0;
        field<uint32_t>(in_esi, 0x4) = 0;
        sub_00886CD0(frame - 8);
        return in_esi;
    }
    t14 = gmem<uint32_t>(field<uint32_t>(self, 0x38) + in_eax * 8 + 4);
    gmem<uint32_t>(in_esi) = gmem<uint32_t>(field<uint32_t>(self, 0x38) + in_eax * 8);
    field<uint32_t>(in_esi, 0x4) = t14;
    if (t14 != 0) {
        ++gmem<uint32_t>(eax_unk);
    }
    return in_esi;
}
    }
}
