// ---------------------------------------------------------------------------
// clDataProcesser.cpp - reconstructed glue sources, group "clDataProcesser" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clDataProcesser.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00854EC0 - clDataProcesser__vslot2_00A11800
// symbol-map: class clDataProcesser, confirmed, stdcall, 4 args
// vtable slot 2 of clDataProcesser (RTTI vftable 0xa11800)
// @lift 00854EC0
// @branches 1
// @indirect 2
uint32_t clDataProcesser__vslot2_00A11800(uint32_t in_esi, uint32_t a1, uint32_t a0)
{
    (void)in_esi;
    (void)a1;
    if ((int32_t)field<uint32_t>(a0, 0xc) < 0) {
        invoke(field<uint32_t>(a0, 0x4), field<uint32_t>(a0, 0x8), 1);
    }
    --g_00EAF02C;
    free(a0);
    return 0;
}
// 0x00854F00 - clDataProcesser__dtor_00A11800
// symbol-map: class clDataProcesser, confirmed, stdcall, 12 args
// vtable slot 0 of clDataProcesser (RTTI vftable 0xa11800)
// @lift 00854F00
// @branches 0
// @indirect 1
uint32_t clDataProcesser__dtor_00A11800(uint32_t in_esi, uint32_t a1, uint32_t a0)
{
    uint32_t r2;
    r2 = invoke(field<uint32_t>(a0, 0x4), field<uint32_t>(a0, 0x8), 0, in_esi, a1);
    field<uint32_t>(a0, 0xc) = r2;
    return r2;
}
// 0x00854F20 - clDataProcesser__vtable_init_00854F20
// symbol-map: class clDataProcesser, confirmed, stdcall, 8 args
// installs the clDataProcesser vtable 0xa11800 (constructor/destructor)
// @lift 00854F20
// @branches 1
// @indirect 1
// @calls 00830CA0
uint32_t sub_00854F20(uint32_t a2, uint32_t a1)
{
    uint32_t r7;
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    r7 = sub_00830CA0(0x10, a2);
    if (r7 == 0) {
        gmem<uint32_t>(eax_unk) = 0xA11800;
        field<uint32_t>(eax_unk, 0x4) = 0x85E2D0;
        field<uint32_t>(eax_unk, 0x8) = a1;
        field<uint32_t>(eax_unk, 0xc) = 0x80004005;
    }
    return invoke(field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xc), field<uint32_t>(ebp_unk, 0x8), 0xA9F484, eax_unk, 0, 0);
}
    }
}
