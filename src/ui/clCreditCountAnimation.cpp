// ---------------------------------------------------------------------------
// clCreditCountAnimation.cpp - reconstructed runtime sources, group "clCreditCountAnimation" (7 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clCreditCountAnimation.h"
namespace mkdx {
    namespace ui {
// 0x0078C690 - clCreditCountAnimation__vslot6_009F988C
// @lift 0078C690
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clCreditCountAnimation__vslot6_009F988C(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0x2c) == 0) {
        sub_00833670(self, 0x9F9830, in_esi);
    }
    if (field<uint32_t>(self, 0x30) < 0x10) goto L_0078C6B7;
    L_0078C6B7:;
    return 0;
}
// 0x0078C800 - clCreditCountAnimation__dtor_009F988C
// @lift 0078C800
// @this ecx
// @branches 1
// @indirect 0
// @calls 0078C830
uint32_t clCreditCountAnimation__dtor_009F988C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_0078C830(self, guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x0078C830 - clCreditCountAnimation__vtable_init_0078C830
// @lift 0078C830
// @this ecx
// @branches 6
// @indirect 0
// @calls 005E5CB0, 00402CD0
uint32_t sub_0078C830(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a5, uint32_t a2)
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
    a0 = 0x9F988C;
    v_m8 = 1;
    if (field<uint32_t>(a0, 0xb8) != 0) {
        sub_005E5CB0();
        field<uint32_t>(a0, 0xb8) = 0;
    }
    sub_00402CD0(a0 + 0x40);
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
// 0x0078CA40 - clCreditCountAnimation__helper_0078CA40
// @lift 0078CA40
// @branches 7
// @indirect 0
uint32_t sub_0078CA40()
{
    uint32_t _jt;
    if (g_00EAEE58 == 0) goto L_0078CA74;
    if (field<uint32_t>(g_00EAEE58, 0x3c) > 0x39) goto L_0078CA74;
    _jt = gmem<uint32_t>(field<uint8_t>(field<uint32_t>(g_00EAEE58, 0x3c), 0x78ca90) * 4 + 0x78CA7C);
    if (_jt != 0x78CA5F) {
        if (_jt == 0x78CA65) goto L_0078CA65;
        if (_jt == 0x78CA6B) goto L_0078CA6B;
        if (_jt == 0x78CA6E) goto L_0078CA6E;
        if (_jt == 0x78CA74) goto L_0078CA74;
    return invoke(_jt);
    }
    return 2;
    L_0078CA65:;
    return 1;
    L_0078CA6B:;
    return 0;
    L_0078CA6E:;
    return 4;
    L_0078CA74:;
    return 3;
}
// 0x0078CAD0 - clCreditCountAnimation__vslot2_009F988C
// @lift 0078CAD0
// @this ecx
// @branches 47
// @indirect 0
// @calls 00402DE0, 00884F90, 0078CF40, 00885CC0, 0078D020, 0078CA40
uint32_t clCreditCountAnimation__vslot2_009F988C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t arg_7)
{
    double _fp0 = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t119;
    uint32_t ecx_unk = guest_undefined();
    uint32_t _ct;
    uint32_t t122;
    uint32_t _jt;
    uint32_t r124;
    uint32_t a0_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t phi5;
    uint32_t r137;
    uint32_t eax_unk = guest_undefined();
    uint32_t __sf__ = guest_undefined();
    uint32_t __of__ = guest_undefined();
    uint32_t r138;
    uint32_t esi_unk = guest_undefined();
    uint32_t t144;
    uint32_t r149;
    uint32_t r154;
    uint32_t v_mC;
    uint32_t v_m8;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    gmem<uint8_t>(self + 0x40 + 0x75) = 1;
    if (field<uint32_t>(self, 0x48) == 0) goto L_0078CB12;
    if (gmem<uint8_t>(self + 0x40 + 0x74) == 0) {
        sub_00402DE0(self, self + 0x40);
    }
    if (gmem<uint32_t>(self + 0x40 + 0x8) != 0) {
        t119 = gmem<uint32_t>(self + 0x40 + 0x8);
        gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
        sub_00884F90(t119, ecx_unk);
        _ct = gmem<uint32_t>(gmem<uint32_t>(self + 0x40 + 0x58) + 0x8);
        invoke(_ct);
    }
    if (field<uint8_t>(self, 0xbc) == 0) {
        if (field<uint8_t>(self, 0xb4) == 0) goto L_0078CEAA;
        field<uint8_t>(self, 0xbc) = 1;
    return 0;
    }
    t122 = ecx_unk & 0xFFFFFF00 | field<uint8_t>(g_00EC2A08, 0x4) & 0xFF;
    v_mC = g_00EC2A08;
    arg_7 = (uint8_t)t122;
    if (g_00EAEE58 == 0) goto L_0078CB8C;
    if (field<uint32_t>(g_00EAEE58, 0x3c) > 0x39) goto L_0078CB8C;
    _jt = gmem<uint32_t>(field<uint8_t>(field<uint32_t>(g_00EAEE58, 0x3c), 0x78cec8) * 4 + 0x78CEB4);
    if (_jt != 0x78CB68) {
        if (_jt == 0x78CB71) goto L_0078CB71;
        if (_jt == 0x78CB7A) goto L_0078CB7A;
        if (_jt == 0x78CB83) goto L_0078CB83;
        if (_jt == 0x78CB8C) goto L_0078CB8C;
    return invoke(_jt, a0, arg_7);
    }
    v_m8 = 2;
    goto L_0078CB93;
    L_0078CB71:;
    v_m8 = 1;
    goto L_0078CB93;
    L_0078CB7A:;
    v_m8 = 0;
    goto L_0078CB93;
    L_0078CB83:;
    v_m8 = 4;
    goto L_0078CB93;
    L_0078CB8C:;
    v_m8 = 3;
    L_0078CB93:;
    r124 = sub_0078CF40(guest_undefined(), self);
    if ((uint8_t)r124 != 0) {
        if (a0_unk != 0) {
            if (field<uint8_t>(self, 0x39) == 0) {
                if (field<uint8_t>(self, 0x38) != 0) goto L_0078CC46;
            }
            if (field<uint8_t>(self, 0x38) != 0) {
                _ct = gmem<uint32_t>(gmem<uint32_t>(self + 0x40 + 0x58) + 0x14);
                invoke(_ct, 0x7710FCCE, 2);
            }
            sub_00885CC0(6);
            _ct = gmem<uint32_t>(gmem<uint32_t>(self + 0x40 + 0x58) + 0x14);
            invoke(_ct, 0x73847287, 1);
            field<uint16_t>(self, 0x38) = 1;
        } else {
            if (field<uint8_t>(self, 0x39) != 0) {
                if (field<uint8_t>(self, 0x38) != 0) goto L_0078CC46;
            }
            if (field<uint8_t>(self, 0x38) != 0) {
                _ct = gmem<uint32_t>(gmem<uint32_t>(self + 0x40 + 0x58) + 0x14);
                invoke(_ct, 0x73847287, 2);
            }
            sub_00885CC0(5);
            _ct = gmem<uint32_t>(gmem<uint32_t>(self + 0x40 + 0x58) + 0x14);
            invoke(_ct, 0x7710FCCE, 1);
            field<uint16_t>(self, 0x38) = 0x101;
        }
        L_0078CC46:;
        if (gmem<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffffc) * 4 + 0xA78CE8) >= 4) {
        }
        _ct = gmem<uint32_t>(gmem<uint32_t>(self + 0x40 + 0x58) + 0x14);
        invoke(_ct, 0xE10AC11A, ecx_unk);
        goto L_0078CCD7;
    }
    if (g_00A78CE8 < 4) {
        phi5 = 0;
    } else {
        phi5 = gmem<uint32_t>(g_00EC2A08 + g_00A78CE8 * 4 + 0x8);
    }
    _ct = gmem<uint32_t>(gmem<uint32_t>(self + 0x40 + 0x58) + 0x14);
    invoke(_ct, 0xE10AC11A, phi5);
    if (a0_unk == 0) {
        if (field<uint8_t>(self, 0x39) == 0) goto L_0078CCD7;
        _ct = gmem<uint32_t>(gmem<uint32_t>(self + 0x40 + 0x58) + 0x14);
        invoke(_ct, 0x7710FCCE, 2);
        field<uint8_t>(self, 0x39) = 0;
        goto L_0078CCD7;
    }
    if (field<uint8_t>(self, 0x39) == 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(self + 0x40 + 0x58) + 0x14);
        invoke(_ct, 0x73847287, 2);
        field<uint8_t>(self, 0x39) = 1;
    }
    r137 = sub_0078D020(guest_undefined(), guest_undefined());
    if ((uint8_t)r137 != 0) goto L_0078CD17;
    if (field<uint8_t>(self, 0xc0) != (uint8_t)eax_unk) {
        if (field<uint8_t>(self, 0x38) != (uint8_t)eax_unk) goto L_0078CD9D;
    } else {
        if (field<uint8_t>(self, 0x38) != 0) goto L_0078CD9D;
    }
    if (__sf__ != __of__) {
        r138 = sub_0078CA40();
        if (r138 == 4) goto L_0078CD9D;
    }
    if (field<uint8_t>(self, 0x38) != 0) {
        if (field<uint8_t>(self, 0x39) != 0) goto L_0078CD33;
        L_0078CD33:;
        _ct = gmem<uint32_t>(gmem<uint32_t>(self + 0x40 + 0x58) + 0x14);
        invoke(_ct, eax_unk);
        field<uint8_t>(self, 0x38) = 0;
    }
    if (field<uint8_t>(ebp_unk, 0xb) == 0) {
        if (field<uint8_t>(self, 0x39) == 0) goto L_0078CD7B;
        _ct = gmem<uint32_t>(gmem<uint32_t>(self + 0x40 + 0x58) + 0x14);
        invoke(_ct, 0x7710FCCE, 2);
        field<uint8_t>(self, 0x39) = 0;
        goto L_0078CD7B;
    }
    if (field<uint8_t>(self, 0x39) == 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(self + 0x40 + 0x58) + 0x14);
        invoke(_ct, 0x73847287, 2);
        field<uint8_t>(self, 0x39) = 1;
    }
    if (g_00A78CE8 >= 4) {
    }
    _ct = gmem<uint32_t>(gmem<uint32_t>(self + 0x40 + 0x58) + 0x14);
    invoke(_ct, 0xE10AC11A, eax_unk);
    L_0078CD9D:;
    t144 = field<uint32_t>(field<uint32_t>(esi_unk, 0x4), 0x1c);
    field<uint32_t>(ebp_unk, 0xfffffffc) = field<uint32_t>(field<uint32_t>(esi_unk, 0x4), 0x1c);
    if (t144 > 0x63) {
        field<uint32_t>(ebp_unk, 0xfffffffc) = 0x63;
    }
    _ct = gmem<uint32_t>(gmem<uint32_t>(self + 0x40 + 0x58) + 0x14);
    invoke(_ct, 0xFFE0AAA0, esi_unk);
    if (field<uint32_t>(self, 0x3c) >= 2) goto L_0078CE28;
    if (field<uint32_t>(field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff8), 0x4), 0x2c) <= 0) {
        if (field<uint8_t>(self, 0xbf) == 0) goto L_0078CE28;
    }
    if (field<uint8_t>(ebp_unk, 0xb) == 0) {
        field<uint8_t>(self, 0xbd) = 1;
        if (field<uint8_t>(self, 0xbe) != 0) goto L_0078CEA9;
        sub_00885CC0(6);
        _ct = gmem<uint32_t>(gmem<uint32_t>(self + 0x40 + 0x58) + 0x14);
        r149 = invoke(_ct, 0xC0B04326, 1);
        field<uint8_t>(self, 0xbe) = 1;
        return r149;
    }
    field<uint8_t>(self, 0xbd) = 0;
    if (field<uint8_t>(self, 0xbe) != 0) {
        sub_00885CC0(6);
        _ct = gmem<uint32_t>(gmem<uint32_t>(self + 0x40 + 0x58) + 0x14);
        invoke(_ct, 0xC0B04326, 2);
        field<uint8_t>(self, 0xbe) = 0;
    }
    if (esi_unk == 0) goto L_0078CEA2;
    if ((int32_t)field<uint32_t>(self, 0x3c) <= 1) {
        if (field<uint8_t>(self, 0x38) != 0) goto L_0078CEA9;
        sub_00885CC0(6);
        _ct = gmem<uint32_t>(gmem<uint32_t>(self + 0x40 + 0x58) + 0x14);
        r154 = invoke(_ct, 0x73847287, 1);
        field<uint8_t>(self, 0x38) = 1;
        field<uint8_t>(self, 0xc0) = 1;
        return r154;
    }
    field<uint8_t>(self, 0xc0) = 0;
    L_0078CEA9:;
    L_0078CEAA:;
    return 0;
    L_0078CB12:;
    L_0078CCD7:;
    L_0078CD17:;
    L_0078CD7B:;
    L_0078CE28:;
    L_0078CEA2:;
}
// 0x0078CF40 - clCreditCountAnimation__helper_0078CF40
// @lift 0078CF40
// @branches 9
// @indirect 0
uint32_t sub_0078CF40(uint32_t a1, uint32_t a0)
{
    uint32_t _jt;
    uint32_t eax_unk = guest_undefined();
    (void)a1;
    if (g_00EAEE58 == 0) goto L_0078CF8E;
    if (field<uint32_t>(g_00EAEE58, 0x3c) > 0x39) goto L_0078CF8E;
    _jt = gmem<uint32_t>(field<uint8_t>(field<uint32_t>(g_00EAEE58, 0x3c), 0x78cf9c) * 4 + 0x78CF94);
    if (_jt != 0x78CF62) {
        if (_jt == 0x78CF8E) goto L_0078CF8E;
    return invoke(_jt, a0);
    }
    if (eax_unk == 0) goto L_0078CF7C;
    if (field<uint32_t>(eax_unk, 0x3c) > 0x39) goto L_0078CF7C;
    _jt = gmem<uint32_t>(field<uint8_t>(eax_unk, 0x78cfe4) * 4 + 0x78CFD8);
    if (_jt != 0x78CF7C) {
        if (_jt == 0x78CF8E) goto L_0078CF8E;
    return invoke(_jt, a0);
    }
    if (field<uint32_t>(a0, 0x3c) == 0) {
        return 1;
    }
    return 0;
    L_0078CF7C:;
    L_0078CF8E:;
}
// 0x0078D020 - clCreditCountAnimation__helper_0078D020
// @lift 0078D020
// @branches 10
// @indirect 0
uint32_t sub_0078D020(uint32_t in_eax, uint32_t d0)
{
    uint32_t _jt;
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    if ((int32_t)field<uint32_t>(d0, 0x3c) >= 2) {
        return in_eax & 0xFFFFFF00 | 1;
    }
    if (g_00EAEE58 == 0) goto L_0078D048;
    if (field<uint32_t>(g_00EAEE58, 0x3c) > 0x39) goto L_0078D048;
    _jt = gmem<uint32_t>(field<uint8_t>(field<uint32_t>(g_00EAEE58, 0x3c), 0x78d07c) * 4 + 0x78D074);
    if (_jt != 0x78D048) {
        if (_jt == 0x78D051) goto L_0078D051;
    return invoke(_jt);
    }
    if (field<uint8_t>(edx_unk, 0xc0) == 0) goto L_0078D06E;
    L_0078D051:;
    if (eax_unk == 0) goto L_0078D06B;
    if (field<uint32_t>(eax_unk, 0x3c) > 0x39) goto L_0078D06B;
    _jt = gmem<uint32_t>(field<uint8_t>(field<uint32_t>(eax_unk, 0x3c), 0x78d0c4) * 4 + 0x78D0B8);
    if (_jt != 0x78D06B) {
        if (_jt == 0x78D06E) goto L_0078D06E;
    return invoke(_jt);
    }
    return 0;
    L_0078D06E:;
    return 1;
    L_0078D048:;
    L_0078D06B:;
}
    }
}
