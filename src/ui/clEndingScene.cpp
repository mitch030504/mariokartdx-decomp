// ---------------------------------------------------------------------------
// clEndingScene.cpp - reconstructed runtime sources, group "clEndingScene" (8 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clEndingScene.h"
namespace mkdx {
    namespace ui {
// 0x007E18F0 - clEndingScene__vslot6_00A0692C
// @lift 007E18F0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clEndingScene__vslot6_00A0692C(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0xb4) == 0) {
        sub_00833670(self, 0xA068E0, in_esi);
    }
    if (field<uint32_t>(self, 0xb8) < 0x10) goto L_007E1923;
    L_007E1923:;
    return 0;
}
// 0x007E1930 - clEndingScene__vtable_init_007E1930
// @lift 007E1930
// @this ecx
// @branches 3
// @indirect 0
// @calls 007E89D0, 00830CA0, 007C4320, 007C4250, 007C3460
uint32_t sub_007E1930(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r26;
    uint32_t eax_unk = guest_undefined();
    uint32_t r22 = guest_undefined();
    uint32_t phi1;
    uint32_t r28;
    uint32_t phi2;
    uint32_t r23 = guest_undefined();
    uint32_t phi3;
    uint32_t r30;
    uint32_t ebp_unk = guest_undefined();
    uint32_t r24 = guest_undefined();
    uint32_t phi4;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m14;
    double _fp0 = guest_undefined();
    (void)d0;
    g_exceptionList = frame - 12;
    sub_007E89D0(self, a0, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx, self, g_exceptionList, 0x917C67, 0xFFFFFFFF, a5);
    v_m8 = 0;
    a0 = 0xA0692C;
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    field<uint32_t>(a0, 0xdc) = _fp0;
    field<uint32_t>(a0, 0xc0) = 0;
    field<uint32_t>(a0, 0xc4) = 0;
    field<uint32_t>(a0, 0xc8) = 0;
    field<uint32_t>(a0, 0xd8) = 0;
    field<uint8_t>(a0, 0xe0) = 0;
    r26 = sub_00830CA0(0xBC);
    v_m14 = r26;
    v_m8 = 2;
    if (r26 == 0) {
        sub_007C4320(eax_unk);
        phi1 = r22;
        phi2 = frame - 4;
    } else {
        phi1 = 0;
        phi2 = frame;
    }
    field<uint32_t>(a0, 0xc0) = phi1;
    r28 = sub_00830CA0(8);
    field<uint32_t>(phi2, 0xfffffff0) = r28;
    field<uint8_t>(phi2, 0xfffffffc) = 3;
    if (r28 == 0) {
        sub_007C4250();
        phi3 = r23;
    } else {
        phi3 = 0;
    }
    field<uint32_t>(a0, 0xc4) = phi3;
    r30 = sub_00830CA0(0x90);
    field<uint32_t>(ebp_unk, 0xfffffff0) = r30;
    field<uint8_t>(ebp_unk, 0xfffffffc) = 4;
    if (r30 == 0) {
        sub_007C3460(eax_unk);
        phi4 = r24;
    } else {
        phi4 = 0;
    }
    field<uint32_t>(a0, 0xc8) = phi4;
    field<uint32_t>(a0, 0xcc) = _fp0;
    field<uint32_t>(a0, 0xd4) = 0;
    field<uint32_t>(a0, 0xd0) = _fp0;
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return a0;
}
// 0x007E1A50 - clEndingScene__dtor_00A0692C
// @lift 007E1A50
// @this ecx
// @branches 1
// @indirect 0
// @calls 007E1A80
uint32_t clEndingScene__dtor_00A0692C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007E1A80(self, guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007E1A80 - clEndingScene__vtable_init_007E1A80
// @lift 007E1A80
// @this ecx
// @branches 4
// @indirect 0
// @calls 007E8F40
uint32_t sub_007E1A80(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a5, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t _ct;
    uint32_t t16;
    uint32_t ebp_unk = guest_undefined();
    uint32_t r18;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)a1;
    (void)a5;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0xA0692C;
    v_m8 = 1;
    if (field<uint32_t>(a0, 0xc0) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(a0, 0xc0), 0x4);
        invoke(_ct, 1);
        field<uint32_t>(a0, 0xc0) = 0;
    }
    if (field<uint32_t>(a0, 0xc4) != 0) {
        _ct = field<uint32_t>(a0, 0xc4);
        invoke(_ct, 1);
        field<uint32_t>(a0, 0xc4) = 0;
    }
    if (field<uint32_t>(a0, 0xc8) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(a0, 0xc8), 0x4);
        invoke(_ct, 1);
        field<uint32_t>(a0, 0xc8) = 0;
    }
    if (field<uint32_t>(a0, 0xb8) >= 0x10) {
        t16 = field<uint32_t>(a0, 0xa4);
        --g_00EAF02C;
        free(t16);
    }
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    r18 = sub_007E8F40(a0);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r18;
}
// 0x007E1B50 - clEndingScene__vslot7_00A0692C
// @lift 007E1B50
// @branches 2
// @indirect 0
// @calls 00606B20
uint32_t clEndingScene__vslot7_00A0692C()
{
    double _fp0 = guest_undefined();
    double _fp1 = guest_undefined();
    uint32_t v_m4;
    uint32_t v_m8;
    if (g_00EAF4BC == 0) goto L_007E1B73;
    if (field<uint8_t>(g_00EAF4BC, 0x18) != 0) {
        v_m4 = _fp0;
        v_m8 = _fp1;
        sub_00606B20(g_00EAF4BC);
    }
    return 0;
    L_007E1B73:;
}
// 0x007E1B80 - clEndingScene__vslot11_00A0692C
// @lift 007E1B80
// @this ecx
// @branches 4
// @indirect 0
uint32_t clEndingScene__vslot11_00A0692C(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r7;
    uint32_t eax_unk = guest_undefined();
    uint32_t r8;
    _ct = field<uint32_t>(field<uint32_t>(self, 0xc0), 0x8);
    r7 = invoke(_ct, in_esi);
    if ((uint8_t)r7 != 0) goto L_007E1B98;
    do {
        return eax_unk & 0xFFFFFF00;
        L_007E1B98:;
        _ct = field<uint32_t>(field<uint32_t>(self, 0xc8), 0x8);
        r8 = invoke(_ct);
        if ((uint8_t)r8 == 0) goto L_007E1B94;
        if (field<uint32_t>(field<uint32_t>(self, 0xc4), 0x4) == 0) goto L_007E1B94;
    } while ((uint8_t)(field<uint32_t>(field<uint32_t>(self, 0xc4), 0x4) & 0xFFFFFF00 | (int32_t)field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0xc4), 0x4), 0x80) >= 2 & 0xFF) == 0);
    return (field<uint32_t>(field<uint32_t>(self, 0xc4), 0x4) & 0xFFFFFF00 | (int32_t)field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0xc4), 0x4), 0x80) >= 2 & 0xFF) & 0xFFFFFF00 | 1;
    L_007E1B94:;
}
// 0x007E1BE0 - clEndingScene__vslot18_00A0692C
// @lift 007E1BE0
// @this ecx
// @branches 3
// @indirect 0
// @calls 007C3EA0
uint32_t clEndingScene__vslot18_00A0692C(uint32_t self, uint32_t d0, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t _ct;
    uint32_t esp_after_call13 = guest_undefined();
    uint32_t t55;
    uint32_t esp_after_call14 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t esp_after_call15 = guest_undefined();
    uint32_t t62;
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    double _fp0;
    double _fp1;
    (void)in_esi;
    (void)a4;
    (void)a0;
    if (field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) != (d0 | 0xFFFFFFFF)) goto L_007E1C02;
    if (field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) == 6) {
        field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) = d0 | 0xFFFFFFFF;
        goto L_007E1C02;
    }
    ++field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10);
    L_007E1C02:;
    _ct = gmem<uint32_t>(field<uint32_t>(self, 0xd8) * 4 + 0xA74A28);
    invoke(_ct, in_edi);
    t55 = field<uint32_t>(self, 0xc0);
    gmem<uint32_t>(esp_after_call13 + -4) = _fp0;
    invoke(_ct, field<uint32_t>(self, 0xc0));
    gmem<uint32_t>(esp_after_call14 + -4) = _fp0;
    sub_007C3EA0(ecx_clobber);
    t62 = field<uint32_t>(self, 0xc8);
    gmem<uint32_t>(esp_after_call15 + -4) = _fp0;
    invoke(_ct, field<uint32_t>(self, 0xc8));
    if (field<uint8_t>(self, 0xe0) == 0) {
        _fp0 = field<uint32_t>(self, 0xdc);
        field<uint32_t>(self, 0xdc) = _fp0;
    }
    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp0 = field<uint32_t>(self, 0xcc);
    field<uint32_t>(self, 0xcc) = _fp0;
    _fp1 = _fp1 + field<uint32_t>(self, 0xd0);
    field<uint32_t>(self, 0xd0) = _fp1;
    return 0;
}
// 0x007E1CA0 - clEndingScene__vslot19_00A0692C
// @lift 007E1CA0
// @branches 2
// @indirect 0
uint32_t clEndingScene__vslot19_00A0692C()
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t _ct;
    uint32_t edi_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    _ct = field<uint32_t>(field<uint32_t>(ecx_unk, 0xc8), 0x10);
    invoke(_ct, edi_unk, esi_unk, ebx_unk);
    if (0) {
        do {
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(ecx_unk, 0xc4), 0x4), 0x8), 0x8), 0x8);
            invoke(_ct);
        } while (0);
    }
    return invoke(field<uint32_t>(field<uint32_t>(ecx_unk, 0xc0), 0x10));
}
    }
}
