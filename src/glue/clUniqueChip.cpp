// ---------------------------------------------------------------------------
// clUniqueChip.cpp - reconstructed glue sources, group "clUniqueChip" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clUniqueChip.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x0064B010 - clUniqueChip__vtable_init_0064B010
// symbol-map: class clUniqueChip, confirmed, thiscall, 4 args
// installs the clUniqueChip vtable 0x9be34c (constructor/destructor)
// @lift 0064B010
// @this ecx
// @branches 1
// @indirect 1
uint32_t sub_0064B010(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)a2;
    gmem<uint32_t>(self) = 0x9BE34C;
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
    }
}
