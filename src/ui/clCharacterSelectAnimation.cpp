// ---------------------------------------------------------------------------
// clCharacterSelectAnimation.cpp - reconstructed runtime sources, group "clCharacterSelectAnimation" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clCharacterSelectAnimation.h"
namespace mkdx {
    namespace ui {
// 0x00778530 - clCharacterSelectAnimation__dtor_delete_009F65CC
// @lift 00778530
// @this ecx
// @branches 1
// @indirect 0
// @calls 00778560
uint32_t clCharacterSelectAnimation__dtor_delete_009F65CC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_00778560(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x00778560 - clCharacterSelectAnimation__vtable_init_00778560
// @lift 00778560
// @this ecx
// @branches 19
// @indirect 0
// @calls 00778F00, 00402DE0, 00884F90, 00402CD0
uint32_t sub_00778560(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t _ct;
    uint32_t ebx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t v_m14_unk = guest_undefined();
    uint32_t t113;
    uint32_t t116;
    uint32_t t120;
    uint32_t t123;
    uint32_t t125;
    uint32_t ebp_unk = guest_undefined();
    uint32_t t129;
    uint32_t t133;
    uint32_t t135;
    uint32_t r137;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m14;
    double _fp0 = guest_undefined();
    (void)self;
    (void)a3;
    (void)a1;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0x9F65CC;
    v_m8 = 2;
    sub_00778F00(a0, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx);
    if (field<uint32_t>(a0, 0x170) > 0) {
        v_m14 = field<uint32_t>(a0, 0x170);
        do {
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x84), 0x58), 0x14);
            invoke(_ct, field<uint32_t>(ebx_unk, 0x8), 0);
            field<uint8_t>(field<uint32_t>(a0, 0x84), 0x75) = 1;
            if (field<uint32_t>(field<uint32_t>(a0, 0x84), 0x8) == 0) goto L_00778607;
            if (field<uint8_t>(edi_unk, 0x74) == 0) {
                sub_00402DE0(edi_unk);
            }
            if (field<uint32_t>(edi_unk, 0x8) != 0) {
                gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
                sub_00884F90(eax_unk, ecx_clobber);
                _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x58), 0x8);
                invoke(_ct);
            }
            v_m14 = v_m14_unk - 1;
        } while (v_m14_unk != 1);
    }
    t113 = field<uint32_t>(a0, 0x16c);
    field<uint32_t>(a0, 0x16c) = field<uint32_t>(a0, 0x16c);
    field<uint32_t>(field<uint32_t>(a0, 0x16c), 0x4) = field<uint32_t>(a0, 0x16c);
    field<uint32_t>(a0, 0x170) = 0;
    if (t113 != field<uint32_t>(a0, 0x16c)) {
        do {
            t116 = gmem<uint32_t>(eax_unk);
            --g_00EAF02C;
            free(eax_unk);
        } while (t116 != field<uint32_t>(a0, 0x16c));
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x84), 0x58), 0x14);
    invoke(_ct, 0x3D3F1D95, 0);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x84), 0x58), 0x14);
    invoke(_ct, 0x3F871527, 0);
    t120 = field<uint32_t>(a0, 0x16c);
    field<uint32_t>(a0, 0x16c) = field<uint32_t>(a0, 0x16c);
    field<uint32_t>(field<uint32_t>(a0, 0x16c), 0x4) = field<uint32_t>(a0, 0x16c);
    field<uint32_t>(a0, 0x170) = 0;
    if (t120 != field<uint32_t>(a0, 0x16c)) {
        do {
            t123 = gmem<uint32_t>(eax_unk);
            --g_00EAF02C;
            free(eax_unk);
        } while (t123 != field<uint32_t>(a0, 0x16c));
    }
    t125 = field<uint32_t>(a0, 0x16c);
    --g_00EAF02C;
    free(t125);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 0;
    if (field<uint32_t>(a0, 0x168) == 0) goto L_0077872F;
    --field<uint32_t>(a0, 0x168);
    if (field<uint32_t>(a0, 0x168) == 0) {
        if (field<uint32_t>(a0, 0x164) != 0) {
            _ct = field<uint32_t>(a0, 0x164);
            invoke(_ct, 1);
        }
        t129 = field<uint32_t>(a0, 0x168);
        field<uint32_t>(a0, 0x164) = 0;
        if (gmem<uint32_t>(t129) != 0) goto L_00778729;
        if (field<uint32_t>(eax_unk, 0x4) == 0) {
            --g_00EAF02C;
            free(eax_unk);
        }
        field<uint32_t>(a0, 0x168) = 0;
    }
    a0 = 0x9DAB14;
    field<uint32_t>(ebp_unk, 0xfffffffc) = 3;
    if (field<uint32_t>(a0, 0x88) == 0) goto L_0077879F;
    --field<uint32_t>(a0, 0x88);
    if (field<uint32_t>(a0, 0x88) == 0) {
        if (field<uint32_t>(a0, 0x84) != 0) {
            sub_00402CD0(field<uint32_t>(a0, 0x84));
            t133 = field<uint32_t>(a0, 0x84);
            --g_00EAF02C;
            free(t133);
        }
        t135 = field<uint32_t>(a0, 0x88);
        field<uint32_t>(a0, 0x84) = 0;
        if (gmem<uint32_t>(t135) != 0) goto L_00778795;
        if (field<uint32_t>(eax_unk, 0x4) == 0) {
            --g_00EAF02C;
            free(eax_unk);
        }
        field<uint32_t>(a0, 0x88) = 0;
    }
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    r137 = sub_00402CD0(a0 + 12);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r137;
    L_00778607:;
    L_00778729:;
    L_0077872F:;
    L_00778795:;
    L_0077879F:;
}
// 0x00778B80 - clCharacterSelectAnimation__vslot2_009F65CC
// @lift 00778B80
// @this ecx
// @branches 3
// @indirect 0
uint32_t clCharacterSelectAnimation__vslot2_009F65CC(uint32_t self)
{
    uint32_t phi1;
    uint32_t _ct;
    uint32_t r4;
    if (field<uint32_t>(self, 0x84) == 0) {
        phi1 = field<uint32_t>(self, 0x84) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(self, 0x84), 0x74) & 0xFF;
    } else {
        phi1 = field<uint32_t>(self, 0x84) & 0xFFFFFF00 | field<uint8_t>(self, 0x80) & 0xFF;
    }
    if ((uint8_t)phi1 == 0) goto L_00778BB0;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x164), 0x4);
    r4 = invoke(_ct);
    if ((uint8_t)r4 != 0) {
        return 1;
    }
    return 0;
    L_00778BB0:;
}
// 0x007791A0 - clCharacterSelectAnimation__helper_007791A0
// @lift 007791A0
// @branches 7
// @indirect 0
uint32_t sub_007791A0(uint32_t in_eax, uint32_t in_esi)
{
    uint32_t __pf__ = guest_undefined();
    uint32_t _ct;
    (void)in_eax;
    if (__pf__) goto L_007792A7;
    if (field<uint32_t>(in_esi, 0x98) < field<uint32_t>(in_esi, 0x90)) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>(0xA9CD68 - (field<uint32_t>(in_esi, 0x98) * 8 - field<uint32_t>(in_esi, 0x98) + (field<uint32_t>(in_esi, 0x98) * 8 - field<uint32_t>(in_esi, 0x98)) + (field<uint32_t>(in_esi, 0x98) * 8 - field<uint32_t>(in_esi, 0x98) + (field<uint32_t>(in_esi, 0x98) * 8 - field<uint32_t>(in_esi, 0x98))) + (field<uint32_t>(in_esi, 0x98) * 8 - field<uint32_t>(in_esi, 0x98) + (field<uint32_t>(in_esi, 0x98) * 8 - field<uint32_t>(in_esi, 0x98)) + (field<uint32_t>(in_esi, 0x98) * 8 - field<uint32_t>(in_esi, 0x98) + (field<uint32_t>(in_esi, 0x98) * 8 - field<uint32_t>(in_esi, 0x98)))))), 1);
    }
    if (field<uint32_t>(in_esi, 0x98) < 0x13 - field<uint32_t>(in_esi, 0x90)) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>(0xA9CF98 - (field<uint32_t>(in_esi, 0x98) * 8 - field<uint32_t>(in_esi, 0x98) + (field<uint32_t>(in_esi, 0x98) * 8 - field<uint32_t>(in_esi, 0x98)) + (field<uint32_t>(in_esi, 0x98) * 8 - field<uint32_t>(in_esi, 0x98) + (field<uint32_t>(in_esi, 0x98) * 8 - field<uint32_t>(in_esi, 0x98))) + (field<uint32_t>(in_esi, 0x98) * 8 - field<uint32_t>(in_esi, 0x98) + (field<uint32_t>(in_esi, 0x98) * 8 - field<uint32_t>(in_esi, 0x98)) + (field<uint32_t>(in_esi, 0x98) * 8 - field<uint32_t>(in_esi, 0x98) + (field<uint32_t>(in_esi, 0x98) * 8 - field<uint32_t>(in_esi, 0x98)))))), 1);
    }
    if (g_00EB90AC != 0) goto L_0077927D;
    if (field<uint32_t>(in_esi, 0x98) >= (int32_t)(field<uint32_t>(in_esi, 0x90) - (field<uint32_t>(in_esi, 0x90) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x58), 0x14);
        invoke(_ct, 0x3D3F1D95, 1);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x58), 0x14);
        invoke(_ct, 0x302CC365, 0);
    }
    ++field<uint32_t>(in_esi, 0x98);
    if ((int32_t)field<uint32_t>(in_esi, 0x98) <= (int32_t)field<uint32_t>(in_esi, 0x90)) goto L_007792A7;
    if ((int32_t)field<uint32_t>(in_esi, 0x98) > (int32_t)(0x13 - field<uint32_t>(in_esi, 0x90))) {
        field<uint16_t>(in_esi, 0x134) = 1;
    }
    return 0;
    L_0077927D:;
    L_007792A7:;
}
// 0x007797F0 - clCharacterSelectAnimation__dtor_009F65CC
// @lift 007797F0
// @this ecx
// @branches 17
// @indirect 0
// @calls 00778BC0, 00778F00, 007791A0
uint32_t clCharacterSelectAnimation__dtor_009F65CC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t edi_unk = guest_undefined();
    uint32_t _ct;
    uint32_t ebx_unk = guest_undefined();
    uint32_t t75;
    uint32_t eax_unk = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t t79;
    uint32_t t81;
    uint32_t t80;
    uint32_t t82;
    uint32_t t85;
    uint32_t edx_unk = guest_undefined();
    uint32_t r86;
    uint32_t v_m1C_unk = guest_undefined();
    uint32_t t87;
    uint32_t v_m8_unk = guest_undefined();
    uint32_t t89;
    uint32_t ebp_unk = guest_undefined();
    uint32_t t91;
    uint32_t t92;
    uint32_t v_m8;
    uint32_t v_m18;
    uint32_t v_m14;
    uint32_t v_m10;
    uint32_t v_mC;
    uint32_t v_m1C;
    double _fp0;
    double _fp1;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    if (field<uint8_t>(field<uint32_t>(self, 0x84), 0x74) != 0) {
        if (field<uint8_t>(self, 0x134) == 0) goto L_007798BC;
        sub_00778BC0(self, 0);
        sub_00778F00(self);
        field<uint8_t>(self, 0x134) = 0;
        if (field<uint32_t>(self, 0x8c) > 0) {
            do {
                if (gmem<uint8_t>(field<uint32_t>(edi_unk, 0xffffffb4) + self * 1 + 0x14A) != 0) {
                    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
                    invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(edi_unk) * 8 - gmem<uint32_t>(edi_unk)) * 8 + 0xA9CB70 + 0x2C), 1);
                }
            } while (ebx_unk + 1 < field<uint32_t>(self, 0x8c));
        }
        t75 = field<uint32_t>(g_00EAEE6C, 0x14);
        field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xec2) = 1;
        field<uint8_t>(t75, 0xebd) = 1;
        if (field<uint8_t>(t75, 0x481) != 0) {
            field<uint8_t>(eax_unk, 0x481) = 0;
            goto L_007798BC;
        }
        field<uint8_t>(eax_unk, 0x480) = 1;
        field<uint32_t>(eax_unk, 0x47c) = _fp0;
        L_007798BC:;
        if (field<uint8_t>(self, 0x135) != 0) {
            sub_007791A0(guest_undefined(), guest_undefined());
        }
        if (g_00EAF498 == 0) goto L_00779A81;
        if ((field<uint32_t>(g_00EAF498, 0x4c) & 0x80000) == 0) goto L_00779A81;
        field<uint32_t>(self, 0x136) = 0x1010101;
        field<uint32_t>(self, 0x13a) = 0x1010101;
        field<uint32_t>(self, 0x13e) = 0x1010101;
        field<uint32_t>(self, 0x142) = 0x1010101;
        field<uint32_t>(self, 0x146) = 0x1010101;
        v_m8 = 0;
        if ((int32_t)field<uint32_t>(self, 0x8c) > 0) {
            do {
                _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                t79 = field<uint32_t>(self, 0x164);
                v_m18 = _fp0;
                t80 = field<uint32_t>(t79, 0x40);
                v_m14 = _fp0;
                t81 = field<uint32_t>(self, 0x84);
                v_m10 = _fp1;
                t82 = field<uint32_t>(t81, 0x8);
                v_mC = _fp1;
                t85 = field<uint32_t>(t82, 0x70);
                v_m1C = t80 + (gmem<uint32_t>(ebx_unk) + gmem<uint32_t>(ebx_unk) * 4) * 4;
                if (t85 != 0) {
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    _ct = gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 0x24);
                    r86 = invoke(_ct, edx_unk);
                    t87 = field<uint32_t>(edi_unk, 0x1c) + (r86 + r86 * 4) * 4;
                    gmem<uint32_t>(field<uint32_t>(edi_unk, 0x1c) + (r86 + r86 * 4) * 4) = v_m1C_unk;
                    field<uint32_t>(t87, 0x4) = _fp0;
                    field<uint32_t>(t87, 0x8) = _fp0;
                    field<uint32_t>(t87, 0xc) = _fp1;
                    field<uint32_t>(t87, 0x10) = _fp1;
                }
                t89 = v_m8_unk + 1;
                v_m8 = v_m8_unk + 1;
            } while (t89 < field<uint32_t>(self, 0x8c));
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        }
        if (field<uint32_t>(self, 0x8c) > 0) {
            do {
                t91 = field<uint32_t>(self, 0x84);
                t92 = (int32_t)edi_unk >= (int32_t)field<uint32_t>(self, 0x90) & 0xFF;
                field<uint32_t>(ebp_unk, 0xfffffffc) = gmem<uint32_t>((gmem<uint32_t>(ebx_unk) * 8 - gmem<uint32_t>(ebx_unk)) * 8 + 0xA9CB70 + 0x14);
                _ct = field<uint32_t>(field<uint32_t>(t91, 0x58), 0x14);
                invoke(_ct, field<uint32_t>(ebp_unk, 0xfffffffc), t92 + 7);
            } while (edi_unk + 1 < field<uint32_t>(self, 0x8c));
        }
        if ((int32_t)field<uint32_t>(self, 0x8c) > 0) {
            goto L_00779A30;
            L_00779A30:;
            field<uint32_t>(ebp_unk, 0xfffffffc) = 0;
            if (gmem<uint8_t>(field<uint32_t>(edi_unk, 0xffffffb4) + self * 1 + 0x136) == 0) {
                field<uint32_t>(ebp_unk, 0xfffffffc) = 1;
            }
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
            invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(edi_unk) * 8 - gmem<uint32_t>(edi_unk)) * 8 + 0xA9CB70 + 0x28), field<uint32_t>(ebp_unk, 0xfffffffc));
            if ((int32_t)(ebx_unk + 1) < (int32_t)field<uint32_t>(self, 0x8c)) goto L_00779A30;
        }
    }
    return 0;
    L_00779A81:;
}
    }
}
