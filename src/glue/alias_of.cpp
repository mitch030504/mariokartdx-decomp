// ---------------------------------------------------------------------------
// alias_of.cpp - reconstructed glue sources, group "alias_of" (9 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/alias_of.h"
namespace mkdx {
    namespace glue {
// 0x0061F520 - alias_of___ftol2_0061F520
// symbol-map: confirmed, cdecl
// single-call wrapper around __ftol2
// @lift 0061F520
// @this ecx
// @branches 1
// @indirect 0
// @calls 008F1A20
uint32_t alias_of___ftol2_0061F520(uint32_t in_eax, uint32_t self, uint32_t a2)
{
    uint32_t t7;
    uint32_t fpu_top = guest_undefined();
    uint32_t v_m8;
    uint32_t _ft0;
    double _fp0;
    double _fp1;
    (void)a2;
    t7 = field<uint32_t>(in_eax, 0x4);
    v_m8 = field<uint32_t>(in_eax, 0x4);
    if ((int32_t)t7 <= 0) {
        return 0;
    }
    _ft0 = fpu_top;
    _fp0 = field<uint32_t>(in_eax, 0x4);
    _fp1 = g_00A17738;
    _fp0 = _fp0 / _fp1;
    _fp0 = _fp0 * _fp1;
    return sub_008F1A20(self);
}
// 0x00648BD0 - alias_of___ftol2_00648BD0
// symbol-map: confirmed, cdecl
// single-call wrapper around __ftol2
// @lift 00648BD0
// @this ecx
// @branches 1
// @indirect 0
// @calls 008F1A20
uint32_t alias_of___ftol2_00648BD0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t a3)
{
    uint32_t fpu_top = guest_undefined();
    uint32_t fpu_sw;
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t c = guest_undefined();
    uint32_t v_m8;
    double _fp0;
    double _fp1;
    (void)a3;
    _ft0 = fpu_top;
    _fp0 = field<uint32_t>(in_eax, 0x330);
    v_m8 = _fp0;
    _fp1 = _fp0;
    fpu_sw = fcompare(_fp1, g_00A176A0);
    if (((uint8_t)((in_eax & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp0 = _fp0 * g_00A17928;
        sub_008F1A20(self);
        gmem<uint32_t>(in_esi) |= c << 1;
        field<uint32_t>(in_esi, 0x4) = c << 1;
        return c << 1;
    }
    _ft0 = _ft0 + 7 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    return in_eax & 0xFFFF0000 | fpu_sw & 0xFFFF;
}
// 0x00657A70 - alias_of___security_check_cookie_00657A70
// symbol-map: confirmed, stdcall, 4 args
// single-call wrapper around __security_check_cookie
// @lift 00657A70
// @this ecx
// @branches 10
// @indirect 0
// @calls 008C68A1
uint32_t alias_of___security_check_cookie_00657A70(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_after_call4 = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t t38;
    uint32_t t39;
    uint32_t __zf__ = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    (void)a0;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x2C + 0x28) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x2C;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x2C + 8) = 0;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x2C + 12) = 0;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x2C + 0x10) = 0;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x2C + 0x14) = 0;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x2C + 0x18) = 0;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x2C + 0x1C) = 0;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x2C + 0x20) = 0;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x2C + 0x24) = 0;
    gmem<uint32_t>(esp_after_call4 + -12 + 0x10) = 4;
    do {
        if (gmem<uint32_t>(esi_unk) == 0) goto L_00657AE1;
        L_00657AD4:;
        if ((ecx_unk & edx_unk) != 0) {
            if (eax_unk + 1 < 0x20) goto L_00657AD4;
            L_00657AE1:;
            L_00657AE3:;
            do {
                if (gmem<uint32_t>(esp_unk + eax_unk * 8 + 0x18) == 0) goto L_00657AFF;
                if (gmem<uint32_t>(esp_unk + eax_unk * 8 + 0x14) == ecx_unk) goto L_00657B09;
            } while (eax_unk + 1 < 4);
        } else {
            goto L_00657AE3;
            L_00657AFF:;
            gmem<uint32_t>(esp_unk + eax_unk * 8 + 0x14) = ecx_unk;
            gmem<uint32_t>(esp_unk + eax_unk * 8 + 0x18) = 1;
            goto L_00657B0D;
            L_00657B09:;
            ++gmem<uint32_t>(esp_unk + eax_unk * 8 + 0x18);
        }
        if (eax_unk > 3) {
            if (eax_unk == 0) goto L_00657B45;
        }
        if (gmem<uint32_t>(esp_unk + eax_unk * 8 + 0x18) > gmem<uint32_t>(esp_unk + eax_unk * 8 + 0x10)) {
            t38 = gmem<uint32_t>(esp_unk + eax_unk * 8 + 12);
            t39 = gmem<uint32_t>(esp_unk + eax_unk * 8 + 0x10);
            gmem<uint32_t>(esp_unk + eax_unk * 8 + 0x14 - 8) = gmem<uint32_t>(esp_unk + eax_unk * 8 + 0x14);
            gmem<uint32_t>(esp_unk + eax_unk * 8 + 0x14 - 4) = gmem<uint32_t>(esp_unk + eax_unk * 8 + 0x14 + 4);
            gmem<uint32_t>(esp_unk + eax_unk * 8 + 0x14) = t38;
            gmem<uint32_t>(esp_unk + eax_unk * 8 + 0x14 + 4) = t39;
        }
        --field<uint32_t>(esp_unk, 0x10);
    } while (!__zf__);
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x34) ^ esp_after_call0 + 12);
    L_00657B0D:;
    L_00657B45:;
}
// 0x00657ACA - alias_of___security_check_cookie_00657ACA
// symbol-map: confirmed, stdcall, 4 args
// single-call wrapper around __security_check_cookie
// @lift 00657ACA
// @branches 10
// @indirect 0
// @calls 008C68A1
uint32_t alias_of___security_check_cookie_00657ACA(uint32_t in_esi, uint32_t in_edi, uint32_t a6, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a12)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t23;
    uint32_t t24;
    uint32_t a3_unk = guest_undefined();
    uint32_t __zf__ = guest_undefined();
    (void)in_esi;
    (void)in_edi;
    (void)a6;
    (void)a4;
    (void)a5;
    do {
        if (gmem<uint32_t>(esi_unk) == 0) goto L_00657AE1;
        L_00657AD4:;
        if ((ecx_unk & edx_unk) != 0) {
            if (eax_unk + edi_unk < 0x20) goto L_00657AD4;
            L_00657AE1:;
            L_00657AE3:;
            do {
                if (gmem<uint32_t>(frame + eax_unk * 8 + 0x18) == 0) goto L_00657AFF;
                if (gmem<uint32_t>(frame + eax_unk * 8 + 0x14) == ecx_unk) goto L_00657B09;
            } while (eax_unk + edi_unk < 4);
        } else {
            goto L_00657AE3;
            L_00657AFF:;
            gmem<uint32_t>(frame + eax_unk * 8 + 0x14) = ecx_unk;
            gmem<uint32_t>(frame + eax_unk * 8 + 0x18) = edi_unk;
            goto L_00657B0D;
            L_00657B09:;
            gmem<uint32_t>(frame + eax_unk * 8 + 0x18) += edi_unk;
        }
        if (eax_unk > 3) {
            if (eax_unk == 0) goto L_00657B45;
        }
        if (gmem<uint32_t>(frame + eax_unk * 8 + 0x18) > gmem<uint32_t>(frame + eax_unk * 8 + 0x10)) {
            t23 = gmem<uint32_t>(frame + eax_unk * 8 + 12);
            t24 = gmem<uint32_t>(frame + eax_unk * 8 + 0x10);
            gmem<uint32_t>(frame + eax_unk * 8 + 0x14 - 8) = gmem<uint32_t>(frame + eax_unk * 8 + 0x14);
            gmem<uint32_t>(frame + eax_unk * 8 + 0x14 - 4) = gmem<uint32_t>(frame + eax_unk * 8 + 0x14 + 4);
            gmem<uint32_t>(frame + eax_unk * 8 + 0x14) = t23;
            gmem<uint32_t>(frame + eax_unk * 8 + 0x14 + 4) = t24;
        }
        a3 = a3_unk - edi_unk;
    } while (!__zf__);
    return sub_008C68A1(a12 ^ frame + 12);
    L_00657B0D:;
    L_00657B45:;
}
// 0x006A09E0 - alias_of___ftol2_006A09E0
// symbol-map: confirmed, stdcall, 4 args
// single-call wrapper around __ftol2
// @lift 006A09E0
// @branches 2
// @indirect 0
// @calls 008F1A20
uint32_t alias_of___ftol2_006A09E0(uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    uint32_t fpu_top = guest_undefined();
    uint32_t r25;
    uint32_t t26;
    uint32_t ecx_unk = guest_undefined();
    uint32_t t28;
    uint32_t t30;
    uint32_t _ft0;
    double _fp0;
    _ft0 = fpu_top;
    _fp0 = a0;
    _fp0 = _fp0 / g_00A17738;
    _fp0 = _fp0 * g_00A179B0;
    r25 = sub_008F1A20(a2);
    if ((int32_t)(gmem<uint32_t>(in_esi) - r25) > (int32_t)field<uint32_t>(in_esi, 0x8)) {
        t26 = field<uint32_t>(in_esi, 0x8);
        gmem<uint32_t>(in_esi) = field<uint32_t>(in_esi, 0x8);
        field<uint8_t>(in_esi, 0xc) = 1;
        return t26;
    }
    if ((int32_t)ecx_unk < (int32_t)field<uint32_t>(in_esi, 0x4)) {
        t28 = field<uint32_t>(in_esi, 0x8);
        gmem<uint32_t>(in_esi) = field<uint32_t>(in_esi, 0x4);
        field<uint8_t>(in_esi, 0xc) = 1;
        return t28;
    }
    t30 = field<uint32_t>(in_esi, 0x8);
    gmem<uint32_t>(in_esi) = ecx_unk;
    field<uint8_t>(in_esi, 0xc) = 1;
    return t30;
}
// 0x006A0A60 - alias_of___ftol2_006A0A60
// symbol-map: confirmed, stdcall, 4 args
// single-call wrapper around __ftol2
// @lift 006A0A60
// @branches 2
// @indirect 0
// @calls 008F1A20
uint32_t alias_of___ftol2_006A0A60(uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    uint32_t fpu_top = guest_undefined();
    uint32_t r22;
    uint32_t eax_unk = guest_undefined();
    uint32_t _ft0;
    double _fp0;
    _ft0 = fpu_top;
    _fp0 = a0;
    _fp0 = _fp0 * g_00A179B0;
    r22 = sub_008F1A20(a2);
    if ((int32_t)r22 > (int32_t)field<uint32_t>(in_esi, 0x8)) {
        gmem<uint32_t>(in_esi) = field<uint32_t>(in_esi, 0x8);
        field<uint8_t>(in_esi, 0xc) = 0;
    return guest_undefined();
    }
    if ((int32_t)eax_unk < (int32_t)field<uint32_t>(in_esi, 0x4)) {
        gmem<uint32_t>(in_esi) = field<uint32_t>(in_esi, 0x4);
        field<uint8_t>(in_esi, 0xc) = 0;
    return guest_undefined();
    }
    gmem<uint32_t>(in_esi) = eax_unk;
    field<uint8_t>(in_esi, 0xc) = 0;
    return guest_undefined();
}
// 0x0074D32D - alias_of___security_check_cookie_0074D32D
// symbol-map: confirmed, stdcall, 4 args
// single-call wrapper around __security_check_cookie
// @lift 0074D32D
// @branches 0
// @indirect 1
// @calls 008C68A1
uint32_t alias_of___security_check_cookie_0074D32D(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t g_exceptionList;
    (void)in_ebx;
    (void)in_esi;
    --g_00EAF02C;
    invoke(in_edi);
    g_exceptionList = field<uint32_t>(a2, 0xfffffff4);
    return sub_008C68A1(field<uint32_t>(a2, 0xfffffff0) ^ a2);
}
// 0x0076BAE0 - alias_of___ArrayConstruct_0076BAE0
// symbol-map: confirmed, thiscall
// single-call wrapper around __ArrayConstruct
// @lift 0076BAE0
// @this ecx
// @branches 0
// @indirect 0
// @calls 008C6920
uint32_t alias_of___ArrayConstruct_0076BAE0(uint32_t self, uint32_t in_esi)
{
    double _fp0;
    _fp0 = 0.0;
    field<uint32_t>(self, 0x3c) = f2u(_fp0);
    field<uint32_t>(self, 0x38) = f2u(_fp0);
    field<uint32_t>(self, 0x34) = f2u(_fp0);
    field<uint32_t>(self, 0x30) = f2u(_fp0);
    field<uint32_t>(self, 0x2c) = f2u(_fp0);
    field<uint32_t>(self, 0x28) = f2u(_fp0);
    field<uint32_t>(self, 0x24) = f2u(_fp0);
    field<uint32_t>(self, 0x20) = f2u(_fp0);
    field<uint32_t>(self, 0x1c) = f2u(_fp0);
    field<uint32_t>(self, 0x18) = f2u(_fp0);
    field<uint32_t>(self, 0x14) = f2u(_fp0);
    field<uint32_t>(self, 0x10) = f2u(_fp0);
    field<uint32_t>(self, 0xc) = f2u(_fp0);
    field<uint32_t>(self, 0x8) = f2u(_fp0);
    field<uint32_t>(self, 0x4) = f2u(_fp0);
    gmem<uint32_t>(self) = f2u(_fp0);
    sub_008C6920(self, self + 0x48, 12, 2, 0x431230, 0x625D90, in_esi);
    return self;
}
// 0x00786ED0 - alias_of___ftol2_00786ED0
// symbol-map: confirmed, cdecl
// single-call wrapper around __ftol2
// @lift 00786ED0
// @branches 1
// @indirect 0
// @calls 008F1A20
uint32_t alias_of___ftol2_00786ED0(uint32_t in_esi)
{
    uint32_t fpu_top = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t _ft0;
    double _fp0;
    _ft0 = fpu_top;
    _fp0 = field<uint32_t>(in_esi, 0x84);
    _fp0 = _fp0 / g_00A17738;
    _fp0 = _fp0 - g_00A177D8;
    sub_008F1A20();
    if ((int32_t)field<uint32_t>(in_esi, 0x7c) < 0) {
        return 0;
    }
    return ecx_unk;
}
    }
}
