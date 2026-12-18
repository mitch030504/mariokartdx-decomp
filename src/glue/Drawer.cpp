// ---------------------------------------------------------------------------
// Drawer.cpp - reconstructed glue sources, group "Drawer" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/Drawer.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00889EB0 - Drawer__vtable_init_00889EB0
// symbol-map: class Drawer, confirmed, thiscall, 4 args
// installs the Drawer vtable 0xa1478c (constructor/destructor)
// @lift 00889EB0
// @this ecx
// @branches 1
// @indirect 1
uint32_t sub_00889EB0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)a2;
    gmem<uint32_t>(self) = 0xA1478C;
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x0088EDF0 - Drawer__vtable_init_0088EDF0
// symbol-map: class Drawer, confirmed, cdecl
// installs the Drawer vtable 0xa1478c (constructor/destructor)
// @lift 0088EDF0
// @this ecx
// @branches 0
// @indirect 0
uint32_t sub_0088EDF0(uint32_t self)
{
    gmem<uint32_t>(self) = 0xA1478C;
    return guest_undefined();
}
// 0x00942E50 - Drawer__vtable_init_00942E50
// symbol-map: class Drawer, confirmed, cdecl
// installs the Drawer vtable 0xa1478c (constructor/destructor)
// @lift 00942E50
// @branches 0
// @indirect 0
uint32_t sub_00942E50()
{
    g_00EC51D8 = 0xA1478C;
    return guest_undefined();
}
// 0x00942E60 - Drawer__vtable_init_00942E60
// symbol-map: class Drawer, confirmed, cdecl
// installs the Drawer vtable 0xa1478c (constructor/destructor)
// @lift 00942E60
// @branches 0
// @indirect 0
uint32_t sub_00942E60()
{
    g_00EC51D0 = 0xA1478C;
    return guest_undefined();
}
// 0x00942E70 - Drawer__vtable_init_00942E70
// symbol-map: class Drawer, confirmed, cdecl
// installs the Drawer vtable 0xa1478c (constructor/destructor)
// @lift 00942E70
// @branches 0
// @indirect 0
uint32_t sub_00942E70()
{
    g_00EC51D4 = 0xA1478C;
    return guest_undefined();
}
    }
}
