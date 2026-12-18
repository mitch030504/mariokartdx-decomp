// ---------------------------------------------------------------------------
// clCloneCourseSelectAnimation.cpp - reconstructed runtime sources, group "clCloneCourseSelectAnimation" (6 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clCloneCourseSelectAnimation.h"
namespace mkdx {
    namespace ui {
// 0x007806A0 - clCloneCourseSelectAnimation__dtor_delete_009F6EE0
// @lift 007806A0
// @this ecx
// @branches 1
// @indirect 0
// @calls 007806D0
uint32_t clCloneCourseSelectAnimation__dtor_delete_009F6EE0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007806D0(self, guest_undefined(), guest_undefined(), self, in_esi, a2, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007806D0 - clCloneCourseSelectAnimation__vtable_init_007806D0
// @lift 007806D0
// @this ecx
// @branches 1
// @indirect 0
// @calls 00606C50, 0060D900, 00402CD0
uint32_t sub_007806D0(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2, uint32_t a3, uint32_t a7, uint32_t a5, uint32_t a6)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t15;
    uint32_t ebp_unk = guest_undefined();
    uint32_t r21;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)in_esi;
    (void)a1;
    (void)a4;
    (void)a2;
    (void)a3;
    (void)a7;
    (void)a5;
    (void)a6;
    g_exceptionList = frame - 12;
    a0 = 0x9F6EE0;
    v_m8 = 2;
    if (field<uint32_t>(a0, 0x94) != 0) {
        t15 = field<uint32_t>(a0, 0x94);
        --g_00EAF02C;
        free(t15);
        field<uint32_t>(a0, 0x94) = 0;
    }
    sub_00606C50(a0 + 0xB4);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
    sub_00606C50(a0 + 0xAC);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 0;
    sub_00606C50(a0 + 0xA4);
    a0 = 0x9DAB14;
    field<uint32_t>(ebp_unk, 0xfffffffc) = 3;
    sub_0060D900(a0 + 0x84);
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    r21 = sub_00402CD0(a0 + 12);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r21;
}
// 0x00780DE0 - clCloneCourseSelectAnimation__helper_00780DE0
// @lift 00780DE0
// @this ecx
// @branches 6
// @indirect 0
uint32_t sub_00780DE0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5)
{
    uint32_t __zf__ = guest_undefined();
    uint32_t _ct;
    uint32_t phi2;
    (void)self;
    (void)in_ebx;
    (void)in_edi;
    (void)a5;
    if (!__zf__) {
        if (in_eax != 1) {
            if (in_eax != 1) goto L_00780F01;
            if (field<uint32_t>(in_esi, 0x98) == 10) {
                _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x58), 0x14);
                invoke(_ct, gmem<uint32_t>(field<uint32_t>(in_esi, 0x9c) * 4 + 0xEBDDA0));
                _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x58), 0x14);
    return invoke(_ct, gmem<uint32_t>(field<uint32_t>(in_esi, 0x9c) * 4 + 0xEBDCE0), 0);
            }
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x58), 0x14);
            invoke(_ct, gmem<uint32_t>(field<uint32_t>(in_esi, 0x9c) * 4 + 0xEBDDC8));
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x58), 0x14);
    return invoke(_ct, gmem<uint32_t>(field<uint32_t>(in_esi, 0x9c) * 4 + 0xEBDD08), 0);
        }
        if (field<uint32_t>(in_esi, 0x98) != 10) {
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x58), 0x14);
            invoke(_ct, gmem<uint32_t>(field<uint32_t>(in_esi, 0x9c) * 4 + 0xEBDCE0));
            phi2 = gmem<uint32_t>(field<uint32_t>(in_esi, 0x9c) * 4 + 0xEBDD40);
        } else {
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x58), 0x14);
            invoke(_ct, gmem<uint32_t>(field<uint32_t>(in_esi, 0x9c) * 4 + 0xEBDD08));
            phi2 = gmem<uint32_t>(field<uint32_t>(in_esi, 0x9c) * 4 + 0xEBDD68);
        }
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x58), 0x14);
        invoke(_ct, phi2, ((int32_t)field<uint32_t>(in_esi, 0x9c) >= (int32_t)((int32_t)(field<uint32_t>(in_esi, 0x98) - (field<uint32_t>(in_esi, 0x98) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1) & 0xFF) + ((int32_t)field<uint32_t>(in_esi, 0x9c) >= (int32_t)((int32_t)(field<uint32_t>(in_esi, 0x98) - (field<uint32_t>(in_esi, 0x98) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1) & 0xFF) * 1 + 1);
        L_00780F01:;
    return 0;
    }
    if (field<uint32_t>(in_esi, 0x98) == 10) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>(field<uint32_t>(in_esi, 0x9c) * 4 + 0xEBDDA0));
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x58), 0x14);
    return invoke(_ct, gmem<uint32_t>(field<uint32_t>(in_esi, 0x9c) * 4 + 0xEBDCE0), 1);
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x58), 0x14);
    invoke(_ct, gmem<uint32_t>(field<uint32_t>(in_esi, 0x9c) * 4 + 0xEBDDC8));
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x58), 0x14);
    return invoke(_ct, gmem<uint32_t>(field<uint32_t>(in_esi, 0x9c) * 4 + 0xEBDD08), 1);
}
// 0x00780F90 - clCloneCourseSelectAnimation__helper_00780F90
// @lift 00780F90
// @branches 4
// @indirect 0
uint32_t sub_00780F90(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t _ct;
    uint32_t edi_unk = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    if (field<uint32_t>(in_eax, 0x98) == 10) goto L_00780FAE;
    L_00780FAE:;
    if (field<uint32_t>(in_eax, 0x9c) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>(edi_unk + (field<uint32_t>(in_eax, 0x9c) + field<uint32_t>(in_eax, 0x9c) * 4) * 4 + 0x8), a0);
    }
    if (field<uint32_t>(in_eax, 0x9c) != field<uint32_t>(in_eax, 0x98) - 1) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>(edi_unk + (field<uint32_t>(in_eax, 0x9c) + field<uint32_t>(in_eax, 0x9c) * 4) * 4 + 0x4), a0);
    }
    if ((int32_t)field<uint32_t>(in_eax, 0x9c) < (int32_t)((int32_t)(field<uint32_t>(in_eax, 0x98) - (field<uint32_t>(in_eax, 0x98) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1)) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    return invoke(_ct, gmem<uint32_t>(edi_unk + (field<uint32_t>(in_eax, 0x9c) + field<uint32_t>(in_eax, 0x9c) * 4) * 4 + 0xC));
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    return invoke(_ct, gmem<uint32_t>(edi_unk + (field<uint32_t>(in_eax, 0x9c) + field<uint32_t>(in_eax, 0x9c) * 4) * 4 + 0x10));
}
// 0x00781050 - clCloneCourseSelectAnimation__vslot2_009F6EE0
// @lift 00781050
// @this ecx
// @branches 4
// @indirect 0
uint32_t clCloneCourseSelectAnimation__vslot2_009F6EE0(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r10;
    uint32_t r11;
    uint32_t r12;
    uint32_t eax_unk = guest_undefined();
    (void)in_esi;
    if (field<uint8_t>(field<uint32_t>(self, 0x84), 0x74) == 0) goto L_00781096;
    _ct = field<uint32_t>(field<uint32_t>(self, 0xa4), 0x4);
    r10 = invoke(_ct);
    if ((uint8_t)r10 == 0) goto L_00781096;
    _ct = field<uint32_t>(field<uint32_t>(self, 0xac), 0x4);
    r11 = invoke(_ct);
    if ((uint8_t)r11 == 0) goto L_00781096;
    _ct = field<uint32_t>(field<uint32_t>(self, 0xb4), 0x4);
    r12 = invoke(_ct);
    if ((uint8_t)r12 != 0) {
        return eax_unk & 0xFFFFFF00 | 1;
    }
    return eax_unk & 0xFFFFFF00;
    L_00781096:;
}
// 0x00781490 - clCloneCourseSelectAnimation__dtor_009F6EE0
// @lift 00781490
// @this ecx
// @branches 16
// @indirect 0
// @calls 00780DE0, 00780F90, 004032B0
uint32_t clCloneCourseSelectAnimation__dtor_009F6EE0(uint32_t self, uint32_t in_esi)
{
    uint32_t t27;
    uint32_t eax_unk = guest_undefined();
    uint32_t _jt;
    uint32_t phi1;
    uint32_t r29;
    uint32_t _ct;
    uint32_t phi2;
    uint32_t r30;
    uint32_t phi3;
    uint32_t r31;
    uint32_t phi4;
    uint32_t r32;
    double _fp0 = guest_undefined();
    (void)in_esi;
    if (field<uint8_t>(field<uint32_t>(self, 0x84), 0x74) == 0) goto L_00781612;
    if (field<uint8_t>(self, 0xa0) != 0) {
        sub_00780DE0(guest_undefined(), self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
        sub_00780F90(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), 1);
        t27 = field<uint32_t>(g_00EAEE6C, 0x14);
        field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xec2) = 1;
        field<uint8_t>(t27, 0xebd) = 1;
        if (field<uint8_t>(t27, 0x481) == 0) {
            field<uint8_t>(eax_unk, 0x481) = 0;
        } else {
            field<uint8_t>(eax_unk, 0x480) = 1;
            field<uint32_t>(eax_unk, 0x47c) = _fp0;
        }
        field<uint8_t>(self, 0xa0) = 0;
    }
    if (field<uint32_t>(self, 0x8c) - 1 > 4) goto L_00781612;
    _jt = gmem<uint32_t>((field<uint32_t>(self, 0x8c) - 1) * 4 + 0x781614);
    if (_jt != 0x781512) {
        if (_jt == 0x781556) goto L_00781556;
        if (_jt == 0x781594) goto L_00781594;
        if (_jt == 0x7815D4) goto L_007815D4;
        if (_jt == 0x781612) goto L_00781612;
    return invoke(_jt);
    }
    if (field<uint32_t>(self, 0x98) != 10) {
        phi1 = gmem<uint32_t>(field<uint32_t>(self, 0x9c) * 4 + 0xEBDD40);
    } else {
        phi1 = gmem<uint32_t>(field<uint32_t>(self, 0x9c) * 4 + 0xEBDD68);
    }
    r29 = sub_004032B0(field<uint32_t>(self, 0x84), phi1);
    if ((uint8_t)(r29 & 0xFFFFFF00 | (uint8_t)r29 == 0 & 0xFF) == 0) goto L_00781612;
    field<uint32_t>(self, 0x8c) = 2;
    return 0;
    L_00781556:;
    if (field<uint32_t>(self, 0x98) != 10) {
        phi2 = gmem<uint32_t>(field<uint32_t>(self, 0x9c) * 4 + 0xEBDCE0);
    } else {
        phi2 = gmem<uint32_t>(field<uint32_t>(self, 0x9c) * 4 + 0xEBDD08);
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
    r30 = invoke(_ct, phi2);
    field<uint32_t>(self, 0x8c) = 3;
    return r30;
    L_00781594:;
    if (field<uint32_t>(self, 0x98) != 10) {
        phi3 = gmem<uint32_t>(field<uint32_t>(self, 0x9c) * 4 + 0xEBDCE0);
    } else {
        phi3 = gmem<uint32_t>(field<uint32_t>(self, 0x9c) * 4 + 0xEBDD08);
    }
    r31 = sub_004032B0(field<uint32_t>(self, 0x84), phi3);
    if ((uint8_t)(r31 & 0xFFFFFF00 | (uint8_t)r31 == 0 & 0xFF) == 0) goto L_00781612;
    field<uint32_t>(self, 0x8c) = 4;
    return 0;
    L_007815D4:;
    if (field<uint32_t>(self, 0x98) != 10) {
        phi4 = gmem<uint32_t>(field<uint32_t>(self, 0x9c) * 4 + 0xEBDCE0);
    } else {
        phi4 = gmem<uint32_t>(field<uint32_t>(self, 0x9c) * 4 + 0xEBDD08);
    }
    r32 = sub_004032B0(field<uint32_t>(self, 0x84), phi4);
    if ((uint8_t)(r32 & 0xFFFFFF00 | (uint8_t)r32 == 0 & 0xFF) != 0) {
        field<uint32_t>(self, 0x8c) = 6;
    }
    return 0;
    L_00781612:;
}
    }
}
