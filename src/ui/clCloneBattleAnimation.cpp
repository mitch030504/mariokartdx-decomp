// ---------------------------------------------------------------------------
// clCloneBattleAnimation.cpp - reconstructed runtime sources, group "clCloneBattleAnimation" (7 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clCloneBattleAnimation.h"
namespace mkdx {
    namespace ui {
// 0x00775E70 - clCloneBattleAnimation__member_00775E70
// @lift 00775E70
// @branches 2
// @indirect 0
// @calls 00885CC0
uint32_t clCloneBattleAnimation__member_00775E70(uint32_t in_eax, uint32_t in_esi)
{
    uint32_t _ct;
    (void)in_esi;
    if (field<uint8_t>(in_eax, 0x8c) != 0) goto L_00775EBC;
    _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    invoke(_ct, 0x699ECEE9, 1);
    field<uint8_t>(in_eax, 0x8c) = 1;
    if (field<uint8_t>(in_eax, 0x8d) != 0) {
        sub_00885CC0(2);
    }
    return 0;
    L_00775EBC:;
}
// 0x0077D290 - clCloneBattleAnimation__dtor_delete_009F6984
// @lift 0077D290
// @this ecx
// @branches 1
// @indirect 0
// @calls 0077D2C0
uint32_t clCloneBattleAnimation__dtor_delete_009F6984(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_0077D2C0(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x0077D2C0 - clCloneBattleAnimation__vtable_init_0077D2C0
// @lift 0077D2C0
// @this ecx
// @branches 4
// @indirect 0
// @calls 004B86A0, 004B9DF0, 00606C50, 0060D900, 00402CD0
uint32_t sub_0077D2C0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a6, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t40;
    uint32_t t43;
    uint32_t t46;
    uint32_t t49;
    uint32_t ebp_unk = guest_undefined();
    uint32_t r57;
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
    a0 = 0x9F6984;
    v_m8 = 8;
    if (field<uint32_t>(a0, 0x204) != 0) {
        sub_004B86A0(field<uint32_t>(a0, 0x204));
        t40 = field<uint32_t>(a0, 0x204);
        --g_00EAF02C;
        free(t40);
        field<uint32_t>(a0, 0x204) = 0;
    }
    if (field<uint32_t>(a0, 0x1fc) != 0) {
        sub_004B9DF0();
        t43 = field<uint32_t>(a0, 0x1fc);
        --g_00EAF02C;
        free(t43);
        field<uint32_t>(a0, 0x1fc) = 0;
    }
    if (field<uint32_t>(a0, 0x1f4) != 0) {
        sub_004B9DF0();
        t46 = field<uint32_t>(a0, 0x1f4);
        --g_00EAF02C;
        free(t46);
        field<uint32_t>(a0, 0x1f4) = 0;
    }
    if (field<uint32_t>(a0, 0x1ec) != 0) {
        sub_004B9DF0();
        t49 = field<uint32_t>(a0, 0x1ec);
        --g_00EAF02C;
        free(t49);
        field<uint32_t>(a0, 0x1ec) = 0;
    }
    field<uint8_t>(ebp_unk, 0xfffffffc) = 4;
    sub_00606C50(a0 + 0x1E4);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 3;
    sub_00606C50(a0 + 0x1DC);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 2;
    sub_00606C50(a0 + 0x1D4);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
    sub_00606C50(a0 + 0x1CC);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 0;
    sub_00606C50(a0 + 0x1C4);
    a0 = 0x9DAB14;
    field<uint32_t>(ebp_unk, 0xfffffffc) = 9;
    sub_0060D900(a0 + 0x84);
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    r57 = sub_00402CD0(a0 + 12);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r57;
}
// 0x0077D420 - clCloneBattleAnimation__dtor_009F6984
// @lift 0077D420
// @this ecx
// @branches 19
// @indirect 0
// @calls 0077DA80, 004B8C30, 0077DB40, 004B75D0, 0077CD10, 004032B0
uint32_t clCloneBattleAnimation__dtor_009F6984(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r46;
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t fpu_sw = guest_undefined();
    uint32_t _ct;
    uint32_t t52;
    uint32_t r55;
    uint32_t r56;
    uint32_t r57;
    uint32_t r58;
    uint32_t r59;
    uint32_t r60;
    double _fp0;
    double _fp1;
    (void)in_edi;
    r46 = sub_0077DA80(self, in_esi);
    if ((uint8_t)r46 == 0) {
    return sub_004B8C30();
    }
    if (field<uint8_t>(self, 0x94) == 0) {
        sub_0077DB40(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    }
    if (field<uint8_t>(self, 0x8d) == 0) goto L_0077D53E;
    if (field<uint32_t>(self, 0x90) != 1) goto L_0077D4B7;
    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp0 = field<uint32_t>(self, 0x4);
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(self, 0x90) = 2;
        if (g_00EC2A34 != 0) {
            sub_004B75D0(0, g_00EC2A34, 0x16);
        }
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, 0x789A72FC, 1);
        field<uint32_t>(self, 0x4) = _fp0;
        field<uint8_t>(self, 0x8) = 1;
        goto L_0077D4F3;
    }
    if (field<uint32_t>(self, 0x90) == 2) {
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp0 = field<uint32_t>(self, 0x4);
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_0077D4F3;
        t52 = field<uint32_t>(self, 0x90);
        field<uint32_t>(self, 0x90) = 3;
        sub_0077CD10(t52);
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, 0xDEED7948, 1);
        field<uint32_t>(self, 0x4) = _fp0;
        field<uint8_t>(self, 0x8) = 0;
        goto L_0077D4F3;
    }
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    L_0077D4F3:;
    if (field<uint32_t>(self, 0x90) != 3) goto L_0077D53E;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x20);
    r55 = invoke(_ct, 0x49726861);
    if ((uint8_t)r55 != 2) {
        if ((uint8_t)eax_unk != 4) goto L_0077D53E;
    }
    r56 = sub_004032B0(self + 12, 0x789A72FC);
    if ((uint8_t)r56 != 0) goto L_0077D53E;
    r57 = sub_004032B0(self + 12, 0xDEED7948);
    if ((uint8_t)r57 == 0) {
        field<uint8_t>(self, 0x8d) = (uint8_t)eax_unk;
    }
    if (field<uint8_t>(self, 0x8c) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x20);
        r58 = invoke(_ct, 0x49726861, in_ebx);
        if ((uint8_t)r58 != 2) {
            if ((uint8_t)eax_unk != 4) goto L_0077D592;
        }
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x20);
        r59 = invoke(_ct, 0x789A72FC);
        if ((uint8_t)r59 != 2) {
            if ((uint8_t)eax_unk != 4) goto L_0077D592;
        }
        r60 = sub_004032B0(self + 12, 0xDEED7948);
        if ((uint8_t)r60 == 0) {
            field<uint8_t>(self, 0x8c) = (uint8_t)eax_unk;
        }
    }
    return 0;
    L_0077D4B7:;
    L_0077D53E:;
    L_0077D592:;
}
// 0x0077DA80 - helper_clCloneBattleAnimation_0077DA80
// @lift 0077DA80
// @this ecx
// @branches 10
// @indirect 0
uint32_t helper_clCloneBattleAnimation_0077DA80(uint32_t self, uint32_t in_esi, uint32_t a0)
{
    uint32_t _ct;
    uint32_t r16;
    uint32_t r17;
    uint32_t r18;
    uint32_t r19;
    uint32_t r20;
    (void)self;
    (void)a0;
    if (field<uint8_t>(in_esi, 0x80) == 0) goto L_0077DB18;
    _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x1cc), 0x4);
    r16 = invoke(_ct);
    if ((uint8_t)r16 == 0) goto L_0077DB18;
    _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x1d4), 0x4);
    r17 = invoke(_ct);
    if ((uint8_t)r17 == 0) goto L_0077DB18;
    _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x1dc), 0x4);
    r18 = invoke(_ct);
    if ((uint8_t)r18 == 0) goto L_0077DB18;
    _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x1c4), 0x4);
    r19 = invoke(_ct);
    if ((uint8_t)r19 == 0) goto L_0077DB18;
    _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x1e4), 0x4);
    r20 = invoke(_ct);
    if ((uint8_t)r20 == 0) goto L_0077DB18;
    if (field<uint8_t>(field<uint32_t>(in_esi, 0x1ec), 0x38) == 0) goto L_0077DB18;
    if (field<uint8_t>(field<uint32_t>(in_esi, 0x1f4), 0x38) == 0) goto L_0077DB18;
    if (field<uint8_t>(field<uint32_t>(in_esi, 0x1fc), 0x38) == 0) goto L_0077DB18;
    if (field<uint8_t>(field<uint32_t>(in_esi, 0x204), 0x40) != 0) {
        return 1;
    }
    return 0;
    L_0077DB18:;
}
// 0x0077DB20 - clCloneBattleAnimation__vslot2_009F6984
// @lift 0077DB20
// @this ecx
// @branches 2
// @indirect 0
// @calls 0077DA80
uint32_t clCloneBattleAnimation__vslot2_009F6984(uint32_t self, uint32_t in_esi)
{
    uint32_t r4;
    if (field<uint8_t>(self, 0x94) == 0) goto L_0077DB3C;
    r4 = sub_0077DA80(self, in_esi);
    if ((uint8_t)r4 != 0) {
        return 1;
    }
    return 0;
    L_0077DB3C:;
}
// 0x0077DB40 - clCloneBattleAnimation__helper_0077DB40
// @lift 0077DB40
// @branches 6
// @indirect 0
// @calls 00886270, 008905C0, 00891070
uint32_t sub_0077DB40(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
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
        sub_008905C0(field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4), field<uint32_t>(field<uint32_t>(in_esi, 0x1ec), 0x2c), frame - 4, in_esi + 0x1F0);
    }
    if (field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4) != 0) {
        t55 = field<uint32_t>(in_esi, 0x204);
        t56 = field<uint32_t>(field<uint32_t>(in_esi, 0x204), 0x2c);
        v_mC = 0xE6D061D;
        r58 = sub_00891070(t55);
        r58 = t56;
    }
    if (field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4) != 0) {
        sub_008905C0(field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4), field<uint32_t>(field<uint32_t>(in_esi, 0x1fc), 0x2c), ebp_unk - 4, in_esi + 0x200);
    }
    if (field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4) != 0) {
        t61 = field<uint32_t>(in_esi, 0x204);
        t62 = field<uint32_t>(field<uint32_t>(in_esi, 0x204), 0x2c);
        field<uint32_t>(ebp_unk, 0xfffffff8) = 0xE6D061D;
        r63 = sub_00891070(t61);
        r63 = t62;
    }
    if (field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4) != 0) {
        sub_008905C0(field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4), field<uint32_t>(field<uint32_t>(in_esi, 0x1f4), 0x2c), ebp_unk - 4, in_esi + 0x1F8);
    }
    if (field<uint32_t>(field<uint32_t>(in_esi, 0x14), 0xd4) != 0) {
        t66 = field<uint32_t>(in_esi, 0x204);
        t67 = field<uint32_t>(field<uint32_t>(in_esi, 0x204), 0x2c);
        field<uint32_t>(ebp_unk, 0xfffffff8) = 0xE6D061D;
        r68 = sub_00891070(t66);
        r68 = t67;
    }
    field<uint8_t>(in_esi, 0x94) = 1;
    return 0;
}
    }
}
