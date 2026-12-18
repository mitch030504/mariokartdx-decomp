// ---------------------------------------------------------------------------
// DebuggerWindows.cpp - reconstructed runtime sources, group "DebuggerWindows" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/DebuggerWindows.h"
namespace mkdx {
    namespace ui {
// 0x00866DF0 - DebuggerWindows__vtable_init_00866DF0
// @lift 00866DF0
// @branches 1
// @indirect 0
// @calls 008C6AED
uint32_t sub_00866DF0()
{
    uint32_t _ct;
    uint32_t r6;
    if ((g_00EC51DC & 1) == 0) {
        g_00EC51DC |= 1;
        g_00EC5108 = 0;
        g_00EC5104 = 0xA13ADC;
        sub_008C6AED(0x942D50);
    }
    _ct = gmem<uint32_t>(g_00EC5104);
    r6 = invoke(_ct, 0);
    return r6 & 0xFFFFFF00 | 1;
}
    }
}
