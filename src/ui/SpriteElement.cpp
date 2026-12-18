// ---------------------------------------------------------------------------
// SpriteElement.cpp - reconstructed runtime sources, group "SpriteElement" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/SpriteElement.h"
namespace mkdx {
    namespace ui {
// 0x0089C740 - SpriteElement__vslot2_00A1657C
// @lift 0089C740
// @this ecx
// @branches 0
// @indirect 0
uint32_t SpriteElement__vslot2_00A1657C(uint32_t self)
{
    double _fp0;
    _fp0 = field<uint32_t>(field<uint32_t>(self, 0x28), 0x54);
    return field<uint32_t>(self, 0x28);
}
    }
}
