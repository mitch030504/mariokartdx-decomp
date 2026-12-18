// ---------------------------------------------------------------------------
// clCloneAvatarEntryAnimation.cpp - reconstructed runtime sources, group "clCloneAvatarEntryAnimation" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clCloneAvatarEntryAnimation.h"
namespace mkdx {
    namespace ui {
// 0x0077A280 - clCloneAvatarEntryAnimation__dtor_delete_009F6600
// @lift 0077A280
// @this ecx
// @branches 1
// @indirect 0
// @calls 00606C50, 0060D900, 00402CD0
uint32_t clCloneAvatarEntryAnimation__dtor_delete_009F6600(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t ebp_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    g_exceptionList = frame - 12;
    v_m14 = self;
    self = 0x9F6600;
    v_m8 = 0;
    sub_00606C50(self + 0x98, g_00A57ABC ^ frame, in_esi, self, g_exceptionList, 0x9119C5, 0xFFFFFFFF, a2);
    self = 0x9DAB14;
    v_m8 = 1;
    sub_0060D900(self + 0x84);
    v_m8 = 0xFFFFFFFF;
    sub_00402CD0(self + 12);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return self;
}
    }
}
