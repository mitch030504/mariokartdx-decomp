// ---------------------------------------------------------------------------
// alias_of_clDSMovie.cpp - reconstructed runtime sources, group "alias_of_clDSMovie" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/alias_of_clDSMovie.h"
namespace mkdx {
    namespace ui {
// 0x00857170 - alias_of_clDSMovie__helper_00857030_00857170
// @lift 00857170
// @branches 1
// @indirect 0
// @calls 00857030
uint32_t sub_00857170(uint32_t in_eax, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r9;
    (void)in_esi;
    if (field<uint32_t>(in_eax, 0x14) == 0) {
        return field<uint32_t>(in_eax, 0x14) & 0xFFFFFF00;
    }
    _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x14), 0x24);
    invoke(_ct, field<uint32_t>(in_eax, 0x14));
    Sleep(0);
    field<uint32_t>(in_eax, 0x8) = 1;
    r9 = sub_00857030(guest_undefined(), guest_undefined());
    return r9 & 0xFFFFFF00 | 1;
}
    }
}
#include "mkdx/ui/clDSMovie.h"
