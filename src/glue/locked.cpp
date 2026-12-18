// ---------------------------------------------------------------------------
// locked.cpp - reconstructed glue sources, group "locked" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/locked.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00805D10 - locked_platform_object_accessor_00805D10
// symbol-map: likely
// Locked accessor for a platform object.
// @lift 00805D10
// @branches 0
// @indirect 2
uint32_t locked_platform_object_accessor_00805D10(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t arg0 = guest_undefined();
    (void)in_esi;
    EnterCriticalSection(arg0);
    field<uint8_t>(in_edi, 0xa) = 0;
    return LeaveCriticalSection(arg0);
}
    }
}
