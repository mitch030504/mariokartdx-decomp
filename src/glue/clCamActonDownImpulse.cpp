// ---------------------------------------------------------------------------
// clCamActonDownImpulse.cpp - reconstructed glue sources, group "clCamActonDownImpulse" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clCamActonDownImpulse.h"
namespace mkdx {
    namespace glue {
// 0x0061C790 - clCamActonDownImpulse__dtor_delete_009BC580
// symbol-map: class clCamActonDownImpulse, confirmed, thiscall, 8 args
// vtable slot 1 of clCamActonDownImpulse (RTTI vftable 0x9bc580)
// @lift 0061C790
// @this ecx
// @branches 23
// @indirect 0
// @calls 008F1A20, 008F1BFA, 00837FE0, 004188E0, 00837CA0, 00410140, 008C68A1
uint32_t clCamActonDownImpulse__dtor_delete_009BC580(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1)
{
    uint32_t fpu_top = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_after_call24 = guest_undefined();
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t fpu_sw;
    uint32_t esp_unk = guest_undefined();
    uint32_t r94;
    uint32_t esp_after_call25 = guest_undefined();
    uint32_t esp_after_call26 = guest_undefined();
    uint32_t r95;
    uint32_t __df__ = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t _cb = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t esp_after_call27 = guest_undefined();
    uint32_t esp_after_call28 = guest_undefined();
    uint32_t t103;
    uint32_t r102;
    uint32_t r110;
    uint32_t esp_after_call30 = guest_undefined();
    uint32_t esp_after_call31 = guest_undefined();
    uint32_t t116;
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp4;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    _ft0 = fpu_top;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x104 + 0x100) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x104;
    _fp0 = a1;
    _fp0 = _fp0 + field<uint32_t>(self, 0x4);
    gmem<uint32_t>(esp_after_call24 + -8 + 0x24) = f2u(_fp0);
    _fp1 = gmem<uint32_t>(esp_after_call24 + -12 + 0x28);
    gmem<uint32_t>(esp_after_call24 + -12 + 0x18) = a0;
    field<uint32_t>(self, 0x4) = f2u(_fp1);
    gmem<uint8_t>(esp_after_call24 + -12 + 0x13) = 0;
    if (field<uint32_t>(self, 0x8) != 0) {
        _ft0 = _ft0 + 7 & 7;
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp0 = field<uint32_t>(self, 0xc);
        _fp0 = g_00A17F70 - _fp0;
        _fp0 = _fp0 * g_00A17AE8;
        _fp0 = _fp0 + field<uint32_t>(self, 0xc);
        field<uint32_t>(self, 0xc) = f2u(_fp0);
        fpu_sw = fcompare(_fp1, g_00A18090);
        if (((uint8_t)(((g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x104) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_0061C878;
        _fp0 = 0.0;
        field<uint32_t>(self, 0x8) = 1;
        field<uint32_t>(self, 0x4) = f2u(_fp0);
    } else {
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp1 = _fp0;
        _fp2 = g_00A17D50;
        _fp3 = _fp2;
        _fp1 = _fp3 - _fp1;
        _fp1 = _fp1 / _fp2;
        field<uint32_t>(esp_unk, 0x2c) = f2u(_fp1);
        r94 = sub_008F1A20(self);
        _ft0 = _ft0 + 7 & 7;
        gmem<uint32_t>(esp_after_call25 + 0x14) = r94 & 7;
        _fp0 = gmem<uint32_t>(esp_after_call25 + 0x14);
        _fp0 = _fp0 * g_00A178E8;
        _fp0 = _fp0 * g_00A17890;
        gmem<uint32_t>(esp_after_call25 + 0x14) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call25 + 0x14);
        r95 = sub_008F1BFA();
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(esp_after_call26 + 0x14) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call26 + 0x14);
        _fp2 = gmem<uint32_t>(esp_after_call26 + 0x2C);
        _fp3 = g_00A18338;
        _fp3 = _fp3 * _fp2;
        _fp1 = _fp1 * _fp3;
        _fp2 = _fp2 * g_00A17F70;
        _fp1 = _fp1 + _fp2;
        field<uint32_t>(self, 0xc) = f2u(_fp1);
        _fp4 = gmem<uint32_t>(esp_after_call26 + 0x28);
        fpu_sw = fcompare(_fp4, g_00A17D50);
        if (((uint8_t)((r95 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_0061C878;
        field<uint8_t>(esp_unk, 0x13) = 1;
    }
    _fp0 = field<uint32_t>(self, 0xc);
    if (!__df__) {
        if (_n) {
            if (esp_unk + 0x88 - a0 >= _cb && a0 - (esp_unk + 0x88) >= _cb) {
                guest_memcpy(esp_unk + 0x88, a0, _cb);
            }
            __l_loop99:;
            if (_n) {
                gmem<uint32_t>(esp_unk + 0x88 + _cb) = gmem<uint32_t>(a0 + _cb);
                goto __l_loop99;
            }
        }
    }
    __l_loop100:;
    if (0) {
        gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
        goto __l_loop100;
    }
    gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
    sub_00837FE0(ecx_unk);
    r102 = sub_004188E0(gmem<uint32_t>(esp_after_call27 + 0x1C), esp_after_call0 + -4 + 0x4C);
    _fp0 = 0.0;
    t103 = gmem<uint32_t>(esp_after_call27 + 0x1C);
    gmem<uint32_t>(esp_after_call28 + 0x1C) = f2u(_fp0);
    _fp1 = g_009926E4;
    gmem<uint32_t>(esp_after_call28 + 0x20) = f2u(_fp1);
    if (!__df__) {
        if (_n) {
            if (t103 - r102 >= _cb && r102 - t103 >= _cb) {
                guest_memcpy(t103, r102, _cb);
            }
            __l_loop107:;
            if (_n) {
                gmem<uint32_t>(t103 + _cb) = gmem<uint32_t>(r102 + _cb);
                goto __l_loop107;
            }
        }
    }
    __l_loop108:;
    if (0) {
        gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
        goto __l_loop108;
    }
    gmem<uint32_t>(esp_after_call28 + 0x24) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call28 + 0x18) = r102;
    sub_00837CA0(esp_after_call28 + 0x88, esp_after_call28 + 0x88);
    r110 = sub_00837CA0(t103);
    sub_00410140(r110, esp_after_call30 + 0x3C);
    _fp0 = gmem<uint32_t>(esp_after_call31 + 0x1C);
    if (!__df__) {
        if (_n) {
            if (esp_after_call31 + 0x48 - gmem<uint32_t>(esp_after_call31 + 0x18) >= _cb && gmem<uint32_t>(esp_after_call31 + 0x18) - (esp_after_call31 + 0x48) >= _cb) {
                t116 = gmem<uint32_t>(esp_after_call31 + 0x18);
                guest_memcpy(esp_after_call31 + 0x48, gmem<uint32_t>(esp_after_call31 + 0x18), _cb);
            }
            __l_loop117:;
            if (_n) {
                gmem<uint32_t>(esp_after_call31 + 0x48 + _cb) = gmem<uint32_t>(t116 + _cb);
                goto __l_loop117;
            }
        }
    }
    __l_loop118:;
    if (0) {
        gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
        goto __l_loop118;
    }
    _fp0 = _fp0 + gmem<uint32_t>(esp_after_call31 + 0x78);
    gmem<uint32_t>(esp_after_call31 + 0x78) = f2u(_fp0);
    _fp1 = gmem<uint32_t>(esp_after_call31 + 0x20);
    _fp1 = _fp1 + gmem<uint32_t>(esp_after_call31 + 0x7C);
    gmem<uint32_t>(esp_after_call31 + 0x7C) = f2u(_fp1);
    _fp2 = gmem<uint32_t>(esp_after_call31 + 0x24);
    _fp2 = _fp2 + gmem<uint32_t>(esp_after_call31 + 0x80);
    gmem<uint32_t>(esp_after_call31 + 0x80) = f2u(_fp2);
    if (!__df__) {
        if (_n) {
            if (t103 - (esp_after_call31 + 0x48) >= _cb && esp_after_call31 + 0x48 - t103 >= _cb) {
                guest_memcpy(t103, esp_after_call31 + 0x48, _cb);
            }
            __l_loop122:;
            if (_n) {
                gmem<uint32_t>(t103 + _cb) = gmem<uint32_t>(esp_after_call31 + 0x48 + _cb);
                goto __l_loop122;
            }
        }
    }
    __l_loop123:;
    if (0) {
        gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
        goto __l_loop123;
    }
    return sub_008C68A1(gmem<uint32_t>(esp_after_call31 + 0x10C) ^ esp_after_call31 + 12);
    L_0061C878:;
}
    }
}
