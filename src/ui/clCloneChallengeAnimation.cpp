// ---------------------------------------------------------------------------
// clCloneChallengeAnimation.cpp - reconstructed runtime sources, group "clCloneChallengeAnimation" (6 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clCloneChallengeAnimation.h"
namespace mkdx {
    namespace ui {
// 0x0077E7B0 - clCloneChallengeAnimation__dtor_delete_009F6C3C
// @lift 0077E7B0
// @this ecx
// @branches 1
// @indirect 0
// @calls 0077E7E0
uint32_t clCloneChallengeAnimation__dtor_delete_009F6C3C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_0077E7E0(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x0077E7E0 - clCloneChallengeAnimation__vtable_init_0077E7E0
// @lift 0077E7E0
// @this ecx
// @branches 4
// @indirect 0
// @calls 004B86A0, 004B9DF0, 008C69E3, 0060D900, 00402CD0
uint32_t sub_0077E7E0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a6, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t32;
    uint32_t t35;
    uint32_t t38;
    uint32_t t41;
    uint32_t ebp_unk = guest_undefined();
    uint32_t r45;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    (void)a6;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0x9F6C3C;
    v_m8 = 4;
    if (field<uint32_t>(a0, 0x17c) != 0) {
        sub_004B86A0(field<uint32_t>(a0, 0x17c));
        t32 = field<uint32_t>(a0, 0x17c);
        --g_00EAF02C;
        free(t32);
        field<uint32_t>(a0, 0x17c) = 0;
    }
    if (field<uint32_t>(a0, 0x174) != 0) {
        sub_004B9DF0();
        t35 = field<uint32_t>(a0, 0x174);
        --g_00EAF02C;
        free(t35);
        field<uint32_t>(a0, 0x174) = 0;
    }
    if (field<uint32_t>(a0, 0x16c) != 0) {
        sub_004B9DF0();
        t38 = field<uint32_t>(a0, 0x16c);
        --g_00EAF02C;
        free(t38);
        field<uint32_t>(a0, 0x16c) = 0;
    }
    if (field<uint32_t>(a0, 0x164) != 0) {
        sub_004B9DF0();
        t41 = field<uint32_t>(a0, 0x164);
        --g_00EAF02C;
        free(t41);
        field<uint32_t>(a0, 0x164) = 0;
    }
    field<uint8_t>(ebp_unk, 0xfffffffc) = 0;
    sub_008C69E3(a0 + 0xF4, 8, 14, 0x606C50);
    a0 = 0x9DAB14;
    field<uint32_t>(ebp_unk, 0xfffffffc) = 5;
    sub_0060D900(a0 + 0x84);
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    r45 = sub_00402CD0(a0 + 12);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r45;
}
// 0x0077E910 - clCloneChallengeAnimation__dtor_009F6C3C
// @lift 0077E910
// @this ecx
// @branches 15
// @indirect 0
// @calls 0077F050, 004B8C30, 0077F0E0, 004B75D0
uint32_t clCloneChallengeAnimation__dtor_009F6C3C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r28;
    uint32_t eax_unk = guest_undefined();
    uint32_t fpu_sw = guest_undefined();
    uint32_t _ct;
    uint32_t r33;
    uint32_t r34;
    uint32_t r35;
    uint32_t r36;
    double _fp0;
    (void)in_ebx;
    (void)in_edi;
    r28 = sub_0077F050(self, in_esi);
    if ((uint8_t)r28 == 0) {
    return sub_004B8C30();
    }
    if (field<uint8_t>(self, 0xf3) == 0) {
        sub_0077F0E0(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    }
    if (field<uint8_t>(self, 0xf1) == 0) goto L_0077E9D1;
    if (field<uint8_t>(self, 0xf2) != 0) goto L_0077E998;
    _fp0 = field<uint32_t>(self, 0x4);
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
        field<uint8_t>(self, 0xf2) = 1;
        if (g_00EC2A34 != 0) {
            sub_004B75D0(0, g_00EC2A34, 0x16);
        }
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, 0xF053967B, 1);
        field<uint32_t>(self, 0x4) = _fp0;
        field<uint8_t>(self, 0x8) = 0;
    }
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x20);
    r33 = invoke(_ct, 0xF053967B);
    if ((uint8_t)r33 != 2) {
        if ((uint8_t)eax_unk != 4) goto L_0077E9D1;
    }
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x20);
    r34 = invoke(_ct, 0x14584C2);
    if ((uint8_t)r34 != 2) {
        if ((uint8_t)eax_unk != 4) goto L_0077E9D1;
    }
    field<uint16_t>(self, 0xf1) = 0;
    L_0077E9D1:;
    if (field<uint8_t>(self, 0xf0) == 0) goto L_0077EA17;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x20);
    r35 = invoke(_ct, 0xF053967B);
    if ((uint8_t)r35 != 2) {
        if ((uint8_t)eax_unk != 4) goto L_0077EA17;
    }
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x20);
    r36 = invoke(_ct, 0x14584C2);
    if ((uint8_t)r36 != 2) {
        if ((uint8_t)eax_unk != 4) goto L_0077EA17;
    }
    field<uint8_t>(self, 0xf0) = 0;
    field<uint8_t>(self, 0xf2) = 0;
    L_0077EA17:;
    return 0;
    L_0077E998:;
}
// 0x0077F050 - helper_clCloneChallengeAnimation_0077F050
// @lift 0077F050
// @this ecx
// @branches 7
// @indirect 0
uint32_t helper_clCloneChallengeAnimation_0077F050(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0)
{
    uint32_t edi_unk = guest_undefined();
    uint32_t _ct;
    uint32_t r4;
    uint32_t esi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    (void)self;
    (void)in_esi;
    (void)in_edi;
    (void)a0;
    if (field<uint8_t>(in_eax, 0x80) != 0) goto L_0077F05C;
    do {
        return in_eax & 0xFFFFFF00;
        L_0077F05C:;
        if (field<uint8_t>(field<uint32_t>(in_eax, 0x164), 0x38) == 0) goto L_0077F059;
        if (field<uint8_t>(field<uint32_t>(in_eax, 0x16c), 0x38) == 0) goto L_0077F059;
        if (field<uint8_t>(field<uint32_t>(in_eax, 0x174), 0x38) == 0) goto L_0077F059;
    } while (field<uint8_t>(field<uint32_t>(in_eax, 0x17c), 0x40) == 0);
    L_0077F096:;
    _ct = gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(edi_unk)) + 0x4);
    r4 = invoke(_ct);
    if ((uint8_t)r4 != 0) {
        if ((int32_t)(esi_unk + 1) < 14) goto L_0077F096;
        return eax_unk & 0xFFFFFF00 | 1;
    }
    return eax_unk & 0xFFFFFF00;
    L_0077F059:;
}
// 0x0077F0C0 - clCloneChallengeAnimation__vslot2_009F6C3C
// @lift 0077F0C0
// @this ecx
// @branches 2
// @indirect 0
// @calls 0077F050
uint32_t clCloneChallengeAnimation__vslot2_009F6C3C(uint32_t self)
{
    uint32_t r4;
    if (field<uint8_t>(self, 0xf3) == 0) goto L_0077F0DA;
    r4 = sub_0077F050(self);
    if ((uint8_t)r4 != 0) {
        return 1;
    }
    return 0;
    L_0077F0DA:;
}
// 0x0077F0E0 - clCloneChallengeAnimation__helper_0077F0E0
// @lift 0077F0E0
// @branches 6
// @indirect 0
// @calls 00886270, 008905C0, 00891070
uint32_t sub_0077F0E0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t55;
    uint32_t t56;
    uint32_t r58;
    uint32_t ebp_unk = guest_undefined();
    uint32_t t61;
    uint32_t t62;
    uint32_t r63;
    uint32_t t66;
    uint32_t t67;
    uint32_t r68;
    uint32_t v_mC;
    (void)in_ebx;
    (void)in_edi;
    (void)a3;
    sub_00886270(field<uint32_t>(in_esi, 0x14), 0x15);
    if (field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4) != 0) {
        sub_008905C0(field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4), field<uint32_t>(field<uint32_t>(in_esi, 0x164), 0x2c), frame - 4, in_esi + 0x168);
    }
    if (field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4) != 0) {
        t55 = field<uint32_t>(in_esi, 0x17c);
        t56 = field<uint32_t>(field<uint32_t>(in_esi, 0x17c), 0x2c);
        v_mC = 0xE6D061D;
        r58 = sub_00891070(t55);
        r58 = t56;
    }
    if (field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4) != 0) {
        sub_008905C0(field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4), field<uint32_t>(field<uint32_t>(in_esi, 0x174), 0x2c), ebp_unk - 4, in_esi + 0x178);
    }
    if (field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4) != 0) {
        t61 = field<uint32_t>(in_esi, 0x17c);
        t62 = field<uint32_t>(field<uint32_t>(in_esi, 0x17c), 0x2c);
        field<uint32_t>(ebp_unk, 0xfffffff8) = 0xE6D061D;
        r63 = sub_00891070(t61);
        r63 = t62;
    }
    if (field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4) != 0) {
        sub_008905C0(field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4), field<uint32_t>(field<uint32_t>(in_esi, 0x16c), 0x2c), ebp_unk - 4, in_esi + 0x170);
    }
    if (field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4) != 0) {
        t66 = field<uint32_t>(in_esi, 0x17c);
        t67 = field<uint32_t>(field<uint32_t>(in_esi, 0x17c), 0x2c);
        field<uint32_t>(ebp_unk, 0xfffffff8) = 0xE6D061D;
        r68 = sub_00891070(t66);
        r68 = t67;
    }
    field<uint8_t>(in_esi, 0xf3) = 1;
    return 0;
}
    }
}
