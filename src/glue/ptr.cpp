// ---------------------------------------------------------------------------
// ptr.cpp - reconstructed glue sources, group "ptr" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/ptr.h"
namespace mkdx {
    namespace glue {
// 0x00724180 - ptr_array_release_0x20_00724180
// symbol-map: confirmed
// Destroys and nulls each non-null object in a 0x20-stride array.
// @lift 00724180
// @branches 3
// @indirect 1
uint32_t ptr_array_release_0x20_00724180(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    (void)in_esi;
    if (in_eax != in_edi) {
        do {
            if (gmem<uint32_t>(esi_unk) != 0) {
                invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk)), 1);
                gmem<uint32_t>(esi_unk) = 0;
            }
        } while (esi_unk + 0x20 != in_edi);
    }
    return guest_undefined();
}
    }
}
