// ---------------------------------------------------------------------------
// alias_of_failure.cpp - reconstructed glue sources, group "alias_of_failure" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/alias_of_failure.h"
namespace mkdx {
    namespace glue {
// 0x008351E5 - alias_of_failure__vtable_init_0042A240_008351E5
// symbol-map: confirmed, cdecl
// single-call wrapper around failure__vtable_init_0042A240
// @lift 008351E5
// @branches 3
// @indirect 1
// @calls 0042A240
uint32_t sub_008351E5(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t g_exceptionList;
    (void)in_esi;
    (void)a2;
    if ((in_ebx | 2) != 0) {
        if (gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(in_edi) + 4) + in_edi + 0x38) != 0) goto L_00835201;
        L_00835201:;
        sub_0042A240(gmem<uint32_t>(gmem<uint32_t>(in_edi) + 4) + in_edi, eax_unk, 0);
    }
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    if (gmem<uint32_t>(field<uint32_t>(field<uint32_t>(ebp_unk, 0xffffffe0), 0x4) + field<uint32_t>(ebp_unk, 0xffffffe0) * 1 + 0x38) != 0) {
        invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(ebp_unk, 0xffffffe0), 0x4) + field<uint32_t>(ebp_unk, 0xffffffe0) * 1 + 0x38)) + 8));
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return in_edi;
}
    }
}
