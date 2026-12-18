// ---------------------------------------------------------------------------
// clAbnmlDajareFrozen.cpp - reconstructed glue sources, group "clAbnmlDajareFrozen" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clAbnmlDajareFrozen.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00642C30 - clAbnmlDajareFrozen__dtor_009BDE7C
// symbol-map: class clAbnmlDajareFrozen, confirmed, thiscall, 4 args
// vtable slot 0 of clAbnmlDajareFrozen (RTTI vftable 0x9bde7c)
// @lift 00642C30
// @this ecx
// @branches 1
// @indirect 1
// @calls 006416E0
uint32_t clAbnmlDajareFrozen__dtor_009BDE7C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    gmem<uint32_t>(self) = 0x9BDE7C;
    sub_006416E0(self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
    }
}
