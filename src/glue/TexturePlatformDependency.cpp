// ---------------------------------------------------------------------------
// TexturePlatformDependency.cpp - reconstructed glue sources, group "TexturePlatformDependency" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/TexturePlatformDependency.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x008AAE10 - TexturePlatformDependency__vtable_init_008AAE10
// symbol-map: class TexturePlatformDependency, confirmed, cdecl
// installs the TexturePlatformDependency vtable 0xa16ea4 (constructor/destructor)
// @lift 008AAE10
// @this ecx
// @branches 0
// @indirect 0
uint32_t sub_008AAE10(uint32_t self)
{
    gmem<uint32_t>(self) = 0xA16EA4;
    return guest_undefined();
}
// 0x008AAE20 - TexturePlatformDependency__vtable_init_008AAE20
// symbol-map: class TexturePlatformDependency, confirmed, thiscall, 4 args
// installs the TexturePlatformDependency vtable 0xa16ea4 (constructor/destructor)
// @lift 008AAE20
// @this ecx
// @branches 1
// @indirect 1
uint32_t sub_008AAE20(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)a2;
    gmem<uint32_t>(self) = 0xA16EA4;
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
    }
}
