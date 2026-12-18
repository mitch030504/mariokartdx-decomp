// ---------------------------------------------------------------------------
// clCollaborationPopupAnimation.cpp - reconstructed runtime sources, group "clCollaborationPopupAnimation" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clCollaborationPopupAnimation.h"
namespace mkdx {
    namespace ui {
// 0x00783240 - clCollaborationPopupAnimation__dtor_delete_009F716C
// @lift 00783240
// @this ecx
// @branches 1
// @indirect 0
// @calls 00783270
uint32_t clCollaborationPopupAnimation__dtor_delete_009F716C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_00783270(self, guest_undefined(), guest_undefined(), self, in_esi, a2, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x00783270 - clCollaborationPopupAnimation__vtable_init_00783270
// @lift 00783270
// @this ecx
// @branches 0
// @indirect 0
// @calls 00606C50, 0060D900, 00402CD0
uint32_t sub_00783270(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2, uint32_t a3, uint32_t a7, uint32_t a5, uint32_t a6)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t r8;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)a4;
    (void)a2;
    (void)a3;
    (void)a7;
    (void)a5;
    (void)a6;
    g_exceptionList = frame - 12;
    a0 = 0x9F716C;
    v_m8 = 1;
    sub_00606C50(a0 + 0x98, g_00A57ABC ^ frame, in_esi, g_exceptionList, 0x911843, 0xFFFFFFFF, a1);
    v_m8 = 0;
    sub_00606C50(a0 + 0x90);
    a0 = 0x9DAB14;
    v_m8 = 2;
    sub_0060D900(a0 + 0x84);
    v_m8 = 0xFFFFFFFF;
    r8 = sub_00402CD0(a0 + 12);
    g_exceptionList = v_m10;
    return r8;
}
// 0x00783430 - clCollaborationPopupAnimation__vslot2_009F716C
// @lift 00783430
// @this ecx
// @branches 3
// @indirect 0
uint32_t clCollaborationPopupAnimation__vslot2_009F716C(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r7;
    uint32_t r8;
    (void)in_esi;
    if (field<uint8_t>(self, 0x80) == 0) goto L_00783465;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x90), 0x4);
    r7 = invoke(_ct);
    if ((uint8_t)r7 == 0) goto L_00783465;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x98), 0x4);
    r8 = invoke(_ct);
    if ((uint8_t)r8 != 0) {
        return 1;
    }
    return 0;
    L_00783465:;
}
    }
}
