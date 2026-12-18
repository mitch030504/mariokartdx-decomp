// ---------------------------------------------------------------------------
// clRoundSelectAnimation.cpp - reconstructed runtime sources, group "clRoundSelectAnimation" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clRoundSelectAnimation.h"
namespace mkdx {
    namespace ui {
// 0x007AE6E0 - clRoundSelectAnimation__dtor_delete_009FAE94
// @lift 007AE6E0
// @this ecx
// @branches 1
// @indirect 0
// @calls 007AE710
uint32_t clRoundSelectAnimation__dtor_delete_009FAE94(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007AE710(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007AE710 - clRoundSelectAnimation__vtable_init_007AE710
// @lift 007AE710
// @this ecx
// @branches 6
// @indirect 0
// @calls 00885CC0, 00886790, 00402DE0, 00884F90, 00606C50, 0060D900, 00402CD0
uint32_t sub_007AE710(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t42;
    uint32_t edi_unk = guest_undefined();
    uint32_t _ct;
    uint32_t esi_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t v_m10 = guest_undefined();
    uint32_t r53;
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
    a0 = 0x9FAE94;
    v_m8 = 2;
    if (field<uint32_t>(a0, 0x84) != 0) {
        sub_00885CC0(1);
        t42 = field<uint32_t>(field<uint32_t>(a0, 0x84), 0x38);
        v_m14 = field<uint32_t>(field<uint32_t>(a0, 0x84), 0x38);
        if (t42 != 0) {
            do {
                _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x58), 0x10);
                invoke(_ct, gmem<uint32_t>(field<uint32_t>(edi_unk, 0x44) + esi_unk * 4), gmem<uint32_t>(field<uint32_t>(edi_unk, 0x40) + esi_unk * 4));
            } while (esi_unk + 1 < field<uint32_t>(field<uint32_t>(a0, 0x84), 0x38));
        }
        sub_00886790();
        field<uint8_t>(field<uint32_t>(a0, 0x84), 0x75) = 1;
        if (field<uint32_t>(field<uint32_t>(a0, 0x84), 0x8) == 0) goto L_007AE7DD;
        if (field<uint8_t>(esi_unk, 0x74) == 0) {
            sub_00402DE0(esi_unk);
        }
        if (field<uint32_t>(esi_unk, 0x8) != 0) {
            gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
            sub_00884F90(eax_unk, ecx_clobber);
            _ct = field<uint32_t>(field<uint32_t>(esi_unk, 0x58), 0x8);
            invoke(_ct);
        }
    }
    v_m8 = 1;
    sub_00606C50(a0 + 0x168);
    v_m8 = 0;
    sub_00606C50(a0 + 0x160);
    a0 = 0x9DAB14;
    v_m8 = 3;
    sub_0060D900(a0 + 0x84);
    v_m8 = 0xFFFFFFFF;
    r53 = sub_00402CD0(a0 + 12);
    g_exceptionList = v_m10;
    return r53;
    L_007AE7DD:;
}
// 0x007AFDC0 - clRoundSelectAnimation__helper_007AFDC0
// @lift 007AFDC0
// @branches 9
// @indirect 0
uint32_t sub_007AFDC0(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _jt;
    uint32_t eax_unk = guest_undefined();
    uint32_t _ct;
    uint32_t edi_unk = guest_undefined();
    (void)in_esi;
    if (field<uint32_t>(in_eax, 0x100) == 1) goto L_007AFE91;
    if (field<uint32_t>(in_eax, 0xfc) > 3) goto L_007AFE91;
    _jt = gmem<uint32_t>(field<uint32_t>(in_eax, 0xfc) * 4 + 0x7AFE94);
    if (_jt != 0x7AFDE8) {
        if (_jt == 0x7AFE0B) goto L_007AFE0B;
        if (_jt == 0x7AFE42) goto L_007AFE42;
        if (_jt == 0x7AFE79) goto L_007AFE79;
    return invoke(_jt);
    }
    if ((int32_t)eax_unk < 2) goto L_007AFE91;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    return invoke(_ct, 0xA5839133, in_edi);
    L_007AFE0B:;
    if (eax_unk >= 3) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0x8C4B25C1, in_edi);
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    return invoke(_ct, 0x23F5F6EA, edi_unk);
    L_007AFE42:;
    if (eax_unk >= 4) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0x2223B450, in_edi);
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    return invoke(_ct, 0x9A0E2D02, edi_unk);
    L_007AFE79:;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    invoke(_ct, 0x10F2218, in_edi);
    L_007AFE91:;
    return 0;
}
// 0x007AFF70 - clRoundSelectAnimation__helper_007AFF70
// @lift 007AFF70
// @branches 5
// @indirect 0
uint32_t sub_007AFF70(uint32_t in_eax)
{
    uint32_t _ct;
    uint32_t edx_unk = guest_undefined();
    uint32_t r3;
    if (field<uint8_t>(in_eax, 0x127) == 0) goto L_007AFFC6;
    if (field<uint32_t>(in_eax, 0xfc) != 0) goto L_007AFFA2;
    L_007AFF88:;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x20);
    r3 = invoke(_ct, edx_unk);
    return r3 & 0xFFFFFF00 | (uint8_t)r3 == 2 & 0xFF;
    L_007AFFA2:;
    if (field<uint32_t>(in_eax, 0xfc) == 1) {
        goto L_007AFF88;
    }
    if (field<uint32_t>(in_eax, 0xfc) == 2) {
        goto L_007AFF88;
    }
    if (field<uint32_t>(in_eax, 0xfc) == 3) {
        goto L_007AFF88;
    }
    return in_eax & 0xFFFFFF00;
    L_007AFFC6:;
}
// 0x007B0220 - clRoundSelectAnimation__dtor_009FAE94
// @lift 007B0220
// @this ecx
// @branches 6
// @indirect 0
// @calls 007AFAF0, 007AFDC0, 007AFF70, 007AEE00
uint32_t clRoundSelectAnimation__dtor_009FAE94(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t t30;
    uint32_t r31;
    uint32_t _ct;
    uint32_t t34;
    uint32_t edi_unk = guest_undefined();
    (void)in_esi;
    (void)in_edi;
    if (field<uint8_t>(self, 0x124) != 0) {
        sub_007AFAF0(self);
        sub_007AFDC0(guest_undefined(), guest_undefined(), guest_undefined());
        t30 = field<uint32_t>(g_00EAEE6C, 0x14);
        field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xec2) = 1;
        field<uint16_t>(t30, 0x480) = 1;
        field<uint8_t>(self, 0x124) = 0;
    }
    r31 = sub_007AFF70(guest_undefined());
    if ((uint8_t)r31 != 0) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
        invoke(_ct, 0x34D4BDEF, 0);
    }
    if (g_00EAF498 == 0) goto L_007B0322;
    if ((field<uint32_t>(g_00EAF498, 0x4c) & 0x80000) != 0) {
        field<uint32_t>(self, 0x128) = 0x1010101;
        field<uint32_t>(self, 0x12c) = 0x1010101;
        field<uint32_t>(self, 0x130) = 0x1010101;
        field<uint32_t>(self, 0x134) = 0x1010101;
        field<uint32_t>(self, 0x138) = 0x1010101;
        field<uint32_t>(self, 0x13c) = 0x1010101;
        field<uint32_t>(self, 0x140) = 0x1010101;
        t34 = field<uint32_t>(self, 0x104);
        field<uint32_t>(self, 0x100) = 4;
        sub_007AEE00(t34, self);
    }
    if ((field<uint32_t>(g_00EAF498, 0x4c) & 0x200) != 0) {
        goto L_007B0300;
        L_007B0300:;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
        invoke(_ct, field<uint32_t>(edi_unk, 0xa9c804), 1);
        if (edi_unk + 4 < 0x10) goto L_007B0300;
    }
    return 0;
    L_007B0322:;
}
    }
}
