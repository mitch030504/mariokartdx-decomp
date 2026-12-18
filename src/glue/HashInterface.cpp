// ---------------------------------------------------------------------------
// HashInterface.cpp - reconstructed glue sources, group "HashInterface" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/HashInterface.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x008A66E0 - HashInterface__dtor_00A16968
// symbol-map: class HashInterface, confirmed, thiscall, 4 args
// vtable slot 0 of HashInterface (RTTI vftable 0xa16968)
// @lift 008A66E0
// @this ecx
// @branches 1
// @indirect 1
uint32_t HashInterface__dtor_00A16968(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)a2;
    gmem<uint32_t>(self) = 0xA16968;
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
    }
}
