// ---------------------------------------------------------------------------
// interface.cpp - reconstructed glue sources, group "interface" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/interface.h"
namespace mkdx {
    namespace glue {
// 0x00775CB0 - interface_slot58_forward_00775CB0
// symbol-map: likely
// Forwards its two stack arguments to vtable+0x14 of the interface at this+0x44->+0x58 (ret 8).
// @lift 00775CB0
// @branches 0
// @indirect 1
uint32_t interface_slot58_forward_00775CB0(uint32_t in_eax, uint32_t a3, uint32_t a0, uint32_t a1)
{
    return invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x44), 0x58), 0x14), a0, a1, a3);
}
// 0x00800130 - interface_vtable18_forward_00800130
// symbol-map: likely
// Forwards its single argument to vtable+0x18 of the interface reached through
//   this+0xC04->+0x44.
// @lift 00800130
// @branches 0
// @indirect 1
uint32_t interface_vtable18_forward_00800130(uint32_t in_eax, uint32_t a2, uint32_t a0)
{
    return invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0xc04), 0x44), 0x58), 0x18), a0, a2);
}
    }
}
