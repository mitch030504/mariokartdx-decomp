// ---------------------------------------------------------------------------
// StandardMemoryAllocator.cpp - reconstructed glue sources, group "StandardMemoryAllocator" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/StandardMemoryAllocator.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x008A6570 - StandardMemoryAllocator__dtor_delete_00A16954
// symbol-map: class StandardMemoryAllocator, confirmed, thiscall, 8 args
// vtable slot 1 of StandardMemoryAllocator (RTTI vftable 0xa16954)
// @lift 008A6570
// @branches 0
// @indirect 0
// @calls 00830CA0
uint32_t StandardMemoryAllocator__dtor_delete_00A16954(uint32_t a1, uint32_t a0)
{
    uint64_t _p = guest_undefined();
    (void)a0;
    return sub_00830CA0(_p, _p, a1);
}
// 0x008A65A0 - StandardMemoryAllocator__vslot2_00A16954
// symbol-map: class StandardMemoryAllocator, confirmed, stdcall, 8 args
// vtable slot 2 of StandardMemoryAllocator (RTTI vftable 0xa16954)
// @lift 008A65A0
// @branches 1
// @indirect 1
uint32_t StandardMemoryAllocator__vslot2_00A16954(uint32_t a1, uint32_t a0)
{
    (void)a1;
    if (a0 != 0) {
        --g_00EAF02C;
        free();
    }
    return guest_undefined();
}
// 0x008A65C0 - StandardMemoryAllocator__vslot3_00A16954
// symbol-map: class StandardMemoryAllocator, confirmed, stdcall, 4 args
// vtable slot 3 of StandardMemoryAllocator (RTTI vftable 0xa16954)
// @lift 008A65C0
// @branches 0
// @indirect 0
uint32_t StandardMemoryAllocator__vslot3_00A16954()
{
    return 0x7FFFFFFF;
}
    }
}
