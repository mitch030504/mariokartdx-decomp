// ---------------------------------------------------------------------------
// clBackgroundAnimation.cpp - reconstructed runtime sources, group "clBackgroundAnimation" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clBackgroundAnimation.h"
namespace mkdx {
    namespace ui {
// 0x00775670 - clBackgroundAnimation__dtor_009F6420
// @lift 00775670
// @this ecx
// @branches 3
// @indirect 0
uint32_t clBackgroundAnimation__dtor_009F6420(uint32_t self)
{
    if (field<uint8_t>(self, 0x80) == 0) goto L_007756CE;
    if (g_00EAF498 == 0) goto L_007756CE;
    if ((field<uint32_t>(g_00EAF498, 0x4c) & 0x20000000) != 0) {
        gmem<uint8_t>(gmem<uint32_t>(field<uint32_t>(self, 0x14) + (field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x14), 0x10), 0x5c) * 8 - field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x14), 0x10), 0x5c)) * 8 + 0x8) + 0x40) = (uint8_t)(gmem<uint32_t>(field<uint32_t>(self, 0x14) + (field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x14), 0x10), 0x5c) * 8 - field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x14), 0x10), 0x5c)) * 8 + 0x8) & 0xFFFFFF00 | gmem<uint8_t>(gmem<uint32_t>(field<uint32_t>(self, 0x14) + (field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x14), 0x10), 0x5c) * 8 - field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x14), 0x10), 0x5c)) * 8 + 0x8) + 0x40) == 0 & 0xFF);
    }
    return 0;
    L_007756CE:;
}
    }
}
