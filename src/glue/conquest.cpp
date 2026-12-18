// ---------------------------------------------------------------------------
// conquest.cpp - reconstructed glue sources, group "conquest" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/conquest.h"
namespace mkdx {
    namespace glue {
// 0x00675B00 - conquest_reward_helper_00675B00
// symbol-map: likely
// Conquest-reward helper over the same 0xCC-stride records as 00675A60.
// @lift 00675B00
// @branches 2
// @indirect 0
// @calls 008C6F7E
uint32_t conquest_reward_helper_00675B00(uint32_t in_esi)
{
    uint32_t eax_unk = guest_undefined();
    gmem<uint32_t>(in_esi) = 0;
    sub_008C6F7E(in_esi + 4, 0, 0xC8);
    if (in_esi + 0xCC != in_esi + 0x194) {
        do {
            gmem<uint32_t>(eax_unk) = 6;
        } while (eax_unk + 4 != in_esi + 0x194);
    }
    field<uint32_t>(in_esi, 0x1c0) = 0;
    field<uint32_t>(in_esi, 0x1c4) = 0;
    field<uint32_t>(in_esi, 0x1bc) = 0;
    return 0;
}
    }
}
