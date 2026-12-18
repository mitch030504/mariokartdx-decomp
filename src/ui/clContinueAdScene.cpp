// ---------------------------------------------------------------------------
// clContinueAdScene.cpp - reconstructed runtime sources, group "clContinueAdScene" (10 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clContinueAdScene.h"
namespace mkdx {
    namespace ui {
// 0x007DD7D0 - clContinueAdScene__vslot6_00A064A4
// @lift 007DD7D0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clContinueAdScene__vslot6_00A064A4(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0xb4) == 0) {
        sub_00833670(self, 0xA06450, in_esi);
    }
    if (field<uint32_t>(self, 0xb8) < 0x10) goto L_007DD803;
    L_007DD803:;
    return 0;
}
// 0x007DD810 - clContinueAdScene__vtable_init_007DD810
// @lift 007DD810
// @this ecx
// @branches 0
// @indirect 0
// @calls 007E89D0, 00402A20, 00402F90
uint32_t sub_007DD810(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m14;
    double _fp0 = guest_undefined();
    (void)d0;
    g_exceptionList = frame - 12;
    sub_007E89D0(self, a0, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx, self, g_exceptionList, 0x917D2E, 0xFFFFFFFF, a5);
    v_m8 = 0;
    a0 = 0xA064A4;
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    v_m8 = 1;
    gmem<uint32_t>(a0 + 0xC0 + 0x4) = _fp0;
    v_m14 = a0 + 0xC0;
    field<uint32_t>(a0, 0xc0) = 0x9DAB14;
    gmem<uint8_t>(a0 + 0xC0 + 0x8) = 0;
    sub_00402A20(a0 + 0xC0 + 12);
    gmem<uint32_t>(a0 + 0xC0 + 0x84) = 0;
    gmem<uint32_t>(a0 + 0xC0 + 0x88) = 0;
    v_m8 = 2;
    field<uint32_t>(a0, 0xc0) = 0x9F7190;
    sub_00402F90(0x9F7180, a0 + 0xC0 + 12);
    g_exceptionList = v_m10;
    return a0;
}
// 0x007DD8C0 - clContinueAdScene__dtor_00A064A4
// @lift 007DD8C0
// @this ecx
// @branches 1
// @indirect 0
// @calls 007DD8F0
uint32_t clContinueAdScene__dtor_00A064A4(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007DD8F0(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007DD8F0 - clContinueAdScene__vtable_init_007DD8F0
// @lift 007DD8F0
// @this ecx
// @branches 1
// @indirect 0
// @calls 0060D900, 00402CD0, 007E8F40
uint32_t sub_007DD8F0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t18;
    uint32_t v_m10 = guest_undefined();
    uint32_t r20;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m14;
    (void)a1;
    (void)a7;
    g_exceptionList = frame - 12;
    a0 = 0xA064A4;
    v_m8 = 0;
    field<uint8_t>(g_00EC2A08, 0x165) = 0;
    v_m14 = a0 + 0xC0;
    field<uint32_t>(a0, 0xc0) = 0x9DAB14;
    v_m8 = 2;
    sub_0060D900(a0 + 0xC0 + 0x84, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx, self, g_exceptionList, 0x916393, 0xFFFFFFFF, a2);
    v_m8 = 1;
    sub_00402CD0(a0 + 0xC0 + 12);
    if (field<uint32_t>(a0, 0xb8) >= 0x10) {
        t18 = field<uint32_t>(a0, 0xa4);
        --g_00EAF02C;
        free(t18, t18);
    }
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    r20 = sub_007E8F40(a0);
    g_exceptionList = v_m10;
    return r20;
}
// 0x007DD9B0 - clContinueAdScene__vslot7_00A064A4
// @lift 007DD9B0
// @branches 1
// @indirect 0
// @calls 007E9490
uint32_t clContinueAdScene__vslot7_00A064A4()
{
    if (g_00EAEE74 != 0) {
        sub_007E9490(1);
    }
    return 0;
}
// 0x007DD9D0 - clContinueAdScene__vslot10_00A064A4
// @lift 007DD9D0
// @branches 7
// @indirect 0
// @calls 0071D870
uint32_t clContinueAdScene__vslot10_00A064A4(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r4;
    uint32_t edi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    (void)in_esi;
    (void)in_edi;
    if (g_00EAEE74 != 0) goto L_007DD9DF;
    do {
        return in_eax & 0xFFFFFF00 | 1;
        L_007DD9DF:;
    } while (g_00EAEE6C == 0);
    if (g_00EAEE58 != 0) {
    }
    if (gmem<uint8_t>(g_00EAEE74) == 0) goto L_007DDA14;
    r4 = sub_0071D870();
    if ((int32_t)r4 > 1) {
        if (field<uint8_t>(g_00EAEE74, 0x58) == 0) goto L_007DDA19;
        if (field<uint32_t>(g_00EAEE74, 0x5c) != edi_unk) goto L_007DDA19;
    }
    return eax_unk & 0xFFFFFF00 | 1;
    L_007DDA19:;
    return eax_unk & 0xFFFFFF00;
    L_007DDA14:;
}
// 0x007DDA20 - clContinueAdScene__vslot8_00A064A4
// @lift 007DDA20
// @this ecx
// @branches 4
// @indirect 0
// @calls 008F0EE0, 004B7AC0, 008EFBE0, 008C68A1
uint32_t clContinueAdScene__vslot8_00A064A4(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t _ct;
    uint32_t r25 = guest_undefined();
    uint32_t phi1;
    uint32_t v_m8;
    (void)in_esi;
    (void)in_edi;
    v_m8 = g_00A57ABC ^ frame;
    field<uint8_t>(field<uint32_t>(self, 0x38), 0xec5) = 1;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x124), 0x14);
    invoke(_ct, 0x8C28EB4C, 1, in_ebx, self, a4);
    if (field<uint32_t>(g_00EAEE70, 0x80) != 11) {
        field<uint32_t>(g_00EAEE70, 0x80) = 11;
        do {
            sub_008F0EE0(0);
        } while (field<uint32_t>(g_00EAEE70, 0x80) != 11);
        if (g_00EC2A34 == 0) {
            sub_004B7AC0(g_00EC2A34, 2, 10);
            phi1 = r25;
        } else {
            phi1 = 0;
        }
        if (field<uint32_t>(phi1, 0x4) != 0) {
            sub_008EFBE0();
            field<uint8_t>(g_00EC2A08, 0x165) = 1;
    return sub_008C68A1(g_00A57ABC);
        }
        field<uint8_t>(g_00EC2A08, 0x165) = 1;
    return sub_008C68A1(g_00A57ABC);
    }
    field<uint8_t>(g_00EC2A08, 0x165) = 1;
    return sub_008C68A1(g_00A57ABC);
}
// 0x007DDB00 - clContinueAdScene__vslot9_00A064A4
// @lift 007DDB00
// @this ecx
// @branches 0
// @indirect 0
uint32_t clContinueAdScene__vslot9_00A064A4(uint32_t self)
{
    uint32_t t2;
    t2 = field<uint32_t>(self, 0x38);
    field<uint8_t>(field<uint32_t>(self, 0x38), 0xec5) = 1;
    return t2;
}
// 0x007DDB10 - clContinueAdScene__vslot12_00A064A4
// @lift 007DDB10
// @this ecx
// @branches 2
// @indirect 0
uint32_t clContinueAdScene__vslot12_00A064A4(uint32_t self)
{
    uint32_t _ct;
    uint32_t r4;
    uint32_t eax_unk = guest_undefined();
    _ct = field<uint32_t>(field<uint32_t>(self, 0x124), 0x20);
    r4 = invoke(_ct, 0x8C28EB4C);
    if ((uint8_t)r4 == 2) goto L_007DDB3C;
    if ((uint8_t)eax_unk != 4) {
        return 0;
    }
    return 1;
    L_007DDB3C:;
}
// 0x007DDB50 - clContinueAdScene__vslot18_00A064A4
// @lift 007DDB50
// @this ecx
// @branches 3
// @indirect 0
uint32_t clContinueAdScene__vslot18_00A064A4(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    uint32_t _ct;
    uint32_t r19;
    uint32_t esp_after_call0 = guest_undefined();
    double _fp0 = guest_undefined();
    (void)in_esi;
    (void)a2;
    (void)a0;
    if (field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) != 3) goto L_007DDB85;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x30);
    r19 = invoke(_ct);
    if ((uint8_t)r19 == 0) goto L_007DDB85;
    if (field<uint32_t>(g_00EAEE6C, 0x10) == 6) {
        field<uint32_t>(g_00EAEE6C, 0x10) = 0xFFFFFFFF;
        goto L_007DDB85;
    }
    ++field<uint32_t>(g_00EAEE6C, 0x10);
    L_007DDB85:;
    gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
    return invoke(_ct, self + 0xC0);
}
    }
}
