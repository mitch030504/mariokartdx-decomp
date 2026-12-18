// ---------------------------------------------------------------------------
// clNowLoading.cpp - reconstructed glue sources, group "clNowLoading" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clNowLoading.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x0079A4F0 - clNowLoading__vtable_init_0079A4F0
// symbol-map: class clNowLoading, confirmed, thiscall, 4 args
// installs the clNowLoading vtable 0x9fa51c (constructor/destructor)
// @lift 0079A4F0
// @this ecx
// @branches 1
// @indirect 1
uint32_t sub_0079A4F0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)a2;
    gmem<uint32_t>(self) = 0x9FA51C;
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
    }
}
