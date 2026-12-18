// ---------------------------------------------------------------------------
// clCourseSelectAnimation.cpp - reconstructed runtime sources, group "clCourseSelectAnimation" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clCourseSelectAnimation.h"
namespace mkdx {
    namespace ui {
// 0x00788DF0 - clCourseSelectAnimation__dtor_delete_009F97A8
// @lift 00788DF0
// @this ecx
// @branches 1
// @indirect 0
// @calls 00788E20
uint32_t clCourseSelectAnimation__dtor_delete_009F97A8(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_00788E20(self, guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x00788E20 - clCourseSelectAnimation__vtable_init_00788E20
// @lift 00788E20
// @this ecx
// @branches 0
// @indirect 0
// @calls 00606C50, 0060D900, 00402CD0
uint32_t sub_00788E20(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t r14;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)a4;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0x9F97A8;
    v_m8 = 4;
    sub_00606C50(a0 + 0xD0, g_00A57ABC ^ frame, in_esi, g_exceptionList, 0x912A6D, 0xFFFFFFFF, a1);
    v_m8 = 3;
    sub_00606C50(a0 + 0xC8);
    v_m8 = 2;
    sub_00606C50(a0 + 0xC0);
    v_m8 = 1;
    sub_00606C50(a0 + 0xB8);
    v_m8 = 0;
    sub_00606C50(a0 + 0xB0);
    a0 = 0x9DAB14;
    v_m8 = 5;
    sub_0060D900(a0 + 0x84);
    v_m8 = 0xFFFFFFFF;
    r14 = sub_00402CD0(a0 + 12);
    g_exceptionList = v_m10;
    return r14;
}
// 0x0078AED0 - clCourseSelectAnimation__vslot2_009F97A8
// @lift 0078AED0
// @this ecx
// @branches 5
// @indirect 0
uint32_t clCourseSelectAnimation__vslot2_009F97A8(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r16;
    uint32_t eax_unk = guest_undefined();
    uint32_t r17;
    uint32_t r18;
    uint32_t r19;
    uint32_t r20;
    _ct = field<uint32_t>(field<uint32_t>(self, 0xb8), 0x4);
    r16 = invoke(_ct, in_esi);
    if ((uint8_t)r16 != 0) goto L_0078AEE8;
    do {
        return eax_unk & 0xFFFFFF00;
        L_0078AEE8:;
        _ct = field<uint32_t>(field<uint32_t>(self, 0xb0), 0x4);
        r17 = invoke(_ct);
        if ((uint8_t)r17 == 0) goto L_0078AEE4;
        _ct = field<uint32_t>(field<uint32_t>(self, 0xc0), 0x4);
        r18 = invoke(_ct);
        if ((uint8_t)r18 == 0) goto L_0078AEE4;
        _ct = field<uint32_t>(field<uint32_t>(self, 0xc8), 0x4);
        r19 = invoke(_ct);
        if ((uint8_t)r19 == 0) goto L_0078AEE4;
        _ct = field<uint32_t>(field<uint32_t>(self, 0xd0), 0x4);
        r20 = invoke(_ct);
    } while ((uint8_t)r20 == 0);
    return field<uint32_t>(self, 0x84) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(self, 0x84), 0x74) & 0xFF;
    L_0078AEE4:;
}
// 0x0078AF40 - clCourseSelectAnimation__dtor_009F97A8
// @lift 0078AF40
// @this ecx
// @branches 58
// @indirect 0
// @calls 00789A50, 00789F30, 004032B0, 007891A0, 007FB6A0, 0071D420, 007865E0, 008C68A1
uint32_t clCourseSelectAnimation__dtor_009F97A8(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t _ct;
    uint32_t r502;
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t t505;
    uint32_t eax_unk = guest_undefined();
    uint32_t _jt;
    uint32_t ecx_clobber = guest_undefined();
    uint32_t v_m48 = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t r508;
    uint32_t v_m6C_unk = guest_undefined();
    uint32_t r516;
    uint32_t v_m64_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t r522;
    uint32_t edx_clobber = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t r525;
    uint32_t __zf__ = guest_undefined();
    uint32_t v_m60_unk = guest_undefined();
    uint32_t r527;
    uint32_t r531;
    uint32_t r534;
    uint32_t r536;
    uint32_t v_m68_unk = guest_undefined();
    uint32_t r540;
    uint32_t r541;
    uint32_t ebp_unk = guest_undefined();
    uint32_t _p = guest_undefined();
    uint32_t t544;
    uint32_t t546;
    uint32_t r548;
    uint32_t t550;
    uint32_t t549;
    uint32_t t552;
    uint32_t t553;
    uint32_t t554;
    uint32_t t555;
    uint32_t t556;
    uint32_t r558;
    uint32_t t561;
    uint32_t t559;
    uint32_t t562;
    uint32_t t563;
    uint32_t t564;
    uint32_t r565;
    uint32_t t568;
    uint32_t t570;
    uint32_t t569;
    uint32_t t571;
    uint32_t t573;
    uint32_t r574;
    uint32_t t576;
    uint32_t t575;
    uint32_t t578;
    uint32_t t579;
    uint32_t t580;
    uint32_t t583;
    uint32_t t582;
    uint32_t t584;
    uint32_t t585;
    uint32_t r587;
    uint32_t t589;
    uint32_t t588;
    uint32_t t591;
    uint32_t t592;
    uint32_t t593;
    uint32_t t596;
    uint32_t t595;
    uint32_t t597;
    uint32_t t598;
    uint32_t r600;
    uint32_t t602;
    uint32_t t601;
    uint32_t t604;
    uint32_t t605;
    uint32_t t606;
    uint32_t t609;
    uint32_t t608;
    uint32_t t610;
    uint32_t t611;
    uint32_t r613;
    uint32_t t615;
    uint32_t t614;
    uint32_t t617;
    uint32_t t618;
    uint32_t t619;
    uint32_t t620;
    uint32_t t624;
    uint32_t v_m8;
    uint32_t v_m6C;
    uint32_t v_m64;
    uint32_t v_m60;
    uint32_t v_m68;
    double _fp0;
    double _fp1;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    v_m8 = g_00A57ABC ^ frame;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x8);
    r502 = invoke(_ct, in_ebx);
    if ((uint8_t)r502 != 0) {
        if (field<uint8_t>(self, 0x94) != 0) {
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            sub_00789A50(self, 0);
            sub_00789F30(self, 1);
            t505 = field<uint32_t>(g_00EAEE6C, 0x14);
            field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xec2) = 1;
            field<uint8_t>(t505, 0xebd) = 1;
            if (field<uint8_t>(t505, 0x481) == 0) {
                field<uint8_t>(eax_unk, 0x481) = 0;
            } else {
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                field<uint32_t>(eax_unk, 0x47c) = _fp0;
                field<uint8_t>(eax_unk, 0x480) = 1;
            }
            field<uint8_t>(self, 0x94) = 0;
        }
        v_m6C = 0xA07C6F92;
        if (field<uint8_t>(self, 0xa9) == 0) {
            v_m6C = 0x39753E28;
        }
        if (field<uint32_t>(self, 0x8c) - 1 > 7) goto L_0078B40F;
        _jt = gmem<uint32_t>((field<uint32_t>(self, 0x8c) - 1) * 4 + 0x78B7DC);
        if (_jt != 0x78AFF8) {
            if (_jt == 0x78B0E6) goto L_0078B0E6;
            if (_jt == 0x78B2EE) goto L_0078B2EE;
            if (_jt == 0x78B327) goto L_0078B327;
            if (_jt == 0x78B34C) goto L_0078B34C;
            if (_jt == 0x78B3EC) goto L_0078B3EC;
            if (_jt == 0x78B40F) goto L_0078B40F;
    return invoke(_jt);
        }
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        sprintf_s(field<uint32_t>(self, 0xa0) + 1, frame - 0x44, 0x40, 0x9F96C0, field<uint32_t>(self, 0xa0) + 1);
        if ((uint8_t)(ecx_clobber & 0xFFFFFF00 | v_m48 & 0xFF) != 0) {
            do {
            } while ((uint8_t)(((uint8_t)ecx_unk ^ eax_unk) & 0xFF & 0xFFFFFF00 | field<uint8_t>(edi_unk, 0x1) & 0xFF) != 0);
        }
        r508 = sub_004032B0(field<uint32_t>(self, 0x84), ~eax_unk);
        if ((uint8_t)r508 != 0) goto L_0078B40D;
        sub_007891A0(self, 0x9F9790, field<uint8_t>(self, 0xa8));
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
        invoke(_ct, 0x3A771EF6, 1);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
        invoke(_ct, v_m6C_unk, 1);
        if (v_m6C_unk == 0xA07C6F92) {
            sub_007FB6A0(field<uint32_t>(g_00EAEE6C, 0x14));
            sub_00789A50(self, 0);
            sub_00789F30(self, 1);
            field<uint32_t>(self, 0x8c) = 2;
            goto L_0078B40D;
        }
        field<uint32_t>(self, 0x8c) = 3;
        goto L_0078B40D;
        L_0078B0E6:;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        r516 = sub_004032B0(field<uint32_t>(self, 0x84), 0xA07C6F92);
        if ((uint8_t)r516 != 0) goto L_0078B40D;
        if (field<uint8_t>(self, 0x96) == (uint8_t)eax_unk) goto L_0078B40D;
        if (field<uint32_t>(self, 0xac) != 1) goto L_0078B0D7;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
        invoke(_ct, 0xA07C6F92, 3);
        sub_00789A50(self, 2);
        sub_00789F30(self, 0);
        field<uint32_t>(self, 0xac) = 0;
        field<uint8_t>(self, 0x96) = 0;
        v_m64 = 1;
        v_m60 = 14;
        goto L_0078B160;
        L_0078B160:;
        sprintf_s(v_m64_unk, frame - 0x44, 0x40, 0x9F9768, v_m64_unk);
        if ((uint8_t)(ecx_clobber & 0xFFFFFF00 | v_m48 & 0xFF) != 0) {
            do {
            } while ((uint8_t)(((uint8_t)ecx_unk ^ eax_unk) & 0xFF & 0xFFFFFF00 | field<uint8_t>(esi_unk, 0x1) & 0xFF) != 0);
        }
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x18);
        r522 = invoke(_ct, ~eax_unk);
        if ((int32_t)(r522 & 0x80000001) >= 0) goto L_0078B1C7;
        L_0078B1C7:;
        if (ecx_unk == 1) {
            if ((uint8_t)(edx_clobber & 0xFFFFFF00 | v_m48 & 0xFF) != 0) {
                do {
                } while ((uint8_t)(((uint8_t)edx_unk ^ ecx_unk) & 0xFF & 0xFFFFFF00 | field<uint8_t>(esi_unk, 0x1) & 0xFF) != 0);
            }
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
            invoke(_ct, ~ecx_unk, eax_unk - 1);
        }
        sprintf_s(v_m64_unk, frame - 0x44, 0x40, 0x9F9720, v_m64_unk);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x18);
        r525 = invoke(_ct, ~eax_unk);
        if ((int32_t)(r525 & 0x80000001) >= 0) goto L_0078B24B;
        L_0078B24B:;
        if (__zf__) {
            if ((uint8_t)(edx_clobber & 0xFFFFFF00 | v_m48 & 0xFF) != 0) {
                do {
                } while ((uint8_t)(((uint8_t)edx_unk ^ ecx_unk) & 0xFF & 0xFFFFFF00 | field<uint8_t>(esi_unk, 0x1) & 0xFF) != 0);
            }
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
            invoke(_ct, ~ecx_unk, edi_unk + 1);
        }
        v_m64 = v_m64_unk + 1;
        v_m60 = v_m60_unk - 1;
        if (v_m60_unk != 1) goto L_0078B160;
        field<uint32_t>(self, 0x8c) = 0;
        r527 = sub_0071D420();
        if ((uint8_t)r527 == 0) {
            field<uint32_t>(self, 0x90) = 0;
        }
        sub_00789A50(self, 0);
        sub_00789F30(self, 1);
        sub_007FB6A0(field<uint32_t>(g_00EAEE6C, 0x14));
        field<uint32_t>(self, 0x8c) = 8;
        goto L_0078B40D;
        L_0078B2EE:;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        r531 = sub_004032B0(field<uint32_t>(self, 0x84), v_m6C_unk);
        if ((uint8_t)r531 != 0) goto L_0078B40D;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
        invoke(_ct, v_m6C_unk, 2);
        field<uint32_t>(self, 0x8c) = 4;
        goto L_0078B40D;
        L_0078B327:;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        r534 = sub_004032B0(field<uint32_t>(self, 0x84), v_m6C_unk);
        if ((uint8_t)r534 != 0) goto L_0078B40D;
        field<uint32_t>(self, 0x8c) = 5;
        goto L_0078B40D;
        L_0078B34C:;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        r536 = sub_004032B0(field<uint32_t>(self, 0x84), v_m6C_unk);
        if ((uint8_t)(r536 & 0xFFFFFF00 | (uint8_t)r536 == 0 & 0xFF) == 0) goto L_0078B40D;
        v_m68 = gmem<uint32_t>(field<uint32_t>(self, 0x9c) * 4 + 0xA78CF4);
        L_0078B377:;
        if (gmem<uint32_t>(v_m68_unk) != 0x16) {
            sprintf_s(frame - 0x44, 0x40, 0x9F9684, edi_unk);
            if ((uint8_t)(ecx_clobber & 0xFFFFFF00 | v_m48 & 0xFF) != 0) {
                do {
                } while ((uint8_t)(((uint8_t)ecx_unk ^ eax_unk) & 0xFF & 0xFFFFFF00 | field<uint8_t>(esi_unk, 0x1) & 0xFF) != 0);
            }
            r540 = sub_004032B0(field<uint32_t>(self, 0x84), ~eax_unk);
            v_m68 = v_m68_unk + 4;
            if ((uint8_t)(r540 & 0xFFFFFF00 | (uint8_t)r540 == 0 & 0xFF) != 0) goto L_0078B377;
            goto L_0078B40D;
        }
        if ((uint8_t)eax_unk == 0) goto L_0078B40D;
        field<uint32_t>(self, 0x8c) = 7;
        goto L_0078B40D;
        L_0078B3EC:;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        r541 = sub_004032B0(field<uint32_t>(self, 0x84), 0xA07C6F92);
        if ((uint8_t)r541 == 0) {
            field<uint32_t>(self, 0x8c) = 0;
        }
        L_0078B40F:;
        field<uint32_t>(ebp_unk, 0xffffff98) = 0;
        field<uint32_t>(ebp_unk, 0xffffffa0) = 0;
        field<uint32_t>(ebp_unk, 0xffffff9c) = 0;
        field<uint32_t>(ebp_unk, 0xffffffa4) = 0xEB8FF4;
        do {
            if (g_00A7AF18 != eax_unk) {
                if (eax_unk >= 0) {
                    if (eax_unk <= 3) goto L_0078B43A;
                }
                L_0078B43A:;
                if (gmem<uint32_t>(_p + g_00EC3730 * 1 + 0x838) == 0) goto L_0078B542;
                field<uint32_t>(ebp_unk, 0xffffff94) = g_00EC3730 + (eax_unk + eax_unk * 4) * 4 + 0x6B0;
                if (g_00EC3730 + (eax_unk + eax_unk * 4) * 4 + 0x6B0 != 0) {
                    field<uint32_t>(ebp_unk, 0xffffff90) = 14;
                    do {
                        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                        t544 = field<uint32_t>(field<uint32_t>(self, 0x84), 0x8);
                        field<uint32_t>(ebp_unk, 0xffffffac) = _fp1;
                        t546 = field<uint32_t>(t544, 0x70);
                        field<uint32_t>(ebp_unk, 0xffffffb0) = _fp1;
                        field<uint32_t>(ebp_unk, 0xffffffb4) = _fp0;
                        field<uint32_t>(ebp_unk, 0xffffffb8) = _fp0;
                        if (t546 != 0) {
                            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                            _ct = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
                            r548 = invoke(_ct, ecx_unk);
                            t549 = field<uint32_t>(esi_unk, 0x1c) + (r548 + r548 * 4) * 4;
                            t550 = field<uint32_t>(ebp_unk, 0xffffffac);
                            gmem<uint32_t>(field<uint32_t>(esi_unk, 0x1c) + (r548 + r548 * 4) * 4) = field<uint32_t>(ebp_unk, 0xffffff94);
                            t552 = field<uint32_t>(ebp_unk, 0xffffffb0);
                            field<uint32_t>(t549, 0x4) = t550;
                            t553 = field<uint32_t>(ebp_unk, 0xffffffb4);
                            field<uint32_t>(t549, 0x8) = t552;
                            t554 = field<uint32_t>(ebp_unk, 0xffffffb8);
                            field<uint32_t>(t549, 0xc) = t553;
                            field<uint32_t>(t549, 0x10) = t554;
                        }
                        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                        t555 = field<uint32_t>(field<uint32_t>(self, 0x84), 0x8);
                        field<uint32_t>(ebp_unk, 0xffffffac) = _fp1;
                        t556 = field<uint32_t>(t555, 0x70);
                        field<uint32_t>(ebp_unk, 0xffffffb0) = _fp1;
                        field<uint32_t>(ebp_unk, 0xffffffb4) = _fp0;
                        field<uint32_t>(ebp_unk, 0xffffffb8) = _fp0;
                        if (t556 != 0) {
                            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                            _ct = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
                            r558 = invoke(_ct, ecx_unk);
                            t559 = field<uint32_t>(esi_unk, 0x1c) + (r558 + r558 * 4) * 4;
                            t561 = field<uint32_t>(ebp_unk, 0xffffffac);
                            gmem<uint32_t>(field<uint32_t>(esi_unk, 0x1c) + (r558 + r558 * 4) * 4) = field<uint32_t>(ebp_unk, 0xffffff94);
                            t562 = field<uint32_t>(ebp_unk, 0xffffffb0);
                            field<uint32_t>(t559, 0x4) = t561;
                            t563 = field<uint32_t>(ebp_unk, 0xffffffb4);
                            field<uint32_t>(t559, 0x8) = t562;
                            t564 = field<uint32_t>(ebp_unk, 0xffffffb8);
                            field<uint32_t>(t559, 0xc) = t563;
                            field<uint32_t>(t559, 0x10) = t564;
                        }
                        --field<uint32_t>(ebp_unk, 0xffffff90);
                    } while (field<uint32_t>(ebp_unk, 0xffffff90) - 1 != 0);
                    goto L_0078B732;
                }
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                r565 = sub_007865E0(g_00EC3730, field<uint8_t>(field<uint32_t>(ebp_unk, 0xffffffa4), 0x13));
                field<uint32_t>(ebp_unk, 0xffffff90) = r565 + r565 * 4 + (r565 + r565 * 4) + (r565 + r565 * 4 + (r565 + r565 * 4));
                field<uint32_t>(ebp_unk, 0xffffff94) = 14;
                goto L_0078B574;
                do {
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                    L_0078B574:;
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                    t568 = field<uint32_t>(self, 0x84);
                    field<uint32_t>(ebp_unk, 0xffffffac) = _fp0;
                    t569 = field<uint32_t>(t568, 0x8);
                    field<uint32_t>(ebp_unk, 0xffffffb0) = _fp0;
                    t570 = field<uint32_t>(field<uint32_t>(self, 0xc8), 0x40);
                    field<uint32_t>(ebp_unk, 0xffffffb4) = _fp1;
                    t571 = t570 + field<uint32_t>(ebp_unk, 0xffffff90);
                    field<uint32_t>(ebp_unk, 0xffffffb8) = _fp1;
                    t573 = field<uint32_t>(t569, 0x70);
                    field<uint32_t>(ebp_unk, 0xffffffa8) = t571;
                    if (t573 != 0) {
                        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                        _ct = gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 0x24);
                        r574 = invoke(_ct, edx_unk);
                        t575 = field<uint32_t>(edi_unk, 0x1c) + (r574 + r574 * 4) * 4;
                        t576 = field<uint32_t>(ebp_unk, 0xffffffac);
                        gmem<uint32_t>(field<uint32_t>(edi_unk, 0x1c) + (r574 + r574 * 4) * 4) = field<uint32_t>(ebp_unk, 0xffffffa8);
                        t578 = field<uint32_t>(ebp_unk, 0xffffffb0);
                        field<uint32_t>(t575, 0x4) = t576;
                        t579 = field<uint32_t>(ebp_unk, 0xffffffb4);
                        field<uint32_t>(t575, 0x8) = t578;
                        t580 = field<uint32_t>(ebp_unk, 0xffffffb8);
                        field<uint32_t>(t575, 0xc) = t579;
                        field<uint32_t>(t575, 0x10) = t580;
                    }
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                    t582 = field<uint32_t>(field<uint32_t>(self, 0x84), 0x8);
                    field<uint32_t>(ebp_unk, 0xffffffac) = _fp1;
                    t583 = field<uint32_t>(self, 0xc8);
                    field<uint32_t>(ebp_unk, 0xffffffb0) = _fp1;
                    t584 = field<uint32_t>(t583, 0x40) + field<uint32_t>(ebp_unk, 0xffffff90);
                    field<uint32_t>(ebp_unk, 0xffffffb4) = _fp0;
                    t585 = field<uint32_t>(t582, 0x70);
                    field<uint32_t>(ebp_unk, 0xffffffb8) = _fp0;
                    field<uint32_t>(ebp_unk, 0xffffffa8) = t584;
                    if (t585 != 0) {
                        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                        _ct = gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 0x24);
                        r587 = invoke(_ct, edx_unk);
                        t588 = field<uint32_t>(edi_unk, 0x1c) + (r587 + r587 * 4) * 4;
                        t589 = field<uint32_t>(ebp_unk, 0xffffffac);
                        gmem<uint32_t>(field<uint32_t>(edi_unk, 0x1c) + (r587 + r587 * 4) * 4) = field<uint32_t>(ebp_unk, 0xffffffa8);
                        t591 = field<uint32_t>(ebp_unk, 0xffffffb0);
                        field<uint32_t>(t588, 0x4) = t589;
                        t592 = field<uint32_t>(ebp_unk, 0xffffffb4);
                        field<uint32_t>(t588, 0x8) = t591;
                        t593 = field<uint32_t>(ebp_unk, 0xffffffb8);
                        field<uint32_t>(t588, 0xc) = t592;
                        field<uint32_t>(t588, 0x10) = t593;
                    }
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                    t595 = field<uint32_t>(field<uint32_t>(self, 0x84), 0x8);
                    field<uint32_t>(ebp_unk, 0xffffffac) = _fp1;
                    t596 = field<uint32_t>(self, 0xd0);
                    field<uint32_t>(ebp_unk, 0xffffffb0) = _fp1;
                    t597 = field<uint32_t>(t596, 0x40) + field<uint32_t>(ebp_unk, 0xffffff9c);
                    field<uint32_t>(ebp_unk, 0xffffffb4) = _fp0;
                    t598 = field<uint32_t>(t595, 0x70);
                    field<uint32_t>(ebp_unk, 0xffffffb8) = _fp0;
                    field<uint32_t>(ebp_unk, 0xffffffa8) = t597;
                    if (t598 != 0) {
                        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                        _ct = gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 0x24);
                        r600 = invoke(_ct, edx_unk);
                        t601 = field<uint32_t>(edi_unk, 0x1c) + (r600 + r600 * 4) * 4;
                        t602 = field<uint32_t>(ebp_unk, 0xffffffac);
                        gmem<uint32_t>(field<uint32_t>(edi_unk, 0x1c) + (r600 + r600 * 4) * 4) = field<uint32_t>(ebp_unk, 0xffffffa8);
                        t604 = field<uint32_t>(ebp_unk, 0xffffffb0);
                        field<uint32_t>(t601, 0x4) = t602;
                        t605 = field<uint32_t>(ebp_unk, 0xffffffb4);
                        field<uint32_t>(t601, 0x8) = t604;
                        t606 = field<uint32_t>(ebp_unk, 0xffffffb8);
                        field<uint32_t>(t601, 0xc) = t605;
                        field<uint32_t>(t601, 0x10) = t606;
                    }
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                    t608 = field<uint32_t>(field<uint32_t>(self, 0x84), 0x8);
                    field<uint32_t>(ebp_unk, 0xffffffac) = _fp1;
                    t609 = field<uint32_t>(self, 0xd0);
                    field<uint32_t>(ebp_unk, 0xffffffb0) = _fp1;
                    t610 = field<uint32_t>(t609, 0x40) + field<uint32_t>(ebp_unk, 0xffffff9c);
                    field<uint32_t>(ebp_unk, 0xffffffb4) = _fp0;
                    t611 = field<uint32_t>(t608, 0x70);
                    field<uint32_t>(ebp_unk, 0xffffffb8) = _fp0;
                    field<uint32_t>(ebp_unk, 0xffffffa8) = t610;
                    if (t611 != 0) {
                        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                        _ct = gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 0x24);
                        r613 = invoke(_ct, edx_unk);
                        t614 = field<uint32_t>(edi_unk, 0x1c) + (r613 + r613 * 4) * 4;
                        t615 = field<uint32_t>(ebp_unk, 0xffffffac);
                        gmem<uint32_t>(field<uint32_t>(edi_unk, 0x1c) + (r613 + r613 * 4) * 4) = field<uint32_t>(ebp_unk, 0xffffffa8);
                        t617 = field<uint32_t>(ebp_unk, 0xffffffb0);
                        field<uint32_t>(t614, 0x4) = t615;
                        t618 = field<uint32_t>(ebp_unk, 0xffffffb4);
                        field<uint32_t>(t614, 0x8) = t617;
                        t619 = field<uint32_t>(ebp_unk, 0xffffffb8);
                        field<uint32_t>(t614, 0xc) = t618;
                        field<uint32_t>(t614, 0x10) = t619;
                    }
                    --field<uint32_t>(ebp_unk, 0xffffff94);
                } while (field<uint32_t>(ebp_unk, 0xffffff94) != 1);
                L_0078B732:;
                field<uint32_t>(ebp_unk, 0xffffffa0) += 4;
            }
            t620 = field<uint32_t>(ebp_unk, 0xffffffa4);
            field<uint32_t>(ebp_unk, 0xffffff9c) += 0x14;
            field<uint32_t>(ebp_unk, 0xffffff98) = eax_unk + 1;
            field<uint32_t>(ebp_unk, 0xffffffa4) = t620 + 0x2C;
        } while ((int32_t)(t620 + 0x2C) < 0xEB90A4);
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        if (field<uint32_t>(self, 0x8c) == 0) goto L_0078B7C8;
        if (field<uint32_t>(self, 0x8c) != 1) {
            field<uint32_t>(ebp_unk, 0xffffffa4) = 0;
            L_0078B770:;
            goto L_0078B780;
            L_0078B780:;
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
            invoke(_ct, field<uint32_t>(esi_unk, 0xa9c320), 0);
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
            invoke(_ct, field<uint32_t>(esi_unk, 0xa9c278), 0);
            if (edi_unk != 1) goto L_0078B780;
            t624 = field<uint32_t>(ebp_unk, 0xffffffa4) + 4;
            field<uint32_t>(ebp_unk, 0xffffffa4) += 4;
            if ((int32_t)t624 < 12) goto L_0078B770;
        }
    }
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
    L_0078B0D7:;
    L_0078B40D:;
    L_0078B542:;
    L_0078B7C8:;
}
    }
}
