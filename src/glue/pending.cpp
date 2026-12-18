// ---------------------------------------------------------------------------
// pending.cpp - reconstructed glue sources, group "pending" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/pending.h"
namespace mkdx {
    namespace glue {
// 0x0079A5F0 - pending_anim_flush_sub_0079A5F0
// symbol-map: likely
// Flushes the pending animation index of the sub-object at this+4: if +0x8C is set, issues
//   table 0xA9C6C8[+0x90] to the player at +0x64 (vtable+0x14, mode 2), then resets +0x90 to -1
//   and +0x8C to 0.
// @lift 0079A5F0
// @branches 2
// @indirect 1
uint32_t pending_anim_flush_sub_0079A5F0(uint32_t in_eax, uint32_t in_esi)
{
    uint32_t t6;
    (void)in_esi;
    if (field<uint32_t>(in_eax, 0x4) != 0) {
        if (field<uint8_t>(field<uint32_t>(in_eax, 0x4), 0x8c) == 0) goto L_0079A62D;
        invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x4), 0x64), 0x14), gmem<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x4), 0x90) * 4 + 0xA9C6C8), 2);
        t6 = field<uint32_t>(in_eax, 0x4);
        field<uint32_t>(field<uint32_t>(in_eax, 0x4), 0x90) = 0xFFFFFFFF;
        field<uint8_t>(t6, 0x8c) = 0;
    }
    return guest_undefined();
    L_0079A62D:;
}
// 0x007A3590 - pending_anim_flush_007A3590
// symbol-map: likely
// flushes a pending animation/sound index: if +0x8C is set, looks [ +0x90 ] up in table
//   0xA9C6C8, issues it to the player at +0x64 (vtable +0x14, mode 2), then resets the index to
//   -1 and the flag
// @lift 007A3590
// @branches 1
// @indirect 1
uint32_t pending_anim_flush_007A3590(uint32_t in_esi)
{
    if (field<uint8_t>(in_esi, 0x8c) != 0) {
        invoke(field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14), gmem<uint32_t>(field<uint32_t>(in_esi, 0x90) * 4 + 0xA9C6C8), 2);
        field<uint32_t>(in_esi, 0x90) = 0xFFFFFFFF;
        field<uint8_t>(in_esi, 0x8c) = 0;
    }
    return guest_undefined();
}
    }
}
