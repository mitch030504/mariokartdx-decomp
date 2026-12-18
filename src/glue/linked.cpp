// ---------------------------------------------------------------------------
// linked.cpp - reconstructed glue sources, group "linked" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/linked.h"
namespace mkdx {
    namespace glue {
// 0x00806BD0 - linked_list_set_state_3_00806BD0
// symbol-map: confirmed
// Finds a node by key and sets its state word to 3.
// @lift 00806BD0
// @this ecx
// @branches 4
// @indirect 0
uint32_t linked_list_set_state_3_00806BD0(uint32_t in_eax, uint32_t self)
{
    uint32_t eax_unk = guest_undefined();
    if (self != 0) {
        if (field<uint32_t>(in_eax, 0x38) == 0) goto L_00806BF3;
        L_00806BE0:;
        if (self != field<uint32_t>(eax_unk, 0x4)) {
            if (field<uint32_t>(eax_unk, 0x10) != 0) goto L_00806BE0;
    return guest_undefined();
        }
        gmem<uint32_t>(eax_unk) = 3;
    }
    return guest_undefined();
    L_00806BF3:;
}
// 0x008071D0 - linked_list_find_by_key_008071D0
// symbol-map: confirmed
// Finds a list node whose key field equals this+0xC.
// @lift 008071D0
// @this ecx
// @branches 3
// @indirect 0
uint32_t linked_list_find_by_key_008071D0(uint32_t self)
{
    uint32_t eax_unk = guest_undefined();
    if (gmem<uint32_t>(self) != 0) {
        do {
            if (field<uint32_t>(eax_unk, 0x4) == field<uint32_t>(self, 0xc)) goto L_008071EE;
        } while (field<uint32_t>(eax_unk, 0x14) != 0);
    }
    L_008071EE:;
    return guest_undefined();
}
    }
}
