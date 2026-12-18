// ---------------------------------------------------------------------------
// alias_of_HitPlane.cpp - reconstructed glue sources, group "alias_of_HitPlane" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/alias_of_HitPlane.h"
#include "mkdx/glue/HitPlane.h"
namespace mkdx {
    namespace glue {
// 0x00741060 - alias_of_HitPlane__helper_007460B0_00741060
// symbol-map: confirmed, cdecl
// single-call wrapper around HitPlane__helper_007460B0
// @lift 00741060
// @branches 0
// @indirect 0
// @calls 007460B0
uint32_t sub_00741060(uint32_t in_esi)
{
    uint32_t t5;
    uint32_t t6;
    uint32_t r7;
    t5 = field<uint32_t>(field<uint32_t>(g_00EAEE84, 0x38), 0x2618);
    t6 = field<uint32_t>(g_00EAEE84, 0x38);
    field<uint8_t>(field<uint32_t>(field<uint32_t>(g_00EAEE84, 0x38), 0x2618), 0x10424) = 1;
    r7 = sub_007460B0(guest_undefined(), t5, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), 0, in_esi);
    field<uint8_t>(field<uint32_t>(t6, 0x2618), 0x10424) = 0;
    return r7;
}
    }
}
