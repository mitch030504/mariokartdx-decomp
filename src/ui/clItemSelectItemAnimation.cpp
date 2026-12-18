// ---------------------------------------------------------------------------
// clItemSelectItemAnimation.cpp - reconstructed runtime sources, group "clItemSelectItemAnimation" (10 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clItemSelectItemAnimation.h"
namespace mkdx {
    namespace ui {
// 0x0079AF70 - clItemSelectItemAnimation__dtor_delete_009FA6FC
// @lift 0079AF70
// @this ecx
// @branches 1
// @indirect 0
// @calls 0079AFA0
uint32_t clItemSelectItemAnimation__dtor_delete_009FA6FC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_0079AFA0(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x0079AFA0 - clItemSelectItemAnimation__vtable_init_0079AFA0
// @lift 0079AFA0
// @this ecx
// @branches 8
// @indirect 0
// @calls 004B86A0, 00886790, 004B9DF0, 008494D0, 00606C50, 0060D900, 00402CD0
uint32_t sub_0079AFA0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a6, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t _ct;
    uint32_t t98;
    uint32_t t97;
    uint32_t t92 = guest_undefined();
    uint32_t phi3;
    uint32_t ebp_unk = guest_undefined();
    uint32_t t101;
    uint32_t eax_unk = guest_undefined();
    uint32_t t104;
    uint32_t ebx_unk = guest_undefined();
    uint32_t t107;
    uint32_t esi_unk = guest_undefined();
    uint32_t t110;
    uint32_t t116;
    uint32_t r125;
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
    a0 = 0x9FA6FC;
    v_m8 = 7;
    if (field<uint32_t>(a0, 0x104) == 0) {
        if (field<uint32_t>(a0, 0x104) == 0) {
            sub_004B86A0(field<uint32_t>(a0, 0x104));
            t97 = field<uint32_t>(a0, 0x104);
            t98 = field<uint32_t>(a0, 0x104);
            --g_00EAF02C;
            free(t98);
            t97 = 0;
            phi3 = t92;
        } else {
            phi3 = field<uint32_t>(a0, 0x104);
        }
        --g_00EAF02C;
        free(phi3);
        field<uint32_t>(a0, 0x104) = 0;
    }
    if (field<uint32_t>(a0, 0x108) != 0) {
        t101 = field<uint32_t>(a0, 0x108);
        field<uint32_t>(ebp_unk, 0xfffffff0) = field<uint32_t>(a0, 0x108);
        if (t101 != 0) {
            sub_004B86A0(eax_unk);
            t104 = field<uint32_t>(ebp_unk, 0xfffffff0);
            --g_00EAF02C;
            free(t104);
            ebx_unk = 0;
        }
        --g_00EAF02C;
        free(ebx_unk);
        field<uint32_t>(a0, 0x108) = 0;
    }
    if (field<uint32_t>(a0, 0x84) != 0) {
        t107 = field<uint32_t>(field<uint32_t>(a0, 0x84), 0x38);
        field<uint32_t>(ebp_unk, 0xffffffec) = field<uint32_t>(field<uint32_t>(a0, 0x84), 0x38);
        if (t107 != 0) {
            goto L_0079B090;
            L_0079B090:;
            t110 = gmem<uint32_t>(field<uint32_t>(ebx_unk, 0x44) + esi_unk * 4);
            field<uint32_t>(ebp_unk, 0xfffffff0) = gmem<uint32_t>(field<uint32_t>(ebx_unk, 0x40) + esi_unk * 4);
            _ct = field<uint32_t>(field<uint32_t>(ebx_unk, 0x58), 0x10);
            invoke(_ct, t110, field<uint32_t>(ebp_unk, 0xfffffff0));
            if (esi_unk + 1 < field<uint32_t>(ebp_unk, 0xffffffec)) goto L_0079B090;
        }
        sub_00886790();
    }
    if (field<uint32_t>(a0, 0x10c) != 0) {
        sub_004B9DF0();
        t116 = field<uint32_t>(a0, 0x10c);
        --g_00EAF02C;
        free(t116);
        field<uint32_t>(a0, 0x10c) = 0;
    }
    sub_008494D0();
    field<uint8_t>(ebp_unk, 0xfffffffc) = 4;
    sub_00606C50(a0 + 0xAC);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 3;
    sub_00606C50(a0 + 0xA4);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 2;
    sub_00606C50(a0 + 0x9C);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
    sub_00606C50(a0 + 0x94);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 0;
    sub_00606C50(a0 + 0x8C);
    a0 = 0x9DAB14;
    field<uint32_t>(ebp_unk, 0xfffffffc) = 8;
    sub_0060D900(a0 + 0x84);
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    r125 = sub_00402CD0(a0 + 12);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r125;
}
// 0x0079B370 - clItemSelectItemAnimation__vslot2_009FA6FC
// @lift 0079B370
// @this ecx
// @branches 8
// @indirect 0
uint32_t clItemSelectItemAnimation__vslot2_009FA6FC(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r16;
    uint32_t r17;
    uint32_t r18;
    uint32_t r19;
    uint32_t r20;
    uint32_t eax_unk = guest_undefined();
    (void)in_esi;
    if (field<uint8_t>(field<uint32_t>(self, 0x84), 0x74) == 0) goto L_0079B3F4;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x8c), 0x4);
    r16 = invoke(_ct);
    if ((uint8_t)r16 == 0) goto L_0079B3F4;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x94), 0x4);
    r17 = invoke(_ct);
    if ((uint8_t)r17 == 0) goto L_0079B3F4;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x9c), 0x4);
    r18 = invoke(_ct);
    if ((uint8_t)r18 == 0) goto L_0079B3F4;
    _ct = field<uint32_t>(field<uint32_t>(self, 0xa4), 0x4);
    r19 = invoke(_ct);
    if ((uint8_t)r19 == 0) goto L_0079B3F4;
    _ct = field<uint32_t>(field<uint32_t>(self, 0xac), 0x4);
    r20 = invoke(_ct);
    if ((uint8_t)r20 == 0) goto L_0079B3F4;
    if (field<uint8_t>(field<uint32_t>(self, 0x104), 0x40) == 0) goto L_0079B3F4;
    if (field<uint8_t>(field<uint32_t>(self, 0x108), 0x40) != 0) {
        return field<uint32_t>(self, 0x108) & 0xFFFFFF00 | 1;
    }
    return eax_unk & 0xFFFFFF00;
    L_0079B3F4:;
}
// 0x0079B400 - helper_clItemSelectItemAnimation_0079B400
// @lift 0079B400
// @branches 13
// @indirect 0
uint32_t helper_clItemSelectItemAnimation_0079B400(uint32_t in_eax, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    uint32_t _ct;
    uint32_t r67;
    uint32_t __zf__ = guest_undefined();
    uint32_t phi1;
    _ct = gmem<uint32_t>(gmem<uint32_t>(in_eax) + 0x8);
    r67 = invoke(_ct, in_esi, a2);
    if ((uint8_t)r67 == 0) goto L_0079B65B;
    if (__zf__) goto L_0079B61C;
    if (a0 == 1) {
        if (a0 != 1) goto L_0079B65B;
        if (field<uint32_t>(in_eax, 0x11c) == 0) {
            phi1 = 0x814305C8;
            goto L_0079B649;
        }
        if (field<uint32_t>(in_eax, 0x11c) == 1) {
            phi1 = 0x18A163C9;
            goto L_0079B649;
        }
        if (field<uint32_t>(in_eax, 0x11c) != 2) goto L_0079B65B;
    } else {
        if (field<uint32_t>(in_eax, 0x11c) == 0) {
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
            invoke(_ct, 0xEB1868EC, 1);
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
            invoke(_ct, 0x814305C8, 2);
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
            invoke(_ct, 0xA1F9EAE3, 1);
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
            invoke(_ct, 0x1802310B, 1);
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
            invoke(_ct, 0x72FA0EED, 0);
            phi1 = 0xB374D12D;
            goto L_0079B649;
        }
        if (field<uint32_t>(in_eax, 0x11c) == 1) {
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
            invoke(_ct, 0x72FA0EED, 1);
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
            invoke(_ct, 0x18A163C9, 2);
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
            invoke(_ct, 0xB084809A, 1);
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
            invoke(_ct, 0x1802310B, 1);
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
            invoke(_ct, 0xEB1868EC, 0);
            phi1 = 0xB374D12D;
            goto L_0079B649;
        }
        if (field<uint32_t>(in_eax, 0x11c) != 2) goto L_0079B65B;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0xB374D12D, 1);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0xD92FBC09, 2);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0xB084809A, 1);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0xA1F9EAE3, 1);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0xEB1868EC, 0);
        phi1 = 0x72FA0EED;
        goto L_0079B649;
        L_0079B61C:;
        if (field<uint32_t>(in_eax, 0x11c) == 0) {
            phi1 = 0x814305C8;
            goto L_0079B649;
        }
        if (field<uint32_t>(in_eax, 0x11c) == 1) {
            phi1 = 0x18A163C9;
            goto L_0079B649;
        }
        if (field<uint32_t>(in_eax, 0x11c) != 2) goto L_0079B65B;
    }
    phi1 = 0xD92FBC09;
    L_0079B649:;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    invoke(_ct, phi1);
    L_0079B65B:;
    return 0;
}
// 0x0079B660 - helper_clItemSelectItemAnimation_0079B660
// @lift 0079B660
// @branches 4
// @indirect 0
uint32_t helper_clItemSelectItemAnimation_0079B660(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi, uint32_t a0)
{
    uint32_t _ct;
    uint32_t r16;
    (void)a0;
    _ct = gmem<uint32_t>(gmem<uint32_t>(in_eax) + 0x8);
    r16 = invoke(_ct, in_esi);
    if ((uint8_t)r16 == 0) goto L_0079B6E8;
    if (field<uint32_t>(in_eax, 0x11c) == 0) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    return invoke(_ct, 0xC21D54B1, in_edi);
    }
    if (field<uint32_t>(in_eax, 0x11c) == 1) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0x607AB871, in_edi);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    return invoke(_ct, 0xEBD5E043, in_edi);
    }
    if (field<uint32_t>(in_eax, 0x11c) == 2) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0xD9816399, in_edi);
    }
    return 0;
    L_0079B6E8:;
}
// 0x0079B920 - clItemSelectItemAnimation__helper_0079B920
// @lift 0079B920
// @branches 17
// @indirect 0
// @calls 004032B0, 007BC860, 0048A7D0
uint32_t sub_0079B920(uint32_t in_eax, uint32_t in_esi)
{
    uint32_t _jt;
    uint32_t _ct;
    uint32_t r40;
    uint32_t r41;
    uint32_t r42;
    uint32_t eax_unk = guest_undefined();
    uint32_t r43;
    uint32_t r46;
    uint32_t __pf__ = guest_undefined();
    uint32_t fpu_sw = guest_undefined();
    uint32_t r49;
    uint32_t r50;
    double _fp0 = guest_undefined();
    (void)in_esi;
    if (field<uint8_t>(in_eax, 0x19c) != 0) goto L_0079BA2C;
    if (field<uint32_t>(g_00EAEE6C, 0x10) - 2 > 3) goto L_0079BA2C;
    _jt = gmem<uint32_t>((field<uint32_t>(g_00EAEE6C, 0x10) - 2) * 4 + 0x79BA78);
    if (_jt != 0x79B94B) {
        if (_jt == 0x79B96B) goto L_0079B96B;
        if (_jt == 0x79B9AA) goto L_0079B9AA;
        if (_jt == 0x79BA30) goto L_0079BA30;
    return invoke(_jt);
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x20);
    r40 = invoke(_ct, 0x4499226F);
    return r40 & 0xFFFFFF00 | (uint8_t)r40 == 2 & 0xFF;
    L_0079B96B:;
    if (field<uint32_t>(in_eax, 0x1a0) != 6) goto L_0079B9AE;
    r41 = sub_004032B0(field<uint32_t>(in_eax, 0x84), 0x7AA8153D);
    if ((uint8_t)r41 != 0) goto L_0079BA2C;
    r42 = sub_004032B0(field<uint32_t>(in_eax, 0x84), 0x4499226F);
    if ((uint8_t)r42 != 0) goto L_0079BA2C;
    L_0079B9AA:;
    return eax_unk & 0xFFFFFF00 | 1;
    L_0079B9AE:;
    if (field<uint32_t>(in_eax, 0x1a0) == 7) {
        r43 = sub_007BC860();
        if (r43 != 0xFFFFFFFF) {
            sub_0048A7D0();
        } else {
            sub_0048A7D0();
        }
        r46 = sub_004032B0(field<uint32_t>(in_eax, 0x84), 0xC258A738);
        if ((uint8_t)(r46 & 0xFFFFFF00 | (uint8_t)r46 == 0 & 0xFF) == 0) goto L_0079BA2E;
        field<uint8_t>(in_eax, 0x8) = 1;
        field<uint32_t>(in_eax, 0x4) = _fp0;
    return 0;
    }
    if (field<uint32_t>(in_eax, 0x1a0) == 8) {
        if (__pf__) goto L_0079BA2C;
        return (field<uint32_t>(in_eax, 0x1a0) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFFFF00 | 1;
    }
    if (field<uint32_t>(in_eax, 0x1a0) != 12) goto L_0079B9AA;
    sub_007BC860();
    sub_004032B0(field<uint32_t>(in_eax, 0x84), 0xC258A738);
    L_0079BA2C:;
    L_0079BA2E:;
    return 0;
    L_0079BA30:;
    if (field<uint32_t>(in_eax, 0x1a0) == 0) {
        r49 = sub_004032B0(field<uint32_t>(in_eax, 0x84), 0x4499226F);
        return r49 & 0xFFFFFF00 | (uint8_t)r49 == 0 & 0xFF;
    }
    if (field<uint32_t>(in_eax, 0x1a0) != 12) goto L_0079BA2C;
    r50 = sub_004032B0(field<uint32_t>(in_eax, 0x84), 0xD059EF15);
    return r50 & 0xFFFFFF00 | (uint8_t)r50 == 0 & 0xFF;
}
// 0x0079C4B0 - clItemSelectItemAnimation__helper_0079C4B0
// @lift 0079C4B0
// @branches 3
// @indirect 0
uint32_t sub_0079C4B0(uint32_t in_eax, uint32_t in_esi)
{
    uint32_t _ct;
    (void)in_esi;
    if (field<uint32_t>(in_eax, 0x11c) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0xB084809A, 2);
    }
    if (field<uint32_t>(in_eax, 0x11c) != 1) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0xA1F9EAE3, 2);
    }
    if (field<uint32_t>(in_eax, 0x11c) != 2) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0x1802310B, 2);
    }
    return 0;
}
// 0x0079C790 - clItemSelectItemAnimation__dtor_009FA6FC
// @lift 0079C790
// @this ecx
// @branches 44
// @indirect 0
// @calls 004B8C30, 0079BB90, 004032B0, 004032E0, 0079B400, 0079B660, 0079C4B0, 007BC8D0, 0079B920, 0079B6F0
uint32_t clItemSelectItemAnimation__dtor_009FA6FC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t _ct;
    uint32_t eax_unk = guest_undefined();
    uint32_t r177;
    uint32_t fpu_sw = guest_undefined();
    uint32_t r178;
    uint32_t r182;
    uint32_t r184;
    uint32_t r186;
    uint32_t r201;
    uint32_t r203;
    uint32_t r204;
    uint32_t r206;
    uint32_t t211;
    uint32_t esi_unk = guest_undefined();
    uint32_t r213;
    uint32_t r214;
    uint32_t ecx_clobber = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t v_m8_unk = guest_undefined();
    uint32_t phi1;
    uint32_t r221;
    uint32_t r222;
    uint32_t phi2;
    uint32_t v_m8;
    double _fp0;
    (void)in_edi;
    sub_004B8C30(self, in_esi, in_ebx, self, a2);
    sub_004B8C30(field<uint32_t>(self, 0x108));
    if (field<uint8_t>(field<uint32_t>(self, 0x84), 0x74) == 0) goto L_0079CD52;
    if (field<uint32_t>(self, 0x1a0) == 0) goto L_0079CD52;
    sub_0079BB90(self);
    if (field<uint32_t>(self, 0x1a0) != 5) goto L_0079C8B6;
    if (field<uint32_t>(self, 0x120) != field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x204)) {
        if (field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x204) <= 2) goto L_0079C7FC;
        L_0079C7FC:;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
        invoke(_ct, 0x162554D6, eax_unk);
        if (field<uint32_t>(self, 0x120) < field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x204)) {
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
            invoke(_ct, 0xAB5500A6, 1);
            field<uint32_t>(self, 0x4) = _fp0;
            field<uint8_t>(self, 0x8) = 1;
        }
        field<uint32_t>(self, 0x120) = field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x204);
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x18);
    r177 = invoke(_ct, 0xAB5500A6);
    if (r177 != 1) goto L_0079C8B6;
    _fp0 = field<uint32_t>(self, 0x4);
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) goto L_0079C8B6;
    r178 = sub_004032B0(field<uint32_t>(self, 0x84), 0xAB5500A6);
    if ((uint8_t)r178 == 0) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
        invoke(_ct, 0xAB5500A6, 3);
    }
    if (field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x8) == 0) {
        if ((uint8_t)(field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x8) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(self, 0x1a0), 0x210) & 0xFF) == 0) goto L_0079CA5D;
        field<uint8_t>(field<uint32_t>(self, 0x1a0), 0x210) = 0;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x18);
        r182 = invoke(_ct, 0xB863608D);
        if (r182 != 1) goto L_0079CA5D;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
        invoke(_ct, 0xB863608D, 2);
        goto L_0079CA5D;
    }
    if (field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x8) != 1) goto L_0079CA5D;
    if (field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x20c) == 0x86) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x18);
        r184 = invoke(_ct, 0xB863608D);
        if (r184 != 1) goto L_0079CA5D;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
        invoke(_ct, 0xB863608D, 2);
        goto L_0079CA5D;
    }
    if (field<uint8_t>(self, 0x19e) != 0) goto L_0079C9A7;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x18);
    r186 = invoke(_ct, 0xB863608D);
    if (r186 == 2) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
        invoke(_ct, 0xB863608D, 1);
    }
    sub_004032E0(field<uint32_t>(field<uint32_t>(self, 0x8c), 0x40) + (gmem<uint32_t>(field<uint32_t>(self, 0x100) + field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x20c) * 8) + gmem<uint32_t>(field<uint32_t>(self, 0x100) + field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x20c) * 8) * 4) * 4, 0x9FA540, field<uint32_t>(field<uint32_t>(self, 0x8c), 0x40) + (gmem<uint32_t>(field<uint32_t>(self, 0x100) + field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x20c) * 8) + gmem<uint32_t>(field<uint32_t>(self, 0x100) + field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x20c) * 8) * 4) * 4);
    sub_004032E0(field<uint32_t>(field<uint32_t>(self, 0x9c), 0x40), 0x9FA560, field<uint32_t>(field<uint32_t>(self, 0x9c), 0x40) + (gmem<uint32_t>(field<uint32_t>(self, 0x100) + field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x20c) * 8 + 0x4) + gmem<uint32_t>(field<uint32_t>(self, 0x100) + field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x20c) * 8 + 0x4) * 4) * 4);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
    invoke(_ct, 0x50082B3C, field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x20c));
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
    invoke(_ct, 0x2622E0B1, field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x20c) + 0x6C);
    L_0079CA5D:;
    if (field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x4) == 0) {
        sub_0079B400(field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x4));
        sub_0079B660();
        if (field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x4) != 6) goto L_0079CACD;
        field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x4) = 1;
        goto L_0079CBC1;
    }
    if (field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x4) == 2) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
        invoke(_ct, 0xF7101347, 1);
        if (field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x4) == 6) {
            field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x4) = 1;
            goto L_0079CBC1;
        }
        ++field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x4);
        goto L_0079CBC1;
    }
    if (field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x4) == 3) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x20);
        r201 = invoke(_ct, 0xF7101347);
        if ((uint8_t)r201 != 2) goto L_0079CBC1;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
        invoke(_ct, 0xF7101347, 2);
        goto L_0079CBB6;
    }
    if (field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x4) == 4) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x20);
        r203 = invoke(_ct, 0xF7101347);
        if ((uint8_t)r203 != 2) goto L_0079CBC1;
        goto L_0079CBB6;
    }
    if (field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x4) == 5) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x18);
        r204 = invoke(_ct, 0xB863608D);
        if (r204 != 1) goto L_0079CBB6;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
        invoke(_ct, 0xB863608D, 2);
        goto L_0079CBB6;
    }
    if (field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x4) != 6) goto L_0079CBC1;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x20);
    r206 = invoke(_ct, 0xB863608D);
    if ((uint8_t)r206 != 2) goto L_0079CBC1;
    sub_0079B400(0);
    sub_0079C4B0(guest_undefined(), guest_undefined());
    sub_0079B660();
    L_0079CBB6:;
    sub_007BC8D0(field<uint32_t>(self, 0x1a0));
    L_0079CBC1:;
    t211 = field<uint32_t>(field<uint32_t>(self, 0x1a0), 0x204);
    v_m8 = 0;
    if (t211 == 0) {
        v_m8 = 0xC46B719C;
        goto L_0079CC19;
    }
    if (eax_unk == 1) {
        v_m8 = 0xEDA3C56E;
        goto L_0079CC19;
    }
    if (eax_unk == 2) {
        v_m8 = 0x43CB54FF;
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x18);
    r213 = invoke(_ct, esi_unk);
    if (r213 != 0) goto L_0079CC4E;
    r214 = sub_0079B920(guest_undefined(), guest_undefined());
    if ((uint8_t)r214 != 0) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
        invoke(_ct, esi_unk, 1);
    }
    if ((uint8_t)(ecx_clobber & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(self, 0x1a0), 0x212) & 0xFF) != 0) {
        field<uint8_t>(field<uint32_t>(self, 0x1a0), 0x212) = 0;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
        invoke(_ct, esi_unk, 3);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
        invoke(_ct, edi_unk, 1);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
        invoke(_ct, v_m8_unk, 2);
    }
    if (field<uint8_t>(self, 0x19c) == 0) goto L_0079CD52;
    if (field<uint32_t>(self, 0x11c) == 0) {
        phi1 = 0xEB1868EC;
        goto L_0079CCD9;
    }
    if (field<uint32_t>(self, 0x11c) == 1) {
        phi1 = 0x72FA0EED;
        goto L_0079CCD9;
    }
    if (field<uint32_t>(self, 0x11c) != 2) goto L_0079CD52;
    phi1 = 0xB374D12D;
    L_0079CCD9:;
    r221 = sub_004032B0(field<uint32_t>(self, 0x84), phi1);
    if ((uint8_t)(r221 & 0xFFFFFF00 | (uint8_t)r221 == 0 & 0xFF) == 0) goto L_0079CD52;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x20);
    r222 = invoke(_ct, 0xF7101347);
    if ((uint8_t)r222 == 2) {
        if (field<uint32_t>(self, 0x11c) == 0) {
            phi2 = 0xEB1868EC;
            goto L_0079CD30;
        }
        if (field<uint32_t>(self, 0x11c) == 1) {
            phi2 = 0x72FA0EED;
            goto L_0079CD30;
        }
        if (field<uint32_t>(self, 0x11c) != 2) goto L_0079CD44;
        phi2 = 0xB374D12D;
        L_0079CD30:;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
        invoke(_ct, phi2, 0);
        L_0079CD44:;
        sub_0079B6F0();
        field<uint8_t>(self, 0x19c) = 0;
    }
    return 0;
    L_0079C8B6:;
    L_0079C9A7:;
    L_0079CACD:;
    L_0079CC19:;
    L_0079CC4E:;
    L_0079CD52:;
}
// 0x0079CE90 - clItemSelectItemAnimation__vslot4_009FA6FC
// @lift 0079CE90
// @this ecx
// @branches 2
// @indirect 0
// @calls 00885AD0
uint32_t clItemSelectItemAnimation__vslot4_009FA6FC(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r7;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x8);
    r7 = invoke(_ct, in_esi);
    if ((uint8_t)r7 == 0) goto L_0079CEB1;
    if (field<uint32_t>(field<uint32_t>(self, 0x84), 0x8) != 0) {
    return sub_00885AD0();
    }
    return 0;
    L_0079CEB1:;
}
// 0x007BC8D0 - clItemSelectItemAnimation__helper_007BC8D0
// @lift 007BC8D0
// @this ecx
// @branches 1
// @indirect 0
uint32_t sub_007BC8D0(uint32_t self)
{
    uint32_t t5;
    uint32_t t6;
    if (field<uint32_t>(self, 0x4) == 6) {
        t5 = field<uint32_t>(self, 0x4);
        field<uint32_t>(self, 0x4) = 1;
        return t5;
    }
    t6 = field<uint32_t>(self, 0x4) + 1;
    ++field<uint32_t>(self, 0x4);
    return t6;
}
    }
}
