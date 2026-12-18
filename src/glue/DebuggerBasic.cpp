// ---------------------------------------------------------------------------
// DebuggerBasic.cpp - reconstructed glue sources, group "DebuggerBasic" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/DebuggerBasic.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00873460 - DebuggerBasic__vtable_init_00873460
// symbol-map: class DebuggerBasic, confirmed, thiscall, 4 args
// installs the DebuggerBasic vtable 0xa13ab8 (constructor/destructor)
// @lift 00873460
// @this ecx
// @branches 1
// @indirect 1
uint32_t sub_00873460(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)a2;
    gmem<uint32_t>(self) = 0xA13AB8;
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
    }
}
