// ---------------------------------------------------------------------------
// clAvatarSelectAnimation.cpp - reconstructed runtime sources, group "clAvatarSelectAnimation" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clAvatarSelectAnimation.h"
namespace mkdx {
    namespace ui {
// 0x00774A30 - clAvatarSelectAnimation__dtor_delete_009F63FC
// @lift 00774A30
// @this ecx
// @branches 1
// @indirect 0
// @calls 00774A60
uint32_t clAvatarSelectAnimation__dtor_delete_009F63FC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_00774A60(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x00774A60 - clAvatarSelectAnimation__vtable_init_00774A60
// @lift 00774A60
// @this ecx
// @branches 6
// @indirect 0
// @calls 00886790, 00402DE0, 00884F90, 00606C50, 0060D900, 00402CD0
uint32_t sub_00774A60(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t38;
    uint32_t edi_unk = guest_undefined();
    uint32_t _ct;
    uint32_t esi_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t47;
    uint32_t r49;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m14;
    double _fp0 = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    (void)a1;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0x9F63FC;
    v_m8 = 1;
    if (field<uint32_t>(a0, 0x84) == 0) goto L_00774B1D;
    t38 = field<uint32_t>(field<uint32_t>(a0, 0x84), 0x38);
    v_m14 = field<uint32_t>(field<uint32_t>(a0, 0x84), 0x38);
    if (t38 != 0) {
        do {
            _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x58), 0x10);
            invoke(_ct, gmem<uint32_t>(field<uint32_t>(edi_unk, 0x44) + esi_unk * 4), gmem<uint32_t>(field<uint32_t>(edi_unk, 0x40) + esi_unk * 4));
        } while (esi_unk + 1 < field<uint32_t>(field<uint32_t>(a0, 0x84), 0x38));
    }
    sub_00886790();
    field<uint8_t>(field<uint32_t>(a0, 0x84), 0x75) = 1;
    if (field<uint32_t>(field<uint32_t>(a0, 0x84), 0x8) == 0) goto L_00774B1D;
    if (field<uint8_t>(esi_unk, 0x74) == 0) {
        sub_00402DE0(esi_unk);
    }
    if (field<uint32_t>(esi_unk, 0x8) != 0) {
        gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
        sub_00884F90(eax_unk, ecx_clobber);
        _ct = field<uint32_t>(field<uint32_t>(esi_unk, 0x58), 0x8);
        invoke(_ct);
    }
    field<uint8_t>(ebp_unk, 0xfffffffc) = 0;
    sub_00606C50(field<uint32_t>(ebp_unk, 0x8) + 0xA0);
    t47 = field<uint32_t>(ebp_unk, 0x8);
    field<uint32_t>(ebp_unk, 0x8) = 0x9DAB14;
    field<uint32_t>(ebp_unk, 0xfffffffc) = 2;
    sub_0060D900(t47 + 0x84);
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    r49 = sub_00402CD0(t47 + 12);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r49;
    L_00774B1D:;
}
// 0x00774FE0 - clAvatarSelectAnimation__dtor_009F63FC
// @lift 00774FE0
// @this ecx
// @branches 2
// @indirect 0
// @calls 007754F0
uint32_t clAvatarSelectAnimation__dtor_009F63FC(uint32_t self, uint32_t in_esi)
{
    if (field<uint8_t>(field<uint32_t>(self, 0x84), 0x74) == 0) goto L_00774FFE;
    if (field<uint8_t>(self, 0x94) != 0) {
        sub_007754F0(guest_undefined(), self, guest_undefined(), in_esi);
    }
    return 0;
    L_00774FFE:;
}
// 0x007754F0 - clAvatarSelectAnimation__helper_007754F0
// @lift 007754F0
// @this ecx
// @branches 4
// @indirect 0
uint32_t sub_007754F0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t a0)
{
    uint32_t __pf__ = guest_undefined();
    uint32_t t26;
    uint32_t _ct;
    uint32_t t25;
    uint32_t t30;
    uint32_t t29;
    (void)in_eax;
    (void)self;
    (void)a0;
    if (field<uint32_t>(in_esi, 0x98) != 0) goto L_007755A8;
    if (__pf__) goto L_007755A8;
    if ((int32_t)field<uint32_t>(in_esi, 0x90) >= 10) goto L_007755A8;
    t25 = gmem<uint32_t>((gmem<uint32_t>(0x9F63CC - (field<uint32_t>(in_esi, 0x90) + field<uint32_t>(in_esi, 0x90) + (field<uint32_t>(in_esi, 0x90) + field<uint32_t>(in_esi, 0x90)))) * 8 - gmem<uint32_t>(0x9F63CC - (field<uint32_t>(in_esi, 0x90) + field<uint32_t>(in_esi, 0x90) + (field<uint32_t>(in_esi, 0x90) + field<uint32_t>(in_esi, 0x90))))) * 8 + 0xA9E1D8);
    t26 = field<uint32_t>(in_esi, 0x84);
    field<uint32_t>(in_esi, 0x9c) = gmem<uint32_t>((gmem<uint32_t>(0x9F63CC - (field<uint32_t>(in_esi, 0x90) + field<uint32_t>(in_esi, 0x90) + (field<uint32_t>(in_esi, 0x90) + field<uint32_t>(in_esi, 0x90)))) * 8 - gmem<uint32_t>(0x9F63CC - (field<uint32_t>(in_esi, 0x90) + field<uint32_t>(in_esi, 0x90) + (field<uint32_t>(in_esi, 0x90) + field<uint32_t>(in_esi, 0x90))))) * 8 + 0xA9E1D8);
    _ct = field<uint32_t>(field<uint32_t>(t26, 0x58), 0x14);
    invoke(_ct, t25, 1);
    t29 = gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(in_esi, 0x90) * 4 + 0x9F63D0) * 8 - gmem<uint32_t>(field<uint32_t>(in_esi, 0x90) * 4 + 0x9F63D0)) * 8 + 0xA9E1D8);
    t30 = field<uint32_t>(in_esi, 0x84);
    field<uint32_t>(in_esi, 0x9c) = gmem<uint32_t>((gmem<uint32_t>(field<uint32_t>(in_esi, 0x90) * 4 + 0x9F63D0) * 8 - gmem<uint32_t>(field<uint32_t>(in_esi, 0x90) * 4 + 0x9F63D0)) * 8 + 0xA9E1D8);
    _ct = field<uint32_t>(field<uint32_t>(t30, 0x58), 0x14);
    invoke(_ct, t29, 1);
    ++field<uint32_t>(in_esi, 0x90);
    if (field<uint32_t>(in_esi, 0x90) == 10) {
        field<uint8_t>(in_esi, 0x94) = 0;
    }
    return 0;
    L_007755A8:;
}
// 0x00886790 - clAvatarSelectAnimation__update
// @lift 00886790
// @branches 10
// @indirect 0
uint32_t clAvatarSelectAnimation__update(uint32_t in_esi)
{
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t t55;
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t t56;
    uint32_t t57;
    uint32_t t58;
    uint32_t t59;
    uint32_t t60;
    uint32_t t61;
    uint32_t t62;
    uint32_t edi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t63;
    uint32_t t64;
    uint32_t v_m8;
    uint32_t v_m18;
    uint32_t v_m14;
    uint32_t v_m10;
    uint32_t v_mC;
    double _fp0;
    if (field<uint32_t>(in_esi, 0x70) != 0) {
        if ((int32_t)field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x10), 0x2c), 0x18) >= 4) {
            v_m8 = ((field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x10), 0x2c), 0x18) - 4 >> 2) + 1) * 4;
            do {
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                t55 = field<uint32_t>(in_esi, 0x70);
                v_m18 = _fp0;
                v_m14 = _fp0;
                v_m10 = _fp0;
                v_mC = _fp0;
                if (t55 != 0) {
                    t56 = field<uint32_t>(eax_unk, 0x1c);
                    gmem<uint32_t>(field<uint32_t>(eax_unk, 0x1c) + ecx_unk * 1) = 0;
                    gmem<uint32_t>(t56 + ecx_unk + 0x4) = _fp0;
                    gmem<uint32_t>(t56 + ecx_unk + 0x8) = _fp0;
                    gmem<uint32_t>(t56 + ecx_unk + 0xC) = _fp0;
                    gmem<uint32_t>(t56 + ecx_unk + 0x10) = _fp0;
                }
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                t57 = field<uint32_t>(in_esi, 0x70);
                v_m18 = _fp0;
                v_m14 = _fp0;
                v_m10 = _fp0;
                v_mC = _fp0;
                if (t57 != 0) {
                    t58 = field<uint32_t>(eax_unk, 0x1c);
                    gmem<uint32_t>(field<uint32_t>(eax_unk, 0x1c) + ecx_unk * 1 + 0x14) = 0;
                    gmem<uint32_t>(t58 + ecx_unk * 1 + 0x14 + 0x4) = _fp0;
                    gmem<uint32_t>(t58 + ecx_unk * 1 + 0x14 + 0x8) = _fp0;
                    gmem<uint32_t>(t58 + ecx_unk * 1 + 0x14 + 0xC) = _fp0;
                    gmem<uint32_t>(t58 + ecx_unk * 1 + 0x14 + 0x10) = _fp0;
                }
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                t59 = field<uint32_t>(in_esi, 0x70);
                v_m18 = _fp0;
                v_m14 = _fp0;
                v_m10 = _fp0;
                v_mC = _fp0;
                if (t59 != 0) {
                    t60 = field<uint32_t>(eax_unk, 0x1c);
                    gmem<uint32_t>(field<uint32_t>(eax_unk, 0x1c) + ecx_unk * 1 + 0x28) = 0;
                    gmem<uint32_t>(t60 + ecx_unk * 1 + 0x28 + 0x4) = _fp0;
                    gmem<uint32_t>(t60 + ecx_unk * 1 + 0x28 + 0x8) = _fp0;
                    gmem<uint32_t>(t60 + ecx_unk * 1 + 0x28 + 0xC) = _fp0;
                    gmem<uint32_t>(t60 + ecx_unk * 1 + 0x28 + 0x10) = _fp0;
                }
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                t61 = field<uint32_t>(in_esi, 0x70);
                v_m18 = _fp0;
                v_m14 = _fp0;
                v_m10 = _fp0;
                v_mC = _fp0;
                if (t61 != 0) {
                    t62 = field<uint32_t>(eax_unk, 0x1c);
                    gmem<uint32_t>(field<uint32_t>(eax_unk, 0x1c) + ecx_unk * 1 + 0x3C) = 0;
                    gmem<uint32_t>(t62 + ecx_unk * 1 + 0x3C + 0x4) = _fp0;
                    gmem<uint32_t>(t62 + ecx_unk * 1 + 0x3C + 0x8) = _fp0;
                    gmem<uint32_t>(t62 + ecx_unk * 1 + 0x3C + 0xC) = _fp0;
                    gmem<uint32_t>(t62 + ecx_unk * 1 + 0x3C + 0x10) = _fp0;
                }
            } while (edi_unk != 1);
        }
        if (eax_unk < ebx_unk) {
            do {
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                t63 = field<uint32_t>(in_esi, 0x70);
                field<uint32_t>(ebp_unk, 0xffffffec) = _fp0;
                field<uint32_t>(ebp_unk, 0xfffffff0) = _fp0;
                field<uint32_t>(ebp_unk, 0xfffffff4) = _fp0;
                field<uint32_t>(ebp_unk, 0xfffffff8) = _fp0;
                if (t63 != 0) {
                    t64 = field<uint32_t>(eax_unk, 0x1c);
                    gmem<uint32_t>(field<uint32_t>(eax_unk, 0x1c) + ecx_unk * 1) = 0;
                    gmem<uint32_t>(t64 + ecx_unk + 0x4) = field<uint32_t>(ebp_unk, 0xffffffec);
                    gmem<uint32_t>(t64 + ecx_unk + 0x8) = field<uint32_t>(ebp_unk, 0xfffffff0);
                    gmem<uint32_t>(t64 + ecx_unk + 0xC) = field<uint32_t>(ebp_unk, 0xfffffff4);
                    gmem<uint32_t>(t64 + ecx_unk + 0x10) = field<uint32_t>(ebp_unk, 0xfffffff8);
                }
            } while (edi_unk - 1 != 0);
        }
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    }
    return 0;
}
    }
}
