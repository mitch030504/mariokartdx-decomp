// ---------------------------------------------------------------------------
// clCloneAvatarResultScene.cpp - reconstructed runtime sources, group "clCloneAvatarResultScene" (15 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clCloneAvatarResultScene.h"
namespace mkdx {
    namespace ui {
// 0x00781D30 - clCloneAvatarResultScene__helper_00781D30
// @lift 00781D30
// @branches 6
// @indirect 0
uint32_t sub_00781D30(uint32_t in_esi, uint32_t a0)
{
    uint32_t _ct;
    uint32_t r7;
    uint32_t r8;
    (void)a0;
    if (field<uint8_t>(in_esi, 0xb0) == 0) goto L_00781D75;
    _ct = field<uint32_t>(field<uint32_t>(in_esi, 0xc0), 0x4);
    r7 = invoke(_ct);
    if ((uint8_t)r7 == 0) goto L_00781D75;
    if (field<uint32_t>(in_esi, 0xb4) != 0) {
        if (field<uint8_t>(field<uint32_t>(in_esi, 0xb4), 0x74) == 0) goto L_00781D75;
    }
    if (field<uint32_t>(in_esi, 0xc8) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0xc8), 0x4);
        r8 = invoke(_ct);
        if ((uint8_t)r8 == 0) goto L_00781D75;
    }
    return 1;
    L_00781D75:;
    return 0;
}
// 0x00782260 - clCloneAvatarResultScene__helper_00782260
// @lift 00782260
// @this ecx
// @branches 0
// @indirect 0
uint32_t sub_00782260(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x94), 0x14);
    invoke(_ct, 0x692E35CF, 2, in_esi);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x94), 0x14);
    return invoke(_ct, 0xE266607C, 2);
}
// 0x007D9810 - clCloneAvatarResultScene__vslot6_00A059FC
// @lift 007D9810
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clCloneAvatarResultScene__vslot6_00A059FC(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0xb4) == 0) {
        sub_00833670(self, 0xA059A0, in_esi);
    }
    if (field<uint32_t>(self, 0xb8) < 0x10) goto L_007D9843;
    L_007D9843:;
    return 0;
}
// 0x007D9850 - clCloneAvatarResultScene__vtable_init_007D9850
// @lift 007D9850
// @branches 1
// @indirect 0
// @calls 007E89D0, 0077A830, 00781720, 00402A20, 00402F90, 008C6F7E, 00830CA0, 007C4E00, 007C5C50
uint32_t sub_007D9850(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t51;
    uint32_t t52;
    uint32_t t53;
    uint32_t r54;
    uint32_t eax_unk = guest_undefined();
    uint32_t r43 = guest_undefined();
    uint32_t phi2;
    uint32_t phi1;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m18;
    uint32_t v_m14;
    uint32_t v_m44;
    uint32_t v_m40;
    uint32_t v_m3C;
    uint32_t v_m30;
    uint32_t v_m2C;
    uint32_t v_m28;
    uint32_t v_m38;
    uint32_t v_m24;
    double _fp0 = guest_undefined();
    (void)d0;
    (void)a4;
    g_exceptionList = frame - 12;
    sub_007E89D0(a0, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx);
    v_m8 = 0;
    a0 = 0xA059FC;
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    v_m8 = 1;
    sub_0077A830(a0 + 0xC0);
    v_m8 = 2;
    field<uint32_t>(a0, 0x394) = 0;
    sub_00781720(a0 + 0x398, a0 + 0x398);
    v_m8 = 3;
    gmem<uint32_t>(a0 + 0x4A0 + 0x4) = _fp0;
    v_m18 = a0 + 0x4A0;
    field<uint32_t>(a0, 0x4a0) = 0x9DAB14;
    gmem<uint8_t>(a0 + 0x4A0 + 0x8) = 0;
    v_m14 = a0 + 0x4A0 + 12;
    sub_00402A20(a0 + 0x4A0 + 12);
    gmem<uint32_t>(a0 + 0x4A0 + 0x84) = 0;
    gmem<uint32_t>(a0 + 0x4A0 + 0x88) = 0;
    v_m8 = 4;
    field<uint32_t>(a0, 0x4a0) = 0x9F6F04;
    gmem<uint8_t>(a0 + 0x4A0 + 0x8C) = 0;
    sub_00402F90(0x9F6EF4, a0 + 0x4A0 + 12);
    field<uint8_t>(a0, 0x530) = 0;
    field<uint32_t>(a0, 0x534) = 0;
    sub_008C6F7E(frame - 0x40, 0, 0x2C);
    t51 = field<uint32_t>(g_00EAEE5C, 0xa4);
    v_m44 = field<uint32_t>(g_00EAEE5C, 0x9c);
    t52 = field<uint32_t>(g_00EAEE5C, 0xa8);
    v_m40 = t51;
    t53 = field<uint32_t>(g_00EAEE5C, 0xa0);
    v_m3C = 0;
    v_m30 = 0;
    v_m2C = 0;
    v_m28 = 0;
    v_m38 = t52;
    v_m24 = t53;
    r54 = sub_00830CA0(t52, 0x3D8);
    v_m18 = r54;
    v_m8 = 6;
    if (r54 == 0) {
        sub_007C4E00(eax_unk);
        phi1 = r43;
        phi2 = frame - 4;
    } else {
        phi1 = 0;
        phi2 = frame;
    }
    field<uint8_t>(phi2, 0xfffffffc) = 5;
    field<uint32_t>(a0, 0x394) = phi1;
    sub_007C5C50(phi2 - 0x40, phi1, 4);
    field<uint8_t>(field<uint32_t>(a0, 0x394), 0x58) = 0;
    field<uint32_t>(a0, 0x390) = a0 + 0x4A0;
    g_exceptionList = field<uint32_t>(phi2, 0xfffffff4);
    return a0;
}
// 0x007D99D0 - clCloneAvatarResultScene__dtor_00A059FC
// @lift 007D99D0
// @this ecx
// @branches 1
// @indirect 0
// @calls 007D9A00
uint32_t clCloneAvatarResultScene__dtor_00A059FC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007D9A00(self, guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007D9A00 - clCloneAvatarResultScene__vtable_init_007D9A00
// @lift 007D9A00
// @this ecx
// @branches 2
// @indirect 0
// @calls 0060D900, 00402CD0, 00781A30, 0077AE10, 007E8F40
uint32_t sub_007D9A00(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t _ct;
    uint32_t ebp_unk = guest_undefined();
    uint32_t t30;
    uint32_t r32;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    (void)a1;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0xA059FC;
    v_m8 = 4;
    if (field<uint32_t>(a0, 0x394) != 0) {
        _ct = field<uint32_t>(a0, 0x394);
        invoke(_ct, 1);
        field<uint32_t>(a0, 0x394) = 0;
    }
    field<uint32_t>(ebp_unk, 0xfffffff0) = a0 + 0x4A0;
    field<uint32_t>(a0, 0x4a0) = 0x9DAB14;
    field<uint8_t>(ebp_unk, 0xfffffffc) = 5;
    sub_0060D900(a0 + 0x4A0 + 0x84);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 3;
    sub_00402CD0(a0 + 0x4A0 + 12);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 2;
    sub_00781A30(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), a0 + 0x398, guest_undefined(), guest_undefined());
    field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
    sub_0077AE10(a0 + 0xC0, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), a0 + 0xC0, guest_undefined(), guest_undefined());
    if (field<uint32_t>(a0, 0xb8) >= 0x10) {
        t30 = field<uint32_t>(a0, 0xa4);
        --g_00EAF02C;
        free(t30);
    }
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    r32 = sub_007E8F40(a0);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r32;
}
// 0x007D9AF0 - clCloneAvatarResultScene__vslot7_00A059FC
// @lift 007D9AF0
// @this ecx
// @branches 5
// @indirect 0
// @calls 004015C0
uint32_t clCloneAvatarResultScene__vslot7_00A059FC(uint32_t self, uint32_t in_esi)
{
    uint32_t r4;
    (void)in_esi;
    field<uint32_t>(g_00EC2A08, 0x16c) = 1;
    if (g_00EAEE58 == 0) goto L_007D9B39;
    if (field<uint32_t>(g_00EAEE58, 0x3c) != 0x1F) goto L_007D9B39;
    r4 = sub_004015C0(self, g_00EC29FC);
    if ((uint8_t)r4 != 0) goto L_007D9B32;
    if (g_00EC2A0C != 0) {
        if (field<uint8_t>(g_00EC2A0C, 0xdb0) == 0) goto L_007D9B39;
    }
    field<uint8_t>(self, 0x530) = 1;
    L_007D9B39:;
    return 0;
    L_007D9B32:;
}
// 0x007D9B40 - clCloneAvatarResultScene__vslot8_00A059FC
// @lift 007D9B40
// @this ecx
// @branches 3
// @indirect 0
// @calls 007B3A00, 007B5690
uint32_t clCloneAvatarResultScene__vslot8_00A059FC(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    (void)in_esi;
    if (field<uint8_t>(self, 0x530) != 0) goto L_007D9BA2;
    if (g_00EAEE58 != 0) {
        if (field<uint32_t>(g_00EAEE58, 0x3c) == 0x28) goto L_007D9BA2;
    }
    field<uint32_t>(field<uint32_t>(self, 0x38), 0x514) = 0x13;
    sub_007B3A00(self, in_edi);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x38), 0x580), 0x14);
    invoke(_ct, 0x16EF4ED9, 3);
    return sub_007B5690();
    L_007D9BA2:;
    return 0;
}
// 0x007D9BB0 - clCloneAvatarResultScene__vslot9_00A059FC
// @lift 007D9BB0
// @this ecx
// @branches 2
// @indirect 0
// @calls 007B56C0
uint32_t clCloneAvatarResultScene__vslot9_00A059FC(uint32_t self)
{
    if (g_00EAEE58 != 0) {
        if (field<uint32_t>(g_00EAEE58, 0x3c) == 0x28) goto L_007D9BCC;
    }
    return sub_007B56C0(self);
    L_007D9BCC:;
    return g_00EAEE58;
}
// 0x007D9BD0 - clCloneAvatarResultScene__vslot11_00A059FC
// @lift 007D9BD0
// @this ecx
// @branches 5
// @indirect 0
// @calls 007FB6C0, 00781D30
uint32_t clCloneAvatarResultScene__vslot11_00A059FC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r16;
    uint32_t _ct;
    uint32_t r17;
    uint32_t r18;
    uint32_t r19;
    uint32_t r20;
    r16 = sub_007FB6C0(self, in_edi, in_ebx);
    if ((uint8_t)r16 == 0) goto L_007D9C34;
    _ct = field<uint32_t>(field<uint32_t>(self, 0xc0), 0x8);
    r17 = invoke(_ct);
    if ((uint8_t)r17 == 0) goto L_007D9C34;
    r18 = sub_00781D30(guest_undefined(), in_esi);
    if ((uint8_t)r18 == 0) goto L_007D9C34;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x394), 0x1c);
    r19 = invoke(_ct);
    if ((uint8_t)r19 == 0) goto L_007D9C34;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x4a0), 0x8);
    r20 = invoke(_ct);
    if ((uint8_t)r20 != 0) {
        return 1;
    }
    return 0;
    L_007D9C34:;
}
// 0x007D9C40 - clCloneAvatarResultScene__vslot18_00A059FC
// @lift 007D9C40
// @this ecx
// @branches 12
// @indirect 0
// @calls 00782260, 004B75D0
uint32_t clCloneAvatarResultScene__vslot18_00A059FC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t t82;
    uint32_t t84;
    uint32_t t86;
    uint32_t _ct;
    uint32_t t91;
    uint32_t t92;
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t esp_after_call27 = guest_undefined();
    uint32_t t95;
    uint32_t ecx_clobber = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t esp_after_call31 = guest_undefined();
    uint32_t v_m8;
    double _fp0;
    (void)in_esi;
    (void)a4;
    (void)a0;
    if (field<uint8_t>(self, 0x530) != 0) {
        if (field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) == 6) {
            t82 = field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10);
            field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) = 0xFFFFFFFF;
            return t82;
        }
        t84 = field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) + 1;
        ++field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10);
        return t84;
    }
    t86 = field<uint32_t>(self, 0x534);
    v_m8 = g_00EC2A08;
    _ct = gmem<uint32_t>(t86 * 4 + 0xA74F00);
    invoke(_ct);
    if (field<uint32_t>(self, 0x534) == 1) goto L_007D9CA4;
    if (field<uint32_t>(self, 0x534) != 2) {
        if (field<uint32_t>(self, 0x534) != 3) goto L_007D9D4C;
    }
    if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6b) == 0) goto L_007D9D4C;
    field<uint32_t>(self, 0x534) = 4;
    field<uint32_t>(self, 0x14c) = 0xFFFFFFFF;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x124), 0x14);
    invoke(_ct, 0xF37C5C33, 0, in_edi, in_ebx);
    t91 = field<uint32_t>(self, 0x394);
    t92 = field<uint32_t>(field<uint32_t>(self, 0x394), 0x40);
    field<uint8_t>(field<uint32_t>(self, 0x394), 0x5d) = 1;
    field<uint8_t>(t91, 0x58) = 1;
    _ct = field<uint32_t>(field<uint32_t>(t92, 0x8), 0x38);
    invoke(_ct);
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    t95 = field<uint32_t>(t92, 0x8);
    gmem<uint32_t>(esp_after_call27 + -4) = _fp0;
    invoke(_ct, ecx_clobber);
    sub_00782260(self + 0x398, guest_undefined());
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x98));
    }
    if (field<uint32_t>(self, 0x14c) != 0xFFFFFFFF) {
        if (field<uint32_t>(self, 0x14c) != 15) goto L_007D9D4C;
    }
    field<uint32_t>(self, 0x14c) = 0;
    L_007D9D4C:;
    gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
    invoke(_ct, self + 0xC0);
    gmem<uint32_t>(esp_after_call31 + -4) = _fp0;
    invoke(_ct, self + 0x4A0);
    if (field<uint32_t>(self, 0x534) == 1) goto L_007D9D91;
    if (field<uint32_t>(self, 0x534) != 2) {
        if (field<uint32_t>(self, 0x534) != 3) goto L_007D9D9B;
    }
    field<uint8_t>(g_00EC2A08, 0x165) = 1;
    L_007D9D9B:;
    return 0;
    L_007D9CA4:;
    L_007D9D91:;
}
// 0x007D9DB0 - clCloneAvatarResultScene__vslot22_00A059FC
// @lift 007D9DB0
// @branches 0
// @indirect 0
uint32_t clCloneAvatarResultScene__vslot22_00A059FC()
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t _ct;
    uint32_t esi_unk = guest_undefined();
    uint32_t r3;
    _ct = field<uint32_t>(field<uint32_t>(ecx_unk, 0xc0), 0x10);
    r3 = invoke(_ct, esi_unk);
    return invoke(field<uint32_t>(field<uint32_t>(ecx_unk, 0x4a0), 0x10));
}
// 0x007D9ED0 - clCloneAvatarResultScene__member_007D9ED0
// @lift 007D9ED0
// @this ecx
// @branches 1
// @indirect 0
// @calls 007C6450
uint32_t clCloneAvatarResultScene__member_007D9ED0(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    (void)in_esi;
    if (field<uint32_t>(self, 0x14c) == 15) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0x42c), 0x14);
        invoke(_ct, 0xE266607C, 1);
        sub_007C6450();
        field<uint32_t>(self, 0x534) = 3;
    }
    return 0;
}
// 0x007D9F10 - clCloneAvatarResultScene__member_007D9F10
// @lift 007D9F10
// @this ecx
// @branches 2
// @indirect 0
// @calls 007C6450
uint32_t clCloneAvatarResultScene__member_007D9F10(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r7;
    uint32_t eax_unk = guest_undefined();
    _ct = field<uint32_t>(field<uint32_t>(self, 0x42c), 0x20);
    r7 = invoke(_ct, 0xE266607C, in_esi);
    if ((uint8_t)r7 != 2) {
        if ((uint8_t)eax_unk != 4) goto L_007D9F47;
    }
    sub_007C6450();
    field<uint32_t>(self, 0x534) = 3;
    L_007D9F47:;
    return 0;
}
// 0x007D9FC0 - clCloneAvatarResultScene__member_007D9FC0
// @lift 007D9FC0
// @this ecx
// @branches 1
// @indirect 0
uint32_t clCloneAvatarResultScene__member_007D9FC0(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    (void)in_esi;
    if (field<uint32_t>(self, 0x14c) == 15) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0x42c), 0x14);
        invoke(_ct, 0x692E35CF, 3);
        field<uint8_t>(field<uint32_t>(self, 0x394), 0x58) = 0;
        field<uint32_t>(self, 0x534) = 5;
    }
    return 0;
}
    }
}
#include "mkdx/ui/clCloneAvatarResultAnimation.h"
#include "mkdx/ui/clCloneLoadAnimation.h"
