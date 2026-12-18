// ---------------------------------------------------------------------------
// alias_of_clScene.cpp - reconstructed runtime sources, group "alias_of_clScene" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/alias_of_clScene.h"
namespace mkdx {
    namespace ui {
// 0x007E9040 - alias_of_clScene__elapsed_frames_007E9040
// @lift 007E9040
// @branches 1
// @indirect 0
// @calls 007FB820
uint32_t alias_of_clScene__elapsed_frames_007E9040(uint32_t in_esi)
{
    (void)in_esi;
    if (field<uint32_t>(g_00EAEE6C, 0x14) != 0) {
        sub_007FB820();
        return 1;
    }
    return g_00EAEE6C & 0xFFFFFF00 | 1;
}
    }
}
