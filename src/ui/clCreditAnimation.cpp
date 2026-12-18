// ---------------------------------------------------------------------------
// clCreditAnimation.cpp - reconstructed runtime sources, group "clCreditAnimation" (9 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clCreditAnimation.h"
namespace mkdx {
    namespace ui {
// 0x0078B9E0 - clCreditAnimation__vslot6_009F9814
// @lift 0078B9E0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clCreditAnimation__vslot6_009F9814(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0x2c) == 0) {
        sub_00833670(self, 0x9F97C0, in_esi);
    }
    if (field<uint32_t>(self, 0x30) < 0x10) goto L_0078BA07;
    L_0078BA07:;
    return 0;
}
// 0x0078BBA0 - clCreditAnimation__dtor_009F9814
// @lift 0078BBA0
// @this ecx
// @branches 1
// @indirect 0
// @calls 0078BBD0
uint32_t clCreditAnimation__dtor_009F9814(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_0078BBD0(self, guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x0078BBD0 - clCreditAnimation__vtable_init_0078BBD0
// @lift 0078BBD0
// @this ecx
// @branches 6
// @indirect 0
// @calls 005E5CB0, 00402CD0
uint32_t sub_0078BBD0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a5, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t44;
    uint32_t t46;
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    (void)a5;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0x9F9814;
    v_m8 = 1;
    if (field<uint32_t>(a0, 0x38) != 0) {
        sub_005E5CB0();
        field<uint32_t>(a0, 0x38) = 0;
    }
    sub_00402CD0(a0 + 0x3C);
    if (field<uint32_t>(a0, 0x30) >= 0x10) {
        t44 = field<uint32_t>(a0, 0x1c);
        --g_00EAF02C;
        free(t44, t44);
    }
    field<uint32_t>(a0, 0x30) = 15;
    field<uint32_t>(a0, 0x2c) = 0;
    field<uint8_t>(a0, 0x1c) = 0;
    t46 = field<uint32_t>(a0, 0x4) + field<uint32_t>(a0, 0x4) * 2;
    a0 = 0xA101D0;
    if (gmem<uint32_t>(field<uint32_t>(g_00EC3740, 0x8) + t46 * 4) == a0) {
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
// 0x0078BF60 - clCreditAnimation__helper_0078BF60
// @lift 0078BF60
// @this ecx
// @branches 16
// @indirect 0
// @calls 0071D2C0
uint32_t sub_0078BF60(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1)
{
    uint32_t __zf__ = guest_undefined();
    uint32_t _ct;
    uint32_t ebx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t45;
    uint32_t t46;
    uint32_t t44;
    (void)self;
    (void)in_edi;
    (void)a4;
    (void)a1;
    if (field<uint8_t>(in_esi, 0xb0) != 0) {
        field<uint32_t>(in_esi, 0xc4) = a0;
        if (g_00A7AF24 == 1) goto L_0078C000;
        if (g_00A7AF24 == 12) goto L_0078C000;
        if (g_00EAD0D0 != (uint8_t)(in_ebx & 0xFFFFFF00 | 1)) {
            sub_0071D2C0();
        }
        if (!__zf__) goto L_0078BFA8;
        L_0078BFA8:;
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x94), 0x18);
        invoke(_ct, 0xDB45907F);
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x94), 0x18);
        invoke(_ct, 0xDB45907F);
        if ((uint8_t)ebx_unk != 1) {
            if (eax_unk != 0) goto L_0078C000;
        } else {
            if ((int32_t)eax_unk <= 0) goto L_0078C000;
        }
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x94), 0x14);
        invoke(_ct, 0xDB45907F);
        L_0078C000:;
        if (field<uint32_t>(in_esi, 0xb8) == 1) goto L_0078C03B;
        if (field<uint32_t>(ebp_unk, 0x8) == 0) goto L_0078C035;
        if (field<uint8_t>(g_00EC2A08, 0x4) == 0) {
            field<uint32_t>(in_esi, 0xb8) = ((int32_t)field<uint32_t>(ebp_unk, 0xc) < 1 & 0xFF) - 1 & 4;
            goto L_0078C03B;
        }
        field<uint32_t>(in_esi, 0xb8) = 1;
        L_0078C03B:;
        if ((uint8_t)ebx_unk != 1) goto L_0078C103;
        if (field<uint32_t>(in_esi, 0xc4) == field<uint32_t>(in_esi, 0xc8)) {
            if (field<uint32_t>(in_esi, 0xb8) == field<uint32_t>(in_esi, 0xbc)) goto L_0078C103;
        }
        t44 = field<uint32_t>(in_esi, 0xc4);
        t45 = field<uint32_t>(in_esi, 0xb8);
        t46 = field<uint32_t>(in_esi, 0xd4);
        field<uint32_t>(in_esi, 0xc8) = field<uint32_t>(in_esi, 0xc4);
        field<uint32_t>(in_esi, 0xbc) = t45;
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x94), 0x14);
        invoke(_ct, gmem<uint32_t>(t46 * 8 + 0xA9C500), t44);
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x94), 0x14);
        invoke(_ct, gmem<uint32_t>(field<uint32_t>(in_esi, 0xd4) * 4 + 0xA9C4F8), field<uint32_t>(in_esi, 0xb8));
        field<uint32_t>(in_esi, 0xb4) = 0;
        if (field<uint8_t>(in_esi, 0xe2) == 0) goto L_0078C0F9;
        if (field<uint8_t>(in_esi, 0xe3) == 0) {
            _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x94), 0x14);
            invoke(_ct, gmem<uint32_t>(field<uint32_t>(in_esi, 0xd4) * 4 + 0xA9C4E8), 2);
        }
        field<uint32_t>(in_esi, 0xd8) = 1;
        L_0078C103:;
    }
    return 0;
    L_0078C035:;
    L_0078C0F9:;
}
// 0x0078C110 - clCreditAnimation__helper_0078C110
// @lift 0078C110
// @branches 7
// @indirect 0
// @calls 0071DC60
uint32_t sub_0078C110(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r27;
    uint32_t t25 = guest_undefined();
    uint32_t t26 = guest_undefined();
    uint32_t phi1;
    uint32_t eax_unk = guest_undefined();
    uint32_t _ct;
    uint32_t t30;
    uint32_t t33;
    r27 = sub_0071DC60(in_edi);
    if ((int32_t)r27 < 1) goto L_0078C20A;
    if (field<uint8_t>(in_esi, 0xb0) == 0) goto L_0078C20A;
    if (field<uint8_t>(in_esi, 0xe2) == 0) goto L_0078C20A;
    if (field<uint8_t>(in_esi, 0xe3) != 0) goto L_0078C20A;
    field<uint32_t>(in_esi, 0xcc) = in_eax;
    if (in_eax <= 0) {
        field<uint32_t>(in_esi, 0xcc) = 1;
    }
    if (field<uint32_t>(in_esi, 0xcc) != 1) {
        field<uint32_t>(in_esi, 0xc0) = 3;
        phi1 = t25;
    } else {
        field<uint32_t>(in_esi, 0xc0) = 2;
        phi1 = t26;
    }
    if (phi1 != field<uint32_t>(in_esi, 0xd0)) {
        t30 = field<uint32_t>(in_esi, 0xd4);
        field<uint32_t>(in_esi, 0xd0) = eax_unk;
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x94), 0x14);
        invoke(_ct, gmem<uint32_t>(t30 * 8 + 0xA9C504), eax_unk);
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x94), 0x14);
        invoke(_ct, gmem<uint32_t>(field<uint32_t>(in_esi, 0xd4) * 4 + 0xA9C4F8), field<uint32_t>(in_esi, 0xc0));
        t33 = field<uint32_t>(in_esi, 0xd4);
        field<uint32_t>(in_esi, 0xb4) = 1;
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x94), 0x14);
        invoke(_ct, gmem<uint32_t>(t33 * 4 + 0xA9C4E8), 2);
        field<uint32_t>(in_esi, 0xd8) = 1;
    }
    return 0;
    L_0078C20A:;
}
// 0x0078C210 - alias_of_get_field_0x4_0071DC60_0078C210
// @lift 0078C210
// @branches 3
// @indirect 0
// @calls 0071DC60
uint32_t alias_of_get_field_0x4_0071DC60_0078C210(uint32_t in_esi)
{
    uint32_t r7;
    if (field<uint32_t>(in_esi, 0xb4) == 0) {
        r7 = sub_0071DC60();
        if ((int32_t)r7 < 1) goto L_0078C23E;
        field<uint32_t>(in_esi, 0xb4) = 1;
    return 0;
    }
    if (field<uint32_t>(in_esi, 0xb4) == 1) {
        field<uint32_t>(in_esi, 0xb4) = 0;
    }
    return 0;
    L_0078C23E:;
}
// 0x0078C240 - clCreditAnimation__helper_0078C240
// @lift 0078C240
// @branches 7
// @indirect 0
// @calls 0078C210
uint32_t sub_0078C240(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t eax_unk = guest_undefined();
    uint32_t phi1;
    uint32_t r19;
    (void)in_esi;
    if (field<uint8_t>(in_eax, 0xe1) == 0) {
        _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x94), 0x30);
        invoke(_ct, gmem<uint32_t>(field<uint32_t>(in_eax, 0xd4) * 4 + 0xA9C4E8), in_edi);
        if (field<uint8_t>(in_eax, 0xe7) != 0) goto L_0078C2D4;
        if ((int32_t)eax_unk >= 0x41) {
            sub_0078C210();
            if (field<uint32_t>(in_eax, 0xb4) != 0) {
                phi1 = field<uint32_t>(in_eax, 0xb8);
            } else {
                if (field<uint32_t>(in_eax, 0xb4) != 1) goto L_0078C2CD;
                phi1 = field<uint32_t>(in_eax, 0xc0);
            }
            _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x94), 0x14);
            invoke(_ct, gmem<uint32_t>(field<uint32_t>(in_eax, 0xd4) * 4 + 0xA9C4F8), phi1);
            L_0078C2CD:;
            field<uint8_t>(in_eax, 0xe7) = 1;
        }
        _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x94), 0x20);
        r19 = invoke(_ct, gmem<uint32_t>(field<uint32_t>(in_eax, 0xd4) * 4 + 0xA9C4E8));
        if ((uint8_t)r19 != 2) {
            if ((uint8_t)eax_unk != 4) goto L_0078C323;
        }
        _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x94), 0x14);
        invoke(_ct, gmem<uint32_t>(field<uint32_t>(in_eax, 0xd4) * 4 + 0xA9C4E8), 2);
        field<uint8_t>(in_eax, 0xe7) = 0;
        L_0078C323:;
    }
    return 0;
    L_0078C2D4:;
}
// 0x0078C330 - clCreditAnimation__helper_0078C330
// @lift 0078C330
// @this ecx
// @branches 22
// @indirect 0
// @calls 0071DC60, 0078C210, 0078C240, 006006D0, 0078BF60, 0071DB00, 0078C110, 004032B0
uint32_t sub_0078C330(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t _ct;
    uint32_t phi1;
    uint32_t t73 = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t t76 = guest_undefined();
    uint32_t t78 = guest_undefined();
    uint32_t phi4;
    uint32_t r89;
    uint32_t r90;
    uint32_t r92;
    uint32_t phi5;
    uint32_t r96;
    uint32_t a0_unk = guest_undefined();
    uint32_t r100;
    uint32_t phi7;
    uint32_t r102;
    uint32_t r103;
    double _fp0;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)a2;
    if (field<uint8_t>(a0, 0xb0) != 0) {
        if (g_00EC2A0C == 0) goto L_0078C35F;
        if (field<uint32_t>(g_00EC2A0C, 0xdbc) == 1) {
            phi1 = 0;
            goto L_0078C364;
        }
        phi1 = 2;
        L_0078C364:;
        _ct = field<uint32_t>(field<uint32_t>(a0, 0x94), 0x14);
        invoke(_ct, 0x7488B94B, phi1, in_edi);
        if (g_00EAEE58 == 0) goto L_0078C3A2;
        if (field<uint32_t>(g_00EAEE58, 0x3c) == 4) {
            field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x44), 0x7c), 0x40), 0x14) = _fp0;
            phi4 = t73;
            goto L_0078C3CD;
        }
        if (g_00EAD0D0 == 1) {
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x44), 0x7c), 0x40), 0x14) = _fp0;
            phi4 = t76;
            goto L_0078C3CD;
        }
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x44), 0x7c), 0x40), 0x14) = _fp0;
        phi4 = t78;
        L_0078C3CD:;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(phi4, 0x18) = _fp0;
        field<uint8_t>(phi4, 0x3d) = 0;
        if (field<uint8_t>(a0, 0xe5) != 0) goto L_0078C5A4;
        if (field<uint8_t>(a0, 0xe2) != 0) {
            if (field<uint32_t>(g_00EAEE6C, 0x18) == 0) goto L_0078C452;
            if ((int32_t)field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x18), 0x40) > 1) {
                _ct = field<uint32_t>(field<uint32_t>(a0, 0x94), 0x18);
                r89 = invoke(_ct, 0xDB45907F);
                if (r89 != 2) {
                    _ct = field<uint32_t>(field<uint32_t>(a0, 0x94), 0x18);
                    r90 = invoke(_ct, 0xDB45907F);
                    if (r90 != 1) goto L_0078C471;
                }
                _ct = field<uint32_t>(field<uint32_t>(a0, 0x94), 0x14);
                invoke(_ct, 0xDB45907F, 4);
                goto L_0078C471;
            }
            r92 = sub_0071DC60(g_00EAEE6C);
            if ((int32_t)r92 >= 1) goto L_0078C46A;
            if (field<uint32_t>(a0, 0xb4) == 1) {
                sub_0078C210();
            }
            sub_0078C240(guest_undefined(), guest_undefined(), guest_undefined());
            L_0078C471:;
            if (g_00EAEE58 == 0) {
                a0 = field<uint32_t>(g_00EAEE58, 0x3c);
                phi5 = field<uint32_t>(g_00EAEE58, 0x3c);
            } else {
                a0 = 0xFFFFFFFF;
                phi5 = 0xFFFFFFFF;
            }
            if (phi5 != 0x30) {
            }
            r96 = sub_006006D0();
            sub_0078BF60(field<uint32_t>(field<uint32_t>(g_00EC2A08, 0x4), 0x1c), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), r96, field<uint32_t>(field<uint32_t>(g_00EC2A08, 0x4), 0x1c));
            if (a0_unk == 0x30) goto L_0078C5A4;
            sub_0071DB00();
            sub_0078C110(guest_undefined(), guest_undefined(), guest_undefined());
            if (field<uint8_t>(a0, 0xe1) == 0) goto L_0078C5A4;
            r100 = sub_004032B0(a0 + 0x3C, gmem<uint32_t>(field<uint32_t>(a0, 0xd4) * 4 + 0xA9C4F0));
            if ((uint8_t)r100 != 0) goto L_0078C5A4;
            if (field<uint32_t>(a0, 0xb4) != 0) {
                phi7 = field<uint32_t>(a0, 0xb8);
            } else {
                if (field<uint32_t>(a0, 0xb4) != 1) goto L_0078C540;
                phi7 = field<uint32_t>(a0, 0xc0);
            }
            _ct = field<uint32_t>(field<uint32_t>(a0, 0x94), 0x14);
            invoke(_ct, gmem<uint32_t>(field<uint32_t>(a0, 0xd4) * 4 + 0xA9C4F8), phi7);
            L_0078C540:;
            _ct = field<uint32_t>(field<uint32_t>(a0, 0x94), 0x14);
            r102 = invoke(_ct, gmem<uint32_t>(field<uint32_t>(a0, 0xd4) * 4 + 0xA9C4F0), 2);
            field<uint8_t>(a0, 0xe1) = 0;
            return r102;
        }
        _ct = field<uint32_t>(field<uint32_t>(a0, 0x94), 0x18);
        r103 = invoke(_ct, 0xDB45907F);
        if (r103 != 4) {
            _ct = field<uint32_t>(field<uint32_t>(a0, 0x94), 0x14);
            invoke(_ct, 0xDB45907F, 0);
        }
    }
    return 0;
    L_0078C35F:;
    L_0078C3A2:;
    L_0078C452:;
    L_0078C46A:;
    L_0078C5A4:;
}
// 0x0078C5B0 - clCreditAnimation__vslot2_009F9814
// @lift 0078C5B0
// @this ecx
// @branches 7
// @indirect 0
// @calls 0078C330, 00402DE0, 00884F90
uint32_t clCreditAnimation__vslot2_009F9814(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    double _fp0;
    uint32_t ebp_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t18;
    uint32_t ecx_clobber = guest_undefined();
    uint32_t _ct;
    (void)in_esi;
    (void)a2;
    (void)a0;
    if (g_00EAEE6C == 0) goto L_0078C5CE;
    if (g_00EAEE58 != 0) {
        if (field<uint32_t>(g_00EAEE58, 0x3c) == 0x28) goto L_0078C624;
    }
    if (field<uint8_t>(self, 0xe0) != 0) {
        _fp0 = field<uint32_t>(self, 0xdc);
        field<uint32_t>(self, 0xdc) = _fp0;
    }
    sub_0078C330(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self);
    gmem<uint8_t>(self + 0x3C + 0x75) = 1;
    if (gmem<uint32_t>(self + 0x3C + 0x8) == 0) goto L_0078C624;
    if (gmem<uint8_t>(self + 0x3C + 0x74) == 0) {
        sub_00402DE0(self + 0x3C);
    }
    if (gmem<uint32_t>(self + 0x3C + 0x8) != 0) {
        _fp0 = field<uint32_t>(ebp_unk, 0x8);
        t18 = gmem<uint32_t>(self + 0x3C + 0x8);
        gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
        sub_00884F90(t18, ecx_clobber);
        _ct = gmem<uint32_t>(gmem<uint32_t>(self + 0x3C + 0x58) + 0x8);
        invoke(_ct);
    }
    return 0;
    L_0078C5CE:;
    L_0078C624:;
}
    }
}
