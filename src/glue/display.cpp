// ---------------------------------------------------------------------------
// display.cpp - reconstructed glue sources, group "display" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/display.h"
namespace mkdx {
    namespace glue {
// 0x0086CA00 - display_manager_get_0086CA00
// symbol-map: likely
// Lazy singleton accessor for the display/device manager at 0xEAF988.
// @lift 0086CA00
// @branches 5
// @indirect 0
// @calls 00830CA0, 0086CA90, 008C6AED, 0083BA30, 0086CB70
uint32_t display_manager_get_0086CA00(uint32_t in_esi, uint32_t a1)
{
    uint32_t r16;
    uint32_t eax_unk = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_mC = guest_undefined();
    uint32_t v_m8 = guest_undefined();
    (void)a1;
    if ((g_00EC5B74 & 1) == 0) {
        g_00EC5B74 |= 1;
        if (g_00EAF988 == 0) {
            r16 = sub_00830CA0(0x44);
            if (r16 == 0) {
                sub_0086CA90(in_esi);
            }
            g_00EAF988 = eax_unk;
        }
        sub_008C6AED(0x942DE0);
    }
    if (g_00EAF988 != 0) {
        if (gmem<uint8_t>(g_00EAF988) != 0) goto L_0086CA83;
        field<uint8_t>(g_00EAF988, 0x34) = 0;
        sub_0083BA30(frame - 8, frame - 8, frame - 4);
        sub_0086CB70(v_mC, v_m8);
    }
    return g_00EAF988;
    L_0086CA83:;
}
    }
}
