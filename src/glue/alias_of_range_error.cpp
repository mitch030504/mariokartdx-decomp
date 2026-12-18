// ---------------------------------------------------------------------------
// alias_of_range_error.cpp - reconstructed glue sources, group "alias_of_range_error" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/alias_of_range_error.h"
#include "mkdx/glue/range_error.h"
namespace mkdx {
    namespace glue {
// 0x0074CBE0 - alias_of_range_error__vtable_init_0074D430_0074CBE0
// symbol-map: confirmed, stdcall, 4 args
// single-call wrapper around range_error__vtable_init_0074D430
// @lift 0074CBE0
// @this ecx
// @branches 2
// @indirect 0
// @calls 0074D430
uint32_t sub_0074CBE0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t a4, uint32_t a0)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t v_m8;
    (void)self;
    (void)a4;
    (void)a0;
    v_m8 = 0;
    if (gmem<uint16_t>(in_eax) != 0) {
        do {
        } while (field<uint16_t>(ecx_unk, 0x2) != 0);
    }
    sub_0074D430(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), in_esi, in_eax);
    return in_esi;
}
    }
}
