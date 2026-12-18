// ---------------------------------------------------------------------------
// clItemSelectPanelAnimation.cpp - reconstructed runtime sources, group "clItemSelectPanelAnimation" (16 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clItemSelectPanelAnimation.h"
namespace mkdx {
    namespace ui {
// 0x0079DA70 - clItemSelectPanelAnimation__dtor_delete_009FA750
// @lift 0079DA70
// @this ecx
// @branches 1
// @indirect 0
// @calls 0079DAA0
uint32_t clItemSelectPanelAnimation__dtor_delete_009FA750(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_0079DAA0(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x0079DAA0 - clItemSelectPanelAnimation__vtable_init_0079DAA0
// @lift 0079DAA0
// @this ecx
// @branches 3
// @indirect 0
// @calls 00886790, 00606C50, 0060D900, 00402CD0
uint32_t sub_0079DAA0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t22;
    uint32_t edi_unk = guest_undefined();
    uint32_t _ct;
    uint32_t esi_unk = guest_undefined();
    uint32_t v_m10 = guest_undefined();
    uint32_t r28;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m14;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    (void)a1;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0x9FA750;
    v_m8 = 1;
    if (field<uint32_t>(a0, 0x84) != 0) {
        t22 = field<uint32_t>(field<uint32_t>(a0, 0x84), 0x38);
        v_m14 = field<uint32_t>(field<uint32_t>(a0, 0x84), 0x38);
        if (t22 != 0) {
            do {
                _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x58), 0x10);
                invoke(_ct, gmem<uint32_t>(field<uint32_t>(edi_unk, 0x44) + esi_unk * 4), gmem<uint32_t>(field<uint32_t>(edi_unk, 0x40) + esi_unk * 4));
            } while (esi_unk + 1 < field<uint32_t>(field<uint32_t>(a0, 0x84), 0x38));
        }
        sub_00886790();
    }
    v_m8 = 0;
    sub_00606C50(a0 + 0x624);
    a0 = 0x9DAB14;
    v_m8 = 2;
    sub_0060D900(a0 + 0x84);
    v_m8 = 0xFFFFFFFF;
    r28 = sub_00402CD0(a0 + 12);
    g_exceptionList = v_m10;
    return r28;
}
// 0x0079DB80 - clItemSelectPanelAnimation__member_0079DB80
// @lift 0079DB80
// @branches 4
// @indirect 0
// @calls 0079DDB0, 0079DC90, 0079F5E0
uint32_t clItemSelectPanelAnimation__member_0079DB80(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t _ct;
    double _fp0 = guest_undefined();
    (void)in_esi;
    field<uint32_t>(in_edi, 0x62c) = field<uint32_t>(g_00EAEE6C, 0xd0);
    do {
        field<uint8_t>(ecx_unk, 0xffffff79) = (uint8_t)(g_00EAEE5C & 0xFFFFFF00 | gmem<uint8_t>(eax_unk + g_00EAEE5C * 1 + 0x760) != 0 & 0xFF);
        ecx_unk = (uint8_t)(g_00EAEE5C & 0xFFFFFF00 | gmem<uint8_t>(eax_unk + g_00EAEE5C * 1 + 0x764) & 0xFF);
    } while (esi_unk != 1);
    field<uint8_t>(in_edi, 0x510) = 1;
    field<uint32_t>(in_edi, 0x4) = _fp0;
    field<uint8_t>(in_edi, 0x597) = 0;
    field<uint8_t>(in_edi, 0x8) = 1;
    do {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>(esi_unk), 0);
    } while ((int32_t)(esi_unk + 4) < 0xA9EB9C);
    sub_0079DDB0(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    sub_0079DC90();
    do {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>(esi_unk), 0);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x84), 0x58), 0x14);
        invoke(_ct, field<uint32_t>(esi_unk, 0x14), 7);
    } while (esi_unk + 0x38 < 0xA9EA60);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x84), 0x58), 0x14);
    invoke(_ct, 0xADBA1C5, 2);
    do {
        sub_0079F5E0(in_edi, guest_undefined());
    } while ((int32_t)(esi_unk + 1) < 3);
    field<uint8_t>(in_edi, 0x621) = 1;
    return 0;
}
// 0x0079DC90 - clItemSelectPanelAnimation__member_0079DC90
// @lift 0079DC90
// @branches 3
// @indirect 0
uint32_t clItemSelectPanelAnimation__member_0079DC90(uint32_t in_eax)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t _p;
    _p = field<uint32_t>(in_eax, 0x46c) * 0x9C;
    do {
        if (gmem<uint8_t>(gmem<uint32_t>(esi_unk) + in_eax * 1 + 0x598) == 0) {
            if (gmem<uint8_t>(edi_unk + in_eax * 1 + 0x48A) != 0) goto L_0079DCD6;
        }
    } while ((int32_t)(ecx_unk + 1) < (int32_t)gmem<uint32_t>(in_eax + field<uint32_t>(in_eax, 0x46c) * 4 + 0x268));
    return in_eax;
    L_0079DCD6:;
    _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
    field<uint32_t>(in_eax, 0x8c) = ecx_unk;
    field<uint32_t>(field<uint32_t>(in_eax, 0x62c), 0x20c) = gmem<uint32_t>(in_eax + (_p + ecx_unk) * 4 + 0x94);
    return in_eax;
}
// 0x0079DD00 - clItemSelectPanelAnimation__helper_0079DD00
// @lift 0079DD00
// @branches 3
// @indirect 0
uint32_t sub_0079DD00(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a5, uint32_t a2)
{
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t26;
    uint32_t esi_unk = guest_undefined();
    uint32_t _ct;
    uint32_t ecx_unk = guest_undefined();
    uint32_t r27;
    uint32_t t29;
    uint32_t t28;
    uint32_t t30;
    uint32_t t31;
    uint32_t t32;
    uint32_t ebx_unk = guest_undefined();
    uint32_t _p;
    double _fp0;
    (void)in_ebx;
    (void)in_esi;
    (void)a1;
    (void)a0;
    (void)a5;
    (void)a2;
    if ((int32_t)gmem<uint32_t>(in_edi + field<uint32_t>(in_edi, 0x46c) * 4 + 0x268) > 0) {
        do {
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _p = field<uint32_t>(in_edi, 0x46c) * 0x27;
            t26 = field<uint32_t>(in_edi, 0x84);
            field<uint32_t>(ebp_unk, 0xfffffff0) = _fp0;
            field<uint32_t>(ebp_unk, 0xfffffff4) = _fp0;
            field<uint32_t>(ebp_unk, 0xfffffff8) = _fp0;
            field<uint32_t>(ebp_unk, 0xfffffffc) = _fp0;
            if (field<uint32_t>(field<uint32_t>(t26, 0x8), 0x70) != 0) {
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _ct = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
                r27 = invoke(_ct, ecx_unk);
                t28 = field<uint32_t>(esi_unk, 0x1c) + (r27 + r27 * 4) * 4;
                t29 = field<uint32_t>(ebp_unk, 0xfffffff0);
                gmem<uint32_t>(field<uint32_t>(esi_unk, 0x1c) + (r27 + r27 * 4) * 4) = 0;
                t30 = field<uint32_t>(ebp_unk, 0xfffffff4);
                field<uint32_t>(t28, 0x4) = t29;
                t31 = field<uint32_t>(ebp_unk, 0xfffffff8);
                field<uint32_t>(t28, 0x8) = t30;
                t32 = field<uint32_t>(ebp_unk, 0xfffffffc);
                field<uint32_t>(t28, 0xc) = t31;
                field<uint32_t>(t28, 0x10) = t32;
            }
        } while ((int32_t)(ebx_unk + 1) < (int32_t)gmem<uint32_t>(in_edi + field<uint32_t>(in_edi, 0x46c) * 4 + 0x268));
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    }
    return field<uint32_t>(in_edi, 0x46c);
}
// 0x0079DDB0 - clItemSelectPanelAnimation__helper_0079DDB0
// @lift 0079DDB0
// @this ecx
// @branches 21
// @indirect 0
// @calls 0079DD00
uint32_t sub_0079DDB0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t t87;
    uint32_t _ct;
    uint32_t t86;
    uint32_t _p;
    uint32_t ebx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t t99;
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t r100;
    uint32_t t101;
    uint32_t t103;
    uint32_t t107;
    uint32_t r108;
    uint32_t v_m18_unk = guest_undefined();
    uint32_t t109;
    uint32_t v_m14;
    uint32_t v_m10;
    uint32_t v_mC;
    uint32_t v_m8;
    uint32_t v_m18;
    double _fp0;
    double _fp1 = guest_undefined();
    (void)self;
    (void)a3;
    sub_0079DD00(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), in_edi, in_esi, in_ebx);
    t86 = field<uint32_t>(field<uint32_t>(in_eax, 0x62c), 0x208);
    t87 = field<uint32_t>(in_eax, 0x84);
    field<uint32_t>(in_eax, 0x46c) = field<uint32_t>(field<uint32_t>(in_eax, 0x62c), 0x208);
    _ct = field<uint32_t>(field<uint32_t>(t87, 0x58), 0x14);
    invoke(_ct, 0x97B822AC, gmem<uint32_t>(in_eax + (t86 + t86 * 2) * 4 + 0x448) - 1);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    invoke(_ct, 0x2A724E62, gmem<uint32_t>(in_eax + (field<uint32_t>(in_eax, 0x46c) + field<uint32_t>(in_eax, 0x46c) * 2) * 4 + 0x44C) - 1);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    invoke(_ct, 0xF7E497E7, gmem<uint32_t>(in_eax + (field<uint32_t>(in_eax, 0x46c) + field<uint32_t>(in_eax, 0x46c) * 2 + 0x114) * 4) - 1);
    if (field<uint32_t>(in_eax, 0x46c) == 2) {
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    invoke(_ct, 0x4C5CE1DE);
    if (gmem<uint32_t>(in_eax + field<uint32_t>(in_eax, 0x46c) * 4 + 0x268) > 0) {
        do {
            _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
            if (gmem<uint32_t>(in_eax + (_p + ebx_unk) * 4 + 0x94) == 0x86) goto L_0079E08F;
            if (field<uint32_t>(in_eax, 0x62c) == 5) {
                if (gmem<uint8_t>(gmem<uint32_t>(in_eax + eax_unk * 4 + 0x94) + in_eax * 1 + 0x511) != 0) {
                }
                _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
                invoke(_ct, eax_unk);
                _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
                if (gmem<uint8_t>(g_00EAEE5C + gmem<uint32_t>(in_eax + (_p + ebx_unk) * 4 + 0x94) * 8 + 0x760) < 2) goto L_0079DF21;
                if (gmem<uint8_t>(edx_unk + in_eax * 1 + 0x598) == 0) {
                    goto L_0079DF23;
                }
                L_0079DF23:;
                _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
                invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(in_eax + eax_unk * 4 + 0x274) * 8 - gmem<uint32_t>(in_eax + eax_unk * 4 + 0x274)) * 8 + 0xA9E1D8 + 0x30));
            }
            _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
            if (gmem<uint8_t>(gmem<uint32_t>(in_eax + (_p + ebx_unk) * 4 + 0x94) + in_eax * 1 + 0x48A) != 0) {
                if (edx_unk == 0x3A) goto L_0079DF8A;
                if (ecx_unk == 0x3C) goto L_0079DF8A;
                if (ecx_unk == 0x53) goto L_0079DF8A;
                goto L_0079DF8A;
            }
            L_0079DF8A:;
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
            invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(in_eax + eax_unk * 4 + 0x274) * 8 - gmem<uint32_t>(in_eax + eax_unk * 4 + 0x274)) * 8 + 0xA9E1D8 + 0x28), esi_unk);
            if (esi_unk != 2) {
                _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
                if (gmem<uint8_t>(gmem<uint32_t>(in_eax + (_p + ebx_unk) * 4 + 0x94) + in_eax * 1 + 0x598) == 0) {
                    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
                    invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(in_eax + eax_unk * 4 + 0x274) * 8 - gmem<uint32_t>(in_eax + eax_unk * 4 + 0x274)) * 8 + 0xA9E1D8 + 0x28), 3);
                } else {
                    if (gmem<uint32_t>(in_eax + eax_unk * 4 + 0x94) == 0x3A) goto L_0079E028;
                    if (ecx_unk == 0x3C) goto L_0079E028;
                    if (ecx_unk != 0x53) {
                        goto L_0079E02A;
                    }
                    L_0079E02A:;
                    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
                    invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(in_eax + eax_unk * 4 + 0x274) * 8 - gmem<uint32_t>(in_eax + eax_unk * 4 + 0x274)) * 8 + 0xA9E1D8 + 0x28));
                }
                _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
                _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
                invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(in_eax + (_p + ebx_unk) * 4 + 0x274) * 8 - gmem<uint32_t>(in_eax + (_p + ebx_unk) * 4 + 0x274)) * 8 + 0xA9E1D8 + 0x10));
            }
        } while (ebx_unk + 1 < gmem<uint32_t>(in_eax + field<uint32_t>(in_eax, 0x46c) * 4 + 0x268));
    }
    if ((int32_t)gmem<uint32_t>(in_eax + field<uint32_t>(in_eax, 0x46c) * 4 + 0x268) > 0) {
        goto L_0079E0C0;
        L_0079E0C0:;
        _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
        t99 = field<uint32_t>(in_eax, 0x84);
        v_m14 = _fp0;
        v_m10 = _fp0;
        v_mC = _fp0;
        v_m8 = _fp0;
        if (field<uint32_t>(field<uint32_t>(t99, 0x8), 0x70) != 0) {
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _ct = gmem<uint32_t>(gmem<uint32_t>(ebx_unk) + 0x24);
            r100 = invoke(_ct, ecx_unk);
            t101 = field<uint32_t>(ebx_unk, 0x1c) + (r100 + r100 * 4) * 4;
            gmem<uint32_t>(field<uint32_t>(ebx_unk, 0x1c) + (r100 + r100 * 4) * 4) = 0;
            field<uint32_t>(t101, 0x4) = _fp0;
            field<uint32_t>(t101, 0x8) = _fp0;
            field<uint32_t>(t101, 0xc) = _fp0;
            field<uint32_t>(t101, 0x10) = _fp0;
        }
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        v_m14 = _fp0;
        t103 = field<uint32_t>(in_eax, 0x62c);
        v_m10 = _fp0;
        v_mC = _fp1;
        v_m8 = _fp1;
        t107 = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x8), 0x70);
        v_m18 = field<uint32_t>(field<uint32_t>(t103, 0xc), 0x40) + (gmem<uint32_t>(in_eax + (_p + esi_unk) * 4 + 0x94) + gmem<uint32_t>(in_eax + (_p + esi_unk) * 4 + 0x94) * 4) * 4;
        if (t107 != 0) {
            _ct = gmem<uint32_t>(gmem<uint32_t>(ebx_unk) + 0x24);
            r108 = invoke(_ct, edx_unk);
            t109 = field<uint32_t>(ebx_unk, 0x1c) + (r108 + r108 * 4) * 4;
            gmem<uint32_t>(field<uint32_t>(ebx_unk, 0x1c) + (r108 + r108 * 4) * 4) = v_m18_unk;
            field<uint32_t>(t109, 0x4) = _fp0;
            field<uint32_t>(t109, 0x8) = _fp0;
            field<uint32_t>(t109, 0xc) = _fp1;
            field<uint32_t>(t109, 0x10) = _fp1;
        }
        _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(in_eax + (_p + esi_unk) * 4 + 0x274) * 8 - gmem<uint32_t>(in_eax + (_p + esi_unk) * 4 + 0x274)) * 8 + 0xA9E1D8), 2);
        if ((int32_t)(esi_unk + 1) < (int32_t)gmem<uint32_t>(in_eax + field<uint32_t>(in_eax, 0x46c) * 4 + 0x268)) goto L_0079E0C0;
    }
    return 0;
    L_0079DF21:;
    L_0079E028:;
    L_0079E08F:;
}
// 0x0079E220 - helper_clItemSelectPanelAnimation_0079E220
// @lift 0079E220
// @branches 4
// @indirect 0
// @calls 0079E890, 0079DDB0, 0079DC90, 0079F5E0
uint32_t helper_clItemSelectPanelAnimation_0079E220(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t _ct;
    uint32_t _p;
    uint32_t esi_unk = guest_undefined();
    sub_0079E890(in_edi, in_esi, in_ebx, a2);
    _p = field<uint32_t>(a0, 0x46c) * 0x27;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x84), 0x58), 0x14);
    invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(a0 + (_p + field<uint32_t>(a0, 0x8c)) * 4 + 0x274) * 8 - gmem<uint32_t>(a0 + (_p + field<uint32_t>(a0, 0x8c)) * 4 + 0x274)) * 8 + 0xA9E1D8 + 0xC), 0);
    if (field<uint8_t>(a0, 0x620) == 0) {
        _p = field<uint32_t>(a0, 0x46c) * 0x27;
        gmem<uint8_t>(gmem<uint32_t>(a0 + (_p + field<uint32_t>(a0, 0x8c)) * 4 + 0x94) + a0 * 1 + 0x598) = 1;
    }
    if ((int32_t)gmem<uint32_t>(a0 + field<uint32_t>(a0, 0x46c) * 4 + 0x268) > 0) {
        do {
            _p = field<uint32_t>(a0, 0x46c) * 0x27;
            if (gmem<uint32_t>(a0 + (field<uint32_t>(a0, 0x8c) + _p) * 4 + 0x94) != 0x86) {
                _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x84), 0x58), 0x14);
                invoke(_ct, 0xB2A4CC82, 2);
                _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x84), 0x58), 0x14);
                invoke(_ct, 0xF324723E, 0);
                _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x84), 0x58), 0x14);
                invoke(_ct, 0x9465096, 0);
                _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x84), 0x58), 0x14);
                invoke(_ct, 0x3C856EDD, 0);
            } else {
                _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x84), 0x58), 0x14);
                invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(a0 + (_p + esi_unk) * 4 + 0x274) * 8 - gmem<uint32_t>(a0 + (_p + esi_unk) * 4 + 0x274)) * 8 + 0xA9E1D8 + 0x4), 0);
                _p = field<uint32_t>(a0, 0x46c) * 0x27;
                _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x84), 0x58), 0x14);
                invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(a0 + (_p + esi_unk) * 4 + 0x274) * 8 - gmem<uint32_t>(a0 + (_p + esi_unk) * 4 + 0x274)) * 8 + 0xA9E1D8), 2);
                _p = field<uint32_t>(a0, 0x46c) * 0x27;
                _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x84), 0x58), 0x14);
                invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(a0 + (_p + esi_unk) * 4 + 0x274) * 8 - gmem<uint32_t>(a0 + (_p + esi_unk) * 4 + 0x274)) * 8 + 0xA9E1D8 + 0x8), 0);
            }
        } while ((int32_t)(esi_unk + 1) < (int32_t)gmem<uint32_t>(a0 + field<uint32_t>(a0, 0x46c) * 4 + 0x268));
    }
    sub_0079DDB0(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    sub_0079DC90();
    return sub_0079F5E0(a0, guest_undefined());
}
// 0x0079E410 - msg_getitem_d_d_list_item_d_d__0079E410
// @lift 0079E410
// @this ecx
// @branches 9
// @indirect 0
// @calls 00830E90
uint32_t msg_getitem_d_d_list_item_d_d__0079E410(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0)
{
    uint32_t _p;
    uint32_t _ct;
    (void)in_esi;
    (void)a0;
    _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
    if (gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x94) == 0x86) {
        if (self == 0) {
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
            invoke(_ct, 0xB2A4CC82, 0);
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    return invoke(_ct, 0x3C856EDD, 1);
        }
        if (self == 1) {
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
            invoke(_ct, 0xB2A4CC82, 0);
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
            invoke(_ct, 0x9465096, 1);
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    return invoke(_ct, 0x3C856EDD, 1);
        }
        if (self != 2) goto L_0079E880;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0xB2A4CC82, 2);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0xF324723E, 0);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0x9465096, 0);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    return invoke(_ct, 0x3C856EDD, 0);
    }
    if (self == 0) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x274) * 8 - gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x274)) * 8 + 0xA9E1D8), 0, in_edi, in_ebx);
        _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x274) * 8 - gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x274)) * 8 + 0xA9E1D8 + 0x4), 1);
        _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
        if (gmem<uint8_t>(g_00EAEE5C + gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x94) * 8 + 0x760) < 2) goto L_0079E5EA;
        if (gmem<uint32_t>(field<uint32_t>(in_eax, 0x62c) + field<uint32_t>(field<uint32_t>(in_eax, 0x62c), 0x204) * 4 + 0x24) != gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x94)) {
            goto L_0079E5FA;
        }
        L_0079E5FA:;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>(gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x274) * 4 + 0xA9EB00));
        _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
    return sub_00830E90(gmem<uint32_t>(field<uint32_t>(in_eax, 0x62c) + field<uint32_t>(field<uint32_t>(in_eax, 0x62c), 0x204) * 4 + 0x24), 0x9FA728, field<uint32_t>(field<uint32_t>(in_eax, 0x62c), 0x204), gmem<uint32_t>(field<uint32_t>(in_eax, 0x62c) + field<uint32_t>(field<uint32_t>(in_eax, 0x62c), 0x204) * 4 + 0x24), field<uint32_t>(in_eax, 0x46c), field<uint32_t>(in_eax, 0x8c), gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x94));
    }
    if (self == 1) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x274) * 8 - gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x274)) * 8 + 0xA9E1D8), 0);
        _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x274) * 8 - gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x274)) * 8 + 0xA9E1D8 + 0x4), 2);
        _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x274) * 8 - gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x274)) * 8 + 0xA9E1D8 + 0xC), 1);
        _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>(gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x274) * 4 + 0xA9EA60), 0);
        _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>(gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x274) * 4 + 0xA9EB00), 0);
        _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    return invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x274) * 8 - gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x274)) * 8 + 0xA9E1D8 + 0x30), 0);
    }
    if (self == 2) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x274) * 8 - gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x274)) * 8 + 0xA9E1D8 + 0x4), 0);
        _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x274) * 8 - gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x274)) * 8 + 0xA9E1D8), 2);
        _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x274) * 8 - gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x274)) * 8 + 0xA9E1D8 + 0x8), 1);
        _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>(gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x274) * 4 + 0xA9EB00), 0);
    }
    return 0;
    L_0079E5EA:;
    L_0079E880:;
}
// 0x0079EA50 - clItemSelectPanelAnimation__helper_0079EA50
// @lift 0079EA50
// @this ecx
// @branches 8
// @indirect 0
uint32_t sub_0079EA50(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t __pf__ = guest_undefined();
    uint32_t _ct;
    uint32_t _p;
    uint32_t t34;
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    double _fp0 = guest_undefined();
    (void)in_eax;
    (void)self;
    if (__pf__) goto L_0079EC32;
    if ((int32_t)field<uint32_t>(in_esi, 0x90) < (int32_t)gmem<uint32_t>(in_esi + (field<uint32_t>(in_esi, 0x46c) + field<uint32_t>(in_esi, 0x46c) * 2) * 4 + 0x448)) {
        _p = field<uint32_t>(in_esi, 0x46c) * 0x27;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(in_esi + (_p + (gmem<uint32_t>(in_esi + (field<uint32_t>(in_esi, 0x46c) + field<uint32_t>(in_esi, 0x46c) * 2) * 4 + 0x448) - field<uint32_t>(in_esi, 0x90) - 1)) * 4 + 0x274) * 8 - gmem<uint32_t>(in_esi + (_p + (gmem<uint32_t>(in_esi + (field<uint32_t>(in_esi, 0x46c) + field<uint32_t>(in_esi, 0x46c) * 2) * 4 + 0x448) - field<uint32_t>(in_esi, 0x90) - 1)) * 4 + 0x274)) * 8 + 0xA9E1D8), 1, in_edi);
        _p = field<uint32_t>(in_esi, 0x46c) * 0x27;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(in_esi + (gmem<uint32_t>(in_esi + (field<uint32_t>(in_esi, 0x46c) + field<uint32_t>(in_esi, 0x46c) * 2) * 4 + 0x448) + _p + field<uint32_t>(in_esi, 0x90)) * 4 + 0x274) * 8 - gmem<uint32_t>(in_esi + (gmem<uint32_t>(in_esi + (field<uint32_t>(in_esi, 0x46c) + field<uint32_t>(in_esi, 0x46c) * 2) * 4 + 0x448) + _p + field<uint32_t>(in_esi, 0x90)) * 4 + 0x274)) * 8 + 0xA9E1D8), 1);
        _p = field<uint32_t>(in_esi, 0x46c) * 0x27;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(in_esi + (_p + (gmem<uint32_t>(in_esi + (field<uint32_t>(in_esi, 0x46c) + field<uint32_t>(in_esi, 0x46c) * 2) * 4 + 0x448) - field<uint32_t>(in_esi, 0x90) - 1) + gmem<uint32_t>(in_esi + (field<uint32_t>(in_esi, 0x46c) + field<uint32_t>(in_esi, 0x46c) * 2) * 4 + 0x448) * 2) * 4 + 0x274) * 8 - gmem<uint32_t>(in_esi + (_p + (gmem<uint32_t>(in_esi + (field<uint32_t>(in_esi, 0x46c) + field<uint32_t>(in_esi, 0x46c) * 2) * 4 + 0x448) - field<uint32_t>(in_esi, 0x90) - 1) + gmem<uint32_t>(in_esi + (field<uint32_t>(in_esi, 0x46c) + field<uint32_t>(in_esi, 0x46c) * 2) * 4 + 0x448) * 2) * 4 + 0x274)) * 8 + 0xA9E1D8), 1);
        ++field<uint32_t>(in_esi, 0x90);
        if (field<uint32_t>(in_esi, 0x90) == gmem<uint32_t>(in_esi + (field<uint32_t>(in_esi, 0x46c) + field<uint32_t>(in_esi, 0x46c) * 2) * 4 + 0x448)) {
            t34 = field<uint32_t>(in_esi, 0x62c);
            field<uint8_t>(in_esi, 0x489) = 0;
            if (field<uint32_t>(t34, 0x4) != 0xFFFFFFFF) goto L_0079EB91;
            if (field<uint32_t>(eax_unk, 0x4) == 6) {
                field<uint32_t>(eax_unk, 0x4) = 1;
                goto L_0079EB91;
            }
            field<uint32_t>(eax_unk, 0x4) = ecx_unk + 1;
            L_0079EB91:;
            if (gmem<uint32_t>(in_esi + field<uint32_t>(in_esi, 0x46c) * 4 + 0x268) > 0) {
                goto L_0079EBB0;
                L_0079EBB0:;
                _p = field<uint32_t>(in_esi, 0x46c) * 0x27;
                if (gmem<uint8_t>(gmem<uint32_t>(in_esi + (_p + edi_unk) * 4 + 0x94) + in_esi * 1 + 0x511) != 0) {
                }
                _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x58), 0x14);
                invoke(_ct, eax_unk);
                if (edi_unk + 1 < gmem<uint32_t>(in_esi + field<uint32_t>(in_esi, 0x46c) * 4 + 0x268)) goto L_0079EBB0;
            }
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x58), 0x14);
            invoke(_ct, 0xB2A4CC82, 1);
        }
        field<uint8_t>(in_esi, 0x8) = 1;
        field<uint32_t>(in_esi, 0x4) = _fp0;
    }
    return 0;
    L_0079EC32:;
}
// 0x0079EEA0 - clItemSelectPanelAnimation__member_0079EEA0
// @lift 0079EEA0
// @this ecx
// @branches 5
// @indirect 0
// @calls 0079E410, 0079E890, 004B75D0
uint32_t clItemSelectPanelAnimation__member_0079EEA0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t __sf__ = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t _p;
    (void)self;
    (void)in_ebx;
    do {
        if (!__sf__) goto L_0079EEC1;
        L_0079EEC1:;
        if (ebx_unk == field<uint32_t>(in_esi, 0x8c)) goto L_0079EF63;
        _p = field<uint32_t>(in_esi, 0x46c) * 0x27;
        if (gmem<uint8_t>(gmem<uint32_t>(in_esi + (_p + ebx_unk) * 4 + 0x94) + in_esi * 1 + 0x48A) == 0) goto L_0079EEB0;
    } while (gmem<uint8_t>(gmem<uint32_t>(in_esi + (_p + ebx_unk) * 4 + 0x94) + in_esi * 1 + 0x598) != 0);
    sub_0079E410(2, in_edi);
    sub_0079E890();
    field<uint32_t>(in_esi, 0x8c) = ebx_unk;
    sub_0079E410(0);
    sub_0079E890();
    _p = field<uint32_t>(in_esi, 0x46c) * 0x27;
    field<uint32_t>(field<uint32_t>(in_esi, 0x62c), 0x20c) = gmem<uint32_t>(in_esi + (_p + field<uint32_t>(in_esi, 0x8c)) * 4 + 0x94);
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x8c));
    }
    return 0;
    L_0079EEB0:;
    L_0079EF63:;
}
// 0x0079EF70 - clItemSelectPanelAnimation__member_0079EF70
// @lift 0079EF70
// @this ecx
// @branches 5
// @indirect 0
// @calls 0079E410, 0079E890, 004B75D0
uint32_t clItemSelectPanelAnimation__member_0079EF70(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t ebx_unk = guest_undefined();
    uint32_t _p;
    (void)self;
    (void)in_ebx;
    (void)in_edi;
    do {
        if (ebx_unk + 1 < gmem<uint32_t>(in_esi + field<uint32_t>(in_esi, 0x46c) * 4 + 0x268)) goto L_0079EF8E;
        L_0079EF8E:;
        if (ebx_unk == field<uint32_t>(in_esi, 0x8c)) goto L_0079F02A;
        _p = field<uint32_t>(in_esi, 0x46c) * 0x27;
        if (gmem<uint8_t>(gmem<uint32_t>(in_esi + (_p + ebx_unk) * 4 + 0x94) + in_esi * 1 + 0x48A) == 0) goto L_0079EF87;
    } while (gmem<uint8_t>(gmem<uint32_t>(in_esi + (_p + ebx_unk) * 4 + 0x94) + in_esi * 1 + 0x598) != 0);
    sub_0079E410(2);
    sub_0079E890();
    field<uint32_t>(in_esi, 0x8c) = ebx_unk;
    sub_0079E410(0);
    sub_0079E890();
    _p = field<uint32_t>(in_esi, 0x46c) * 0x27;
    field<uint32_t>(field<uint32_t>(in_esi, 0x62c), 0x20c) = gmem<uint32_t>(in_esi + (_p + field<uint32_t>(in_esi, 0x8c)) * 4 + 0x94);
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x8c));
    }
    return 0;
    L_0079EF87:;
    L_0079F02A:;
}
// 0x0079F030 - clItemSelectPanelAnimation__member_0079F030
// @lift 0079F030
// @branches 2
// @indirect 0
// @calls 0079F290, 0079E410, 0079E890, 004B75D0
uint32_t clItemSelectPanelAnimation__member_0079F030(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r25;
    uint32_t ebx_unk = guest_undefined();
    uint32_t _p;
    r25 = sub_0079F290(in_esi, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), in_ebx);
    if (r25 == 0xFFFFFFFF) goto L_0079F0B3;
    sub_0079E410(2, in_edi);
    sub_0079E890();
    field<uint32_t>(in_esi, 0x8c) = ebx_unk;
    sub_0079E410(0);
    sub_0079E890();
    _p = field<uint32_t>(in_esi, 0x46c) * 0x27;
    field<uint32_t>(field<uint32_t>(in_esi, 0x62c), 0x20c) = gmem<uint32_t>(in_esi + (_p + field<uint32_t>(in_esi, 0x8c)) * 4 + 0x94);
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x8c));
    }
    return 0;
    L_0079F0B3:;
}
// 0x0079F0C0 - clItemSelectPanelAnimation__member_0079F0C0
// @lift 0079F0C0
// @branches 3
// @indirect 0
// @calls 0079E410, 004B75D0
uint32_t clItemSelectPanelAnimation__member_0079F0C0(uint32_t in_eax, uint32_t in_esi)
{
    uint32_t _p;
    uint32_t t64;
    uint32_t t65;
    uint32_t eax_unk = guest_undefined();
    uint32_t t71;
    sub_0079E410(1, in_esi);
    _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
    t64 = _p + field<uint32_t>(in_eax, 0x8c);
    field<uint8_t>(in_eax, 0x61f) = 1;
    t65 = t64 & 0xFFFFFF00 | gmem<uint32_t>(in_eax + t64 * 4 + 0x94) == 0x86 & 0xFF;
    field<uint8_t>(in_eax, 0x620) = (uint8_t)(t64 & 0xFFFFFF00 | gmem<uint32_t>(in_eax + t64 * 4 + 0x94) == 0x86 & 0xFF);
    if ((uint8_t)t65 == 0) {
        gmem<uint32_t>(in_eax + field<uint32_t>(field<uint32_t>(in_eax, 0x62c), 0x204) * 4 + 0x470) = eax_unk;
        gmem<uint32_t>(in_eax + field<uint32_t>(field<uint32_t>(in_eax, 0x62c), 0x204) * 4 + 0x47C) = field<uint32_t>(in_eax, 0x46c);
        _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
        t71 = field<uint32_t>(in_eax, 0x62c);
        gmem<uint32_t>(field<uint32_t>(in_eax, 0x62c) + field<uint32_t>(field<uint32_t>(in_eax, 0x62c), 0x204) * 4 + 0x24) = gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x94);
        field<uint8_t>(t71, 0x212) = 1;
        _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
        gmem<uint8_t>(gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x94) + in_eax * 1 + 0x511) = 0;
    }
    if (field<uint32_t>(field<uint32_t>(in_eax, 0x62c), 0x4) != 6) {
        field<uint32_t>(field<uint32_t>(in_eax, 0x62c), 0x4) = 1;
    } else {
        ++field<uint32_t>(field<uint32_t>(in_eax, 0x62c), 0x4);
    }
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x90));
    }
    return 0;
}
// 0x0079F410 - clItemSelectPanelAnimation__dtor_009FA750
// @lift 0079F410
// @this ecx
// @branches 13
// @indirect 0
// @calls 0079EA50, 0079DDB0, 0079DC90, 007FB820, 0079E410, 0079E890, 004032B0, 0079E220
uint32_t clItemSelectPanelAnimation__dtor_009FA750(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t t63;
    uint32_t _p;
    uint32_t t67;
    uint32_t r72;
    uint32_t r76;
    uint32_t r77;
    uint32_t r78;
    uint32_t _ct;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    if (field<uint8_t>(field<uint32_t>(self, 0x84), 0x74) == 0) goto L_0079F5BA;
    if (field<uint32_t>(self, 0x62c) != 0) {
        if (field<uint8_t>(self, 0x489) != 0) {
            sub_0079EA50(guest_undefined(), self, guest_undefined(), guest_undefined());
        }
        if (field<uint32_t>(self, 0x62c) != 5) goto L_0079F493;
        if ((uint8_t)(ecx_unk & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(self, 0x62c), 0x211) & 0xFF) != 0) {
            t63 = ecx_unk & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(self, 0x62c), 0x211) & 0xFF;
            field<uint8_t>(field<uint32_t>(self, 0x62c), 0x211) = 0;
            sub_0079DDB0(guest_undefined(), t63, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
            sub_0079DC90();
            t67 = field<uint32_t>(self, 0x62c);
            field<uint32_t>(self, 0x46c) = field<uint32_t>(field<uint32_t>(self, 0x62c), 0x208);
            field<uint32_t>(t67, 0x20c) = gmem<uint32_t>(self + (_p + field<uint32_t>(self, 0x8c)) * 4 + 0x94);
        }
        if (field<uint32_t>(field<uint32_t>(self, 0x62c), 0x8) != 1) goto L_0079F5B8;
        if ((uint8_t)(ecx_unk & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(self, 0x62c), 0x210) & 0xFF) != 0) {
            field<uint8_t>(field<uint32_t>(self, 0x62c), 0x210) = 0;
            field<uint8_t>(self, 0x488) = 1;
        }
        if (field<uint8_t>(self, 0x488) == 0) goto L_0079F4F1;
        r72 = sub_007FB820();
        if (r72 != 0) {
            sub_0079E410(0);
            sub_0079E890();
            field<uint8_t>(self, 0x488) = 0;
        }
        if (field<uint8_t>(self, 0x61f) == 0) goto L_0079F5B8;
        if (field<uint8_t>(self, 0x620) != 0) {
            r76 = sub_004032B0(field<uint32_t>(self, 0x84), 0x9465096);
            if ((uint8_t)r76 != 0) goto L_0079F5B8;
            r77 = sub_0079E220(self);
            field<uint16_t>(self, 0x61f) = 0;
            return r77;
        }
        _p = field<uint32_t>(self, 0x46c) * 0x27;
        r78 = sub_004032B0(field<uint32_t>(self, 0x84), gmem<uint32_t>((gmem<uint32_t>(self + (_p + field<uint32_t>(self, 0x8c)) * 4 + 0x274) * 8 - gmem<uint32_t>(self + (_p + field<uint32_t>(self, 0x8c)) * 4 + 0x274)) * 8 + 0xA9E1D8 + 0xC));
        if ((uint8_t)r78 == 0) {
            _p = field<uint32_t>(self, 0x46c) * 0x27;
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
            invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(self + (_p + field<uint32_t>(self, 0x8c)) * 4 + 0x274) * 8 - gmem<uint32_t>(self + (_p + field<uint32_t>(self, 0x8c)) * 4 + 0x274)) * 8 + 0xA9E1D8 + 0xC), 0);
            sub_0079E220(self);
            field<uint16_t>(self, 0x61f) = 0;
        }
    }
    return 0;
    L_0079F493:;
    L_0079F4F1:;
    L_0079F5B8:;
    L_0079F5BA:;
}
// 0x0079F5C0 - clItemSelectPanelAnimation__vslot4_009FA750
// @lift 0079F5C0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00885AD0
uint32_t clItemSelectPanelAnimation__vslot4_009FA750(uint32_t self)
{
    if (field<uint8_t>(self, 0x621) == 0) goto L_0079F5DB;
    if (field<uint32_t>(field<uint32_t>(self, 0x84), 0x8) != 0) {
    return sub_00885AD0(self);
    }
    return 0;
    L_0079F5DB:;
}
// 0x0079F5E0 - clItemSelectPanelAnimation__helper_0079F5E0
// @lift 0079F5E0
// @this ecx
// @branches 6
// @indirect 0
uint32_t sub_0079F5E0(uint32_t self, uint32_t in_esi)
{
    uint32_t __zf__ = guest_undefined();
    uint32_t _p = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    if ((int32_t)gmem<uint32_t>(self + in_esi * 4 + 0x268) >= 0) {
        L_0079F5F0:;
        if (!__zf__) {
            if (gmem<uint32_t>(self + (_p + edx_unk) * 4 + 0x94) == 0x86) goto L_0079F61B;
            if (gmem<uint8_t>(eax_unk + self * 1 + 0x48A) != 0) {
                if (gmem<uint8_t>(eax_unk + self * 1 + 0x598) == 0) goto L_0079F632;
            }
            if ((int32_t)(edx_unk + 1) <= (int32_t)gmem<uint32_t>(self + in_esi * 4 + 0x268)) goto L_0079F5F0;
    return 0;
        }
        gmem<uint8_t>(field<uint32_t>(self, 0x62c) + in_esi * 1 + 0x215) = 0;
    return 0;
        L_0079F632:;
        gmem<uint8_t>(field<uint32_t>(self, 0x62c) + in_esi * 1 + 0x215) = 1;
    }
    return 0;
    L_0079F61B:;
}
    }
}
#include "mkdx/ui/clItemSelectScene.h"
