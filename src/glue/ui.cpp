// ---------------------------------------------------------------------------
// ui.cpp - reconstructed glue sources, group "ui" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/ui.h"
namespace mkdx {
    namespace glue {
// 0x007713C0 - ui_screen_rect_init_007713C0
// symbol-map: likely
// Initializes a UI element rectangle from g_pScreenSize plus fixed layout defaults.
// @lift 007713C0
// @this ecx
// @branches 2
// @indirect 0
uint32_t ui_screen_rect_init_007713C0(uint32_t self)
{
    uint32_t t11;
    if (gmem<uint32_t>(self) == 0) {
        t11 = field<uint32_t>(g_00EC29C0, 0x4);
        field<uint32_t>(self, 0x14) = field<uint32_t>(g_00EC29C0, 0x4);
        field<uint32_t>(self, 0x18) = field<uint32_t>(g_00EC29C0, 0x8);
        return t11 & 0xFFFFFF00 | 1;
    }
    if (gmem<uint32_t>(self) == 1) {
        field<uint32_t>(self, 0x10) = field<uint32_t>(g_00EC29C0, 0x4);
        field<uint32_t>(self, 0x14) = field<uint32_t>(g_00EC29C0, 0x8);
        field<uint32_t>(self, 0x2c) = 1;
        field<uint32_t>(self, 0x30) = 0;
        field<uint32_t>(self, 0x20) = 0x1C;
        field<uint32_t>(self, 0x18) = 0x3C;
        field<uint32_t>(self, 0x1c) = 1;
        field<uint8_t>(self, 0x58) = 0;
        field<uint32_t>(self, 0x4c) = 0;
    }
    return 1;
}
    }
}
