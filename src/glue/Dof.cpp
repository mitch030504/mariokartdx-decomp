// ---------------------------------------------------------------------------
// Dof.cpp - reconstructed glue sources, group "Dof" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/Dof.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x0089CCA0 - Dof__vtable_init_0089CCA0
// symbol-map: class Dof, confirmed, thiscall, 4 args
// installs the Dof vtable 0xa1658c (constructor/destructor)
// @lift 0089CCA0
// @this ecx
// @branches 1
// @indirect 1
// @calls 0089CCE0
uint32_t sub_0089CCA0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    gmem<uint32_t>(self) = 0xA1658C;
    sub_0089CCE0(guest_undefined(), self, guest_undefined(), in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x0089CCE0 - Dof__helper_0089CCE0
// symbol-map: likely, cdecl
// helper with a Dof plurality among named callers (1/2)
// @lift 0089CCE0
// @this ecx
// @branches 6
// @indirect 6
uint32_t sub_0089CCE0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t a0, uint32_t a1)
{
    uint32_t t17;
    (void)self;
    (void)in_esi;
    (void)a0;
    (void)a1;
    if (field<uint32_t>(in_eax, 0x1c) != 0) {
        t17 = field<uint32_t>(in_eax, 0x1c);
        g_00EC2B28 -= field<uint32_t>(field<uint32_t>(in_eax, 0x1c), 0xfffffff0);
        invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EC2B50) + 8), t17 - 0x10, 0);
    }
    if (field<uint32_t>(in_eax, 0x4) != 0) {
        invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EC2B68) + 8), field<uint32_t>(in_eax, 0x4));
    }
    if (field<uint32_t>(in_eax, 0x8) != 0) {
        invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EC2B68) + 0x38), field<uint32_t>(in_eax, 0x8));
    }
    if (field<uint32_t>(in_eax, 0xc) != 0) {
        invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EC2B68) + 0x38), field<uint32_t>(in_eax, 0xc));
    }
    if (field<uint32_t>(in_eax, 0x10) != 0) {
        invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EC2B68) + 0x38), field<uint32_t>(in_eax, 0x10));
    }
    if (field<uint32_t>(in_eax, 0x14) != 0) {
        invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EC2B68) + 0x38), field<uint32_t>(in_eax, 0x14));
    }
    return guest_undefined();
}
    }
}
