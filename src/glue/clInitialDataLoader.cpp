// ---------------------------------------------------------------------------
// clInitialDataLoader.cpp - reconstructed glue sources, group "clInitialDataLoader" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clInitialDataLoader.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x008014C0 - clInitialDataLoader__vslot6_00A0DEC4
// symbol-map: class clInitialDataLoader, confirmed, cdecl
// vtable slot 6 of clInitialDataLoader (RTTI vftable 0xa0dec4)
// @lift 008014C0
// @branches 0
// @indirect 0
uint32_t clInitialDataLoader__vslot6_00A0DEC4()
{
    return 0xA0DEAC;
}
// 0x008015E0 - clInitialDataLoader__dtor_00A0DEC4
// symbol-map: class clInitialDataLoader, confirmed, thiscall, 4 args
// vtable slot 0 of clInitialDataLoader (RTTI vftable 0xa0dec4)
// @lift 008015E0
// @this ecx
// @branches 1
// @indirect 1
// @calls 00801610
uint32_t clInitialDataLoader__dtor_00A0DEC4(uint32_t self, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    sub_00801610(self, guest_undefined(), guest_undefined(), in_edi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x00801610 - clInitialDataLoader__vtable_init_00801610
// symbol-map: class clInitialDataLoader, confirmed, cdecl
// installs the clInitialDataLoader vtable 0xa0dec4 (constructor/destructor)
// @lift 00801610
// @this ecx
// @branches 5
// @indirect 0
// @calls 005E5CB0
uint32_t sub_00801610(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1)
{
    uint32_t t34;
    uint32_t eax_unk = guest_undefined();
    (void)self;
    (void)in_esi;
    (void)a0;
    (void)a1;
    gmem<uint32_t>(in_edi) = 0xA0DEC4;
    if (field<uint32_t>(in_edi, 0x24) != 0) {
        sub_005E5CB0();
        field<uint32_t>(in_edi, 0x24) = 0;
    }
    t34 = field<uint32_t>(in_edi, 0x4);
    gmem<uint32_t>(in_edi) = 0xA101D0;
    if (gmem<uint32_t>(field<uint32_t>(g_00EC3740, 0x8) + (t34 + t34 * 2) * 4) == in_edi) {
        gmem<uint32_t>(eax_unk) = field<uint32_t>(in_edi, 0x10);
    }
    if (field<uint32_t>(eax_unk, 0x4) == in_edi) {
        field<uint32_t>(eax_unk, 0x4) = field<uint32_t>(in_edi, 0xc);
    }
    if (field<uint32_t>(in_edi, 0xc) != 0) {
        field<uint32_t>(field<uint32_t>(in_edi, 0xc), 0x10) = field<uint32_t>(in_edi, 0x10);
    }
    if (field<uint32_t>(in_edi, 0x10) != 0) {
        field<uint32_t>(field<uint32_t>(in_edi, 0x10), 0xc) = field<uint32_t>(in_edi, 0xc);
    }
    return guest_undefined();
}
    }
}
