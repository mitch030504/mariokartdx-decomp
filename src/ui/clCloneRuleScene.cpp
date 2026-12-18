// ---------------------------------------------------------------------------
// clCloneRuleScene.cpp - reconstructed runtime sources, group "clCloneRuleScene" (10 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clCloneRuleScene.h"
namespace mkdx {
    namespace ui {
// 0x007DC980 - clCloneRuleScene__vslot6_00A06344
// @lift 007DC980
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clCloneRuleScene__vslot6_00A06344(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0xb4) == 0) {
        sub_00833670(self, 0xA062F0, in_esi);
    }
    if (field<uint32_t>(self, 0xb8) < 0x10) goto L_007DC9B3;
    L_007DC9B3:;
    return 0;
}
// 0x007DC9C0 - clCloneRuleScene__vtable_init_007DC9C0
// @lift 007DC9C0
// @this ecx
// @branches 2
// @indirect 0
// @calls 007E89D0, 00830CA0, 007822A0, 007826B0
uint32_t sub_007DC9C0(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t a4, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r19;
    uint32_t eax_unk = guest_undefined();
    uint32_t r16 = guest_undefined();
    uint32_t phi1;
    uint32_t r21;
    uint32_t phi2;
    uint32_t r22;
    uint32_t ebp_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m14;
    double _fp0 = guest_undefined();
    (void)d0;
    g_exceptionList = frame - 12;
    sub_007E89D0(self, a0, g_00A57ABC ^ frame, in_esi, in_ebx, self, g_exceptionList, 0x917DBC, 0xFFFFFFFF, a4);
    v_m8 = 0;
    a0 = 0xA06344;
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    field<uint32_t>(a0, 0xcc) = _fp0;
    field<uint32_t>(a0, 0xc0) = 0;
    field<uint32_t>(a0, 0xc4) = 0;
    field<uint32_t>(a0, 0xc8) = 0;
    field<uint32_t>(a0, 0xd0) = 0;
    r19 = sub_00830CA0(0x9C);
    v_m14 = r19;
    v_m8 = 2;
    if (r19 == 0) {
        sub_007822A0(eax_unk);
        phi1 = r16;
        phi2 = frame - 4;
    } else {
        phi1 = 0;
        phi2 = frame;
    }
    field<uint32_t>(a0, 0xc0) = phi1;
    r21 = sub_00830CA0(0x13C);
    field<uint32_t>(phi2, 0xfffffff0) = r21;
    field<uint8_t>(phi2, 0xfffffffc) = 3;
    if (r21 == 0) {
        r22 = sub_007826B0(eax_unk);
        field<uint32_t>(a0, 0xc4) = r22;
    } else {
        field<uint32_t>(a0, 0xc4) = 0;
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return a0;
}
// 0x007DCAA0 - clCloneRuleScene__dtor_00A06344
// @lift 007DCAA0
// @this ecx
// @branches 1
// @indirect 0
// @calls 007DCAD0
uint32_t clCloneRuleScene__dtor_00A06344(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007DCAD0(self, guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007DCAD0 - clCloneRuleScene__vtable_init_007DCAD0
// @lift 007DCAD0
// @this ecx
// @branches 3
// @indirect 0
// @calls 007E8F40
uint32_t sub_007DCAD0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a5, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t _ct;
    uint32_t t13;
    uint32_t ebp_unk = guest_undefined();
    uint32_t r15;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)a1;
    (void)a5;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0xA06344;
    v_m8 = 1;
    if (field<uint32_t>(a0, 0xc0) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(a0, 0xc0), 0x4);
        invoke(_ct, 1);
        field<uint32_t>(a0, 0xc0) = 0;
    }
    if (field<uint32_t>(a0, 0xc4) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(a0, 0xc4), 0x4);
        invoke(_ct, 1);
        field<uint32_t>(a0, 0xc4) = 0;
    }
    if (field<uint32_t>(a0, 0xb8) >= 0x10) {
        t13 = field<uint32_t>(a0, 0xa4);
        --g_00EAF02C;
        free(t13);
    }
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    r15 = sub_007E8F40(a0);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r15;
}
// 0x007DCB90 - clCloneRuleScene__vslot7_00A06344
// @lift 007DCB90
// @this ecx
// @branches 0
// @indirect 0
// @calls 00782990
uint32_t clCloneRuleScene__vslot7_00A06344(uint32_t self, uint32_t in_edi)
{
    return sub_00782990(self, in_edi);
}
// 0x007DCBA0 - clCloneRuleScene__vslot8_00A06344
// @lift 007DCBA0
// @this ecx
// @branches 1
// @indirect 0
// @calls 004B75D0
uint32_t clCloneRuleScene__vslot8_00A06344(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r8;
    (void)in_esi;
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, 0x746);
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0xc0), 0x64), 0x14);
    r8 = invoke(_ct, 0x7A063352, 1);
    field<uint32_t>(field<uint32_t>(self, 0xc0), 0x8c) = 0xFFFFFFFF;
    field<uint32_t>(g_00EC2A08, 0x16c) = 1;
    return r8;
}
// 0x007DCBF0 - clCloneRuleScene__vslot9_00A06344
// @lift 007DCBF0
// @branches 0
// @indirect 0
uint32_t clCloneRuleScene__vslot9_00A06344()
{
    field<uint8_t>(g_00EC2A08, 0x165) = 0;
    field<uint32_t>(g_00EC2A08, 0x16c) = 0;
    return g_00EC2A08;
}
// 0x007DCC10 - clCloneRuleScene__vslot11_00A06344
// @lift 007DCC10
// @this ecx
// @branches 1
// @indirect 0
uint32_t clCloneRuleScene__vslot11_00A06344(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r7;
    uint32_t r8;
    _ct = field<uint32_t>(field<uint32_t>(self, 0xc0), 0x8);
    r7 = invoke(_ct, in_esi);
    if ((uint8_t)r7 == 0) {
    return 0;
    }
    _ct = field<uint32_t>(field<uint32_t>(self, 0xc4), 0x8);
    r8 = invoke(_ct);
    return r8 & 0xFFFFFF00 | (uint8_t)r8 != 0 & 0xFF;
}
// 0x007DCC40 - clCloneRuleScene__vslot12_00A06344
// @lift 007DCC40
// @this ecx
// @branches 4
// @indirect 0
uint32_t clCloneRuleScene__vslot12_00A06344(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r7;
    uint32_t eax_unk = guest_undefined();
    uint32_t r8;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0xc0), 0x64), 0x20);
    r7 = invoke(_ct, 0x1381B415, in_esi);
    if ((uint8_t)r7 == 2) goto L_007DCC66;
    if ((uint8_t)eax_unk == 4) goto L_007DCC66;
    L_007DCC62:;
    return eax_unk & 0xFFFFFF00;
    L_007DCC66:;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0xc4), 0x64), 0x20);
    r8 = invoke(_ct, 0x15C2C329);
    if ((uint8_t)r8 != 2) {
        if ((uint8_t)eax_unk != 4) goto L_007DCC62;
    }
    return eax_unk & 0xFFFFFF00 | 1;
}
// 0x007DCC90 - clCloneRuleScene__vslot18_00A06344
// @lift 007DCC90
// @this ecx
// @branches 3
// @indirect 0
uint32_t clCloneRuleScene__vslot18_00A06344(uint32_t self, uint32_t d0, uint32_t in_esi, uint32_t a3, uint32_t a0)
{
    uint32_t _ct;
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t46;
    uint32_t esp_after_call11 = guest_undefined();
    uint32_t t50;
    double _fp1;
    double _fp0;
    (void)in_esi;
    (void)a3;
    (void)a0;
    if (field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) != (d0 | 0xFFFFFFFF)) goto L_007DCCB2;
    if (field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) == 6) {
        field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) = d0 | 0xFFFFFFFF;
        goto L_007DCCB2;
    }
    ++field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10);
    L_007DCCB2:;
    _ct = gmem<uint32_t>(field<uint32_t>(self, 0xd0) * 4 + 0xA74A64);
    invoke(_ct);
    if (field<uint32_t>(self, 0xd0) == 2) {
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp1 = _fp1 + field<uint32_t>(self, 0xcc);
        field<uint32_t>(self, 0xcc) = _fp1;
    }
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    t46 = field<uint32_t>(self, 0xc0);
    gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
    invoke(_ct, field<uint32_t>(self, 0xc0));
    t50 = field<uint32_t>(self, 0xc4);
    gmem<uint32_t>(esp_after_call11 + -4) = _fp0;
    return invoke(_ct, field<uint32_t>(self, 0xc4));
}
    }
}
