// ---------------------------------------------------------------------------
// clCloneLoadAnimation.cpp - reconstructed runtime sources, group "clCloneLoadAnimation" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clCloneLoadAnimation.h"
namespace mkdx {
    namespace ui {
// 0x007816F0 - clCloneLoadAnimation__vslot6_009F709C
// @lift 007816F0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clCloneLoadAnimation__vslot6_009F709C(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0x2c) == 0) {
        sub_00833670(self, 0x9F7038, in_esi);
    }
    if (field<uint32_t>(self, 0x30) < 0x10) goto L_00781717;
    L_00781717:;
    return 0;
}
// 0x00781A00 - clCloneLoadAnimation__dtor_009F709C
// @lift 00781A00
// @this ecx
// @branches 1
// @indirect 0
// @calls 00781A30
uint32_t clCloneLoadAnimation__dtor_009F709C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_00781A30(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x00781A30 - clCloneLoadAnimation__vtable_init_00781A30
// @lift 00781A30
// @this ecx
// @branches 7
// @indirect 0
// @calls 00402CD0, 005E5CB0, 00606C50
uint32_t sub_00781A30(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a6, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t60;
    uint32_t ebp_unk = guest_undefined();
    uint32_t t68;
    uint32_t t70;
    uint32_t eax_unk = guest_undefined();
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
    a0 = 0x9F709C;
    v_m8 = 5;
    if (field<uint32_t>(a0, 0xb4) != 0) {
        sub_00402CD0(field<uint32_t>(a0, 0xb4));
        t60 = field<uint32_t>(a0, 0xb4);
        --g_00EAF02C;
        free(t60);
        field<uint32_t>(a0, 0xb4) = 0;
    }
    if (field<uint32_t>(a0, 0x38) != 0) {
        sub_005E5CB0();
        field<uint32_t>(a0, 0x38) = 0;
    }
    field<uint8_t>(ebp_unk, 0xfffffffc) = 4;
    sub_00606C50(a0 + 0xC8);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 3;
    sub_00606C50(a0 + 0xC0);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 2;
    sub_00606C50(a0 + 0xB8);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
    sub_00402CD0(a0 + 0x3C);
    if (field<uint32_t>(a0, 0x30) >= 0x10) {
        t68 = field<uint32_t>(a0, 0x1c);
        --g_00EAF02C;
        free(t68, t68);
    }
    field<uint32_t>(a0, 0x30) = 15;
    field<uint32_t>(a0, 0x2c) = 0;
    field<uint8_t>(a0, 0x1c) = 0;
    t70 = field<uint32_t>(a0, 0x4) + field<uint32_t>(a0, 0x4) * 2;
    a0 = 0xA101D0;
    if (gmem<uint32_t>(field<uint32_t>(g_00EC3740, 0x8) + t70 * 4) == a0) {
        eax_unk = field<uint32_t>(a0, 0x10);
    }
    if (field<uint32_t>(eax_unk, 0x4) == a0) {
        field<uint32_t>(eax_unk, 0x4) = field<uint32_t>(a0, 0xc);
    }
    if (field<uint32_t>(a0, 0xc) != 0) {
        field<uint32_t>(field<uint32_t>(a0, 0xc), 0x10) = field<uint32_t>(a0, 0x10);
    }
    if (field<uint32_t>(a0, 0x10) != 0) {
        field<uint32_t>(field<uint32_t>(a0, 0x10), 0xc) = field<uint32_t>(a0, 0xc);
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return 0;
}
// 0x00781D80 - clCloneLoadAnimation__vslot2_009F709C
// @lift 00781D80
// @this ecx
// @branches 43
// @indirect 0
// @calls 004B75D0, 004032B0, 004032E0, 00402DE0, 00884F90
uint32_t clCloneLoadAnimation__vslot2_009F709C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t _ct;
    uint32_t r92;
    uint32_t r93;
    uint32_t _jt;
    uint32_t edi_unk = guest_undefined();
    uint32_t __pf__ = guest_undefined();
    uint32_t r102;
    uint32_t eax_unk = guest_undefined();
    uint32_t _n;
    uint32_t _d;
    uint32_t r105;
    uint32_t ebx_unk = guest_undefined();
    uint32_t r111;
    uint32_t fpu_sw = guest_undefined();
    uint32_t r113;
    uint32_t ebp_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t115;
    uint32_t ecx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t v_mC;
    uint32_t v_m8;
    double _fp0;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    if (field<uint8_t>(self, 0xb0) == 0) goto L_00782134;
    _ct = field<uint32_t>(field<uint32_t>(self, 0xc0), 0x4);
    r92 = invoke(_ct);
    if ((uint8_t)r92 == 0) goto L_00782134;
    if (field<uint32_t>(self, 0xb4) != 0) {
        if (field<uint8_t>(field<uint32_t>(self, 0xb4), 0x74) == 0) goto L_00782134;
    }
    if (field<uint32_t>(self, 0xc8) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0xc8), 0x4);
        r93 = invoke(_ct);
        if ((uint8_t)r93 == 0) goto L_00782134;
    }
    if (field<uint8_t>(self, 0x105) != 0) goto L_00782134;
    if (field<uint32_t>(self, 0xd0) > 5) goto L_00782134;
    _jt = gmem<uint32_t>(field<uint32_t>(self, 0xd0) * 4 + 0x7821CC);
    if (_jt == 0x781DFD) goto L_00781DFD;
    if (_jt == 0x781E78) goto L_00781E78;
    if (_jt == 0x782021) goto L_00782021;
    if (_jt == 0x782083) goto L_00782083;
    if (_jt == 0x7820BC) {
        if (_jt == 0x7820FE) goto L_007820FE;
    return invoke(_jt);
        L_00781DFD:;
        if (field<uint8_t>(self, 0xf0) == 0) goto L_00782134;
        _ct = field<uint32_t>(field<uint32_t>(self, 0x94), 0x14);
        invoke(_ct, 0x94855D70, g_00A796D4);
        _ct = field<uint32_t>(field<uint32_t>(self, 0x94), 0x14);
        invoke(_ct, 0x585DC5C, 1);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0xb4), 0x58), 0x14);
        invoke(_ct, 0xAEE95844, 3);
        field<uint32_t>(self, 0xec) = _fp0;
        field<uint8_t>(self, 0xf3) = 1;
        field<uint32_t>(self, 0xd0) = 1;
        goto L_00782134;
        L_00781E78:;
        v_mC = self + 0x94;
        invoke(_ct, 0x585DC5C);
        if (field<uint32_t>(self, 0xd4) >= 4) goto L_00781ECD;
        if ((int32_t)edi_unk >= (int32_t)gmem<uint32_t>(self + field<uint32_t>(self, 0xd4) * 4 + 0xD8)) {
            if (g_00EC2A34 != 0) {
                sub_004B75D0(0, g_00EC2A34, 0x742);
            }
            ++field<uint32_t>(self, 0xd4);
            field<uint32_t>(self, 0xe8) = edi_unk;
        }
        if ((int32_t)edi_unk < (int32_t)field<uint32_t>(self, 0xe8)) {
            field<uint32_t>(self, 0xd4) = 0;
            field<uint32_t>(self, 0xe8) = edi_unk;
        }
        if (__pf__) goto L_00781F23;
        r102 = sub_004032B0(self + 0x3C, 0x94855D70);
        if ((uint8_t)r102 == 0) {
            field<uint8_t>(self, 0xf3) = (uint8_t)eax_unk;
            field<uint32_t>(self, 0xd0) = 2;
            goto L_00781F23;
        }
        field<uint8_t>(self, 0x104) = 0;
        L_00781F23:;
        ++field<uint32_t>(self, 0xf4);
        _n = (field<uint32_t>(self, 0xf4) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(self, 0xf4);
        if (_n % _d != 0) goto L_00782134;
        if (field<uint8_t>(self, 0x104) == (uint8_t)(_n % _d)) goto L_00782134;
        rand(0x2D);
        rand(9);
        v_m8 = _n % _d;
        r105 = rand(0x28);
        if ((int32_t)(r105 & 0x80000003) >= 0) goto L_00781F7B;
        L_00781F7B:;
        if (_n % _d != field<uint32_t>(self, 0xf8)) goto L_00781F90;
        L_00781F90:;
        if (_n % _d == field<uint32_t>(self, 0x100)) {
            v_m8 = _n % _d;
        }
        if (ebx_unk != field<uint32_t>(self, 0xfc)) goto L_00781FBD;
        if ((int32_t)(ebx_unk + 1 & 0x80000003) >= 0) goto L_00781FBD;
        L_00781FBD:;
        _ct = field<uint32_t>(field<uint32_t>(self, 0x94), 0x14);
        invoke(_ct, gmem<uint32_t>(_n % _d * 4 + 0xA9C184), ebx_unk);
        sub_004032E0(field<uint32_t>(field<uint32_t>(self, 0xc0), 0x40) + (_n % _d + _n % _d * 4) * 4, gmem<uint32_t>(_n % _d * 4 + 0xA796E0), field<uint32_t>(field<uint32_t>(self, 0xc0), 0x40) + (_n % _d + _n % _d * 4) * 4);
        _ct = field<uint32_t>(field<uint32_t>(self, 0x94), 0x14);
        invoke(_ct, gmem<uint32_t>(_n % _d * 4 + 0xA9C160), 1);
        field<uint32_t>(self, 0xf8) = _n % _d;
        field<uint32_t>(self, 0x100) = _n % _d;
        field<uint32_t>(self, 0xfc) = ebx_unk;
        goto L_00782134;
        L_00782021:;
        if (field<uint8_t>(self, 0xf1) == 0) goto L_00782134;
        _ct = field<uint32_t>(field<uint32_t>(self, 0x94), 0x14);
        invoke(_ct, 0x94855D70, g_00A796D8);
        if (g_00EC2A34 != 0) {
            sub_004B75D0(0, g_00EC2A34, 0x743);
        }
        field<uint8_t>(self, 0xf3) = 1;
        field<uint32_t>(self, 0xec) = _fp0;
        field<uint32_t>(self, 0xd0) = 3;
        goto L_00782134;
        L_00782083:;
        r111 = sub_004032B0(self + 0x3C, 0x94855D70);
        if ((uint8_t)r111 != 0) goto L_00782134;
        _fp0 = field<uint32_t>(self, 0xec);
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) goto L_00782134;
        field<uint32_t>(self, 0xd0) = 4;
    } else {
        if (field<uint8_t>(self, 0xf2) == 0) goto L_00782134;
        _ct = field<uint32_t>(field<uint32_t>(self, 0x94), 0x14);
        invoke(_ct, 0x94855D70, g_00A796DC);
        field<uint32_t>(self, 0xec) = _fp0;
        field<uint8_t>(self, 0xf3) = 1;
        field<uint32_t>(self, 0xd0) = 5;
        goto L_00782134;
        L_007820FE:;
        r113 = sub_004032B0(self + 0x3C, 0x94855D70);
        if ((uint8_t)r113 != 0) goto L_00782134;
        _fp0 = field<uint32_t>(self, 0xec);
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) goto L_00782134;
        field<uint32_t>(self, 0xd0) = 6;
    }
    field<uint8_t>(self, 0xf3) = 0;
    L_00782134:;
    if (field<uint8_t>(self, 0xf3) != 0) {
        _fp0 = field<uint32_t>(self, 0xec);
        _fp0 = _fp0 + field<uint32_t>(ebp_unk, 0x8);
        field<uint32_t>(self, 0xec) = _fp0;
    }
    gmem<uint8_t>(self + 0x3C + 0x75) = 1;
    if (field<uint32_t>(self, 0x44) == 0) goto L_00782184;
    if (gmem<uint8_t>(self + 0x3C + 0x74) == 0) {
        sub_00402DE0(self + 0x3C);
    }
    if (gmem<uint32_t>(self + 0x3C + 0x8) != 0) {
        _fp0 = field<uint32_t>(ebp_unk, 0x8);
        t115 = gmem<uint32_t>(self + 0x3C + 0x8);
        gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
        sub_00884F90(t115, ecx_unk);
        _ct = gmem<uint32_t>(gmem<uint32_t>(self + 0x3C + 0x58) + 0x8);
        invoke(_ct);
    }
    if (field<uint32_t>(self, 0xb4) == 0) goto L_007821C3;
    field<uint8_t>(field<uint32_t>(self, 0xb4), 0x75) = 1;
    if (field<uint32_t>(field<uint32_t>(self, 0xb4), 0x8) == 0) goto L_007821C3;
    if (field<uint8_t>(esi_unk, 0x74) == 0) {
        sub_00402DE0(esi_unk);
    }
    if (field<uint32_t>(esi_unk, 0x8) != 0) {
        _fp0 = field<uint32_t>(ebp_unk, 0x8);
        gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
        sub_00884F90(eax_unk, ecx_unk);
        _ct = field<uint32_t>(field<uint32_t>(esi_unk, 0x58), 0x8);
        invoke(_ct);
    }
    return 0;
    L_00781ECD:;
    L_00782184:;
    L_007821C3:;
}
    }
}
