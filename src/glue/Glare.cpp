// ---------------------------------------------------------------------------
// Glare.cpp - reconstructed glue sources, group "Glare" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/Glare.h"
#include "mkdx/glue/Dof.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x0089CD80 - Glare__vtable_init_0089CD80
// symbol-map: class Glare, confirmed, thiscall, 4 args
// installs the Glare vtable 0xa16594 (constructor/destructor)
// @lift 0089CD80
// @this ecx
// @branches 1
// @indirect 1
// @calls 0089CCE0
uint32_t sub_0089CD80(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    gmem<uint32_t>(self) = 0xA16594;
    sub_0089CCE0(guest_undefined(), self, guest_undefined(), in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
    }
}
