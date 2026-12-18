// ---------------------------------------------------------------------------
// alias_of_clCSVObject.cpp - reconstructed glue sources, group "alias_of_clCSVObject" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/alias_of_clCSVObject.h"
#include "mkdx/glue/clCSVObject.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00805B50 - alias_of_clCSVObject__vtable_init_008058F0_00805B50
// symbol-map: confirmed, cdecl
// single-call wrapper around clCSVObject__vtable_init_008058F0
// @lift 00805B50
// @branches 1
// @indirect 3
// @calls 008058F0
uint32_t sub_00805B50(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t arg0 = guest_undefined();
    (void)in_edi;
    EnterCriticalSection(arg0);
    if (field<uint32_t>(in_esi, 0xc) != 0) {
        imp_nbamQrTerminate_YA_AW4nbamQr_retval_t_PAX_Z_652a();
        field<uint32_t>(in_esi, 0xc) = 0;
    }
    LeaveCriticalSection(arg0);
    return sub_008058F0(in_esi, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
}
    }
}
