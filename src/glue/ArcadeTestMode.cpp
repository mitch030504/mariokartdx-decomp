// ---------------------------------------------------------------------------
// ArcadeTestMode.cpp - reconstructed glue sources, group "ArcadeTestMode" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/ArcadeTestMode.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00600EC0 - ArcadeTestMode__vtable_init_00600EC0
// symbol-map: class ArcadeTestMode, confirmed, thiscall, 4 args
// installs the ArcadeTestMode vtable 0x9b54c8 (constructor/destructor)
// @lift 00600EC0
// @this ecx
// @branches 1
// @indirect 2
uint32_t sub_00600EC0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    --g_00EAF02C;
    gmem<uint32_t>(self) = 0x9B54C8;
    free(self);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free();
    }
    return self;
}
// 0x00600F00 - ArcadeTestMode__vtable_init_00600F00
// symbol-map: class ArcadeTestMode, confirmed, thiscall
// installs the ArcadeTestMode vtable 0x9b54c8 (constructor/destructor)
// @lift 00600F00
// @this ecx
// @branches 0
// @indirect 1
uint32_t sub_00600F00(uint32_t self)
{
    --g_00EAF02C;
    gmem<uint32_t>(self) = 0x9B54C8;
    return free(self);
}
    }
}
