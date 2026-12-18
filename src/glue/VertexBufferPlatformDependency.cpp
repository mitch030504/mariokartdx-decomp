// ---------------------------------------------------------------------------
// VertexBufferPlatformDependency.cpp - reconstructed glue sources, group "VertexBufferPlatformDependency" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/VertexBufferPlatformDependency.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x008A8850 - VertexBufferPlatformDependency__vtable_init_008A8850
// symbol-map: class VertexBufferPlatformDependency, confirmed, cdecl
// installs the VertexBufferPlatformDependency vtable 0xa169e4 (constructor/destructor)
// @lift 008A8850
// @this ecx
// @branches 0
// @indirect 0
uint32_t sub_008A8850(uint32_t self)
{
    gmem<uint32_t>(self) = 0xA169E4;
    return guest_undefined();
}
// 0x008A8860 - VertexBufferPlatformDependency__vtable_init_008A8860
// symbol-map: class VertexBufferPlatformDependency, confirmed, thiscall, 4 args
// installs the VertexBufferPlatformDependency vtable 0xa169e4 (constructor/destructor)
// @lift 008A8860
// @this ecx
// @branches 1
// @indirect 1
uint32_t sub_008A8860(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)a2;
    gmem<uint32_t>(self) = 0xA169E4;
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
    }
}
