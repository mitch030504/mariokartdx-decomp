// ---------------------------------------------------------------------------
// error_category.cpp - reconstructed glue sources, group "error_category" (7 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/error_category.h"
namespace mkdx {
    namespace glue {
// 0x008B2E3A - table_dispatch_008B2E3A
// symbol-map: class error_category, likely, thiscall, 8 args
// address appears in a run of function pointers (indirect dispatch table)
// @lift 008B2E3A
// @this ecx
// @branches 0
// @indirect 0
uint32_t table_dispatch_008B2E3A(uint32_t self, uint32_t in_edi, uint32_t a0, uint32_t a1)
{
    (void)in_edi;
    gmem<uint32_t>(a0) = a1;
    field<uint32_t>(a0, 0x4) = self;
    return a0;
}
// 0x008B2E4E - table_dispatch_008B2E4E
// symbol-map: class error_category, likely, thiscall, 8 args
// address appears in a run of function pointers (indirect dispatch table)
// @lift 008B2E4E
// @this ecx
// @branches 0
// @indirect 1
// @calls 008B2E19
uint32_t table_dispatch_008B2E4E(uint32_t self, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r3;
    (void)in_edi;
    r3 = invoke(gmem<uint32_t>(gmem<uint32_t>(self) + 12), frame - 8, a0, a1, self, self, a4);
    return sub_008B2E19(r3);
}
// 0x008B2E6F - table_dispatch_008B2E6F
// symbol-map: class error_category, likely, thiscall, 8 args
// address appears in a run of function pointers (indirect dispatch table)
// @lift 008B2E6F
// @this ecx
// @branches 2
// @indirect 0
uint32_t table_dispatch_008B2E6F(uint32_t self, uint32_t in_edi, uint32_t a0, uint32_t a1)
{
    (void)in_edi;
    if (self != field<uint32_t>(a0, 0x4)) {
        if (gmem<uint32_t>(a0) != a1) goto L_008B2E88;
    }
    return guest_undefined();
    L_008B2E88:;
}
// 0x008B2EA2 - error_category__dtor_delete_008B2EA2
// symbol-map: class error_category, confirmed, thiscall, 4 args
// destroying destructor: installs the error_category vtable and frees (operator delete)
// @lift 008B2EA2
// @this ecx
// @branches 1
// @indirect 0
// @calls 00830D00
uint32_t error_category__dtor_delete_008B2EA2(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    gmem<uint32_t>(self) = 0x944684;
    if ((a0 & 1) != 0) {
        sub_00830D00(self, self);
    }
    return self;
}
// 0x00942ED8 - error_category__vtable_init_00942ED8
// symbol-map: class error_category, confirmed, cdecl
// installs the error_category vtable 0x944684 (constructor/destructor)
// @lift 00942ED8
// @branches 0
// @indirect 0
uint32_t sub_00942ED8()
{
    g_00A57150 = 0x944684;
    return guest_undefined();
}
// 0x00942EE3 - error_category__vtable_init_00942EE3
// symbol-map: class error_category, confirmed, cdecl
// installs the error_category vtable 0x944684 (constructor/destructor)
// @lift 00942EE3
// @branches 0
// @indirect 0
uint32_t sub_00942EE3()
{
    g_00A57158 = 0x944684;
    return guest_undefined();
}
// 0x00942EEE - error_category__vtable_init_00942EEE
// symbol-map: class error_category, confirmed, cdecl
// installs the error_category vtable 0x944684 (constructor/destructor)
// @lift 00942EEE
// @branches 0
// @indirect 0
uint32_t sub_00942EEE()
{
    g_00A57160 = 0x944684;
    return guest_undefined();
}
    }
}
