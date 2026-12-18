// ---------------------------------------------------------------------------
// clLogoScene.cpp - reconstructed runtime sources, group "clLogoScene" (6 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clLogoScene.h"
namespace mkdx {
    namespace ui {
// 0x007E74B0 - clLogoScene__vslot6_00A08524
// @lift 007E74B0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clLogoScene__vslot6_00A08524(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0xb4) == 0) {
        sub_00833670(self, 0xA084D8, in_esi);
    }
    if (field<uint32_t>(self, 0xb8) < 0x10) goto L_007E74E3;
    L_007E74E3:;
    return 0;
}
// 0x007E74F0 - clLogoScene__vtable_init_007E74F0
// @lift 007E74F0
// @branches 0
// @indirect 0
// @calls 007E89D0, 007A35D0, 007AB830
uint32_t sub_007E74F0(uint32_t d0, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)d0;
    g_exceptionList = frame - 12;
    sub_007E89D0(a0, g_00A57ABC ^ frame, in_edi, in_esi, g_exceptionList, 0x917AB5, 0xFFFFFFFF, a3);
    v_m8 = 0;
    a0 = 0xA08524;
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    v_m8 = 1;
    sub_007A35D0();
    v_m8 = 2;
    sub_007AB830(a0 + 0xC0);
    g_exceptionList = v_m10;
    return a0;
}
// 0x007E7570 - clLogoScene__dtor_00A08524
// @lift 007E7570
// @this ecx
// @branches 1
// @indirect 0
// @calls 007E75A0
uint32_t clLogoScene__dtor_00A08524(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007E75A0(self, guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007E75A0 - clLogoScene__vtable_init_007E75A0
// @lift 007E75A0
// @this ecx
// @branches 1
// @indirect 0
// @calls 00606C50, 0060D900, 00402CD0, 007E8F40
uint32_t sub_007E75A0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a6)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t22;
    uint32_t v_m10 = guest_undefined();
    uint32_t r24;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m14;
    (void)a1;
    (void)a6;
    g_exceptionList = frame - 12;
    a0 = 0xA08524;
    v_m8 = 0;
    v_m14 = a0 + 0xC0;
    field<uint32_t>(a0, 0xc0) = 0x9FA88C;
    v_m8 = 2;
    sub_00606C50(a0 + 0xC0 + 0x8C, g_00A57ABC ^ frame, in_edi, in_esi, self, g_exceptionList, 0x91624B, 0xFFFFFFFF, a2);
    field<uint32_t>(a0, 0xc0) = 0x9DAB14;
    v_m8 = 3;
    sub_0060D900(a0 + 0xC0 + 0x84);
    v_m8 = 1;
    sub_00402CD0(a0 + 0xC0 + 12);
    if (field<uint32_t>(a0, 0xb8) >= 0x10) {
        t22 = field<uint32_t>(a0, 0xa4);
        --g_00EAF02C;
        free(t22);
    }
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    r24 = sub_007E8F40(a0);
    g_exceptionList = v_m10;
    return r24;
}
// 0x007E7670 - clLogoScene__vslot12_00A08524
// @lift 007E7670
// @this ecx
// @branches 0
// @indirect 0
uint32_t clLogoScene__vslot12_00A08524(uint32_t in_eax, uint32_t self)
{
    return in_eax & 0xFFFFFF00 | field<uint8_t>(self, 0x160) & 0xFF;
}
// 0x007F8DE0 - table_dispatch_007F8DE0
// @lift 007F8DE0
// @this ecx
// @branches 3
// @indirect 0
uint32_t table_dispatch_007F8DE0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    uint32_t _ct;
    uint32_t r19;
    uint32_t esp_after_call0 = guest_undefined();
    double _fp0 = guest_undefined();
    (void)a0;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x30);
    r19 = invoke(_ct, in_esi, a2);
    if ((uint8_t)r19 == 0) goto L_007F8E15;
    if (field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) != 3) goto L_007F8E15;
    if (field<uint32_t>(g_00EAEE6C, 0x10) == 6) {
        field<uint32_t>(g_00EAEE6C, 0x10) = 0xFFFFFFFF;
        goto L_007F8E15;
    }
    ++field<uint32_t>(g_00EAEE6C, 0x10);
    L_007F8E15:;
    gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
    return invoke(_ct, self + 0xC0);
}
    }
}
