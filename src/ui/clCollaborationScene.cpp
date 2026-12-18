// ---------------------------------------------------------------------------
// clCollaborationScene.cpp - reconstructed runtime sources, group "clCollaborationScene" (9 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clCollaborationScene.h"
namespace mkdx {
    namespace ui {
// 0x007DD090 - clCollaborationScene__vslot6_00A063F4
// @lift 007DD090
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clCollaborationScene__vslot6_00A063F4(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0xb4) == 0) {
        sub_00833670(self, 0xA063A0, in_esi);
    }
    if (field<uint32_t>(self, 0xb8) < 0x10) goto L_007DD0C3;
    L_007DD0C3:;
    return 0;
}
// 0x007DD0D0 - clCollaborationScene__vtable_init_007DD0D0
// @lift 007DD0D0
// @branches 0
// @indirect 0
// @calls 007E89D0, 00783020
uint32_t sub_007DD0D0(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t a3, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    double _fp0 = guest_undefined();
    (void)d0;
    g_exceptionList = frame - 12;
    sub_007E89D0(a0, g_00A57ABC ^ frame, in_esi, in_ebx, g_exceptionList, 0x917D66, 0xFFFFFFFF, a3);
    v_m8 = 0;
    a0 = 0xA063F4;
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    v_m8 = 1;
    sub_00783020(a0 + 0xC0);
    field<uint32_t>(a0, 0x16c) = _fp0;
    field<uint32_t>(a0, 0x160) = 5;
    field<uint32_t>(a0, 0x164) = 5;
    field<uint32_t>(a0, 0x168) = 4;
    field<uint32_t>(a0, 0x170) = 0;
    g_exceptionList = v_m10;
    return a0;
}
// 0x007DD170 - clCollaborationScene__dtor_00A063F4
// @lift 007DD170
// @this ecx
// @branches 1
// @indirect 0
// @calls 007DD1A0
uint32_t clCollaborationScene__dtor_00A063F4(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007DD1A0(self, guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007DD1A0 - clCollaborationScene__vtable_init_007DD1A0
// @lift 007DD1A0
// @this ecx
// @branches 1
// @indirect 0
// @calls 00783270, 007E8F40
uint32_t sub_007DD1A0(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t14;
    uint32_t v_m10 = guest_undefined();
    uint32_t r16;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)a4;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0xA063F4;
    v_m8 = 1;
    sub_00783270(guest_undefined(), guest_undefined(), guest_undefined(), a0 + 0xC0, g_00A57ABC ^ frame, in_esi, g_exceptionList, 0x9160C6, 0xFFFFFFFF, a1);
    if (field<uint32_t>(a0, 0xb8) >= 0x10) {
        t14 = field<uint32_t>(a0, 0xa4);
        --g_00EAF02C;
        free(t14, t14);
    }
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    r16 = sub_007E8F40(a0);
    g_exceptionList = v_m10;
    return r16;
}
// 0x007DD230 - clCollaborationScene__vslot7_00A063F4
// @lift 007DD230
// @this ecx
// @branches 0
// @indirect 0
uint32_t clCollaborationScene__vslot7_00A063F4(uint32_t self)
{
    field<uint16_t>(self, 0x172) = 0;
    return 0;
}
// 0x007DD240 - clCollaborationScene__vslot8_00A063F4
// @lift 007DD240
// @this ecx
// @branches 0
// @indirect 0
uint32_t clCollaborationScene__vslot8_00A063F4(uint32_t self)
{
    field<uint32_t>(self, 0x164) = 5;
    field<uint32_t>(self, 0x160) = 0;
    field<uint32_t>(self, 0x168) = 0;
    return 0;
}
// 0x007DD730 - clCollaborationScene__vslot12_00A063F4
// @lift 007DD730
// @this ecx
// @branches 0
// @indirect 0
uint32_t clCollaborationScene__vslot12_00A063F4(uint32_t self)
{
    return field<uint32_t>(self, 0x160) != 5 & 0xFF;
}
// 0x007DD740 - clCollaborationScene__vslot18_00A063F4
// @lift 007DD740
// @this ecx
// @branches 3
// @indirect 0
uint32_t clCollaborationScene__vslot18_00A063F4(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    uint32_t _ct;
    uint32_t r16;
    uint32_t esp_after_call0 = guest_undefined();
    double _fp0;
    (void)in_esi;
    (void)a2;
    (void)a0;
    if (field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) != 3) goto L_007DD76B;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x2C);
    r16 = invoke(_ct);
    if ((uint8_t)r16 != 0) {
        _ct = gmem<uint32_t>(field<uint32_t>(self, 0x160) * 4 + 0xA74A54);
        invoke(_ct);
    }
    gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
    invoke(_ct, self + 0xC0);
    if (field<uint8_t>(self, 0x171) != 0) {
        _fp0 = field<uint32_t>(self, 0x16c);
        field<uint32_t>(self, 0x16c) = _fp0;
    }
    return 0;
    L_007DD76B:;
}
// 0x007DD7A0 - clCollaborationScene__vslot19_00A063F4
// @lift 007DD7A0
// @branches 1
// @indirect 0
uint32_t clCollaborationScene__vslot19_00A063F4()
{
    uint32_t _ct;
    uint32_t ecx_unk = guest_undefined();
    if (g_00EABAA8 != 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(g_00EABAA8) + 0x2C);
        invoke(_ct, g_00EABAA8, field<uint32_t>(g_00EC29C4, 0x44));
    }
    return invoke(field<uint32_t>(field<uint32_t>(ecx_unk, 0xc0), 0x10));
}
    }
}
#include "mkdx/ui/clCollaborationPopupAnimation.h"
