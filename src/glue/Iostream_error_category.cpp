// ---------------------------------------------------------------------------
// _Iostream_error_category.cpp - reconstructed glue sources, group "_Iostream_error_category" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/Iostream_error_category.h"
namespace mkdx {
    namespace glue {
// 0x008B2EE7 - _Iostream_error_category__vslot2_009446DC
// symbol-map: class _Iostream_error_category, confirmed, stdcall, 8 args
// vtable slot 2 of _Iostream_error_category (RTTI vftable 0x9446dc)
// @lift 008B2EE7
// @this ecx
// @branches 1
// @indirect 0
// @calls 008C6F1E, 00404CA0
uint32_t _Iostream_error_category__vslot2_009446DC(uint32_t self, uint32_t in_edi, uint32_t a3, uint32_t a1)
{
    uint32_t ebp_unk = guest_undefined();
    uint32_t v_m8;
    (void)in_edi;
    (void)a3;
    v_m8 = 0;
    if (a1 == 1) {
        sub_008C6F1E(self, a1);
    }
    sub_00404CA0(field<uint32_t>(ebp_unk, 0x8));
    return field<uint32_t>(ebp_unk, 0x8);
}
    }
}
