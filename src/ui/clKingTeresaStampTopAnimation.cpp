// ---------------------------------------------------------------------------
// clKingTeresaStampTopAnimation.cpp - reconstructed runtime sources, group "clKingTeresaStampTopAnimation" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clKingTeresaStampTopAnimation.h"
namespace mkdx {
    namespace ui {
// 0x007A31E0 - clKingTeresaStampTopAnimation__dtor_delete_009FA82C
// @lift 007A31E0
// @this ecx
// @branches 1
// @indirect 0
// @calls 00606C50, 0060D900, 00402CD0
uint32_t clKingTeresaStampTopAnimation__dtor_delete_009FA82C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t ebp_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    g_exceptionList = frame - 12;
    v_m14 = self;
    self = 0x9FA82C;
    v_m8 = 0;
    sub_00606C50(self + 0x8C, g_00A57ABC ^ frame, in_esi, self, g_exceptionList, 0x9119C5, 0xFFFFFFFF, a2);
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
// 0x007A3390 - clKingTeresaStampTopAnimation__vslot2_009FA82C
// @lift 007A3390
// @this ecx
// @branches 3
// @indirect 0
uint32_t clKingTeresaStampTopAnimation__vslot2_009FA82C(uint32_t self)
{
    uint32_t phi1;
    uint32_t _ct;
    uint32_t r4;
    if (field<uint32_t>(self, 0x84) == 0) {
        phi1 = field<uint32_t>(self, 0x84) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(self, 0x84), 0x74) & 0xFF;
    } else {
        phi1 = field<uint32_t>(self, 0x84) & 0xFFFFFF00 | field<uint8_t>(self, 0x80) & 0xFF;
    }
    if ((uint8_t)phi1 == 0) goto L_007A33C0;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x8c), 0x4);
    r4 = invoke(_ct);
    if ((uint8_t)r4 != 0) {
        return 1;
    }
    return 0;
    L_007A33C0:;
}
    }
}
