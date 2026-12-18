// ---------------------------------------------------------------------------
// ValueAllocator.cpp - reconstructed glue sources, group "ValueAllocator" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/ValueAllocator.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00892C20 - ValueAllocator__vtable_init_00892C20
// symbol-map: class ValueAllocator, confirmed, thiscall, 4 args
// installs the ValueAllocator vtable 0xa161e0 (constructor/destructor)
// @lift 00892C20
// @this ecx
// @branches 1
// @indirect 1
uint32_t sub_00892C20(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)a2;
    gmem<uint32_t>(self) = 0xA161E0;
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x00942E90 - ValueAllocator__vtable_init_00942E90
// symbol-map: class ValueAllocator, confirmed, cdecl
// installs the ValueAllocator vtable 0xa161e0 (constructor/destructor)
// @lift 00942E90
// @branches 0
// @indirect 0
uint32_t sub_00942E90()
{
    g_00EC38A4 = 0xA161E0;
    return guest_undefined();
}
    }
}
