// ---------------------------------------------------------------------------
// clEndingBack.cpp - reconstructed glue sources, group "clEndingBack" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clEndingBack.h"
namespace mkdx {
    namespace glue {
// 0x007C34E0 - clEndingBack__dtor_00A03C70
// symbol-map: class clEndingBack, confirmed, cdecl
// vtable slot 0 of clEndingBack (RTTI vftable 0xa03c70)
// @lift 007C34E0
// @this ecx
// @branches 1
// @indirect 0
uint32_t clEndingBack__dtor_00A03C70(uint32_t self)
{
    if (field<uint8_t>(self, 0x80) != 0) {
        field<uint8_t>(self, 0x8c) = 1;
    }
    return guest_undefined();
}
// 0x007C3500 - clEndingBack__vslot2_00A03C70
// symbol-map: class clEndingBack, confirmed, thiscall
// vtable slot 2 of clEndingBack (RTTI vftable 0xa03c70)
// @lift 007C3500
// @this ecx
// @branches 0
// @indirect 0
uint32_t clEndingBack__vslot2_00A03C70(uint32_t in_eax, uint32_t self)
{
    return in_eax & 0xFFFFFF00 | field<uint8_t>(self, 0x8c) & 0xFF;
}
    }
}
