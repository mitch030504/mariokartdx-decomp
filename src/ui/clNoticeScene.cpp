// ---------------------------------------------------------------------------
// clNoticeScene.cpp - reconstructed runtime sources, group "clNoticeScene" (9 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clNoticeScene.h"
namespace mkdx {
    namespace ui {
// 0x007AB960 - clNoticeScene__helper_007AB960
// @lift 007AB960
// @branches 2
// @indirect 0
uint32_t sub_007AB960(uint32_t in_eax)
{
    uint32_t t4;
    uint32_t ecx_unk = guest_undefined();
    t4 = field<uint32_t>(in_eax, 0x94);
    field<uint8_t>(in_eax, 0xa4) = 0;
    if (t4 != 0) {
        if (ecx_unk - 1 > 2) goto L_007AB98D;
        field<uint32_t>(in_eax, 0x94) = 4;
        return in_eax;
    }
    field<uint32_t>(in_eax, 0x94) = 6;
    L_007AB98D:;
    return in_eax;
}
// 0x007F1AE0 - clNoticeScene__vslot6_00A094F4
// @lift 007F1AE0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clNoticeScene__vslot6_00A094F4(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0xb4) == 0) {
        sub_00833670(self, 0xA09498, in_esi);
    }
    if (field<uint32_t>(self, 0xb8) < 0x10) goto L_007F1B13;
    L_007F1B13:;
    return 0;
}
// 0x007F1B20 - clNoticeScene__vtable_init_007F1B20
// @lift 007F1B20
// @branches 0
// @indirect 0
// @calls 007E89D0, 007AB6C0, 004B8DE0
uint32_t sub_007F1B20(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    double _fp0 = guest_undefined();
    (void)d0;
    g_exceptionList = frame - 12;
    sub_007E89D0(a0, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx, g_exceptionList, 0x918645, 0xFFFFFFFF, a4);
    v_m8 = 0;
    a0 = 0xA094F4;
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    v_m8 = 1;
    sub_007AB6C0();
    v_m8 = 2;
    field<uint32_t>(a0, 0x168) = 0;
    sub_004B8DE0(0x100);
    field<uint32_t>(a0, 0x214) = _fp0;
    field<uint32_t>(a0, 0x210) = 0;
    field<uint32_t>(a0, 0x218) = 0;
    field<uint8_t>(a0, 0x21c) = 0;
    field<uint32_t>(a0, 0x21e) = 0;
    field<uint32_t>(a0, 0x222) = 0;
    field<uint32_t>(a0, 0x226) = 0;
    field<uint32_t>(a0, 0x22a) = 0;
    field<uint32_t>(a0, 0x22e) = 0;
    field<uint32_t>(a0, 0x232) = 0;
    field<uint32_t>(a0, 0x236) = 0;
    field<uint32_t>(a0, 0x23a) = 0;
    g_exceptionList = v_m10;
    return a0;
}
// 0x007F1C00 - clNoticeScene__dtor_00A094F4
// @lift 007F1C00
// @this ecx
// @branches 1
// @indirect 0
// @calls 007F1C30
uint32_t clNoticeScene__dtor_00A094F4(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007F1C30(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007F1C30 - clNoticeScene__vtable_init_007F1C30
// @lift 007F1C30
// @this ecx
// @branches 3
// @indirect 0
// @calls 004B9DF0, 004B8ED0, 00606C50, 0060D900, 00402CD0, 007E8F40
uint32_t sub_007F1C30(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7)
{
    // SEH prologue (0x007F1C30-4C): fs:[0] links a record at [ebp-0xC] whose
    // handler is 0x91608A and whose cookie is g_00A57ABC ^ ebp.
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t38;
    uint32_t t39;
    uint32_t edi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t46;
    uint32_t r48;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    (void)a1;
    (void)a7;
    g_exceptionList = frame - 12;
    a0 = 0xA094F4;
    v_m8 = 2;
    if (field<uint32_t>(a0, 0x168) != 0) {
        if (field<uint32_t>(a0, 0x168) != 0) {
            sub_004B9DF0(self);
            t38 = field<uint32_t>(a0, 0x168);
            t39 = field<uint32_t>(a0, 0x168);
            --g_00EAF02C;
            free(t38);
            t39 = 0;
        }
        --g_00EAF02C;
        free(edi_unk);
        field<uint32_t>(a0, 0x168) = 0;
    }
    sub_004B8ED0(a0 + 0x16C);
    field<uint32_t>(ebp_unk, 0xfffffff0) = a0 + 0xC0;
    field<uint32_t>(a0, 0xc0) = 0x9FAC30;
    field<uint8_t>(ebp_unk, 0xfffffffc) = 3;
    sub_00606C50(a0 + 0xC0 + 0x8C);
    field<uint32_t>(a0, 0xc0) = 0x9DAB14;
    field<uint8_t>(ebp_unk, 0xfffffffc) = 4;
    sub_0060D900(a0 + 0xC0 + 0x84);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
    sub_00402CD0(a0 + 0xC0 + 12);
    if (field<uint32_t>(a0, 0xb8) >= 0x10) {
        t46 = field<uint32_t>(a0, 0xa4);
        --g_00EAF02C;
        free(t46, t46);
    }
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    r48 = sub_007E8F40(a0);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r48;
}
// 0x007F1D50 - clNoticeScene__vslot7_00A094F4
// @lift 007F1D50
// @this ecx
// @branches 2
// @indirect 0
// @calls 007AB830, 00830CA0, 004B9C80, 004B9EB0, 004B8AB0
uint32_t clNoticeScene__vslot7_00A094F4(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r21;
    uint32_t r22;
    uint32_t r23;
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t phi1;
    uint32_t eax_unk = guest_undefined();
    uint32_t r25;
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    uint32_t v_m18;
    (void)a3;
    // SEH prologue: handler 0x918B36; 0x9B3D54 is a static object passed
    // in edx to sub_004B8AB0 at 0x007F1DEF.
    g_exceptionList = frame - 12;
    sub_007AB830(self, self + 0xC0, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx);
    r21 = sub_00830CA0(4);
    v_m14 = r21;
    v_m8 = 0;
    if (r21 != 0) {
        r22 = sub_00830CA0(0x58);
        v_m18 = r22;
        v_m8 = 1;
        if (r22 != 0) {
            r23 = sub_004B9C80();
            esi_unk = r23;
            phi1 = frame - 4;
            goto L_007F1DCC;
        }
        esi_unk = 0;
        phi1 = frame;
        goto L_007F1DCC;
    }
    phi1 = frame;
    L_007F1DCC:;
    field<uint32_t>(phi1, 0xfffffffc) = ecx_clobber | 0xFFFFFFFF;
    field<uint32_t>(self, 0x168) = eax_unk;
    sub_004B9EB0(ecx_clobber | 0xFFFFFFFF, gmem<uint32_t>(eax_unk), g_00A74208);
    r25 = sub_004B8AB0(field<uint32_t>(self, 0x20c));
    g_exceptionList = field<uint32_t>(phi1, 0xfffffff4);
    return r25;
}
// 0x007F1E10 - clNoticeScene__vslot11_00A094F4
// @lift 007F1E10
// @this ecx
// @branches 5
// @indirect 1
// @calls 007FB6C0
uint32_t clNoticeScene__vslot11_00A094F4(uint32_t self)
{
    // the receiver arrives in ecx and is kept in esi (0x007F1E11)
    uint32_t member38 = field<uint32_t>(self, 0x38);        // 0x007F1E14
    // 0x007FB6C0 gets member38 in edi; its exact signature is not
    // established, so the value is the only argument.
    if ((sub_007FB6C0(member38) & 0xFF) != 0) {              // 0x007F1E17-1E1E
        uint32_t p = field<uint32_t>(self, 0x168);           // 0x007F1E25
        if (p != 0) {                                       // 0x007F1E2B-2D
            if (field<uint8_t>(gmem<uint32_t>(p), 0x38) == 0)
                return 0;                                  // 0x007F1E2F-35, 0x007F1E20
        }
        uint32_t q = field<uint32_t>(self, 0x20C);           // 0x007F1E37
        if (field<uint8_t>(gmem<uint32_t>(q), 0x40) == 0)
            return 0;                                      // 0x007F1E3D-43
        if (field<uint32_t>(self, 0x200) == 0)
            return 0;                                      // 0x007F1E45-4C
        // tail call through vtable slot 2 of the embedded object at +0xC0
        return invoke(field<uint32_t>(field<uint32_t>(self, 0xC0), 0x8), self + 0xC0);
    }                                                      // 0x007F1E4E-5F
    return 0;                                              // 0x007F1E21 xor al, al
}
// 0x007F1E70 - clNoticeScene__vslot18_00A094F4
// @lift 007F1E70
// @this ecx
// @branches 17
// @indirect 0
// @calls 004BAB10, 007AB960, 004B8C30
uint32_t clNoticeScene__vslot18_00A094F4(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    // x87 constants read by the lift: float at 0xA8CFE4 (0x007F1E79),
    // double at 0xA17738 (0x007F1F29). The FPU model does not keep their
    // values, so they are named here instead of invented as literals.
    double _fp0;
    double _fp1;
    double _fp2;
    uint32_t esp_after_call23 = guest_undefined();
    uint32_t t52;
    uint32_t eax_unk = guest_undefined();
    uint32_t _jt;
    uint32_t _ct;
    uint32_t r55;
    uint32_t ecx_unk = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t t57;
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t __pf__ = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    gmem<uint32_t>(esp_after_call23 + -8 + 0x38) = _fp0;
    t52 = field<uint32_t>(self, 0x210);
    gmem<uint32_t>(esp_after_call23 + -12 + 0x38) = 0;
    if (t52 > 3) goto L_007F2031;
    _jt = gmem<uint32_t>(eax_unk * 4 + 0x7F2060);
    if (_jt != 0x7F1EA8) {
        if (_jt == 0x7F1F0D) goto L_007F1F0D;
        if (_jt == 0x7F1FE0) goto L_007F1FE0;
        if (_jt == 0x7F202B) goto L_007F202B;
    return invoke(_jt, a0);
    }
    if (field<uint32_t>(self, 0x168) == 0) goto L_007F1EC6;
    if (field<uint8_t>(field<uint32_t>(self, 0x168), 0x38) == 0) goto L_007F1EC6;
    if (field<uint32_t>(field<uint32_t>(self, 0x168), 0x2c) != 0) {
        field<uint32_t>(self, 0x200) = field<uint32_t>(field<uint32_t>(self, 0x168), 0x2c);
    }
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x2C);
    r55 = invoke(_ct);
    if ((uint8_t)r55 == 0) goto L_007F2031;
    if (field<uint32_t>(self, 0x154) != 0) {
        if (field<uint32_t>(self, 0x154) != 6) goto L_007F1EFE;
    }
    field<uint32_t>(self, 0x158) = ecx_unk;
    field<uint32_t>(self, 0x154) = 1;
    L_007F1EFE:;
    field<uint32_t>(self, 0x210) = 1;
    goto L_007F2031;
    L_007F1F0D:;
    if (field<uint32_t>(self, 0x154) != 3) goto L_007F2031;
    _fp0 = gmem<uint32_t>(esp_unk + (field<uint32_t>(self, 0x218) + field<uint32_t>(self, 0x218) + (field<uint32_t>(self, 0x218) + field<uint32_t>(self, 0x218)) + (field<uint32_t>(self, 0x218) + field<uint32_t>(self, 0x218) + (field<uint32_t>(self, 0x218) + field<uint32_t>(self, 0x218)))) * 1 + 0x3C);
    t57 = field<uint32_t>(self, 0x218) + field<uint32_t>(self, 0x218) + (field<uint32_t>(self, 0x218) + field<uint32_t>(self, 0x218)) + (field<uint32_t>(self, 0x218) + field<uint32_t>(self, 0x218) + (field<uint32_t>(self, 0x218) + field<uint32_t>(self, 0x218)));
    field<uint32_t>(esp_unk, 0x34) = _fp0;
    if (gmem<uint32_t>(esp_unk + t57 * 1 + 0x38) != 0) {
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp0 = field<uint32_t>(esp_unk, 0x34);
        _fp0 = _fp0 - field<uint32_t>(self, 0x214);
        field<uint8_t>(self, 0x21c) = 1;
        gmem<uint32_t>(esp_unk - 8 + 0x40) = _fp1;
        _fp2 = gmem<uint32_t>(esp_unk - 8 + 0x40);
        gmem<uint64_t>(esp_unk - 0xFFFFFFF8) = _fp2;
        swprintf_s(self + 0x21E, 0x10, 0xA094E0);
        sub_004BAB10();
    } else {
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    }
    _fp0 = field<uint32_t>(self, 0x214);
    field<uint32_t>(esp_unk, 0x38) = _fp0;
    _fp1 = field<uint32_t>(esp_unk, 0x38);
    field<uint32_t>(self, 0x214) = _fp1;
    _fp2 = field<uint32_t>(esp_unk, 0x34);
    if (__pf__) goto L_007F2031;
    if ((int32_t)(field<uint32_t>(self, 0x218) + 1) >= 1) {
        sub_007AB960(guest_undefined());
        field<uint32_t>(self, 0x210) = 3;
        goto L_007F2031;
    }
    ++field<uint32_t>(self, 0x218);
    field<uint32_t>(self, 0x210) = 2;
    goto L_007F2031;
    L_007F1FE0:;
    field<uint32_t>(self, 0x214) = _fp0;
    field<uint8_t>(self, 0x21c) = 0;
    field<uint32_t>(self, 0x210) = 1;
    if (field<uint32_t>(self, 0x154) != 3) goto L_007F2031;
    if (field<uint32_t>(self, 0x158) == eax_unk) goto L_007F2031;
    field<uint32_t>(self, 0x154) = 4;
    field<uint32_t>(self, 0x158) = eax_unk;
    field<uint8_t>(self, 0x164) = 1;
    goto L_007F2031;
    L_007F202B:;
    field<uint8_t>(self, 0x21c) = 0;
    L_007F2031:;
    _fp0 = field<uint32_t>(ebp_unk, 0x8);
    gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
    invoke(_ct, self + 0xC0);
    return sub_004B8C30(field<uint32_t>(self, 0x20c));
    L_007F1EC6:;
}
// 0x007F2070 - clNoticeScene__vslot19_00A094F4
// @lift 007F2070
// @this ecx
// @branches 2
// @indirect 0
// @calls 004B9240, 008885D0
uint32_t clNoticeScene__vslot19_00A094F4(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t esi_unk = guest_undefined();
    uint32_t t20;
    (void)in_esi;
    (void)in_edi;
    if (g_00EABAA8 != 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(g_00EABAA8) + 0x2C);
        invoke(_ct, g_00EABAA8, field<uint32_t>(g_00EC29C4, 0x44));
    }
    _ct = field<uint32_t>(field<uint32_t>(self, 0xc0), 0x10);
    invoke(_ct);
    if (field<uint8_t>(self, 0x21c) != 0) {
        sub_004B9240(field<uint32_t>(g_00EC29C8, 0x2c) - 0x30, self + 0x16C, self + 0x21E, field<uint32_t>(g_00EC29C8, 0x28) - 0x80, field<uint32_t>(g_00EC29C8, 0x2c) - 0x30, 0, 0, 0xFFFFFFFF, 0, 0, esi_unk);
        sub_008885D0(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(self + 0x16C + 0x98)) + 0x4), gmem<uint32_t>(gmem<uint32_t>(self + 0x16C + 0x98)), g_00EC29C4, 0, gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(self + 0x16C + 0x98)) + 0x4));
        t20 = gmem<uint32_t>(gmem<uint32_t>(self + 0x16C + 0x98));
        gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(self + 0x16C + 0x98)) + 0x4) = 0;
        field<uint32_t>(t20, 0x8) = 0;
        field<uint8_t>(t20, 0x29) = 1;
    }
    return 0;
}
    }
}
