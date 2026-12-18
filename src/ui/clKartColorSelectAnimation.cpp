// ---------------------------------------------------------------------------
// clKartColorSelectAnimation.cpp - reconstructed runtime sources, group "clKartColorSelectAnimation" (7 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clKartColorSelectAnimation.h"
namespace mkdx {
    namespace ui {
// 0x0079F940 - clKartColorSelectAnimation__dtor_delete_009FA768
// @lift 0079F940
// @this ecx
// @branches 1
// @indirect 0
// @calls 0079F970
uint32_t clKartColorSelectAnimation__dtor_delete_009FA768(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_0079F970(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x0079F970 - clKartColorSelectAnimation__vtable_init_0079F970
// @lift 0079F970
// @this ecx
// @branches 21
// @indirect 0
// @calls 007A0100, 00402DE0, 00884F90, 008494D0, 00402CD0
uint32_t sub_0079F970(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t _ct;
    uint32_t ebx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t v_m14_unk = guest_undefined();
    uint32_t t112;
    uint32_t t116;
    uint32_t ebp_unk = guest_undefined();
    uint32_t t124;
    uint32_t t129;
    uint32_t t131;
    uint32_t r133;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m14;
    double _fp0 = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    (void)a1;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0x9FA768;
    v_m8 = 3;
    if (field<uint32_t>(a0, 0x114) == 0) goto L_0079FADC;
    sub_007A0100(guest_undefined(), a0, guest_undefined(), guest_undefined());
    if (field<uint32_t>(a0, 0x84) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(a0 + field<uint32_t>(a0, 0xf4) * 4 + 0x108) * 8 - gmem<uint32_t>(a0 + field<uint32_t>(a0, 0xf4) * 4 + 0x108)) * 8 + 0xA9E1D8 + 0x20), 0);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(a0 + field<uint32_t>(a0, 0xf4) * 4 + 0x108) * 8 - gmem<uint32_t>(a0 + field<uint32_t>(a0, 0xf4) * 4 + 0x108)) * 8 + 0xA9E1D8 + 0x24), 0);
    }
    if (field<uint32_t>(a0, 0x130) > 0) {
        v_m14 = field<uint32_t>(a0, 0x130);
        do {
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x84), 0x58), 0x14);
            invoke(_ct, field<uint32_t>(ebx_unk, 0x8), 3);
            field<uint8_t>(field<uint32_t>(a0, 0x84), 0x75) = 1;
            if (field<uint32_t>(field<uint32_t>(a0, 0x84), 0x8) == 0) goto L_0079FA91;
            if (field<uint8_t>(esi_unk, 0x74) == 0) {
                sub_00402DE0(esi_unk);
            }
            if (field<uint32_t>(esi_unk, 0x8) != 0) {
                gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
                sub_00884F90(eax_unk, ecx_clobber);
                _ct = field<uint32_t>(field<uint32_t>(esi_unk, 0x58), 0x8);
                invoke(_ct);
            }
            v_m14 = v_m14_unk - 1;
        } while (v_m14_unk != 1);
    }
    t112 = field<uint32_t>(a0, 0x12c);
    field<uint32_t>(a0, 0x12c) = field<uint32_t>(a0, 0x12c);
    field<uint32_t>(field<uint32_t>(a0, 0x12c), 0x4) = field<uint32_t>(a0, 0x12c);
    field<uint32_t>(a0, 0x130) = 0;
    if (t112 != field<uint32_t>(a0, 0x12c)) {
        do {
            free(eax_unk);
        } while (gmem<uint32_t>(eax_unk) != field<uint32_t>(a0, 0x12c));
        goto L_0079FAE2;
    }
    L_0079FAE2:;
    t116 = field<uint32_t>(a0, 0x12c);
    field<uint32_t>(a0, 0x12c) = field<uint32_t>(a0, 0x12c);
    field<uint32_t>(field<uint32_t>(a0, 0x12c), 0x4) = field<uint32_t>(a0, 0x12c);
    field<uint32_t>(a0, 0x130) = 0;
    if (t116 != field<uint32_t>(a0, 0x12c)) {
        do {
            free(eax_unk);
        } while (gmem<uint32_t>(eax_unk) != field<uint32_t>(a0, 0x12c));
    }
    g_00EAF02C = ebx_unk - 1;
    free(field<uint32_t>(a0, 0x12c));
    field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
    if (field<uint32_t>(a0, 0x128) == 0) goto L_0079FB9C;
    --field<uint32_t>(a0, 0x128);
    if (field<uint32_t>(a0, 0x128) == 0) {
        if (field<uint32_t>(a0, 0x124) != 0) {
            _ct = field<uint32_t>(a0, 0x124);
            invoke(_ct, 1);
        }
        t124 = field<uint32_t>(a0, 0x128);
        field<uint32_t>(a0, 0x124) = 0;
        if (gmem<uint32_t>(t124) != 0) goto L_0079FB92;
        if (field<uint32_t>(eax_unk, 0x4) == 0) {
            g_00EAF02C = ebx_unk - 1;
            free(eax_unk);
        }
        field<uint32_t>(a0, 0x128) = 0;
    }
    sub_008494D0();
    a0 = 0x9DAB14;
    field<uint32_t>(ebp_unk, 0xfffffffc) = 4;
    if (field<uint32_t>(a0, 0x88) == 0) goto L_0079FC17;
    --field<uint32_t>(a0, 0x88);
    if (field<uint32_t>(a0, 0x88) == 0) {
        if (field<uint32_t>(a0, 0x84) != 0) {
            sub_00402CD0(field<uint32_t>(a0, 0x84));
            t129 = field<uint32_t>(a0, 0x84);
            --g_00EAF02C;
            free(t129);
        }
        t131 = field<uint32_t>(a0, 0x88);
        field<uint32_t>(a0, 0x84) = 0;
        if (gmem<uint32_t>(t131) != 0) goto L_0079FC11;
        if (field<uint32_t>(eax_unk, 0x4) == 0) {
            --g_00EAF02C;
            free(eax_unk);
        }
        field<uint32_t>(a0, 0x88) = 0;
    }
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    r133 = sub_00402CD0(a0 + 12);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r133;
    L_0079FA91:;
    L_0079FADC:;
    L_0079FB92:;
    L_0079FB9C:;
    L_0079FC11:;
    L_0079FC17:;
}
// 0x007A0100 - clKartColorSelectAnimation__helper_007A0100
// @lift 007A0100
// @this ecx
// @branches 4
// @indirect 0
uint32_t sub_007A0100(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    (void)in_esi;
    (void)in_edi;
    if (field<uint32_t>(self, 0x84) != 0) {
        if (in_eax == 0) {
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
            invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0x108) * 8 - gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0x108)) * 8 + 0xA9E1D8), 0);
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
    return invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0x108) * 8 - gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0x108)) * 8 + 0xA9E1D8 + 0x4), 1);
        }
        if (in_eax == 1) {
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
            invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0x108) * 8 - gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0x108)) * 8 + 0xA9E1D8), 0);
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
            invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0x108) * 8 - gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0x108)) * 8 + 0xA9E1D8 + 0x4), 2);
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
    return invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0x108) * 8 - gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0x108)) * 8 + 0xA9E1D8 + 0xC), 1);
        }
        if (in_eax == 2) {
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
            invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0x108) * 8 - gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0x108)) * 8 + 0xA9E1D8 + 0x4), 0);
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
            invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0x108) * 8 - gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0x108)) * 8 + 0xA9E1D8), 2);
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
            invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0x108) * 8 - gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0x108)) * 8 + 0xA9E1D8 + 0x8), 1);
        }
    }
    return 0;
}
// 0x007A02A0 - clKartColorSelectAnimation__helper_007A02A0
// @lift 007A02A0
// @this ecx
// @branches 7
// @indirect 0
uint32_t sub_007A02A0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    (void)in_esi;
    (void)in_edi;
    if (field<uint32_t>(self, 0x84) == 0) goto L_007A03A5;
    if (in_eax == 1) {
        if (field<uint32_t>(self, 0xf4) == 0) goto L_007A02F7;
        if (gmem<uint8_t>(field<uint32_t>(self, 0xf4) + self * 1 + 0x11E) != 0) {
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
            invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0x108) * 8 - gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0x108)) * 8 + 0xA9E1D8 + 0x24), 1);
        }
        if (field<uint32_t>(self, 0xf4) == field<uint32_t>(self, 0x114) - 1) goto L_007A03A5;
        if (gmem<uint8_t>(field<uint32_t>(self, 0xf4) + self * 1 + 0x11E) == 0) goto L_007A03A5;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
    return invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0x108) * 8 - gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0x108)) * 8 + 0xA9E1D8 + 0x20), 1);
    }
    if (in_eax == 0) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0x108) * 8 - gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0x108)) * 8 + 0xA9E1D8 + 0x20), 0);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0x108) * 8 - gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0x108)) * 8 + 0xA9E1D8 + 0x24), 0);
    }
    return 0;
    L_007A02F7:;
    L_007A03A5:;
}
// 0x007A0930 - clKartColorSelectAnimation__dtor_009FA768
// @lift 007A0930
// @this ecx
// @branches 19
// @indirect 0
// @calls 007A0100, 007A02A0, 007A03B0
uint32_t clKartColorSelectAnimation__dtor_009FA768(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t t83;
    uint32_t edi_unk = guest_undefined();
    uint32_t v_mC_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t _ct;
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t t89;
    uint32_t t90;
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t95;
    uint32_t t96;
    uint32_t t98;
    uint32_t r99;
    uint32_t t101;
    uint32_t t100;
    uint32_t t103;
    uint32_t t104;
    uint32_t t105;
    uint32_t t107;
    uint32_t v_m8;
    uint32_t v_mC;
    double _fp0;
    double _fp1;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    t83 = field<uint32_t>(self, 0x84);
    v_m8 = field<uint32_t>(self, 0x84);
    if (t83 == 0) goto L_007A0BF5;
    if (field<uint8_t>(edi_unk, 0x74) != 0) {
        if (field<uint8_t>(self, 0x11c) == 0) goto L_007A0A4A;
        sub_007A0100(guest_undefined(), self, guest_undefined(), guest_undefined());
        sub_007A02A0(guest_undefined(), self, guest_undefined(), guest_undefined());
        field<uint8_t>(self, 0x11c) = 0;
        v_mC = 0;
        if ((int32_t)field<uint32_t>(self, 0x114) > 0) {
            do {
                if (gmem<uint8_t>(self + v_mC_unk * 1 + 0x121) == 0) {
                    _ct = field<uint32_t>(edx_unk, 0x14);
                    invoke(_ct, gmem<uint32_t>((ecx_unk - eax_unk) * 8 + 0xA9E1D8 + 0x2C), 1);
                } else {
                    _ct = field<uint32_t>(edx_unk, 0x14);
                    invoke(_ct, gmem<uint32_t>((ecx_unk - eax_unk) * 8 + 0xA9E1D8 + 0x2C), 0);
                }
                _ct = gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 0x14);
                invoke(_ct, gmem<uint32_t>(gmem<uint32_t>(ebx_unk) * 4 + 0xA9EA60));
                t89 = v_mC_unk + 1;
                v_mC = v_mC_unk + 1;
            } while (t89 < field<uint32_t>(self, 0x114));
        }
        t90 = field<uint32_t>(g_00EAEE6C, 0x14);
        field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xec2) = 1;
        field<uint8_t>(t90, 0xebd) = 1;
        if (field<uint8_t>(t90, 0x481) != 0) {
            field<uint8_t>(eax_unk, 0x481) = 0;
            goto L_007A0A4A;
        }
        field<uint8_t>(eax_unk, 0x480) = 1;
        field<uint32_t>(eax_unk, 0x47c) = _fp0;
        L_007A0A4A:;
        if (field<uint8_t>(self, 0x11d) != 0) {
            sub_007A03B0();
        }
        if (g_00EAF498 == 0) goto L_007A0BF4;
        if ((field<uint32_t>(g_00EAF498, 0x4c) & 0x80000) == 0) goto L_007A0BF4;
        field<uint16_t>(self, 0x11e) = 0x1010101;
        field<uint8_t>(self, 0x120) = 0x1010101;
        if (field<uint32_t>(self, 0x114) > 0) {
            do {
                if (ebx_unk == 0) {
                }
                _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                field<uint32_t>(ebp_unk, 0xffffffe8) = _fp0;
                field<uint32_t>(ebp_unk, 0xffffffec) = _fp0;
                t95 = field<uint32_t>(edi_unk, 0x8);
                t96 = field<uint32_t>(field<uint32_t>(self, 0x124), 0x40);
                field<uint32_t>(ebp_unk, 0xfffffff0) = _fp1;
                field<uint32_t>(ebp_unk, 0xfffffff4) = _fp1;
                t98 = field<uint32_t>(t95, 0x70);
                field<uint32_t>(ebp_unk, 0xffffffe4) = t96 + (ecx_unk + ecx_unk * 4) * 4;
                if (t98 != 0) {
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    _ct = gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 0x24);
                    r99 = invoke(_ct, edx_unk);
                    t100 = field<uint32_t>(edi_unk, 0x1c) + (r99 + r99 * 4) * 4;
                    t101 = field<uint32_t>(ebp_unk, 0xffffffe8);
                    gmem<uint32_t>(field<uint32_t>(edi_unk, 0x1c) + (r99 + r99 * 4) * 4) = field<uint32_t>(ebp_unk, 0xffffffe4);
                    t103 = field<uint32_t>(ebp_unk, 0xffffffec);
                    field<uint32_t>(t100, 0x4) = t101;
                    t104 = field<uint32_t>(ebp_unk, 0xfffffff0);
                    field<uint32_t>(t100, 0x8) = t103;
                    t105 = field<uint32_t>(ebp_unk, 0xfffffff4);
                    field<uint32_t>(t100, 0xc) = t104;
                    field<uint32_t>(t100, 0x10) = t105;
                }
            } while (ebx_unk + 1 < field<uint32_t>(self, 0x114));
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        }
        field<uint32_t>(ebp_unk, 0xfffffff8) = 0;
        if ((int32_t)field<uint32_t>(self, 0x114) > 0) {
            do {
                _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x58), 0x14);
                invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(edi_unk) * 8 - gmem<uint32_t>(edi_unk)) * 8 + 0xA9E1D8 + 0x14), 1);
                t107 = field<uint32_t>(ebp_unk, 0xfffffff8) + 1;
                ++field<uint32_t>(ebp_unk, 0xfffffff8);
            } while (t107 < field<uint32_t>(self, 0x114));
        }
        if ((int32_t)field<uint32_t>(self, 0x114) > 0) {
            field<uint32_t>(ebp_unk, 0xfffffff8) = field<uint32_t>(ebp_unk, 0xfffffffc) + 0x58;
            do {
                if (gmem<uint8_t>(self + edi_unk * 1 + 0x11E) != 0) goto L_007A0BC4;
                L_007A0BC4:;
                _ct = field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff8), 0x14);
                invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(ebx_unk) * 8 - gmem<uint32_t>(ebx_unk)) * 8 + 0xA9E1D8 + 0x28), ecx_unk);
            } while ((int32_t)(edi_unk + 1) < (int32_t)field<uint32_t>(self, 0x114));
        }
    }
    return 0;
    L_007A0BF4:;
    L_007A0BF5:;
}
// 0x007A0C00 - clKartColorSelectAnimation__vslot2_009FA768
// @lift 007A0C00
// @this ecx
// @branches 3
// @indirect 0
uint32_t clKartColorSelectAnimation__vslot2_009FA768(uint32_t self)
{
    uint32_t _ct;
    uint32_t r4;
    if (field<uint32_t>(self, 0x84) == 0) {
        return field<uint32_t>(self, 0x84) & 0xFFFFFF00 | 1;
    }
    if (field<uint8_t>(field<uint32_t>(self, 0x84), 0x74) == 0) goto L_007A0C2A;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x124), 0x4);
    r4 = invoke(_ct);
    if ((uint8_t)r4 != 0) {
        return 1;
    }
    return 0;
    L_007A0C2A:;
}
// 0x007A0C30 - clKartColorSelectAnimation__vslot4_009FA768
// @lift 007A0C30
// @this ecx
// @branches 2
// @indirect 0
// @calls 00885AD0
uint32_t clKartColorSelectAnimation__vslot4_009FA768(uint32_t self)
{
    if (field<uint32_t>(self, 0x84) == 0) goto L_007A0C46;
    if (field<uint32_t>(field<uint32_t>(self, 0x84), 0x8) != 0) {
    return sub_00885AD0(self);
    }
    return 0;
    L_007A0C46:;
}
    }
}
