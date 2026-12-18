// ---------------------------------------------------------------------------
// IndexBufferPlatformDependency.cpp - reconstructed glue sources, group "IndexBufferPlatformDependency" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/IndexBufferPlatformDependency.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x008AACD0 - IndexBufferPlatformDependency__vtable_init_008AACD0
// symbol-map: class IndexBufferPlatformDependency, confirmed, cdecl
// installs the IndexBufferPlatformDependency vtable 0xa16e8c (constructor/destructor)
// @lift 008AACD0
// @this ecx
// @branches 0
// @indirect 0
uint32_t sub_008AACD0(uint32_t self)
{
    gmem<uint32_t>(self) = 0xA16E8C;
    return guest_undefined();
}
// 0x008AACE0 - IndexBufferPlatformDependency__vtable_init_008AACE0
// symbol-map: class IndexBufferPlatformDependency, confirmed, thiscall, 4 args
// installs the IndexBufferPlatformDependency vtable 0xa16e8c (constructor/destructor)
// @lift 008AACE0
// @this ecx
// @branches 1
// @indirect 1
uint32_t sub_008AACE0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)a2;
    gmem<uint32_t>(self) = 0xA16E8C;
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
    }
}
