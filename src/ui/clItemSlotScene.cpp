// ---------------------------------------------------------------------------
// clItemSlotScene.cpp - reconstructed runtime sources, group "clItemSlotScene" (14 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clItemSlotScene.h"
namespace mkdx {
    namespace ui {
// 0x007CD500 - clItemSlotScene__member_007CD500
// @lift 007CD500
// @branches 7
// @indirect 0
// @calls 00847D70, 007D4800
uint32_t clItemSlotScene__member_007CD500(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t ebp_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    if (field<uint8_t>(a0, 0x8a6) != 0) goto L_007CD574;
    if (field<uint8_t>(a0, 0x8a5) != 0) {
        if (field<uint32_t>(a0, 0x854) == 0x13) goto L_007CD543;
        if (field<uint32_t>(a0, 0x854) != 0x14) {
    return sub_00847D70();
        }
        if ((int32_t)field<uint32_t>(a0, 0xb34) > 0) {
            a0 = a0 + 0x5DC;
            do {
                if (field<uint32_t>(ebp_unk, 0x8) != 0) {
                    sub_007D4800();
                }
                field<uint32_t>(ebp_unk, 0x8) += 4;
            } while ((int32_t)(edi_unk + 1) < (int32_t)field<uint32_t>(a0, 0xb34));
        }
    }
    return 0;
    L_007CD543:;
    L_007CD574:;
}
// 0x007CE160 - clItemSlotScene__get_field_0x38_007CE160
// @lift 007CE160
// @this ecx
// @branches 3
// @indirect 0
uint32_t clItemSlotScene__get_field_0x38_007CE160(uint32_t in_eax, uint32_t self)
{
    (void)self;
    if (field<uint32_t>(in_eax, 0x38) != 0) {
        if (field<uint8_t>(field<uint32_t>(in_eax, 0x38), 0x8a4) == 0) goto L_007CE17F;
        if (field<uint8_t>(field<uint32_t>(in_eax, 0x38), 0x8a5) == 0) {
            return 1;
        }
        return 0;
    }
    return field<uint32_t>(in_eax, 0x38) & 0xFFFFFF00;
    L_007CE17F:;
}
// 0x007E4490 - clItemSlotScene__vslot6_00A06E44
// @lift 007E4490
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clItemSlotScene__vslot6_00A06E44(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0xb4) == 0) {
        sub_00833670(self, 0xA06DF0, in_esi);
    }
    if (field<uint32_t>(self, 0xb8) < 0x10) goto L_007E44C3;
    L_007E44C3:;
    return 0;
}
// 0x007E44D0 - clItemSlotScene__helper_007E44D0
// @lift 007E44D0
// @this ecx
// @branches 1
// @indirect 0
// @calls 008C6920, 00830CA0, 007CDBC0
uint32_t sub_007E44D0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r12;
    uint32_t eax_unk = guest_undefined();
    uint32_t r13;
    uint32_t phi1;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m14;
    g_exceptionList = frame - 12;
    a0 = 0;
    sub_008C6920(self, a0 + 0x10, 0x38, 10, 0x7C6D20, 0x625D90, g_00A57ABC ^ frame, in_esi, in_ebx, self, g_exceptionList, 0x9193C6, 0xFFFFFFFF, a2);
    field<uint32_t>(a0, 0x4) = 0;
    field<uint32_t>(a0, 0x8) = 0;
    field<uint8_t>(a0, 0xc) = 0;
    field<uint16_t>(a0, 0x240) = 0;
    v_m8 = 0;
    r12 = sub_00830CA0(0x3C);
    v_m14 = r12;
    v_m8 = 1;
    if (r12 == 0) {
        r13 = sub_007CDBC0(eax_unk);
        field<uint32_t>(a0, 0x244) = r13;
        phi1 = frame - 4;
    } else {
        field<uint32_t>(a0, 0x244) = 0;
        phi1 = frame;
    }
    g_exceptionList = field<uint32_t>(phi1, 0xfffffff4);
    return a0;
}
// 0x007E49B0 - clItemSlotScene__dtor_00A06E44
// @lift 007E49B0
// @this ecx
// @branches 1
// @indirect 0
// @calls 007E49E0
uint32_t clItemSlotScene__dtor_00A06E44(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007E49E0(self, guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007E49E0 - clItemSlotScene__vtable_init_007E49E0
// @lift 007E49E0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00755CD0, 007E8F40
uint32_t sub_007E49E0(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t10;
    uint32_t ebp_unk = guest_undefined();
    uint32_t r12;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)in_esi;
    (void)a1;
    (void)a4;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0xA06E44;
    v_m8 = 1;
    if (field<uint32_t>(a0, 0xc4) != 0) {
        sub_00755CD0(field<uint32_t>(a0, 0xc4));
        field<uint32_t>(a0, 0xc4) = 0;
    }
    if (field<uint32_t>(a0, 0xb8) >= 0x10) {
        t10 = field<uint32_t>(a0, 0xa4);
        --g_00EAF02C;
        free(t10);
    }
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    r12 = sub_007E8F40(a0);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r12;
}
// 0x007E4A80 - clItemSlotScene__vslot7_00A06E44
// @lift 007E4A80
// @this ecx
// @branches 5
// @indirect 0
// @calls 00830CA0, 007E44D0, 007E4570
uint32_t clItemSlotScene__vslot7_00A06E44(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t _ct;
    uint32_t t36;
    uint32_t r37;
    uint32_t ebp_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t r31 = guest_undefined();
    uint32_t phi1;
    uint32_t t40;
    uint32_t g_exceptionList;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    g_exceptionList = frame - 12;
    if (field<uint8_t>(field<uint32_t>(self, 0x38), 0x3f4) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x38), 0x3cc), 0x14);
        invoke(_ct, 0x699ECEE9, 3);
        field<uint16_t>(field<uint32_t>(self, 0x38), 0x3f4) = 0;
    }
    if (field<uint8_t>(field<uint32_t>(self, 0x38), 0x482) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x38), 0x450), 0x14);
        invoke(_ct, 0x7EAE8651, 2);
        t36 = field<uint32_t>(self, 0x38);
        field<uint16_t>(field<uint32_t>(self, 0x38), 0x480) = 0;
        field<uint8_t>(t36, 0x482) = 0;
    }
    if (g_00EAF014 == 0) {
        field<uint32_t>(self, 0xc4) = g_00EAF014;
        g_00EAF014 = 0;
    } else {
        r37 = sub_00830CA0(0x248);
        field<uint32_t>(ebp_unk, 0xfffffff0) = r37;
        field<uint32_t>(ebp_unk, 0xfffffffc) = 0;
        if (r37 == 0) {
            sub_007E44D0(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), eax_unk);
            phi1 = r31;
        } else {
            phi1 = 0;
        }
        field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
        field<uint32_t>(self, 0xc4) = phi1;
        sub_007E4570();
    }
    if (field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0xc4), 0x244), 0x38) != 0) {
        t40 = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0xc4), 0x244), 0x38);
        field<uint8_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0xc4), 0x244), 0x38), 0x8a6) = 0;
        field<uint8_t>(g_00EAEE6C, 0xc4) = 0;
        g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
        return t40;
    }
    field<uint8_t>(g_00EAEE6C, 0xc4) = 0;
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return g_00EAEE6C;
}
// 0x007E4C10 - clItemSlotScene__vslot9_00A06E44
// @lift 007E4C10
// @this ecx
// @branches 0
// @indirect 0
// @calls 007B56C0
uint32_t clItemSlotScene__vslot9_00A06E44(uint32_t self)
{
    field<uint16_t>(g_00EC2A08, 0x164) = 0;
    field<uint32_t>(g_00EC2A08, 0x16c) = 0;
    field<uint32_t>(g_00EC2A08, 0x168) = 0;
    return sub_007B56C0(self);
}
// 0x007E4C40 - clItemSlotScene__vslot11_00A06E44
// @lift 007E4C40
// @branches 5
// @indirect 0
uint32_t clItemSlotScene__vslot11_00A06E44()
{
    if (g_00EAEE78 != 0) goto L_007E4C4C;
    do {
        return g_00EAEE78 & 0xFFFFFF00;
        L_007E4C4C:;
        if (field<uint32_t>(g_00EAEE78, 0x4) == 0) goto L_007E4C49;
        if (field<uint32_t>(g_00EAEE78, 0x104) == 0) goto L_007E4C49;
        if (field<uint32_t>(g_00EAEE78, 0x108) == 0) goto L_007E4C49;
    } while (field<uint32_t>(g_00EAEE78, 0x10c) == 0);
    return g_00EAEE78 & 0xFFFFFF00 | 1;
    L_007E4C49:;
}
// 0x007E4C70 - clItemSlotScene__vslot14_00A06E44
// @lift 007E4C70
// @this ecx
// @branches 0
// @indirect 0
uint32_t clItemSlotScene__vslot14_00A06E44(uint32_t self)
{
    return field<uint32_t>(self, 0xc0);
}
// 0x007E4C80 - clItemSlotScene__vslot15_00A06E44
// @lift 007E4C80
// @this ecx
// @branches 1
// @indirect 0
uint32_t clItemSlotScene__vslot15_00A06E44(uint32_t self)
{
    uint32_t __sf__ = guest_undefined();
    --field<uint32_t>(self, 0xc0);
    if (__sf__) {
        field<uint32_t>(self, 0xc0) = 0;
    }
    return 0;
}
// 0x007E4CA0 - clItemSlotScene__vslot16_00A06E44
// @lift 007E4CA0
// @this ecx
// @branches 1
// @indirect 0
uint32_t clItemSlotScene__vslot16_00A06E44(uint32_t self)
{
    ++field<uint32_t>(self, 0xc0);
    if ((int32_t)field<uint32_t>(self, 0xc0) >= 1) {
        field<uint32_t>(self, 0xc0) = 0;
    }
    return 0;
}
// 0x007E4CC0 - clItemSlotScene__vslot17_00A06E44
// @lift 007E4CC0
// @this ecx
// @branches 1
// @indirect 0
uint32_t clItemSlotScene__vslot17_00A06E44(uint32_t self)
{
    if (field<uint32_t>(self, 0xc4) != 0) {
        field<uint8_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0xc4), 0x244), 0x38), 0x8ba) = 1;
    }
    return 0;
}
// 0x007E4CE0 - clItemSlotScene__vslot18_00A06E44
// @lift 007E4CE0
// @this ecx
// @branches 10
// @indirect 0
// @calls 007CE160
uint32_t clItemSlotScene__vslot18_00A06E44(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t r37;
    uint32_t t39;
    (void)in_esi;
    (void)in_edi;
    if (g_00EAF498 == 0) goto L_007E4D9D;
    if (field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) != 3) goto L_007E4D55;
    field<uint8_t>(g_00EC2A08, 0x165) = 1;
    if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x69) != 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x3C);
        invoke(_ct);
        goto L_007E4D55;
    }
    if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6a) != 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x40);
        invoke(_ct);
        goto L_007E4D55;
    }
    if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6b) == 0) goto L_007E4D55;
    if (field<uint32_t>(self, 0xc4) == 0) goto L_007E4D55;
    r37 = sub_007CE160(self);
    if ((uint8_t)r37 == 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x44);
        invoke(_ct);
        field<uint8_t>(g_00EC2A08, 0x165) = 0;
    }
    if (field<uint32_t>(self, 0xc4) == 0) goto L_007E4D9D;
    if (field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0xc4), 0x244), 0x38), 0x854) == 0x17) {
        if (field<uint32_t>(g_00EAEE6C, 0x10) == 6) {
            t39 = field<uint32_t>(g_00EAEE6C, 0x10);
            field<uint32_t>(g_00EAEE6C, 0x10) = 0xFFFFFFFF;
            field<uint8_t>(g_00EC2A08, 0x165) = 0;
            return t39;
        }
        ++field<uint32_t>(g_00EAEE6C, 0x10);
        field<uint8_t>(g_00EC2A08, 0x165) = 0;
    }
    return 0;
    L_007E4D55:;
    L_007E4D9D:;
}
    }
}
