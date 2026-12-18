// ---------------------------------------------------------------------------
// destroy.cpp - reconstructed glue sources, group "destroy" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/destroy.h"
namespace mkdx {
    namespace glue {
// 0x008676D0 - destroy_game_window_008676D0
// symbol-map: likely
// Tears the game window down.
// @lift 008676D0
// @branches 3
// @indirect 0
// @calls 0084C070, 0083C9D0
uint32_t destroy_game_window_008676D0(uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a1, uint32_t a3)
{
    uint32_t ebp_unk = guest_undefined();
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    if (a1 == 0x219) {
        if (g_00EC29EC == 0) goto L_008676F9;
        if (gmem<uint32_t>(g_00EC29EC) == 0) goto L_008676F9;
        sub_0084C070(g_00EC29EC);
    }
    return sub_0083C9D0(field<uint32_t>(ebp_unk, 0x8), field<uint32_t>(ebp_unk, 0x8), a1, field<uint32_t>(ebp_unk, 0x10), a3);
    L_008676F9:;
}
    }
}
