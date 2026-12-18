// ---------------------------------------------------------------------------
// RenderTexturePlatformDependency.cpp - reconstructed glue sources, group "RenderTexturePlatformDependency" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/RenderTexturePlatformDependency.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x008AA850 - RenderTexturePlatformDependency__vtable_init_008AA850
// symbol-map: class RenderTexturePlatformDependency, confirmed, cdecl
// installs the RenderTexturePlatformDependency vtable 0xa16e7c (constructor/destructor)
// @lift 008AA850
// @this ecx
// @branches 0
// @indirect 0
uint32_t sub_008AA850(uint32_t self)
{
    gmem<uint32_t>(self) = 0xA16E7C;
    return guest_undefined();
}
// 0x008AA860 - RenderTexturePlatformDependency__vtable_init_008AA860
// symbol-map: class RenderTexturePlatformDependency, confirmed, thiscall, 4 args
// installs the RenderTexturePlatformDependency vtable 0xa16e7c (constructor/destructor)
// @lift 008AA860
// @this ecx
// @branches 1
// @indirect 1
uint32_t sub_008AA860(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)a2;
    gmem<uint32_t>(self) = 0xA16E7C;
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
    }
}
