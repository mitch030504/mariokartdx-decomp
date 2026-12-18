// ---------------------------------------------------------------------------
// ParameterAccessorSimple.cpp - reconstructed glue sources, group "ParameterAccessorSimple" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/ParameterAccessorSimple.h"
namespace mkdx {
    namespace glue {
// 0x00883610 - ParameterAccessorSimple__dtor_delete_00A144C4
// symbol-map: class ParameterAccessorSimple, confirmed, thiscall
// vtable slot 1 of ParameterAccessorSimple (RTTI vftable 0xa144c4)
// @lift 00883610
// @this ecx
// @branches 0
// @indirect 1
uint32_t ParameterAccessorSimple__dtor_delete_00A144C4(uint32_t self)
{
    return invoke(field<uint32_t>(field<uint32_t>(self, 0x8), 0x18), field<uint32_t>(self, 0xc));
}
// 0x00883630 - ParameterAccessorSimple__vslot4_00A144C4
// symbol-map: class ParameterAccessorSimple, confirmed, thiscall
// vtable slot 4 of ParameterAccessorSimple (RTTI vftable 0xa144c4)
// @lift 00883630
// @this ecx
// @branches 0
// @indirect 1
uint32_t ParameterAccessorSimple__vslot4_00A144C4(uint32_t self)
{
    return invoke(field<uint32_t>(field<uint32_t>(self, 0x8), 0xc), field<uint32_t>(self, 0xc));
}
    }
}
