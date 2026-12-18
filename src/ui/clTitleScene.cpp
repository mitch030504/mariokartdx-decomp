// ---------------------------------------------------------------------------
// clTitleScene.cpp - reconstructed runtime sources, group "clTitleScene" (8 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTitleScene.h"
namespace mkdx {
    namespace ui {
// 0x00775E20 - clTitleScene__helper_00775E20
// @lift 00775E20
// @this ecx
// @branches 2
// @indirect 0
uint32_t sub_00775E20(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t t13;
    uint32_t edi_unk = guest_undefined();
    uint32_t _ct;
    uint32_t esi_unk = guest_undefined();
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    (void)a0;
    (void)a1;
    (void)a2;
    t13 = field<uint32_t>(field<uint32_t>(in_eax, 0x44), 0x38);
    v_m8 = field<uint32_t>(field<uint32_t>(in_eax, 0x44), 0x38);
    if (t13 != 0) {
        goto L_00775E40;
        L_00775E40:;
        _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x58), 0x10);
        invoke(_ct, gmem<uint32_t>(field<uint32_t>(edi_unk, 0x44) + esi_unk * 4), gmem<uint32_t>(field<uint32_t>(edi_unk, 0x40) + esi_unk * 4));
        if (esi_unk + 1 < field<uint32_t>(field<uint32_t>(in_eax, 0x44), 0x38)) goto L_00775E40;
    }
    return 0;
}
// 0x007F8B10 - clTitleScene__vslot6_00A09B54
// @lift 007F8B10
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clTitleScene__vslot6_00A09B54(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0xb4) == 0) {
        sub_00833670(self, 0xA09B08, in_esi);
    }
    if (field<uint32_t>(self, 0xb8) < 0x10) goto L_007F8B43;
    L_007F8B43:;
    return 0;
}
// 0x007F8B50 - clTitleScene__vtable_init_007F8B50
// @lift 007F8B50
// @branches 2
// @indirect 0
// @calls 007E89D0, 007ABA90, 00402F90, 004B9EB0, 004B8AB0, 007FC0C0
uint32_t sub_007F8B50(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)d0;
    // SEH prologue (handler 0x918545 pushed at 0x007F8B55); 0x9B3D54 is
    // a static object passed in edx to sub_004B8AB0 at 0x007F8BE5.
    g_exceptionList = frame - 12;
    sub_007E89D0(a0, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx, g_exceptionList, 0x918545, 0xFFFFFFFF, a4);
    v_m8 = 0;
    a0 = 0xA09B54;
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    v_m8 = 1;
    sub_007ABA90(a0 + 0xC0);
    v_m8 = 2;
    field<uint32_t>(a0, 0x160) = 0;
    sub_00402F90(0x9B56E4, a0 + 0xC0 + 12);
    sub_004B9EB0(g_00A78634 | 0xFFFFFFFF, gmem<uint32_t>(a0 + 0xC0 + 0x94), g_00A78634);
    sub_004B8AB0(gmem<uint32_t>(a0 + 0xC0 + 0x9C));
    g_00EB9249 = 1;
    field<uint8_t>(g_00EAEE6C, 0x2c) = 1;
    if (field<uint32_t>(g_00EAEE6C, 0x14) == 0) goto L_007F8C24;
    if (field<uint32_t>(g_00EAEE58, 0x44) == 6) {
        field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xec0) = 1;
        sub_007FC0C0(g_00EAEE6C);
    }
    g_exceptionList = v_m10;
    return a0;
    L_007F8C24:;
}
// 0x007F8C40 - clTitleScene__dtor_00A09B54
// @lift 007F8C40
// @this ecx
// @branches 1
// @indirect 0
// @calls 007F8C70
uint32_t clTitleScene__dtor_00A09B54(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007F8C70(self, guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007F8C70 - clTitleScene__vtable_init_007F8C70
// @lift 007F8C70
// @this ecx
// @branches 1
// @indirect 0
// @calls 007ABB90, 007E8F40
uint32_t sub_007F8C70(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2)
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
    a0 = 0xA09B54;
    v_m8 = 1;
    sub_007ABB90(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), a0 + 0xC0, g_00A57ABC ^ frame, in_esi, g_exceptionList, 0x9160C6, 0xFFFFFFFF, a1);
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
// 0x007F8D00 - clTitleScene__vslot8_00A09B54
// @lift 007F8D00
// @branches 11
// @indirect 0
// @calls 00606B20, 0071DB00, 0060AF30
uint32_t clTitleScene__vslot8_00A09B54(uint32_t in_esi)
{
    double _fp0 = guest_undefined();
    double _fp1 = guest_undefined();
    uint32_t r14;
    uint32_t esp_unk = guest_undefined();
    uint32_t esp_after_call11 = guest_undefined();
    uint32_t v_m8;
    uint32_t v_mC;
    (void)in_esi;
    if (g_00EAF4BC == 0) goto L_007F8DBC;
    if (field<uint8_t>(g_00EAF4BC, 0x18) == 0) goto L_007F8D4C;
    if (g_00EAEE58 == 0) goto L_007F8D4C;
    if (field<uint32_t>(g_00EAEE58, 0x44) != 0x38) {
        if (g_00EAEE58 == 0) goto L_007F8D4C;
        if (field<uint32_t>(g_00EAEE58, 0x44) != 10) goto L_007F8D4C;
    }
    v_m8 = _fp0;
    v_mC = _fp1;
    sub_00606B20(g_00EAF4BC);
    field<uint8_t>(g_00EAEE6C, 0x2f) = 0;
    return g_00EAEE6C;
    L_007F8D4C:;
    r14 = sub_0071DB00(g_00EAF4BC);
    if ((int32_t)r14 >= 1) goto L_007F8DBC;
    if (g_00EAEF48 == 0) {
        if ((uint8_t)(g_00EAEE6C & 0xFFFFFF00 | field<uint8_t>(g_00EAEE6C, 0x6b) & 0xFF) == 0) goto L_007F8DBC;
    }
    if (field<uint32_t>(field<uint32_t>(g_00EC2A08, 0x4), 0x1c) < field<uint32_t>(g_00EC2A08, 0x8)) {
        if (field<uint8_t>(g_00EC2A08, 0x4) == 0) goto L_007F8DBC;
    }
    gmem<uint32_t>(esp_unk - 0xFFFFFFF0) = g_00A9F364;
    gmem<uint32_t>(esp_unk - 0x10 + 0x4) = g_00A9F368;
    gmem<uint32_t>(esp_unk - 0x10 + 0x8) = g_00A9F36C;
    gmem<uint32_t>(esp_unk - 0x10 + 0xC) = g_00A9F370;
    gmem<uint32_t>(esp_after_call11 + -4) = _fp0;
    sub_0060AF30(g_00EAF4BC, g_00A9F36C);
    L_007F8DBC:;
    return 0;
}
// 0x007F8DC0 - clTitleScene__vslot12_00A09B54
// @lift 007F8DC0
// @this ecx
// @branches 2
// @indirect 0
uint32_t clTitleScene__vslot12_00A09B54(uint32_t self)
{
    if (g_00EAF4BC == 0) goto L_007F8DD2;
    if (field<uint8_t>(g_00EAF4BC, 0x1a) == 0) {
        return g_00EAF4BC & 0xFFFFFF00;
    }
    return g_00EAF4BC & 0xFFFFFF00 | field<uint8_t>(self, 0x150) & 0xFF;
    L_007F8DD2:;
}
// 0x007FC0C0 - clTitleScene__helper_007FC0C0
// @lift 007FC0C0
// @this eax - the object arrives in eax (0x007FC0C4 mov esi, eax), not ecx
// @branches 3
// @indirect 1
// @calls 00775E20, 004B8C30, 00402DE0, 00884F90
uint32_t sub_007FC0C0(uint32_t self)
{
    // reset the scene state block
    field<float>(self, 0xEB8) = 0.0f;            // 0x007FC0C0-C9 fldz / fstp
    field<uint32_t>(self, 0xEB4) = 0xFFFFFFFF;   // 0x007FC0CF-D1
    field<uint32_t>(self, 0x109C) = 0xFFFFFFFF;  // 0x007FC0D7
    field<uint32_t>(self, 0x10A0) = 0xFFFFFFFF;  // 0x007FC0DD
    field<uint32_t>(self, 0x10A4) = 0xFFFFFFFF;  // 0x007FC0E3
    field<uint32_t>(self, 0x10A8) = 0xFFFFFFFF;  // 0x007FC0E9
    field<uint32_t>(self, 0xEBC) = 0x100;        // 0x007FC0F6
    field<uint16_t>(self, 0xEC0) = 1;            // 0x007FC100
    field<uint8_t>(self, 0xEC2) = 1;             // 0x007FC109
    field<uint32_t>(self, 0x108C) = 0;           // 0x007FC110
    field<uint32_t>(self, 0x1090) = 0;           // 0x007FC116
    field<uint8_t>(self, 0x1094) = 0;            // 0x007FC11C
    field<uint32_t>(self, 0x1088) = 0;           // 0x007FC122
    field<uint32_t>(self, 0x1098) = 0;           // 0x007FC128
    uint32_t manager = field<uint32_t>(self, 0xC04);   // 0x007FC0EF
    // only the manager (in_eax) is established at this call site; the other
    // register/stack parameters of the callee are not set here
    sub_00775E20(manager, guest_undefined(), 0, self, guest_undefined(),
                 guest_undefined(), guest_undefined(), guest_undefined(),
                 guest_undefined());            // 0x007FC12E
    sub_004B8C30(field<uint32_t>(manager, 0x0));       // 0x007FC139-13D
    sub_004B8C30(field<uint32_t>(manager, 0x4));       // 0x007FC142-147
    uint32_t node = field<uint32_t>(manager, 0x44);    // 0x007FC14C
    field<uint8_t>(node, 0x75) = 1;                    // 0x007FC14F
    if (field<uint32_t>(node, 0x8) == 0)               // 0x007FC153-156
        return 0;                                     // eax is not modelled on this path
    if (field<uint8_t>(node, 0x74) == 0)               // 0x007FC158-15B
        sub_00402DE0(node);                           // 0x007FC15E
    uint32_t p = field<uint32_t>(node, 0x8);           // 0x007FC163
    if (p == 0)                                       // 0x007FC166-168
        return 0;
    sub_00884F90(p, 1.0f);                             // 0x007FC16A-171
    // tail call through vtable slot 2 of the object at +0x58
    return invoke(field<uint32_t>(field<uint32_t>(node, 0x58), 0x8),
                  node + 0x58);                       // 0x007FC176-182
}
    }
}
#include "mkdx/ui/clOpningTitleAnimation.h"
