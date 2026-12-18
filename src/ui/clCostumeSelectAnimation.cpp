// ---------------------------------------------------------------------------
// clCostumeSelectAnimation.cpp - reconstructed runtime sources, group "clCostumeSelectAnimation" (7 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clCostumeSelectAnimation.h"
namespace mkdx {
    namespace ui {
// 0x00785CA0 - clCostumeSelectAnimation__dtor_delete_009F738C
// @lift 00785CA0
// @this ecx
// @branches 1
// @indirect 0
// @calls 00785CD0
uint32_t clCostumeSelectAnimation__dtor_delete_009F738C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_00785CD0(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x00785CD0 - clCostumeSelectAnimation__vtable_init_00785CD0
// @lift 00785CD0
// @this ecx
// @branches 6
// @indirect 0
// @calls 00886790, 00402DE0, 00884F90, 00606C50, 008494D0, 0060D900, 00402CD0
uint32_t sub_00785CD0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t44;
    uint32_t edi_unk = guest_undefined();
    uint32_t _ct;
    uint32_t esi_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t55;
    uint32_t r57;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m14;
    double _fp0 = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    (void)a1;
    (void)a7;
    g_exceptionList = frame - 12;
    a0 = 0x9F738C;
    v_m8 = 2;
    if (field<uint32_t>(a0, 0x84) == 0) goto L_00785D8D;
    t44 = field<uint32_t>(field<uint32_t>(a0, 0x84), 0x38);
    v_m14 = field<uint32_t>(field<uint32_t>(a0, 0x84), 0x38);
    if (t44 != 0) {
        do {
            _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x58), 0x10);
            invoke(_ct, gmem<uint32_t>(field<uint32_t>(edi_unk, 0x44) + esi_unk * 4), gmem<uint32_t>(field<uint32_t>(edi_unk, 0x40) + esi_unk * 4));
        } while (esi_unk + 1 < field<uint32_t>(field<uint32_t>(a0, 0x84), 0x38));
    }
    sub_00886790();
    field<uint8_t>(field<uint32_t>(a0, 0x84), 0x75) = 1;
    if (field<uint32_t>(field<uint32_t>(a0, 0x84), 0x8) == 0) goto L_00785D8D;
    if (field<uint8_t>(esi_unk, 0x74) == 0) {
        sub_00402DE0(esi_unk);
    }
    if (field<uint32_t>(esi_unk, 0x8) != 0) {
        gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
        sub_00884F90(eax_unk, ecx_clobber);
        _ct = field<uint32_t>(field<uint32_t>(esi_unk, 0x58), 0x8);
        invoke(_ct);
    }
    field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
    sub_00606C50(field<uint32_t>(ebp_unk, 0x8) + 0x12C);
    sub_008494D0();
    t55 = field<uint32_t>(ebp_unk, 0x8);
    field<uint32_t>(ebp_unk, 0x8) = 0x9DAB14;
    field<uint32_t>(ebp_unk, 0xfffffffc) = 3;
    sub_0060D900(t55 + 0x84);
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    r57 = sub_00402CD0(t55 + 12);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r57;
    L_00785D8D:;
}
// 0x007861A0 - clCostumeSelectAnimation__helper_007861A0
// @lift 007861A0
// @this ecx
// @branches 3
// @indirect 0
uint32_t sub_007861A0(uint32_t in_eax, uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t phi1;
    (void)in_esi;
    if (in_eax == 0) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0xFC) * 8 - gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0xFC)) * 8 + 0xA9CB70), 0);
        phi1 = gmem<uint32_t>((gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0xFC) * 8 - gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0xFC)) * 8 + 0xA9CB70 + 0x4);
        goto L_00786324;
    }
    if (in_eax == 1) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0xFC) * 8 - gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0xFC)) * 8 + 0xA9CB70), 0);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0xFC) * 8 - gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0xFC)) * 8 + 0xA9CB70 + 0x4), 2);
        phi1 = gmem<uint32_t>((gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0xFC) * 8 - gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0xFC)) * 8 + 0xA9CB70 + 0xC);
        goto L_00786324;
    }
    if (in_eax != 2) goto L_00786338;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
    invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0xFC) * 8 - gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0xFC)) * 8 + 0xA9CB70 + 0x4), 0);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
    invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0xFC) * 8 - gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0xFC)) * 8 + 0xA9CB70), 2);
    phi1 = gmem<uint32_t>((gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0xFC) * 8 - gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0xFC)) * 8 + 0xA9CB70 + 0x8);
    L_00786324:;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
    invoke(_ct, phi1, 1);
    L_00786338:;
    return 0;
}
// 0x00786340 - clCostumeSelectAnimation__helper_00786340
// @lift 00786340
// @this ecx
// @branches 4
// @indirect 0
uint32_t sub_00786340(uint32_t in_eax, uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    (void)in_esi;
    if (in_eax == 1) {
        if (field<uint32_t>(self, 0xf4) != 0) {
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
            invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0xFC) * 8 - gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0xFC)) * 8 + 0xA9CB70 + 0x24), 1);
        }
        if (field<uint32_t>(self, 0xf4) == field<uint32_t>(self, 0x10c) - 1) goto L_00786431;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
    return invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0xFC) * 8 - gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0xFC)) * 8 + 0xA9CB70 + 0x20), 1);
    }
    if (in_eax == 0) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0xFC) * 8 - gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0xFC)) * 8 + 0xA9CB70 + 0x20), 0);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0xFC) * 8 - gmem<uint32_t>(self + field<uint32_t>(self, 0xf4) * 4 + 0xFC)) * 8 + 0xA9CB70 + 0x24), 0);
    }
    return 0;
    L_00786431:;
}
// 0x00786440 - clCostumeSelectAnimation__helper_00786440
// @lift 00786440
// @branches 3
// @indirect 0
uint32_t sub_00786440(uint32_t in_eax, uint32_t in_esi)
{
    uint32_t __pf__ = guest_undefined();
    uint32_t _ct;
    (void)in_eax;
    if (__pf__) goto L_007864A7;
    if ((int32_t)field<uint32_t>(in_esi, 0xf8) >= (int32_t)field<uint32_t>(in_esi, 0x10c)) goto L_007864A7;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x58), 0x14);
    invoke(_ct, gmem<uint32_t>(0xA9CD68 - (field<uint32_t>(in_esi, 0xf8) * 8 - field<uint32_t>(in_esi, 0xf8) + (field<uint32_t>(in_esi, 0xf8) * 8 - field<uint32_t>(in_esi, 0xf8)) + (field<uint32_t>(in_esi, 0xf8) * 8 - field<uint32_t>(in_esi, 0xf8) + (field<uint32_t>(in_esi, 0xf8) * 8 - field<uint32_t>(in_esi, 0xf8))) + (field<uint32_t>(in_esi, 0xf8) * 8 - field<uint32_t>(in_esi, 0xf8) + (field<uint32_t>(in_esi, 0xf8) * 8 - field<uint32_t>(in_esi, 0xf8)) + (field<uint32_t>(in_esi, 0xf8) * 8 - field<uint32_t>(in_esi, 0xf8) + (field<uint32_t>(in_esi, 0xf8) * 8 - field<uint32_t>(in_esi, 0xf8)))))), 1);
    ++field<uint32_t>(in_esi, 0xf8);
    if (field<uint32_t>(in_esi, 0xf8) == field<uint32_t>(in_esi, 0x10c)) {
        field<uint16_t>(in_esi, 0x110) = 1;
    }
    return 0;
    L_007864A7:;
}
// 0x007864B0 - clCostumeSelectAnimation__vslot2_009F738C
// @lift 007864B0
// @this ecx
// @branches 2
// @indirect 0
uint32_t clCostumeSelectAnimation__vslot2_009F738C(uint32_t self)
{
    uint32_t _ct;
    uint32_t r4;
    uint32_t eax_unk = guest_undefined();
    if (field<uint8_t>(field<uint32_t>(self, 0x84), 0x74) == 0) goto L_007864D0;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x12c), 0x4);
    r4 = invoke(_ct);
    if ((uint8_t)r4 != 0) {
        return eax_unk & 0xFFFFFF00 | 1;
    }
    return eax_unk & 0xFFFFFF00;
    L_007864D0:;
}
// 0x00786B40 - clCostumeSelectAnimation__dtor_009F738C
// @lift 00786B40
// @this ecx
// @branches 14
// @indirect 0
// @calls 007861A0, 00786340, 00786440
uint32_t clCostumeSelectAnimation__dtor_009F738C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t edi_unk = guest_undefined();
    uint32_t _ct;
    uint32_t ebx_unk = guest_undefined();
    uint32_t t60;
    uint32_t eax_unk = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t t65;
    uint32_t t67;
    uint32_t t68;
    uint32_t t66;
    uint32_t ecx_unk = guest_undefined();
    uint32_t t70;
    uint32_t edx_unk = guest_undefined();
    uint32_t r71;
    uint32_t v_m18_unk = guest_undefined();
    uint32_t t72;
    uint32_t v_m14;
    uint32_t v_m10;
    uint32_t v_mC;
    uint32_t v_m8;
    uint32_t v_m18;
    double _fp0 = guest_undefined();
    double _fp1;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    if (field<uint8_t>(field<uint32_t>(self, 0x84), 0x74) != 0) {
        if (field<uint8_t>(self, 0x110) == 0) goto L_00786C0E;
        sub_007861A0(guest_undefined(), self, guest_undefined());
        sub_00786340(guest_undefined(), self, guest_undefined());
        field<uint8_t>(self, 0x110) = 0;
        do {
            if (gmem<uint8_t>(self + edi_unk * 1 + 0x112) != 0) {
                if (gmem<uint8_t>(edi_unk + self * 1 + 0x116) != 0) {
                    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
                    invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(ebx_unk) * 8 - gmem<uint32_t>(ebx_unk)) * 8 + 0xA9CB70 + 0x2C), 1);
                }
            }
        } while (edi_unk + 1 < 4);
        t60 = field<uint32_t>(g_00EAEE6C, 0x14);
        field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xec2) = 1;
        field<uint8_t>(t60, 0xebd) = 1;
        if (field<uint8_t>(t60, 0x481) != 0) {
            field<uint8_t>(eax_unk, 0x481) = 0;
            goto L_00786C0E;
        }
        field<uint8_t>(eax_unk, 0x480) = 1;
        field<uint32_t>(eax_unk, 0x47c) = _fp0;
        L_00786C0E:;
        if (field<uint8_t>(self, 0x111) != 0) {
            sub_00786440(guest_undefined(), guest_undefined());
        }
        if (g_00EAF498 == 0) goto L_00786D5A;
        if ((field<uint32_t>(g_00EAF498, 0x4c) & 0x80000) == 0) goto L_00786D5A;
        field<uint32_t>(self, 0x112) = 0x1010101;
        if ((int32_t)field<uint32_t>(self, 0x10c) > 0) {
            do {
                if (edi_unk == 0) {
                }
                _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                t65 = field<uint32_t>(self, 0x12c);
                v_m14 = _fp0;
                t66 = field<uint32_t>(t65, 0x40);
                v_m10 = _fp0;
                t67 = field<uint32_t>(self, 0x84);
                v_mC = _fp1;
                t68 = field<uint32_t>(t67, 0x8);
                v_m8 = _fp1;
                t70 = field<uint32_t>(t68, 0x70);
                v_m18 = t66 + (ecx_unk + ecx_unk * 4) * 4;
                if (t70 != 0) {
                    _ct = gmem<uint32_t>(gmem<uint32_t>(ebx_unk) + 0x24);
                    r71 = invoke(_ct, edx_unk);
                    t72 = field<uint32_t>(ebx_unk, 0x1c) + (r71 + r71 * 4) * 4;
                    gmem<uint32_t>(field<uint32_t>(ebx_unk, 0x1c) + (r71 + r71 * 4) * 4) = v_m18_unk;
                    field<uint32_t>(t72, 0x4) = _fp0;
                    field<uint32_t>(t72, 0x8) = _fp0;
                    field<uint32_t>(t72, 0xc) = _fp1;
                    field<uint32_t>(t72, 0x10) = _fp1;
                }
                _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
                invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(self + edi_unk * 4 + 0xFC) * 8 - gmem<uint32_t>(self + edi_unk * 4 + 0xFC)) * 8 + 0xA9CB70 + 0x14), 1);
                if (gmem<uint8_t>(self + edi_unk * 1 + 0x112) != 0) goto L_00786D20;
                L_00786D20:;
                _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
                invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(self + edi_unk * 4 + 0xFC) * 8 - gmem<uint32_t>(self + edi_unk * 4 + 0xFC)) * 8 + 0xA9CB70 + 0x28), edx_unk);
            } while ((int32_t)(edi_unk + 1) < (int32_t)field<uint32_t>(self, 0x10c));
        }
    }
    return 0;
    L_00786D5A:;
}
    }
}
