// ---------------------------------------------------------------------------
// _Generic_error_category.cpp - reconstructed glue sources, group "_Generic_error_category" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/Generic_error_category.h"
namespace mkdx {
    namespace glue {
// 0x008B2E8E - get_field_008B2E8E
// symbol-map: class _Generic_error_category, likely, thiscall
// body shape: get field at rd32+0x00000004 (no string, import, vtable or doc signal)
// @lift 008B2E8E
// @this ecx
// @branches 0
// @indirect 0
uint32_t get_field_008B2E8E(uint32_t self)
{
    return field<uint32_t>(self, 0x4);
}
// 0x008B2EC4 - table_dispatch_008B2EC4
// symbol-map: class _Generic_error_category, likely, stdcall, 8 args
// address appears in a run of function pointers (indirect dispatch table)
// @lift 008B2EC4
// @this ecx
// @branches 0
// @indirect 0
// @calls 008C6F1E, 00404CA0
uint32_t table_dispatch_008B2EC4(uint32_t self, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1)
{
    uint32_t r3;
    uint32_t v_m8;
    (void)in_edi;
    v_m8 = 0;
    r3 = sub_008C6F1E(self, a1, self, a4);
    sub_00404CA0(a0, r3);
    return a0;
}
    }
}
