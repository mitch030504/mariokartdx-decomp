// ---------------------------------------------------------------------------
// attract.cpp - reconstructed glue sources, group "attract" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/attract.h"
namespace mkdx {
    namespace glue {
// 0x0061BE70 - attract_play_demo_loader_helper_0061BE70
// symbol-map: likely
// Attract/race demo helper: sets up the ArcadeIo object at 0061BFD0.
// @lift 0061BE70
// @branches 3
// @indirect 0
// @calls 008336F0, 0061BFD0, 0061C390
uint32_t attract_play_demo_loader_helper_0061BE70(uint32_t in_esi, uint32_t in_edi, uint32_t a0)
{
    uint32_t r10;
    uint32_t v_mC;
    uint32_t v_m8;
    (void)in_esi;
    (void)in_edi;
    (void)a0;
    if (field<uint32_t>(g_00EAEEB4, 0x2c) == 0xFFFFFFFF) {
        v_mC = 0;
        v_m8 = 0x3E9;
        r10 = sub_008336F0();
        field<uint32_t>(g_00EAEEB4, 0x2c) = r10;
        g_00A9F294 = r10 ^ 0x75BCD15;
        g_00A9F298 = r10 ^ 0x159A55E5;
        g_00A9F29C = r10 ^ 0x1F123BB5;
        g_00A9F2A0 = r10 ^ 0x5491333;
        g_00EAF480 = 0;
    }
    if (field<uint32_t>(g_00EAEEB4, 0x20) == 1) {
    return sub_0061BFD0();
    }
    if (field<uint32_t>(g_00EAEEB4, 0x20) == 2) {
        sub_0061C390();
    }
    return guest_undefined();
}
    }
}
