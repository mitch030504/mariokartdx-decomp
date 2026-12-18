// ---------------------------------------------------------------------------
// Writer.cpp - reconstructed glue sources, group "Writer" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/Writer.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00895610 - Writer__dtor_00A16250
// symbol-map: class Writer, confirmed, thiscall, 4 args
// vtable slot 0 of Writer (RTTI vftable 0xa16250)
// @lift 00895610
// @this ecx
// @branches 1
// @indirect 1
uint32_t Writer__dtor_00A16250(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)a2;
    gmem<uint32_t>(self) = 0xA16250;
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
    }
}
