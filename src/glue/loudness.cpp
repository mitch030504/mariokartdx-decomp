// ---------------------------------------------------------------------------
// loudness.cpp - reconstructed glue sources, group "loudness" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/loudness.h"
namespace mkdx {
    namespace glue {
// 0x008F0090 - loudness_meter_init_008F0090
// symbol-map: confirmed
// initialises the ITU-R BS.1770 loudness-meter state at 0xEC38C8
// @lift 008F0090
// @branches 0
// @indirect 0
// @calls 008B2680, 008C6F7E
uint32_t loudness_meter_init_008F0090(uint32_t in_esi)
{
    uint32_t esp_after_call4 = guest_undefined();
    uint32_t t8;
    uint32_t r10;
    sub_008B2680(in_esi);
    t8 = gmem<uint32_t>(esp_after_call4 + 12);
    g_00EC38CC = gmem<uint32_t>(esp_after_call4 + 8);
    g_00EC38C8 = t8;
    sub_008C6F7E(t8, 0xEC38E8, 0, 0x60);
    r10 = sub_008C6F7E(0xEC3948, 0, 0x30);
    g_00EC38D0 = 0;
    g_00EC38D4 = 0;
    return r10;
}
    }
}
