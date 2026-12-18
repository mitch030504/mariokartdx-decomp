// ---------------------------------------------------------------------------
// draw.cpp - reconstructed glue sources, group "draw" (10 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/draw.h"
namespace mkdx {
    namespace glue {
// 0x006118C0 - draw_object_any_active_006118C0
// symbol-map: likely
// Returns true when any of the three draw objects at arg+8..+0x10 has an active child (virtual
//   +0x20 non-zero) or an element in its +0x110 array whose virtual +8 predicate is true.
// @lift 006118C0
// @this ecx
// @branches 9
// @indirect 2
uint32_t draw_object_any_active_006118C0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t ebx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t r10;
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t r11;
    uint32_t v_m8_unk = guest_undefined();
    uint32_t t12;
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    (void)a0;
    v_m8 = 0;
    L_006118D4:;
    if (gmem<uint32_t>(gmem<uint32_t>(ebx_unk) + 0x108) != 0) {
        if (gmem<uint32_t>(eax_unk) == 0) goto L_0061194D;
        r10 = invoke(gmem<uint32_t>(gmem<uint32_t>(eax_unk) + 0x20));
        if (r10 != 0) goto L_0061194D;
        if (field<uint32_t>(esi_unk, 0x110) != eax_unk) {
            if (field<uint32_t>(esi_unk, 0x120) <= 0) goto L_00611933;
            goto L_00611910;
            do {
                if (gmem<uint32_t>(field<uint32_t>(esi_unk, 0x110) + edi_unk * 4) != 0) {
                    r11 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(ecx_unk + edi_unk * 4)) + 8));
                    if ((uint8_t)r11 != 0) goto L_0061194D;
                }
            } while (edi_unk + 1 < field<uint32_t>(esi_unk, 0x120));
        }
        t12 = v_m8_unk + 1;
        v_m8 = v_m8_unk + 1;
        if ((int32_t)t12 < 3) goto L_006118D4;
        return eax_unk & 0xFFFFFF00;
    }
    return eax_unk & 0xFFFFFF00 | 1;
    L_00611910:;
    L_00611933:;
    L_0061194D:;
}
// 0x00620940 - draw_kart_helper_00620940
// symbol-map: likely
// Draw-kart helper: drives the kart draw object member.
// @lift 00620940
// @branches 7
// @indirect 0
// @calls 00676D10, 00678060, 00684AC0
uint32_t draw_kart_helper_00620940(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t r21;
    uint32_t eax_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t r24;
    uint32_t r25;
    uint32_t edi_unk = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    if (in_eax >= 0) {
        if ((int32_t)in_eax < 0x21) {
            if (gmem<uint32_t>(a0 + (in_eax + in_eax * 8) * 4 + 0x650) == 0) goto L_0062096D;
            r21 = sub_00676D10();
            return r21 & 0xFFFFFF00 | (uint8_t)r21 != 0 & 0xFF;
        }
        return eax_unk & 0xFFFFFF00;
    }
    do {
        if (gmem<uint32_t>(ebx_unk) != 0) {
            field<uint32_t>(ebp_unk, 0x8) = field<uint32_t>(eax_unk, 0x4);
            r24 = sub_00678060();
            if ((uint8_t)r24 == 0) goto L_006209B9;
            r25 = sub_00684AC0(field<uint32_t>(ebp_unk, 0x8));
            if ((uint8_t)r25 == 0) goto L_006209B9;
        }
    } while ((int32_t)(edi_unk + 1) < 0x21);
    return eax_unk & 0xFFFFFF00 | 1;
    L_006209B9:;
    return eax_unk & 0xFFFFFF00;
    L_0062096D:;
}
// 0x00677380 - draw_obj_create_00677380
// symbol-map: likely
// Allocates a draw object and initialises it from names.
// @lift 00677380
// @this ecx
// @branches 4
// @indirect 1
// @calls 00830CA0, 00847AC0
uint32_t draw_obj_create_00677380(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t r16;
    uint32_t eax_unk = guest_undefined();
    uint32_t r18;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    if (gmem<uint32_t>(a0) == 0) {
        r16 = sub_00830CA0(0x228);
        if (r16 == 0) {
            gmem<uint32_t>(eax_unk) = 0;
            field<uint32_t>(eax_unk, 0x4) = 0;
            field<uint32_t>(eax_unk, 0x8) = 0;
            field<uint32_t>(eax_unk, 0xc) = 0;
            field<uint16_t>(eax_unk, 0x18) = 1;
            field<uint32_t>(eax_unk, 0x1c) = 0;
        }
        gmem<uint32_t>(a0) = eax_unk;
        sub_00847AC0(gmem<uint32_t>(in_eax), gmem<uint32_t>(in_eax), field<uint32_t>(in_eax, 0x4), 0x46, 0, a2, 0);
        field<uint8_t>(a0, 0x8) = 0;
        if (field<uint32_t>(in_eax, 0x8) != 0) {
            if (gmem<uint32_t>(a1) != 0) {
                r18 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(a1)) + 0x58), field<uint32_t>(in_eax, 0x8));
                field<uint32_t>(a0, 0xc) = r18;
                return r18;
            }
            field<uint32_t>(a0, 0xc) = eax_unk | 0xFFFFFFFF;
            return eax_unk | 0xFFFFFFFF;
        }
        field<uint32_t>(a0, 0xc) = 0;
    }
    return guest_undefined();
}
// 0x006A1000 - draw_obj_create_006A1000
// symbol-map: likely
// Allocates a draw object and initialises it from names.
// @lift 006A1000
// @branches 2
// @indirect 0
// @calls 00830CA0, 00847AC0
uint32_t draw_obj_create_006A1000(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t r10;
    uint32_t eax_unk = guest_undefined();
    r10 = sub_00830CA0(0x228, in_esi, in_ebx, a4);
    if (r10 == 0) {
        gmem<uint32_t>(eax_unk) = 0;
        field<uint32_t>(eax_unk, 0x4) = 0;
        field<uint32_t>(eax_unk, 0x8) = 0;
        field<uint32_t>(eax_unk, 0xc) = 0;
        field<uint16_t>(eax_unk, 0x18) = 1;
        field<uint32_t>(eax_unk, 0x1c) = 0;
    }
    field<uint32_t>(in_edi, 0x38) = eax_unk;
    sub_00847AC0(a0, a0, 0, 4, 0, 1, 0);
    if (field<uint32_t>(in_edi, 0x38) != 0) {
        field<uint32_t>(field<uint32_t>(in_edi, 0x38), 0x134) = 2;
    }
    return guest_undefined();
}
// 0x0076DD40 - draw_obj_create_0076DD40
// symbol-map: likely
// allocates a 0x228-byte draw object and initialises it
// @lift 0076DD40
// @branches 2
// @indirect 0
// @calls 00830CA0, 00847AC0
uint32_t draw_obj_create_0076DD40(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t r10;
    uint32_t eax_unk = guest_undefined();
    r10 = sub_00830CA0(0x228, in_esi, in_ebx, a4);
    if (r10 == 0) {
        gmem<uint32_t>(eax_unk) = 0;
        field<uint32_t>(eax_unk, 0x4) = 0;
        field<uint32_t>(eax_unk, 0x8) = 0;
        field<uint32_t>(eax_unk, 0xc) = 0;
        field<uint16_t>(eax_unk, 0x18) = 1;
        field<uint32_t>(eax_unk, 0x1c) = 0;
    }
    field<uint32_t>(in_edi, 0x38) = eax_unk;
    sub_00847AC0(a0, a0, 0, 0x1004, 0, 1, 0);
    if (field<uint32_t>(in_edi, 0x38) != 0) {
        field<uint32_t>(field<uint32_t>(in_edi, 0x38), 0x134) = 2;
    }
    return guest_undefined();
}
// 0x0076DE10 - draw_obj_transform_apply_38_0076DE10
// symbol-map: likely
// Applies the transform entry at this+0x38 to a matrix and pushes the result into three child
//   objects, then marks the object dirty.
// @lift 0076DE10
// @branches 5
// @indirect 5
// @calls 004188E0, 008C68A1
uint32_t draw_obj_transform_apply_38_0076DE10(uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t35;
    uint32_t t36 = guest_undefined();
    uint32_t r37;
    uint32_t ebp_unk = guest_undefined();
    uint32_t v_m8;
    uint32_t v_m54;
    uint32_t v_m58;
    uint32_t v_m5C;
    uint32_t v_m60;
    uint32_t v_m68;
    uint32_t v_m6C;
    uint32_t v_m70;
    uint32_t v_m74;
    uint32_t v_m7C;
    uint32_t v_m80;
    uint32_t v_m84;
    uint32_t v_m88;
    uint32_t v_m50;
    uint32_t v_m64;
    uint32_t v_m78;
    uint32_t v_m8C;
    double _fp0;
    double _fp1;
    double _fp2;
    (void)in_esi;
    (void)a2;
    v_m8 = g_00A57ABC ^ frame;
    if (field<uint32_t>(in_edi, 0x38) != 0) {
        if (field<uint8_t>(in_edi, 0x44) == 1) goto L_0076DEEB;
        _fp0 = 0.0;
        t35 = field<uint32_t>(in_edi, 0x38);
        v_m54 = _fp0;
        v_m58 = _fp0;
        v_m5C = _fp0;
        v_m60 = _fp0;
        v_m68 = _fp0;
        v_m6C = _fp0;
        v_m70 = _fp0;
        v_m74 = _fp0;
        v_m7C = _fp0;
        v_m80 = _fp0;
        v_m84 = _fp0;
        v_m88 = _fp0;
        _fp1 = 1.0;
        v_m50 = _fp1;
        v_m64 = _fp1;
        v_m78 = _fp1;
        _fp2 = g_00992668;
        v_m8C = _fp2;
        r37 = invoke(t36);
        sub_004188E0(frame - 0x88, r37);
        if (field<uint32_t>(in_edi, 0x38) != 0) {
            invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x38), 0xe8), frame - 0x48);
        }
        if (field<uint32_t>(field<uint32_t>(in_edi, 0x38), 0x4) != 0) {
            invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x38), 0x4), 0xe8), frame - 0x48);
        }
        if (field<uint32_t>(field<uint32_t>(in_edi, 0x38), 0x8) != 0) {
            invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x38), 0x8), 0x5c), frame - 0x48);
        }
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x38), 0x130), 1);
        field<uint8_t>(in_edi, 0x44) = 1;
    }
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
    L_0076DEEB:;
}
// 0x0076EB60 - draw_obj_create_0076EB60
// symbol-map: likely
// allocates a 0x228-byte draw object and initialises it
// @lift 0076EB60
// @branches 2
// @indirect 0
// @calls 00830CA0, 00847AC0
uint32_t draw_obj_create_0076EB60(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t r10;
    uint32_t eax_unk = guest_undefined();
    r10 = sub_00830CA0(0x228, in_esi, in_ebx, a4);
    if (r10 == 0) {
        gmem<uint32_t>(eax_unk) = 0;
        field<uint32_t>(eax_unk, 0x4) = 0;
        field<uint32_t>(eax_unk, 0x8) = 0;
        field<uint32_t>(eax_unk, 0xc) = 0;
        field<uint16_t>(eax_unk, 0x18) = 1;
        field<uint32_t>(eax_unk, 0x1c) = 0;
    }
    field<uint32_t>(in_edi, 0x3c) = eax_unk;
    sub_00847AC0(a0, a0, 0, 4, 0, 1, 0);
    if (field<uint32_t>(in_edi, 0x3c) != 0) {
        field<uint32_t>(field<uint32_t>(in_edi, 0x3c), 0x134) = 2;
    }
    return guest_undefined();
}
// 0x0076EBC0 - draw_obj_transform_apply_3c_0076EBC0
// symbol-map: likely
// Same transform flush as 0x76DE10 but for the entry at this+0x3C.
// @lift 0076EBC0
// @branches 5
// @indirect 5
// @calls 004188E0, 008C68A1
uint32_t draw_obj_transform_apply_3c_0076EBC0(uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t35;
    uint32_t t36 = guest_undefined();
    uint32_t r37;
    uint32_t ebp_unk = guest_undefined();
    uint32_t v_m8;
    uint32_t v_m54;
    uint32_t v_m58;
    uint32_t v_m5C;
    uint32_t v_m60;
    uint32_t v_m68;
    uint32_t v_m6C;
    uint32_t v_m70;
    uint32_t v_m74;
    uint32_t v_m7C;
    uint32_t v_m80;
    uint32_t v_m84;
    uint32_t v_m88;
    uint32_t v_m50;
    uint32_t v_m64;
    uint32_t v_m78;
    uint32_t v_m8C;
    double _fp0;
    double _fp1;
    double _fp2;
    (void)in_esi;
    (void)a2;
    v_m8 = g_00A57ABC ^ frame;
    if (field<uint32_t>(in_edi, 0x3c) != 0) {
        if (field<uint8_t>(in_edi, 0x44) == 1) goto L_0076EC9B;
        _fp0 = 0.0;
        t35 = field<uint32_t>(in_edi, 0x3c);
        v_m54 = _fp0;
        v_m58 = _fp0;
        v_m5C = _fp0;
        v_m60 = _fp0;
        v_m68 = _fp0;
        v_m6C = _fp0;
        v_m70 = _fp0;
        v_m74 = _fp0;
        v_m7C = _fp0;
        v_m80 = _fp0;
        v_m84 = _fp0;
        v_m88 = _fp0;
        _fp1 = 1.0;
        v_m50 = _fp1;
        v_m64 = _fp1;
        v_m78 = _fp1;
        _fp2 = g_00992668;
        v_m8C = _fp2;
        r37 = invoke(t36);
        sub_004188E0(frame - 0x88, r37);
        if (field<uint32_t>(in_edi, 0x3c) != 0) {
            invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x3c), 0xe8), frame - 0x48);
        }
        if (field<uint32_t>(field<uint32_t>(in_edi, 0x3c), 0x4) != 0) {
            invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x3c), 0x4), 0xe8), frame - 0x48);
        }
        if (field<uint32_t>(field<uint32_t>(in_edi, 0x3c), 0x8) != 0) {
            invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x3c), 0x8), 0x5c), frame - 0x48);
        }
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x3c), 0x130), 1);
        field<uint8_t>(in_edi, 0x44) = 1;
    }
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
    L_0076EC9B:;
}
// 0x00847D10 - draw_obj_set_float_param_00847D10
// symbol-map: likely
// Applies one float parameter to a draw object and two of its children through their vtable
//   setters.
// @lift 00847D10
// @branches 5
// @indirect 3
uint32_t draw_obj_set_float_param_00847D10(uint32_t in_esi, uint32_t a3, uint32_t a0, uint32_t a1)
{
    double _fp0;
    uint32_t t26;
    uint32_t t27 = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t30;
    uint32_t t31 = guest_undefined();
    uint32_t t34;
    uint32_t t35 = guest_undefined();
    uint32_t v_mC;
    (void)a3;
    if (field<uint8_t>(in_esi, 0x19) != 0) {
        if (a1 == 0) goto L_00847D38;
        if (field<uint32_t>(in_esi, 0x8) == 0) goto L_00847D38;
        _fp0 = a0;
        t26 = field<uint32_t>(in_esi, 0x8);
        v_mC = _fp0;
        invoke(t27, field<uint32_t>(in_esi, 0x8), 0);
    }
    if (gmem<uint32_t>(in_esi) != 0) {
        _fp0 = field<uint32_t>(ebp_unk, 0x8);
        t30 = gmem<uint32_t>(in_esi);
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
        invoke(t31, gmem<uint32_t>(in_esi));
    }
    if (field<uint32_t>(in_esi, 0x4) != 0) {
        _fp0 = field<uint32_t>(ebp_unk, 0x8);
        t34 = field<uint32_t>(in_esi, 0x4);
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
        invoke(t35, field<uint32_t>(in_esi, 0x4));
    }
    return guest_undefined();
    L_00847D38:;
}
// 0x008A8340 - draw_primitive_count_008A8340
// symbol-map: likely
// Accumulates draw statistics for one primitive batch: adds the vertex count to 0xEC38AC and
//   converts the index count to primitives by topology (point/line/list/strip/fan cases) into
//   0xEC38B0.
// @lift 008A8340
// @branches 8
// @indirect 3
uint32_t draw_primitive_count_008A8340(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1)
{
    uint32_t _jt;
    uint32_t c = guest_undefined();
    int64_t _p = guest_undefined();
    invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EC337C) + 0x48), g_00EC337C, a0, in_esi, in_ebx, a3);
    invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EC337C) + 0x20), g_00EC337C, in_edi, 0, 0);
    g_00EC38AC += a1;
    if (a0 - 1 <= 12) {
        _jt = gmem<uint32_t>((a0 - 1) * 4 + 0x8A83EC);
        if (_jt != 0x8A837E) {
            if (_jt == 0x8A8388) goto L_008A8388;
            if (_jt == 0x8A8399) goto L_008A8399;
            if (_jt == 0x8A83A6) goto L_008A83A6;
            if (_jt == 0x8A83BE) goto L_008A83BE;
            if (_jt == 0x8A83CB) goto L_008A83CB;
            if (_jt == 0x8A83E0) goto L_008A83E0;
    return invoke(_jt, a0, a1);
        }
        g_00EC38B0 += in_edi;
    return guest_undefined();
        L_008A8388:;
        g_00EC38B0 += (int32_t)c >> in_edi - (in_edi & 0x80000000 ? 0xFFFFFFFF : 0);
        return (int32_t)c >> in_edi - (in_edi & 0x80000000 ? 0xFFFFFFFF : 0);
        L_008A8399:;
        g_00EC38B0 += in_edi - 1;
        return in_edi - 1;
        L_008A83A6:;
        g_00EC38B0 += (c >> (_p >> 0x20)) + (_p >> 0x20);
        return (c >> (_p >> 0x20)) + (_p >> 0x20);
        L_008A83BE:;
        g_00EC38B0 += in_edi - 2;
        return in_edi - 2;
        L_008A83CB:;
        g_00EC38B0 += (int32_t)c >> in_edi + ((in_edi & 0x80000000 ? 0xFFFFFFFF : 0) & 3);
        return (int32_t)c >> in_edi + ((in_edi & 0x80000000 ? 0xFFFFFFFF : 0) & 3);
    }
    g_00EC38B0 = g_00EC38B0;
    return 0;
    L_008A83E0:;
}
    }
}
