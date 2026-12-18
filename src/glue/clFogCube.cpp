// ---------------------------------------------------------------------------
// clFogCube.cpp - reconstructed glue sources, group "clFogCube" (11 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clFogCube.h"
#include "mkdx/glue/length_error.h"
#include "mkdx/glue/map.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x0068D8E0 - clFogCube__helper_0068D8E0
// symbol-map: class clFogCube, likely, stdcall, 4 args
// helper used only by clFogCube methods (1/1 named callers)
// @lift 0068D8E0
// @branches 1
// @indirect 0
// @calls 0084D1B0, 008B2BC6
uint32_t sub_0068D8E0(uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t t15;
    (void)a0;
    sub_0084D1B0(field<uint32_t>(field<uint32_t>(in_edi, 0x40), 0x4), field<uint32_t>(in_edi, 0x40), field<uint32_t>(field<uint32_t>(in_edi, 0x40), 0x4), frame + 8, in_esi, a1);
    if (0x3FFFFFFE - field<uint32_t>(in_edi, 0x44) < 1) {
        sub_008B2BC6(field<uint32_t>(in_edi, 0x44), guest_undefined(), guest_undefined(), 0x99C778);
    }
    t15 = field<uint32_t>(in_edi, 0x40);
    field<uint32_t>(in_edi, 0x44) = ecx_unk + 1;
    field<uint32_t>(t15, 0x4) = eax_unk;
    field<uint32_t>(eax_unk, 0x4) = eax_unk;
    return guest_undefined();
}
// 0x0068D960 - clFogCube__helper_0068D960
// symbol-map: class clFogCube, likely, cdecl
// helper used only by clFogCube methods (1/1 named callers)
// @lift 0068D960
// @branches 6
// @indirect 3
uint32_t sub_0068D960(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t edi_unk = guest_undefined();
    uint32_t t24;
    uint32_t eax_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    (void)in_ebx;
    (void)in_edi;
    if (field<uint32_t>(in_esi, 0x44) == 0) {
        if (field<uint32_t>(in_esi, 0x40) == field<uint32_t>(in_esi, 0x40)) goto L_0068D999;
        do {
            if (field<uint32_t>(edi_unk, 0x8) != 0) {
                free();
                field<uint32_t>(edi_unk, 0x8) = 0;
            }
        } while (gmem<uint32_t>(edi_unk) != field<uint32_t>(in_esi, 0x40));
    }
    t24 = field<uint32_t>(in_esi, 0x40);
    field<uint32_t>(in_esi, 0x40) = field<uint32_t>(in_esi, 0x40);
    field<uint32_t>(field<uint32_t>(in_esi, 0x40), 0x4) = field<uint32_t>(in_esi, 0x40);
    field<uint32_t>(in_esi, 0x44) = 0;
    if (t24 != field<uint32_t>(in_esi, 0x40)) {
        do {
            free();
        } while (gmem<uint32_t>(eax_unk) != field<uint32_t>(in_esi, 0x40));
    }
    g_00EAF02C = ebx_unk - 1;
    return free();
    L_0068D999:;
}
// 0x0068DC40 - clFogCube__helper_0068DC40
// symbol-map: class clFogCube, likely, thiscall, 4 args
// helper used only by clFogCube methods (1/1 named callers)
// @lift 0068DC40
// @this ecx
// @branches 0
// @indirect 0
// @calls 00837AF0, 00837A60, 005E3EB0, 00837340, 00837CA0
uint32_t sub_0068DC40(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t v_m20 = guest_undefined();
    uint32_t v_m1C = guest_undefined();
    uint32_t v_m18 = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r13;
    uint32_t v_mC;
    uint32_t v_m14;
    uint32_t v_m10;
    uint32_t v_m28;
    uint32_t v_m2C;
    uint32_t v_m30;
    uint32_t v_m34;
    uint32_t v_m3C;
    uint32_t v_m40;
    uint32_t v_m44;
    uint32_t v_m48;
    uint32_t v_m50;
    uint32_t v_m54;
    uint32_t v_m58;
    uint32_t v_m5C;
    uint32_t v_m24;
    uint32_t v_m60;
    uint32_t v_m4C;
    uint32_t v_m38;
    double _fp1;
    double _fp2;
    double _fp0;
    double _fp3;
    double _fp4;
    double _fp5;
    double _fp6;
    double _fp7;
    double _fp8;
    (void)a2;
    sub_00837AF0(self, in_edi, in_esi, in_ebx);
    sub_00837A60(self);
    _fp0 = v_m20;
    _fp1 = 1.0;
    _fp2 = _fp1;
    _fp0 = _fp2 / _fp0;
    v_mC = _fp0;
    _fp3 = v_m1C;
    _fp3 = _fp1 / _fp3;
    v_m14 = _fp3;
    _fp1 = _fp1 / v_m18;
    v_m10 = _fp1;
    _fp4 = 0.0;
    v_m28 = _fp4;
    v_m2C = _fp4;
    v_m30 = _fp4;
    v_m34 = _fp4;
    v_m3C = _fp4;
    v_m40 = _fp4;
    v_m44 = _fp4;
    v_m48 = _fp4;
    v_m50 = _fp4;
    v_m54 = _fp4;
    v_m58 = _fp4;
    v_m5C = _fp4;
    _fp5 = 1.0;
    v_m24 = _fp5;
    _fp6 = _fp0;
    v_m60 = _fp6;
    _fp7 = _fp3;
    v_m4C = _fp7;
    _fp8 = _fp1;
    v_m38 = _fp8;
    sub_005E3EB0(frame - 0x5C);
    sub_00837340();
    _fp0 = field<uint32_t>(self, 0x30);
    _fp0 = -_fp0;
    v_m10 = _fp0;
    _fp1 = field<uint32_t>(self, 0x34);
    _fp1 = -_fp1;
    v_m14 = _fp1;
    _fp2 = field<uint32_t>(self, 0x38);
    _fp2 = -_fp2;
    v_mC = _fp2;
    _fp3 = _fp0;
    _fp3 = _fp3 / v_m20;
    v_m10 = _fp3;
    _fp4 = _fp1;
    _fp4 = _fp4 / v_m1C;
    v_m14 = _fp4;
    _fp5 = _fp2;
    _fp5 = _fp5 / v_m18;
    v_mC = _fp5;
    _fp6 = _fp3;
    gmem<uint32_t>(a0) = f2u(_fp6);
    _fp7 = _fp4;
    field<uint32_t>(a0, 0x4) = f2u(_fp7);
    _fp8 = _fp5;
    field<uint32_t>(a0, 0x8) = f2u(_fp8);
    r13 = sub_00837CA0(frame - 0x5C);
    gmem<uint32_t>(a0) = gmem<uint32_t>(r13);
    field<uint32_t>(a0, 0x4) = field<uint32_t>(r13, 0x4);
    field<uint32_t>(a0, 0x8) = field<uint32_t>(r13, 0x8);
    return a0;
}
// 0x0068E0B0 - clFogCube__vtable_init_0068E0B0
// symbol-map: class clFogCube, confirmed, stdcall, 4 args
// installs the clFogCube vtable 0x9d7178 (constructor/destructor)
// @lift 0068E0B0
// @branches 93
// @indirect 2
// @calls 008C6F7E, 0068FE90, 0068FB90, 00690080, 0068E800, 0068F670, 00830CA0, 0068D8E0, 0084D1B0, 0068D960, 0068DC40, 008C6E44, 008B2BC6, 00431990, 00837CA0, 008C68A1
uint32_t sub_0068E0B0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t esp_after_call93 = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t t379;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t __df__ = guest_undefined();
    uint32_t _cb = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t t393;
    uint32_t t400;
    uint32_t t399;
    uint32_t t402;
    uint32_t t403;
    uint32_t esp_after_call100 = guest_undefined();
    uint32_t t407;
    uint32_t t413;
    uint32_t t414;
    uint32_t esp_after_call101 = guest_undefined();
    uint32_t t421;
    uint32_t t420;
    uint32_t t427;
    uint32_t t428;
    uint32_t r430;
    uint32_t esp_after_call102 = guest_undefined();
    uint32_t t434;
    uint32_t r437;
    uint32_t t439;
    uint32_t r440;
    uint32_t r442;
    uint32_t r453;
    uint32_t t454;
    uint32_t r456;
    uint32_t t457;
    uint32_t esp_after_call111 = guest_undefined();
    uint32_t t461;
    uint32_t r463;
    uint32_t r466;
    uint32_t t474;
    uint32_t t475;
    uint32_t t479;
    uint32_t t484;
    uint32_t t487;
    uint32_t esp_after_call119 = guest_undefined();
    uint32_t esp_after_call123 = guest_undefined();
    uint32_t r493;
    uint32_t fpu_sw;
    uint32_t g_exceptionList;
    int64_t _n = guest_undefined();
    int64_t _p;
    double _fp0;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    gmem<uint32_t>(esp_after_call93 + -12 - 0x50 + 0x48) = g_00A57ABC ^ esp_after_call93 + -12 - 0x50;
    g_exceptionList = esp_after_call93 + -16 + 0x60;
    gmem<uint32_t>(esp_after_call93 + -16 + 0x28) = a0;
    if (field<uint32_t>(field<uint32_t>(a0, 0xc), 0x4) == 0) {
        if ((int32_t)field<uint32_t>(edx_unk, 0x8) <= 0) goto L_0068E7D6;
        if (field<uint8_t>(edx_unk, 0x10) == 0) goto L_0068E7D6;
        if (field<uint32_t>(field<uint32_t>(a0, 0x10), 0x4) == 0) goto L_0068E7D6;
        if ((int32_t)field<uint32_t>(field<uint32_t>(a0, 0x10), 0x8) <= 0) goto L_0068E7D6;
        if (field<uint8_t>(field<uint32_t>(a0, 0x10), 0x10) == 0) goto L_0068E7D6;
        if (field<uint32_t>(field<uint32_t>(a0, 0x14), 0x4) == 0) goto L_0068E7D6;
        if ((int32_t)field<uint32_t>(field<uint32_t>(a0, 0x14), 0x8) <= 0) goto L_0068E7D6;
        if (field<uint8_t>(field<uint32_t>(a0, 0x14), 0x10) == 0) goto L_0068E7D6;
        if (field<uint8_t>(edx_unk, 0x4) != 0x45) goto L_0068E7D6;
        if (field<uint8_t>(eax_unk, 0x1) != (uint8_t)(edx_unk & 0xFFFFFF00 | 0x46)) goto L_0068E7D6;
        if (field<uint8_t>(eax_unk, 0x2) != (uint8_t)edx_unk) goto L_0068E7D6;
        if (field<uint8_t>(eax_unk, 0x3) != 0x43) goto L_0068E7D6;
        if (field<uint32_t>(eax_unk, 0x4) != 1) goto L_0068E7D6;
        field<uint32_t>(esp_unk, 0x18) = eax_unk + 0x10;
        field<uint32_t>(esp_unk, 0x38) = field<uint32_t>(eax_unk, 0x8);
        L_0068E1A0:;
        if ((uint8_t)(ecx_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF) != gmem<uint8_t>(esi_unk)) {
            if ((uint8_t)ecx_unk != 0) {
                if ((uint8_t)(ecx_unk & 0xFFFFFF00 | field<uint8_t>(eax_unk, 0x1) & 0xFF) != field<uint8_t>(esi_unk, 0x1)) goto L_0068E1C0;
                if ((uint8_t)ecx_unk != 0) goto L_0068E1A0;
            }
        }
        if (eax_unk != 0) goto L_0068E7D6;
        t379 = field<uint8_t>(ebx_unk, 0x10);
        field<uint32_t>(esp_unk, 0x1c) = field<uint8_t>(ebx_unk, 0x10);
        if (t379 != edx_unk) goto L_0068E7D6;
        gmem<uint32_t>(esp_after_call0 + -12 + 0x30) = ebx_unk + (eax_unk + eax_unk * 2 + 3) * 8;
        g_00EAEE24 = 0;
        sub_008C6F7E(0xEB78A8, 0, 0x690);
        sub_008C6F7E(0xEB7F38, 0, 0x1A4);
        sub_008C6F7E(0xEB80E0, 0, 0x1A4);
        if (!__df__) {
            if (_n) {
                if (0xEAFCC0 - (ebx_unk + (eax_unk + eax_unk * 2 + 3) * 8) >= _cb && ebx_unk + (eax_unk + eax_unk * 2 + 3) * 8 - 0xEAFCC0 >= _cb) {
                    guest_memcpy(0xEAFCC0, ebx_unk + (eax_unk + eax_unk * 2 + 3) * 8, _cb);
                }
                __l_loop386:;
                if (_n) {
                    gmem<uint32_t>(0xEAFCC0 + _cb) = gmem<uint32_t>(ebx_unk + (eax_unk + eax_unk * 2 + 3) * 8 + _cb);
                    goto __l_loop386;
                }
            }
        }
        __l_loop387:;
        if (0) {
            gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
            goto __l_loop387;
        }
        if (g_00EAD0B0 != 0) {
            sub_0068FE90();
        }
        do {
            sub_0068FB90(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
        } while ((int32_t)(edi_unk + 1) < 4);
        if (!__df__) {
            if (_n) {
                if (0xEAFD70 - (field<uint32_t>(esp_unk, 0x24) + 0x1A4) >= _cb && field<uint32_t>(esp_unk, 0x24) + 0x1A4 - 0xEAFD70 >= _cb) {
                    t393 = field<uint32_t>(esp_unk, 0x24) + 0x1A4;
                    guest_memcpy(0xEAFD70, field<uint32_t>(esp_unk, 0x24) + 0x1A4, _cb);
                }
                __l_loop394:;
                if (_n) {
                    gmem<uint32_t>(0xEAFD70 + _cb) = gmem<uint32_t>(t393 + _cb);
                    goto __l_loop394;
                }
            }
        }
        __l_loop395:;
        if (0) {
            gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
            goto __l_loop395;
        }
        if (g_00EAD0B0 != 0) {
            sub_00690080();
        }
        _p = field<uint8_t>(ebx_unk, 0x12) * 0x54;
        t399 = field<uint8_t>(ebx_unk, 0x12) + field<uint8_t>(ebx_unk, 0x13);
        t400 = field<uint32_t>(esp_unk, 0x1c) + field<uint32_t>(esp_unk, 0x1c) * 2 + 0x42 + (field<uint32_t>(esp_unk, 0x1c) + field<uint32_t>(esp_unk, 0x1c) * 2 + 0x42) + (field<uint32_t>(esp_unk, 0x1c) + field<uint32_t>(esp_unk, 0x1c) * 2 + 0x42 + (field<uint32_t>(esp_unk, 0x1c) + field<uint32_t>(esp_unk, 0x1c) * 2 + 0x42)) + (field<uint32_t>(esp_unk, 0x1c) + field<uint32_t>(esp_unk, 0x1c) * 2 + 0x42 + (field<uint32_t>(esp_unk, 0x1c) + field<uint32_t>(esp_unk, 0x1c) * 2 + 0x42) + (field<uint32_t>(esp_unk, 0x1c) + field<uint32_t>(esp_unk, 0x1c) * 2 + 0x42 + (field<uint32_t>(esp_unk, 0x1c) + field<uint32_t>(esp_unk, 0x1c) * 2 + 0x42)));
        field<uint32_t>(esp_unk, 0x30) = field<uint32_t>(esp_unk, 0x1c) + field<uint32_t>(esp_unk, 0x1c) * 2 + 0x42 + (field<uint32_t>(esp_unk, 0x1c) + field<uint32_t>(esp_unk, 0x1c) * 2 + 0x42) + (field<uint32_t>(esp_unk, 0x1c) + field<uint32_t>(esp_unk, 0x1c) * 2 + 0x42 + (field<uint32_t>(esp_unk, 0x1c) + field<uint32_t>(esp_unk, 0x1c) * 2 + 0x42)) + (field<uint32_t>(esp_unk, 0x1c) + field<uint32_t>(esp_unk, 0x1c) * 2 + 0x42 + (field<uint32_t>(esp_unk, 0x1c) + field<uint32_t>(esp_unk, 0x1c) * 2 + 0x42) + (field<uint32_t>(esp_unk, 0x1c) + field<uint32_t>(esp_unk, 0x1c) * 2 + 0x42 + (field<uint32_t>(esp_unk, 0x1c) + field<uint32_t>(esp_unk, 0x1c) * 2 + 0x42))) + ebx_unk * 1;
        field<uint32_t>(esp_unk, 0x3c) = _p + t400 + ebx_unk;
        t402 = t399 + field<uint8_t>(ebx_unk, 0x14);
        field<uint32_t>(esp_unk, 0x40) = _p + t400 + ebx_unk;
        _p = (t402 + field<uint8_t>(ebx_unk, 0x15)) * 0x54;
        t403 = field<uint8_t>(ebx_unk, 0x15);
        field<uint32_t>(esp_unk, 0x44) = _p + t400 + ebx_unk;
        field<uint32_t>(esp_unk, 0x48) = _p + t400 + ebx_unk;
        sub_0068E800(t403);
        t407 = gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(esp_after_call100 + 0x28) + 0x14) + 4) + 0x18;
        gmem<uint32_t>(esp_after_call100 + 0x34) = _p + t400 + ebx_unk;
        gmem<uint32_t>(esp_after_call100 + 0x20) = 0xEB78A8;
        gmem<uint32_t>(esp_after_call100 + 0x1C) = t407;
        gmem<uint32_t>(esp_after_call100 + 0x14) = 0;
        do {
            if (gmem<uint32_t>(eax_unk) >= 0) {
                _p = gmem<uint32_t>(ebx_unk + (eax_unk + eax_unk * 2) * 8 + 0x18) * 0x54;
                if (!__df__) {
                    if (_n) {
                        if (field<uint32_t>(esp_unk, 0x14) + 0xEB7F38 - (_p + field<uint32_t>(esp_unk, 0x30)) >= _cb && _p + field<uint32_t>(esp_unk, 0x30) - (field<uint32_t>(esp_unk, 0x14) + 0xEB7F38) >= _cb) {
                            t413 = _p + field<uint32_t>(esp_unk, 0x30);
                            t414 = field<uint32_t>(esp_unk, 0x14) + 0xEB7F38;
                            guest_memcpy(field<uint32_t>(esp_unk, 0x14) + 0xEB7F38, _p + field<uint32_t>(esp_unk, 0x30), _cb);
                        }
                        __l_loop415:;
                        if (_n) {
                            gmem<uint32_t>(t414 + _cb) = gmem<uint32_t>(t413 + _cb);
                            goto __l_loop415;
                        }
                    }
                }
                __l_loop416:;
                if (0) {
                    gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
                    goto __l_loop416;
                }
                field<uint32_t>(esp_unk, 0x2c) = ebx_unk + (eax_unk + eax_unk * 2) * 8 + 0x18;
                field<uint32_t>(esp_unk, 0x10) = ebx_unk + (eax_unk + eax_unk * 2) * 8 + 0x18 + 4;
                do {
                    _p = field<uint32_t>(esp_unk, 0x10) * 0x54;
                    sub_0068F670(_p + gmem<uint32_t>(esp_unk + esi_unk * 4 + 0x3C));
                    gmem<uint32_t>(esp_after_call101 + 0x10) += 4;
                } while (esi_unk + 1 < 4);
                _p = field<uint32_t>(field<uint32_t>(esp_unk, 0x2c), 0x14) * 0x54;
                t420 = _p + field<uint32_t>(esp_unk, 0x34);
                t421 = field<uint32_t>(esp_unk, 0x14);
                ++g_00EAEE24;
                if (!__df__) {
                    if (_n) {
                        if (t421 + 0xEB80E0 - t420 >= _cb && t420 - (t421 + 0xEB80E0) >= _cb) {
                            guest_memcpy(t421 + 0xEB80E0, t420, _cb);
                        }
                        __l_loop425:;
                        if (_n) {
                            gmem<uint32_t>(t421 + 0xEB80E0 + _cb) = gmem<uint32_t>(t420 + _cb);
                            goto __l_loop425;
                        }
                    }
                }
                __l_loop426:;
                if (0) {
                    gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
                    goto __l_loop426;
                }
            }
            t427 = field<uint32_t>(esp_unk, 0x1c);
            t428 = field<uint32_t>(esp_unk, 0x20);
            field<uint32_t>(esp_unk, 0x14) += 0x54;
            field<uint32_t>(esp_unk, 0x1c) = t427 + 4;
            field<uint32_t>(esp_unk, 0x20) = t428 + 0x150;
        } while (t428 + 0x150 < 0xEB7F38);
        field<uint32_t>(esp_unk, 0x2c) = 0;
        if ((int32_t)field<uint32_t>(esp_unk, 0x38) > 0) {
            field<uint32_t>(esp_unk, 0x1c) = field<uint32_t>(esp_unk, 0x18);
            field<uint32_t>(esp_unk, 0x14) = ebx_unk + 0x2C;
            do {
                r430 = sub_00830CA0(0x54);
                gmem<uint32_t>(esp_after_call102 + 4 + 0x20) = r430;
                gmem<uint32_t>(esp_after_call102 + 4 + 0x68) = 0;
                if (r430 == 0) {
                    if (!__df__) {
                        if (_n) {
                            if (ebx_unk - field<uint32_t>(esp_unk, 0x1c) >= _cb && field<uint32_t>(esp_unk, 0x1c) - ebx_unk >= _cb) {
                                t434 = field<uint32_t>(esp_unk, 0x1c);
                                guest_memcpy(ebx_unk, field<uint32_t>(esp_unk, 0x1c), _cb);
                            }
                            __l_loop435:;
                            if (_n) {
                                gmem<uint32_t>(ebx_unk + _cb) = gmem<uint32_t>(t434 + _cb);
                                goto __l_loop435;
                            }
                        }
                    }
                    __l_loop436:;
                    if (0) {
                        gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
                        goto __l_loop436;
                    }
                    field<uint32_t>(ebx_unk, 0x44) = 0;
                    r437 = sub_00830CA0(12);
                    if (r437 == 0) goto L_0068E731;
                    _fp0 = 0.0;
                    field<uint32_t>(ebx_unk, 0x40) = eax_unk;
                    gmem<uint32_t>(eax_unk) = eax_unk;
                    field<uint32_t>(field<uint32_t>(ebx_unk, 0x40), 0x4) = field<uint32_t>(ebx_unk, 0x40);
                    field<uint32_t>(ebx_unk, 0x50) = f2u(_fp0);
                    field<uint32_t>(ebx_unk, 0x4c) = 0;
                    field<uint32_t>(esp_unk, 0x10) = ebx_unk;
                } else {
                    field<uint32_t>(esp_unk, 0x10) = 0;
                }
                t439 = field<uint32_t>(esp_unk, 0x14);
                field<uint32_t>(esp_unk, 0x68) = 0xFFFFFFFF;
                if (field<uint32_t>(t439, 0xffffffec) != 0xFFFFFFFE) {
                    if (eax_unk != 0xFFFFFFFF) {
                        r440 = sub_00830CA0();
                        if (r440 == 0) goto L_0068E4B6;
                        field<uint8_t>(eax_unk, 0x8) = 0;
                    } else {
                        r442 = sub_00830CA0();
                        if (r442 == 0) goto L_0068E4B6;
                        _p = field<uint32_t>(field<uint32_t>(esp_unk, 0x14), 0xffffffec) * 0x54;
                        field<uint8_t>(eax_unk, 0x8) = 1;
                    }
                    field<uint32_t>(eax_unk, 0x4) = g_00EAEE20;
                    ++g_00EAEE20;
                    gmem<uint32_t>(eax_unk) = 0x9D7178;
                    if (!__df__) {
                        if (_n) {
                            if (eax_unk + 12 - esi_unk >= _cb && esi_unk - (eax_unk + 12) >= _cb) {
                                guest_memcpy(eax_unk + 12, esi_unk, _cb);
                            }
                            __l_loop448:;
                            if (_n) {
                                gmem<uint32_t>(eax_unk + 12 + _cb) = gmem<uint32_t>(esi_unk + _cb);
                                goto __l_loop448;
                            }
                        }
                    }
                    __l_loop449:;
                    if (0) {
                        gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
                        goto __l_loop449;
                    }
                    goto L_0068E4B8;
                    L_0068E4B6:;
                    L_0068E4B8:;
                    if (eax_unk == 0) goto L_0068E4C6;
                    sub_0068D8E0(guest_undefined(), guest_undefined(), guest_undefined(), eax_unk);
                }
                field<uint32_t>(esp_unk, 0x20) = field<uint32_t>(esp_unk, 0x24) + 0x54;
                do {
                    if (gmem<uint32_t>(ebx_unk) != 0xFFFFFFFE) {
                        if (eax_unk != 0xFFFFFFFF) {
                            r453 = sub_00830CA0();
                            if (r453 == 0) goto L_0068E565;
                            t454 = field<uint32_t>(esp_unk, 0x20);
                            field<uint32_t>(esi_unk, 0x4) = g_00EAEE20;
                            ++g_00EAEE20;
                            gmem<uint32_t>(esi_unk) = 0x9D716C;
                            field<uint8_t>(esi_unk, 0x8) = 0;
                            sub_0068F670(t454);
                            field<uint32_t>(esi_unk, 0x60) = edi_unk;
                        } else {
                            r456 = sub_00830CA0();
                            if (r456 != 0) {
                                _p = gmem<uint32_t>(ebx_unk) * 0x54;
                                t457 = _p + gmem<uint32_t>(esp_unk + edi_unk * 4 + 0x3C);
                                field<uint32_t>(esi_unk, 0x4) = g_00EAEE20;
                                ++g_00EAEE20;
                                gmem<uint32_t>(esi_unk) = 0x9D716C;
                                field<uint8_t>(esi_unk, 0x8) = 1;
                                sub_0068F670(t457);
                                field<uint32_t>(esi_unk, 0x60) = edi_unk;
                                goto L_0068E567;
                            }
                        }
                        if (esi_unk == 0) goto L_0068E5AE;
                        field<uint32_t>(esp_unk, 0x18) = esi_unk;
                        sub_0084D1B0(esp_unk + 0x18, field<uint32_t>(field<uint32_t>(esp_unk, 0x10), 0x40), field<uint32_t>(field<uint32_t>(field<uint32_t>(esp_unk, 0x10), 0x40), 0x4), esp_unk + 0x18);
                        if (0x3FFFFFFE - gmem<uint32_t>(gmem<uint32_t>(esp_after_call111 + 0x10) + 0x44) < 1) goto L_0068E75F;
                        t461 = field<uint32_t>(field<uint32_t>(esp_unk, 0x10), 0x40);
                        field<uint32_t>(field<uint32_t>(esp_unk, 0x10), 0x44) = ecx_unk + 1;
                        field<uint32_t>(t461, 0x4) = eax_unk;
                        field<uint32_t>(eax_unk, 0x4) = eax_unk;
                    }
                    field<uint32_t>(esp_unk, 0x20) += 0x54;
                } while (edi_unk + 1 < 4);
                if (field<uint32_t>(esp_unk, 0x14) != 0xFFFFFFFE) {
                    if (field<uint32_t>(esp_unk, 0x14) != 0xFFFFFFFF) {
                        r463 = sub_00830CA0();
                        if (r463 == 0) goto L_0068E637;
                        field<uint32_t>(eax_unk, 0x4) = g_00EAEE20;
                        field<uint8_t>(eax_unk, 0x8) = 0;
                    } else {
                        r466 = sub_00830CA0();
                        if (r466 == 0) goto L_0068E637;
                        _p = field<uint32_t>(esp_unk, 0x14) * 0x54;
                        field<uint32_t>(eax_unk, 0x4) = g_00EAEE20;
                        field<uint8_t>(eax_unk, 0x8) = 1;
                    }
                    ++g_00EAEE20;
                    gmem<uint32_t>(eax_unk) = 0x9D7184;
                    if (!__df__) {
                        if (_n) {
                            if (eax_unk + 12 - esi_unk >= _cb && esi_unk - (eax_unk + 12) >= _cb) {
                                guest_memcpy(eax_unk + 12, esi_unk, _cb);
                            }
                            __l_loop472:;
                            if (_n) {
                                gmem<uint32_t>(eax_unk + 12 + _cb) = gmem<uint32_t>(esi_unk + _cb);
                                goto __l_loop472;
                            }
                        }
                    }
                    __l_loop473:;
                    if (0) {
                        gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
                        goto __l_loop473;
                    }
                    goto L_0068E639;
                    L_0068E637:;
                    L_0068E639:;
                    if (eax_unk == 0) goto L_0068E676;
                    t474 = field<uint32_t>(field<uint32_t>(esp_unk, 0x10), 0x40);
                    t475 = field<uint32_t>(esp_unk, 0x10);
                    field<uint32_t>(esp_unk, 0x18) = eax_unk;
                    sub_0084D1B0(t474, field<uint32_t>(t474, 0x4), esp_unk + 0x18);
                    if (0x3FFFFFFE - field<uint32_t>(t475, 0x44) < 1) goto L_0068E75F;
                    field<uint32_t>(edi_unk, 0x44) = ecx_unk + 1;
                    field<uint32_t>(esi_unk, 0x4) = eax_unk;
                    field<uint32_t>(eax_unk, 0x4) = eax_unk;
                }
                if (field<uint32_t>(field<uint32_t>(esp_unk, 0x10), 0x44) != 0) {
                    sub_0068D960(guest_undefined(), guest_undefined(), guest_undefined());
                    t479 = field<uint32_t>(esp_unk, 0x10);
                    --g_00EAF02C;
                    free(t479);
                } else {
                    t484 = field<uint32_t>(esp_unk, 0x28);
                    gmem<uint32_t>(esp_after_call0 + -12 + 0x24) = field<uint32_t>(esp_unk, 0x10);
                    sub_0084D1B0(esp_unk + 0x18, field<uint32_t>(esp_unk, 0x28), field<uint32_t>(field<uint32_t>(esp_unk, 0x28), 0x4), esp_unk + 0x18);
                    if (0x3FFFFFFE - field<uint32_t>(t484, 0x4) < 1) goto L_0068E75F;
                    field<uint32_t>(edi_unk, 0x4) = ecx_unk + 1;
                    field<uint32_t>(esi_unk, 0x4) = eax_unk;
                    field<uint32_t>(eax_unk, 0x4) = eax_unk;
                }
                t487 = field<uint32_t>(esp_unk, 0x2c);
                field<uint32_t>(esp_unk, 0x1c) += 0x40;
                field<uint32_t>(esp_unk, 0x2c) = t487 + 1;
                field<uint32_t>(esp_unk, 0x14) = ebx_unk + 0x18;
            } while ((int32_t)(t487 + 1) < (int32_t)field<uint32_t>(esp_unk, 0x38));
        }
        if (g_00EAEE80 != 0) {
            if (field<uint32_t>(g_00EAEE80, 0x4c) == 0) goto L_0068E7D2;
            if (field<uint32_t>(esp_unk, 0x28) == field<uint32_t>(esp_unk, 0x28)) goto L_0068E7D2;
            do {
                sub_0068DC40(field<uint32_t>(edi_unk, 0x8), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), esp_unk + 0x4C);
                if (gmem<uint32_t>(ebx_unk) == 0) {
                    goto L_0068E77C;
                    L_0068E731:;
                    gmem<uint32_t>(esp_after_call0 + -4 + 0x1C) = 0;
                    imp__0exception_std_QAE_ABQBD_Z_5767(esp_after_call0 + -4 + 0x50, esp_unk + 0x18);
                    gmem<uint32_t>(esp_after_call119 + -8 + 0x54) = 0x9446C4;
                    sub_008C6E44(esp_after_call119 + -4 + 0x50, 0xA32608);
                    L_0068E75F:;
                    sub_008B2BC6(guest_undefined(), guest_undefined(), guest_undefined(), 0x99C778);
                }
                sub_00431990(0, eax_unk, esp_after_call0 + -12 + 0x58, 0xFFFFFFFF, 0xFFFFFFF6, 10);
                L_0068E77C:;
                if (gmem<uint32_t>(ebx_unk) == 0) goto L_0068E788;
                L_0068E788:;
                if (field<uint32_t>(field<uint32_t>(edi_unk, 0x8), 0x4c) != 0) goto L_0068E7C4;
                r493 = sub_00837CA0(field<uint32_t>(ebx_unk, 0x4), field<uint32_t>(edi_unk, 0x8));
                _fp0 = 0.0;
                fpu_sw = fcompare(_fp0, gmem<uint32_t>(esp_after_call123 + 0x44));
                if (parity8((uint8_t)((r493 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) {
                    field<uint32_t>(field<uint32_t>(edi_unk, 0x8), 0x4c) = 1;
                } else {
                    field<uint32_t>(field<uint32_t>(edi_unk, 0x8), 0x4c) = 0xFFFFFFFF;
                }
            } while (gmem<uint32_t>(edi_unk) != field<uint32_t>(esp_unk, 0x28));
        }
    }
    g_exceptionList = field<uint32_t>(esp_unk, 0x60);
    return sub_008C68A1(gmem<uint32_t>(esp_after_call0 + 16 + 0x48) ^ esp_after_call0 + 16);
    L_0068E1C0:;
    L_0068E4C6:;
    L_0068E565:;
    L_0068E567:;
    L_0068E5AE:;
    L_0068E676:;
    L_0068E7C4:;
    L_0068E7D2:;
    L_0068E7D6:;
}
// 0x0068E800 - clFogCube__update
// symbol-map: class clFogCube, likely, cdecl
// fog-cube global update: copies the fog parameters into the four per-corner global blocks
// @lift 0068E800
// @this ecx
// @branches 5
// @indirect 0
uint32_t clFogCube__update(uint32_t self)
{
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp4;
    double _fp5;
    double _fp6;
    double _fp7;
    double _fp8;
    double _fp9;
    double _fp10;
    double _fp11;
    double _fp12;
    double _fp13;
    double _fp14;
    double _fp15;
    double _fp16;
    double _fp17;
    double _fp18;
    double _fp19;
    double _fp20;
    double _fp21;
    double _fp22;
    double _fp23;
    uint32_t __df__ = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t _cb = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t t192;
    uint32_t t193;
    uint32_t t194;
    uint32_t v_m20;
    uint32_t v_m1C;
    uint32_t v_m10;
    uint32_t v_m18;
    uint32_t v_mC;
    uint32_t v_m14;
    uint32_t v_m8;
    (void)self;
    g_00EB8288 = field<uint32_t>(g_00EAD0B0, 0xc);
    g_00EB828C = field<uint32_t>(g_00EAD0B0, 0x10);
    g_00EB8290 = field<uint32_t>(g_00EAD0B0, 0x14);
    g_00EB8294 = field<uint32_t>(g_00EAD0B0, 0x18);
    g_00EB8298 = field<uint32_t>(g_00EAD0B0, 0x1c);
    g_00EB829C = field<uint32_t>(g_00EAD0B0, 0x20);
    g_00EB82A0 = field<uint32_t>(g_00EAD0B0, 0x24);
    g_00EB82A4 = field<uint32_t>(g_00EAD0B0, 0x28);
    g_00EB82A8 = field<uint32_t>(g_00EAD0B0, 0x2c);
    g_00EB82AC = field<uint32_t>(g_00EAD0B0, 0x30);
    g_00EB82B0 = field<uint32_t>(g_00EAD0B0, 0x34);
    g_00EB82B4 = field<uint32_t>(g_00EAD0B0, 0x38);
    g_00EB82B8 = field<uint32_t>(g_00EAD0B0, 0x3c);
    g_00EB82BC = field<uint32_t>(g_00EAD0B0, 0x40);
    g_00EB82C0 = field<uint32_t>(g_00EAD0B0, 0x44);
    g_00EB82C4 = field<uint32_t>(g_00EAD0B0, 0x48);
    _fp0 = field<uint32_t>(g_00EAD0B0, 0x4c);
    g_00EB82C8 = f2u(_fp0);
    g_00EB82CC = field<uint32_t>(g_00EAD0B0, 0x50);
    g_00EB82D0 = field<uint32_t>(g_00EAD0B0, 0x54);
    g_00EB82D4 = field<uint32_t>(g_00EAD0B0, 0x58);
    g_00EB82D8 = field<uint32_t>(g_00EAD0B0, 0x5c);
    _fp1 = field<uint32_t>(g_00EAD0B0, 0x60);
    g_00EB82DC = f2u(_fp1);
    _fp2 = field<uint32_t>(g_00EAD0B0, 0x64);
    g_00EB82E0 = f2u(_fp2);
    _fp3 = field<uint32_t>(g_00EAD0B0, 0x68);
    g_00EB82E4 = f2u(_fp3);
    _fp4 = field<uint32_t>(g_00EAD0B0, 0x6c);
    g_00EB82E8 = f2u(_fp4);
    g_00EB82EC = (uint8_t)field<uint8_t>(g_00EAD0B0, 0x70);
    g_00EB82ED = (uint8_t)field<uint8_t>(g_00EAD0B0, 0x71);
    g_00EB82F0 = field<uint32_t>(g_00EAD0B0, 0x74);
    g_00EB82F4 = field<uint32_t>(g_00EAD0B0, 0x78);
    g_00EB82F8 = field<uint32_t>(g_00EAD0B0, 0x7c);
    g_00EB82FC = field<uint32_t>(g_00EAD0B0, 0x80);
    g_00EB8300 = field<uint32_t>(g_00EAD0B0, 0x84);
    g_00EB8304 = field<uint32_t>(g_00EAD0B0, 0x88);
    g_00EB8308 = field<uint32_t>(g_00EAD0B0, 0x8c);
    g_00EB830C = field<uint32_t>(g_00EAD0B0, 0x90);
    g_00EB8310 = field<uint32_t>(g_00EAD0B0, 0x94);
    g_00EB8314 = field<uint32_t>(g_00EAD0B0, 0x98);
    g_00EB8318 = field<uint32_t>(g_00EAD0B0, 0x9c);
    g_00EB831C = field<uint32_t>(g_00EAD0B0, 0xa0);
    g_00EB8320 = field<uint32_t>(g_00EAD0B0, 0xa4);
    g_00EB8324 = field<uint32_t>(g_00EAD0B0, 0xa8);
    g_00EB8328 = field<uint32_t>(g_00EAD0B0, 0xac);
    g_00EB832C = field<uint32_t>(g_00EAD0B0, 0xb0);
    _fp5 = field<uint32_t>(g_00EAD0B0, 0xb4);
    g_00EB8330 = f2u(_fp5);
    g_00EB8334 = field<uint32_t>(g_00EAD0B0, 0xb8);
    g_00EB8338 = field<uint32_t>(g_00EAD0B0, 0xbc);
    g_00EB833C = field<uint32_t>(g_00EAD0B0, 0xc0);
    g_00EB8340 = field<uint32_t>(g_00EAD0B0, 0xc4);
    _fp6 = field<uint32_t>(g_00EAD0B0, 0xc8);
    g_00EB8344 = f2u(_fp6);
    _fp7 = field<uint32_t>(g_00EAD0B0, 0xcc);
    g_00EB8348 = f2u(_fp7);
    _fp8 = field<uint32_t>(g_00EAD0B0, 0xd0);
    g_00EB834C = f2u(_fp8);
    _fp9 = field<uint32_t>(g_00EAD0B0, 0xd4);
    g_00EB8350 = f2u(_fp9);
    g_00EB8354 = (uint8_t)field<uint8_t>(g_00EAD0B0, 0xd8);
    g_00EB8355 = (uint8_t)field<uint8_t>(g_00EAD0B0, 0xd9);
    g_00EB8358 = field<uint32_t>(g_00EAD0B0, 0xdc);
    g_00EB835C = field<uint32_t>(g_00EAD0B0, 0xe0);
    g_00EB8360 = field<uint32_t>(g_00EAD0B0, 0xe4);
    g_00EB8364 = field<uint32_t>(g_00EAD0B0, 0xe8);
    g_00EB8368 = field<uint32_t>(g_00EAD0B0, 0xec);
    g_00EB836C = field<uint32_t>(g_00EAD0B0, 0xf0);
    g_00EB8370 = field<uint32_t>(g_00EAD0B0, 0xf4);
    g_00EB8374 = field<uint32_t>(g_00EAD0B0, 0xf8);
    g_00EB8378 = field<uint32_t>(g_00EAD0B0, 0xfc);
    g_00EB837C = field<uint32_t>(g_00EAD0B0, 0x100);
    g_00EB8380 = field<uint32_t>(g_00EAD0B0, 0x104);
    g_00EB8384 = field<uint32_t>(g_00EAD0B0, 0x108);
    g_00EB8388 = field<uint32_t>(g_00EAD0B0, 0x10c);
    g_00EB838C = field<uint32_t>(g_00EAD0B0, 0x110);
    g_00EB8390 = field<uint32_t>(g_00EAD0B0, 0x114);
    g_00EB8394 = field<uint32_t>(g_00EAD0B0, 0x118);
    _fp10 = field<uint32_t>(g_00EAD0B0, 0x11c);
    g_00EB8398 = f2u(_fp10);
    g_00EB839C = field<uint32_t>(g_00EAD0B0, 0x120);
    g_00EB83A0 = field<uint32_t>(g_00EAD0B0, 0x124);
    g_00EB83A4 = field<uint32_t>(g_00EAD0B0, 0x128);
    g_00EB83A8 = field<uint32_t>(g_00EAD0B0, 0x12c);
    _fp11 = field<uint32_t>(g_00EAD0B0, 0x130);
    g_00EB83AC = f2u(_fp11);
    _fp12 = field<uint32_t>(g_00EAD0B0, 0x134);
    g_00EB83B0 = f2u(_fp12);
    _fp13 = field<uint32_t>(g_00EAD0B0, 0x138);
    g_00EB83B4 = f2u(_fp13);
    _fp14 = field<uint32_t>(g_00EAD0B0, 0x13c);
    g_00EB83B8 = f2u(_fp14);
    g_00EB83BC = (uint8_t)field<uint8_t>(g_00EAD0B0, 0x140);
    g_00EB83BD = (uint8_t)field<uint8_t>(g_00EAD0B0, 0x141);
    g_00EB83C0 = field<uint32_t>(g_00EAD0B0, 0x144);
    g_00EB83C4 = field<uint32_t>(g_00EAD0B0, 0x148);
    g_00EB83C8 = field<uint32_t>(g_00EAD0B0, 0x14c);
    g_00EB83CC = field<uint32_t>(g_00EAD0B0, 0x150);
    g_00EB83D0 = field<uint32_t>(g_00EAD0B0, 0x154);
    g_00EB83D4 = field<uint32_t>(g_00EAD0B0, 0x158);
    g_00EB83D8 = field<uint32_t>(g_00EAD0B0, 0x15c);
    g_00EB83DC = field<uint32_t>(g_00EAD0B0, 0x160);
    g_00EB83E0 = field<uint32_t>(g_00EAD0B0, 0x164);
    g_00EB83E4 = field<uint32_t>(g_00EAD0B0, 0x168);
    g_00EB83E8 = field<uint32_t>(g_00EAD0B0, 0x16c);
    g_00EB83EC = field<uint32_t>(g_00EAD0B0, 0x170);
    g_00EB83F0 = field<uint32_t>(g_00EAD0B0, 0x174);
    g_00EB83F4 = field<uint32_t>(g_00EAD0B0, 0x178);
    g_00EB83F8 = field<uint32_t>(g_00EAD0B0, 0x17c);
    g_00EB83FC = field<uint32_t>(g_00EAD0B0, 0x180);
    _fp15 = field<uint32_t>(g_00EAD0B0, 0x184);
    g_00EB8400 = f2u(_fp15);
    g_00EB8404 = field<uint32_t>(g_00EAD0B0, 0x188);
    g_00EB8408 = field<uint32_t>(g_00EAD0B0, 0x18c);
    g_00EB840C = field<uint32_t>(g_00EAD0B0, 0x190);
    g_00EB8410 = field<uint32_t>(g_00EAD0B0, 0x194);
    _fp16 = field<uint32_t>(g_00EAD0B0, 0x198);
    g_00EB8414 = f2u(_fp16);
    _fp17 = field<uint32_t>(g_00EAD0B0, 0x19c);
    g_00EB8418 = f2u(_fp17);
    _fp18 = field<uint32_t>(g_00EAD0B0, 0x1a0);
    g_00EB841C = f2u(_fp18);
    _fp19 = field<uint32_t>(g_00EAD0B0, 0x1a4);
    g_00EB8420 = f2u(_fp19);
    g_00EB8424 = (uint8_t)field<uint8_t>(g_00EAD0B0, 0x1a8);
    g_00EB8425 = (uint8_t)field<uint8_t>(g_00EAD0B0, 0x1a9);
    if (!__df__) {
        if (_n) {
            if (0xA9594C - (g_00EAD0B0 + 0x5EB4) >= _cb && g_00EAD0B0 + 0x5EB4 - 0xA9594C >= _cb) {
                guest_memcpy(0xA9594C, g_00EAD0B0 + 0x5EB4, _cb);
            }
            __l_loop189:;
            if (_n) {
                gmem<uint32_t>(0xA9594C + _cb) = gmem<uint32_t>(g_00EAD0B0 + 0x5EB4 + _cb);
                goto __l_loop189;
            }
        }
    }
    __l_loop190:;
    if (0) {
        gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
        goto __l_loop190;
    }
    t192 = field<uint32_t>(g_00EAD0B0, 0x5f04);
    v_m20 = field<uint32_t>(g_00EAD0B0, 0x5f00);
    _fp20 = field<uint32_t>(g_00EAD0B0, 0x5f00);
    t193 = field<uint32_t>(g_00EAD0B0, 0x5f08);
    v_m1C = t192;
    t194 = field<uint32_t>(g_00EAD0B0, 0x5f0c);
    v_m10 = _fp20;
    _fp21 = t192;
    v_m18 = t193;
    v_mC = _fp21;
    _fp22 = t193;
    v_m14 = t194;
    v_m8 = _fp22;
    g_00EAFC14 = _fp20;
    g_00EAFC18 = _fp21;
    g_00EAFC1C = _fp22;
    _fp23 = field<uint32_t>(g_00EAD0B0, 0x5efc);
    g_00EAFC10 = f2u(_fp23);
    return g_00EAD0B0;
}
// 0x0068FB90 - clFogCube__helper_0068FB90
// symbol-map: class clFogCube, likely, cdecl
// helper used only by clFogCube methods (1/1 named callers)
// @lift 0068FB90
// @branches 3
// @indirect 0
// @calls 0068F670
uint32_t sub_0068FB90(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp4;
    double _fp5;
    double _fp6;
    double _fp7;
    double _fp8;
    double _fp9;
    double _fp10;
    double _fp11;
    double _fp12;
    double _fp13;
    double _fp14;
    double _fp15;
    double _fp16;
    int64_t _p = guest_undefined();
    uint32_t v_m14;
    uint32_t v_m10;
    uint32_t v_mC;
    uint32_t v_m8;
    (void)in_eax;
    (void)a2;
    sub_0068F670(in_esi, in_edi);
    _fp0 = gmem<uint32_t>(in_esi);
    v_m14 = _fp0;
    _fp1 = field<uint32_t>(in_esi, 0x4);
    v_m10 = _fp1;
    _fp2 = field<uint32_t>(in_esi, 0x8);
    v_mC = _fp2;
    _fp3 = 1.0;
    v_m8 = _fp3;
    gmem<uint32_t>(_p + g_00EAD0B0 * 1 + 0x10) = _fp0;
    gmem<uint32_t>(_p + g_00EAD0B0 * 1 + 0x14) = _fp1;
    gmem<uint32_t>(_p + g_00EAD0B0 * 1 + 12 + 12) = _fp2;
    gmem<uint32_t>(_p + g_00EAD0B0 * 1 + 12 + 0x10) = _fp3;
    _fp4 = field<uint32_t>(in_esi, 0xc);
    v_m14 = _fp4;
    _fp5 = field<uint32_t>(in_esi, 0x10);
    v_m10 = _fp5;
    _fp6 = field<uint32_t>(in_esi, 0x14);
    gmem<uint32_t>(_p + g_00EAD0B0 * 1 + 12 + 0x14) = _fp4;
    v_mC = _fp6;
    gmem<uint32_t>(_p + g_00EAD0B0 * 1 + 12 + 0x18) = _fp5;
    v_m8 = _fp3;
    gmem<uint32_t>(_p + g_00EAD0B0 * 1 + 12 + 0x1C) = _fp6;
    gmem<uint32_t>(_p + g_00EAD0B0 * 1 + 12 + 0x20) = _fp3;
    _fp7 = field<uint32_t>(in_esi, 0x18);
    v_m14 = _fp7;
    _fp8 = field<uint32_t>(in_esi, 0x1c);
    v_m10 = _fp8;
    _fp9 = field<uint32_t>(in_esi, 0x20);
    gmem<uint32_t>(_p + g_00EAD0B0 * 1 + 12 + 0x24) = _fp7;
    v_mC = _fp9;
    gmem<uint32_t>(_p + g_00EAD0B0 * 1 + 12 + 0x28) = _fp8;
    v_m8 = _fp3;
    gmem<uint32_t>(_p + g_00EAD0B0 * 1 + 12 + 0x2C) = _fp9;
    gmem<uint32_t>(_p + g_00EAD0B0 * 1 + 12 + 0x30) = _fp3;
    gmem<uint32_t>(_p + g_00EAD0B0 * 1 + 12 + 0x34) = field<uint32_t>(in_esi, 0x24);
    gmem<uint32_t>(_p + g_00EAD0B0 * 1 + 12 + 0x38) = field<uint32_t>(in_esi, 0x28);
    gmem<uint32_t>(_p + g_00EAD0B0 * 1 + 12 + 0x3C) = field<uint32_t>(in_esi, 0x2c);
    _fp10 = field<uint32_t>(in_esi, 0x30);
    v_m14 = _fp10;
    _fp11 = field<uint32_t>(in_esi, 0x34);
    v_m10 = _fp11;
    _fp12 = field<uint32_t>(in_esi, 0x38);
    gmem<uint32_t>(_p + g_00EAD0B0 * 1 + 12 + 0x44) = _fp10;
    v_mC = _fp12;
    gmem<uint32_t>(_p + g_00EAD0B0 * 1 + 12 + 0x48) = _fp11;
    v_m8 = _fp3;
    gmem<uint32_t>(_p + g_00EAD0B0 * 1 + 12 + 0x4C) = _fp12;
    gmem<uint32_t>(_p + g_00EAD0B0 * 1 + 12 + 0x50) = _fp3;
    _fp13 = field<uint32_t>(in_esi, 0x44);
    gmem<uint32_t>(_p + g_00EAD0B0 * 1 + 12 + 0x5C) = f2u(_fp13);
    _fp14 = field<uint32_t>(in_esi, 0x40);
    gmem<uint32_t>(_p + g_00EAD0B0 * 1 + 12 + 0x58) = f2u(_fp14);
    _fp15 = field<uint32_t>(in_esi, 0x3c);
    gmem<uint32_t>(_p + g_00EAD0B0 * 1 + 12 + 0x54) = f2u(_fp15);
    _fp16 = field<uint32_t>(in_esi, 0x48);
    gmem<uint32_t>(_p + g_00EAD0B0 * 1 + 12 + 0x60) = f2u(_fp16);
    gmem<uint8_t>(_p + g_00EAD0B0 * 1 + 12 + 0x64) = (uint8_t)(f2u(_fp12) & 0xFFFFFF00 | field<uint32_t>(in_esi, 0x4c) == 1 & 0xFF);
    gmem<uint8_t>(_p + g_00EAD0B0 * 1 + 12 + 0x65) = (uint8_t)(field<uint32_t>(in_esi, 0x50) == 1 & 0xFF);
    if (g_00EAEE84 != 0) {
        if (field<uint32_t>(g_00EAEE84, 0x38) == 0) goto L_0068FCD0;
        if (field<uint8_t>(field<uint32_t>(g_00EAEE84, 0x38), 0x2541) == 0) goto L_0068FCD0;
        _fp0 = gmem<uint32_t>(_p + g_00EAD0B0 * 1 + 12 + 0x34);
        _fp0 = -_fp0;
        gmem<uint32_t>(_p + g_00EAD0B0 * 1 + 12 + 0x34) = f2u(_fp0);
    }
    return _p + g_00EAD0B0 * 1 + 12;
    L_0068FCD0:;
}
// 0x0068FCE0 - clFogCube__dtor_delete_009D7178
// symbol-map: class clFogCube, confirmed, cdecl
// vtable slot 1 of clFogCube (RTTI vftable 0x9d7178)
// @lift 0068FCE0
// @branches 5
// @indirect 0
double clFogCube__dtor_delete_009D7178()
{
    uint32_t __df__ = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t _cb = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t v_m30 = guest_undefined();
    uint32_t v_m2C = guest_undefined();
    uint32_t v_m28 = guest_undefined();
    uint32_t v_m1C = guest_undefined();
    uint32_t v_m14 = guest_undefined();
    uint32_t v_m20 = guest_undefined();
    uint32_t v_m10;
    uint32_t v_mC;
    uint32_t v_m8;
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp4;
    double _fp5;
    if (!__df__) {
        if (_n) {
            if (frame - 0x30 - (g_00EAD0B0 + 0x5EB4) >= _cb && g_00EAD0B0 + 0x5EB4 - (frame - 0x30) >= _cb) {
                guest_memcpy(frame - 0x30, g_00EAD0B0 + 0x5EB4, _cb);
            }
            __l_loop9:;
            if (_n) {
                gmem<uint32_t>(frame - 0x30 + _cb) = gmem<uint32_t>(g_00EAD0B0 + 0x5EB4 + _cb);
                goto __l_loop9;
            }
        }
    }
    __l_loop10:;
    if (0) {
        gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
        goto __l_loop10;
    }
    _fp0 = v_m30;
    v_m10 = _fp0;
    _fp1 = v_m2C;
    v_mC = _fp1;
    _fp2 = v_m28;
    v_m8 = _fp2;
    _fp3 = v_m1C;
    g_00EAFCD0 = f2u(_fp3);
    _fp4 = v_m14;
    g_00EAFCD4 = f2u(_fp4);
    _fp5 = v_m20;
    g_00EAFCCC = f2u(_fp5);
    g_00EAFCC0 = _fp0;
    g_00EAFCC4 = _fp1;
    g_00EAFCC8 = _fp2;
    return _fp0;
}
// 0x0068FD50 - clFogCube__dtor_009D7178
// symbol-map: class clFogCube, confirmed, thiscall, 4 args
// vtable slot 0 of clFogCube (RTTI vftable 0x9d7178)
// @lift 0068FD50
// @this ecx
// @branches 6
// @indirect 0
uint32_t clFogCube__dtor_009D7178(uint32_t self, uint32_t a0)
{
    uint32_t __df__ = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t _cb = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t v_m1C;
    uint32_t v_m18;
    uint32_t v_m14;
    uint32_t v_m10;
    uint32_t v_m8;
    uint32_t v_mC;
    double _fp0;
    double _fp2;
    double _fp1;
    double _fp3;
    double _fp4;
    double _fp5;
    double _fp6;
    double _fp7;
    double _fp8;
    double _fp9;
    double _fp10;
    double _fp11;
    double _fp12;
    double _fp13;
    double _fp14;
    double _fp15;
    double _fp16;
    double _fp17;
    double _fp18;
    double _fp19;
    double _fp20;
    double _fp21;
    double _fp22;
    double _fp23;
    if (g_00A8F5F4 != field<uint32_t>(self, 0x4)) {
        if (!__df__) {
            if (_n) {
                if (-88 >= _cb && 0x58 >= _cb) {
                    guest_memcpy(0xEAFC68, 0xEAFCC0, _cb);
                }
                __l_loop16:;
                if (_n) {
                    gmem<uint32_t>(0xEAFC68 + _cb) = gmem<uint32_t>(0xEAFCC0 + _cb);
                    goto __l_loop16;
                }
            }
        }
        __l_loop17:;
        if (0) {
            gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
            goto __l_loop17;
        }
        g_00A8F5F4 = field<uint32_t>(self, 0x4);
    }
    _fp0 = a0;
    _fp1 = _fp0;
    _fp2 = 1.0;
    _fp1 = _fp2 - _fp1;
    _fp3 = field<uint32_t>(self, 0xc);
    _fp3 = _fp3 * _fp0;
    _fp4 = u2f(g_00EAFC68);
    _fp4 = _fp4 * _fp1;
    _fp3 = _fp3 + _fp4;
    g_00EAFCC0 = f2u(_fp3);
    _fp5 = field<uint32_t>(self, 0x10);
    _fp5 = _fp5 * _fp0;
    _fp6 = u2f(g_00EAFC6C);
    _fp6 = _fp6 * _fp1;
    _fp5 = _fp5 + _fp6;
    g_00EAFCC4 = f2u(_fp5);
    _fp7 = field<uint32_t>(self, 0x14);
    _fp7 = _fp7 * _fp0;
    _fp8 = u2f(g_00EAFC70);
    _fp8 = _fp8 * _fp1;
    _fp7 = _fp7 + _fp8;
    g_00EAFCC8 = f2u(_fp7);
    _fp9 = field<uint32_t>(self, 0x18);
    _fp9 = _fp9 * _fp0;
    _fp10 = u2f(g_00EAFC74);
    _fp10 = _fp10 * _fp1;
    _fp9 = _fp9 + _fp10;
    g_00EAFCCC = f2u(_fp9);
    _fp11 = field<uint32_t>(self, 0x1c);
    _fp11 = _fp11 * _fp0;
    _fp12 = u2f(g_00EAFC78);
    _fp12 = _fp12 * _fp1;
    _fp11 = _fp11 + _fp12;
    g_00EAFCD0 = f2u(_fp11);
    _fp13 = field<uint32_t>(self, 0x20);
    _fp0 = _fp0 * _fp13;
    _fp1 = _fp1 * u2f(g_00EAFC7C);
    _fp0 = _fp0 + _fp1;
    g_00EAFCD4 = f2u(_fp0);
    _fp14 = u2f(g_00EAFCC0);
    v_m1C = _fp14;
    _fp15 = u2f(g_00EAFCC4);
    v_m18 = _fp15;
    _fp16 = u2f(g_00EAFCC8);
    v_m14 = _fp16;
    _fp17 = 1.0;
    v_m10 = _fp17;
    _fp18 = u2f(g_00EAFCCC);
    a0 = _fp18;
    _fp19 = u2f(g_00EAFCD0);
    v_m8 = _fp19;
    _fp20 = u2f(g_00EAFCD4);
    v_mC = _fp20;
    field<uint32_t>(g_00EAD0B0, 0x5eb8) = _fp14;
    _fp21 = _fp18;
    field<uint32_t>(g_00EAD0B0, 0x5ec8) = f2u(_fp21);
    field<uint32_t>(g_00EAD0B0, 0x5ebc) = _fp15;
    _fp22 = _fp19;
    field<uint32_t>(g_00EAD0B0, 0x5ecc) = f2u(_fp22);
    field<uint32_t>(g_00EAD0B0, 0x5ec0) = _fp16;
    _fp23 = _fp20;
    field<uint32_t>(g_00EAD0B0, 0x5ec4) = _fp17;
    field<uint32_t>(g_00EAD0B0, 0x5ed4) = f2u(_fp23);
    return g_00EAD0B0;
}
// 0x0068FE90 - clFogCube__member_0068FE90
// symbol-map: class clFogCube, likely, cdecl
// member of clFogCube inferred from its field signature (no role recovered)
// @lift 0068FE90
// @branches 0
// @indirect 0
uint32_t clFogCube__member_0068FE90()
{
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp4;
    double _fp5;
    double _fp6;
    double _fp7;
    double _fp8;
    double _fp9;
    uint32_t v_m20;
    uint32_t v_m1C;
    uint32_t v_m18;
    uint32_t v_m14;
    uint32_t v_m8;
    uint32_t v_mC;
    uint32_t v_m10;
    _fp0 = u2f(g_00EAFCC0);
    v_m20 = _fp0;
    _fp1 = u2f(g_00EAFCC4);
    v_m1C = _fp1;
    _fp2 = u2f(g_00EAFCC8);
    v_m18 = _fp2;
    _fp3 = 1.0;
    v_m14 = _fp3;
    _fp4 = u2f(g_00EAFCCC);
    v_m8 = _fp4;
    _fp5 = u2f(g_00EAFCD0);
    v_mC = _fp5;
    _fp6 = u2f(g_00EAFCD4);
    v_m10 = _fp6;
    field<uint32_t>(g_00EAD0B0, 0x5eb8) = _fp0;
    _fp7 = _fp4;
    field<uint32_t>(g_00EAD0B0, 0x5ec8) = f2u(_fp7);
    field<uint32_t>(g_00EAD0B0, 0x5ebc) = _fp1;
    _fp8 = _fp5;
    field<uint32_t>(g_00EAD0B0, 0x5ecc) = f2u(_fp8);
    field<uint32_t>(g_00EAD0B0, 0x5ec0) = _fp2;
    _fp9 = _fp6;
    field<uint8_t>(g_00EAD0B0, 0x5eb4) = 1;
    field<uint32_t>(g_00EAD0B0, 0x5ed4) = f2u(_fp9);
    field<uint32_t>(g_00EAD0B0, 0x5ec4) = _fp3;
    return g_00EAD0B0;
}
// 0x0073E0B0 - clFogCube__member_0073E0B0
// symbol-map: class clFogCube, likely, cdecl
// member of clFogCube inferred from its field signature (no role recovered)
// @lift 0073E0B0
// @this ecx
// @branches 0
// @indirect 0
// @calls 0073E120
uint32_t clFogCube__member_0073E0B0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8)
{
    double _fp0;
    (void)in_eax;
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    (void)a8;
    sub_0073E120(self, in_edi, in_esi, self);
    _fp0 = 1.0;
    field<uint8_t>(g_00EAD0B0, 0x5e60) = 0;
    field<uint8_t>(g_00EAD0B0, 0x5f10) = 0;
    field<uint32_t>(g_00EAD0B0, 0x5ec8) = f2u(_fp0);
    field<uint32_t>(g_00EAD0B0, 0x5eb8) = g_00A9F364;
    field<uint32_t>(g_00EAD0B0, 0x5ecc) = f2u(_fp0);
    field<uint32_t>(g_00EAD0B0, 0x5ebc) = g_00A9F368;
    field<uint32_t>(g_00EAD0B0, 0x5ed4) = f2u(_fp0);
    field<uint32_t>(g_00EAD0B0, 0x5ec0) = g_00A9F36C;
    field<uint32_t>(g_00EAD0B0, 0x5ec4) = g_00A9F370;
    field<uint8_t>(g_00EAD0B0, 0x5eb4) = 0;
    return g_00A9F364;
}
// 0x0073E120 - clFogCube__destroy
// symbol-map: class clFogCube, likely, cdecl
// fog-cube teardown: releases the effect registry entries, draw-object buffers and the owned
//   block under the device mutex
// @lift 0073E120
// @this ecx
// @branches 103
// @indirect 44
// @calls 00744F00, 00847CA0, 00414FA0, 00412AB0, 0060DA30
uint32_t clFogCube__destroy(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t540;
    uint32_t eax_unk = guest_undefined();
    uint32_t t550;
    uint32_t t557;
    uint32_t t559;
    uint32_t t569;
    uint32_t t576;
    uint32_t t578;
    uint32_t t580;
    uint32_t t582;
    uint32_t edx_unk = guest_undefined();
    uint32_t t597;
    uint32_t t599;
    uint32_t ebx_unk = guest_undefined();
    uint32_t t614;
    uint32_t t615;
    uint32_t t617;
    uint32_t t632;
    uint32_t t633;
    uint32_t t635;
    uint32_t t637;
    uint32_t t638;
    uint32_t r639;
    uint32_t t644;
    uint32_t t645;
    uint32_t t650;
    uint32_t v_m8;
    double _fp0;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)a2;
    (void)a0;
    (void)a1;
    (void)a7;
    if (field<uint32_t>(in_edi, 0x2588) != 0) {
        invoke(field<uint32_t>(in_edi, 0x2588), 1);
        field<uint32_t>(in_edi, 0x2588) = 0;
    }
    if (field<uint32_t>(in_edi, 0x2554) != 0) {
        invoke(field<uint32_t>(in_edi, 0x2554), 1);
        field<uint32_t>(in_edi, 0x2554) = 0;
    }
    v_m8 = 5;
    do {
        if (gmem<uint32_t>(esi_unk) != 0) {
            invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk)), 1);
            gmem<uint32_t>(esi_unk) = 0;
        }
        --field<uint32_t>(ebp_unk, 0xfffffffc);
    } while (field<uint32_t>(ebp_unk, 0xfffffffc) != 1);
    field<uint32_t>(ebp_unk, 0xfffffffc) = 5;
    do {
        if (gmem<uint32_t>(esi_unk) != 0) {
            invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk)), 1);
            gmem<uint32_t>(esi_unk) = 0;
        }
        --field<uint32_t>(ebp_unk, 0xfffffffc);
    } while (field<uint32_t>(ebp_unk, 0xfffffffc) != 1);
    if (field<uint32_t>(in_edi, 0x2580) != 0) {
        invoke(field<uint32_t>(in_edi, 0x2580), 1);
        field<uint32_t>(in_edi, 0x2580) = 0;
    }
    if (field<uint32_t>(in_edi, 0x2584) != 0) {
        invoke(field<uint32_t>(in_edi, 0x2584), 1);
        field<uint32_t>(in_edi, 0x2584) = 0;
    }
    sub_00744F00(field<uint32_t>(in_edi, 0x2618));
    if (g_00EAD0B0 != 0) {
        field<uint32_t>(g_00EAD0B0, 0x450c) = 0;
    }
    if (field<uint32_t>(in_edi, 0x258c) != 0) {
        sub_00847CA0();
        t540 = field<uint32_t>(in_edi, 0x258c);
        --g_00EAF02C;
        free(t540);
        field<uint32_t>(in_edi, 0x258c) = 0;
    }
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0;
    if (field<uint32_t>(in_edi, 0x2590) > 0) {
        goto L_0073E230;
        do {
            if (gmem<uint32_t>(field<uint32_t>(in_edi, 0x2598) + (field<uint32_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(ebp_unk, 0xfffffffc) + (field<uint32_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(ebp_unk, 0xfffffffc))) * 1) == gmem<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(ebp_unk, 0xfffffffc) + (field<uint32_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(ebp_unk, 0xfffffffc)) + field<uint32_t>(in_edi, 0x2594) * 1)) {
                gmem<uint32_t>(field<uint32_t>(in_edi, 0x2598) + (field<uint32_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(ebp_unk, 0xfffffffc) + (field<uint32_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(ebp_unk, 0xfffffffc))) * 1) = 0;
            }
            if (gmem<uint32_t>(field<uint32_t>(in_edi, 0x259c) + eax_unk * 1) == gmem<uint32_t>(eax_unk + field<uint32_t>(in_edi, 0x2594) * 1)) {
                gmem<uint32_t>(field<uint32_t>(in_edi, 0x259c) + eax_unk * 1) = 0;
            }
            t550 = gmem<uint32_t>(field<uint32_t>(in_edi, 0x2594) + eax_unk * 1);
            field<uint32_t>(ebp_unk, 0xfffffff8) = field<uint32_t>(in_edi, 0x2594) + eax_unk;
            if (t550 != 0) {
                if (field<uint32_t>(esi_unk, 0x1c) != 0) {
                    --g_00EAF02C;
                    free(eax_unk);
                    field<uint32_t>(esi_unk, 0x1c) = 0;
                }
                if (gmem<uint32_t>(esi_unk) != 0) {
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0xC0));
                    gmem<uint32_t>(esi_unk) = 0;
                }
                if (field<uint32_t>(esi_unk, 0x4) != 0) {
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0xC0));
                    field<uint32_t>(esi_unk, 0x4) = 0;
                }
                if (field<uint8_t>(esi_unk, 0x19) != 0) {
                    if (field<uint32_t>(esi_unk, 0x8) == 0) goto L_0073E2CE;
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk)), 1);
                    field<uint32_t>(esi_unk, 0x8) = 0;
                }
                --g_00EAF02C;
                free(esi_unk);
                field<uint32_t>(ebp_unk, 0xfffffff8) = 0;
            }
            t557 = field<uint32_t>(ebp_unk, 0xfffffffc) + 1;
            ++field<uint32_t>(ebp_unk, 0xfffffffc);
        } while (t557 < field<uint32_t>(in_edi, 0x2590));
    }
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0;
    if (field<uint32_t>(in_edi, 0x2590) > 0) {
        goto L_0073E310;
        do {
            t559 = gmem<uint32_t>(field<uint32_t>(in_edi, 0x2598) + eax_unk * 4);
            field<uint32_t>(ebp_unk, 0xfffffff8) = field<uint32_t>(in_edi, 0x2598) + eax_unk * 4;
            if (t559 != 0) {
                if (field<uint32_t>(esi_unk, 0x1c) != 0) {
                    --g_00EAF02C;
                    free(eax_unk);
                    field<uint32_t>(esi_unk, 0x1c) = 0;
                }
                if (gmem<uint32_t>(esi_unk) != 0) {
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0xC0));
                    gmem<uint32_t>(esi_unk) = 0;
                }
                if (field<uint32_t>(esi_unk, 0x4) != 0) {
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0xC0));
                    field<uint32_t>(esi_unk, 0x4) = 0;
                }
                if (field<uint8_t>(esi_unk, 0x19) != 0) {
                    if (field<uint32_t>(esi_unk, 0x8) == 0) goto L_0073E37A;
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk)), 1);
                    field<uint32_t>(esi_unk, 0x8) = 0;
                }
                --g_00EAF02C;
                free(esi_unk);
                field<uint32_t>(ebp_unk, 0xfffffff8) = 0;
            }
            field<uint32_t>(ebp_unk, 0xfffffffc) = eax_unk + 1;
        } while (eax_unk + 1 < field<uint32_t>(in_edi, 0x2590));
    }
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0;
    if (field<uint32_t>(in_edi, 0x2590) > 0) {
        do {
            t569 = gmem<uint32_t>(field<uint32_t>(in_edi, 0x259c) + eax_unk * 4);
            field<uint32_t>(ebp_unk, 0xfffffff8) = field<uint32_t>(in_edi, 0x259c) + eax_unk * 4;
            if (t569 != 0) {
                if (field<uint32_t>(esi_unk, 0x1c) != 0) {
                    --g_00EAF02C;
                    free(eax_unk);
                    field<uint32_t>(esi_unk, 0x1c) = 0;
                }
                if (gmem<uint32_t>(esi_unk) != 0) {
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0xC0));
                    gmem<uint32_t>(esi_unk) = 0;
                }
                if (field<uint32_t>(esi_unk, 0x4) != 0) {
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0xC0));
                    field<uint32_t>(esi_unk, 0x4) = 0;
                }
                if (field<uint8_t>(esi_unk, 0x19) != 0) {
                    if (field<uint32_t>(esi_unk, 0x8) == 0) goto L_0073E41D;
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk)), 1);
                    field<uint32_t>(esi_unk, 0x8) = 0;
                }
                --g_00EAF02C;
                free(esi_unk);
                field<uint32_t>(ebp_unk, 0xfffffff8) = 0;
            }
            field<uint32_t>(ebp_unk, 0xfffffffc) = eax_unk + 1;
        } while (eax_unk + 1 < field<uint32_t>(in_edi, 0x2590));
    }
    field<uint32_t>(in_edi, 0x2590) = 0;
    if (field<uint32_t>(in_edi, 0x2594) != 0) {
        t576 = field<uint32_t>(in_edi, 0x2594);
        --g_00EAF02C;
        free(t576);
        field<uint32_t>(in_edi, 0x2594) = 0;
    }
    if (field<uint32_t>(in_edi, 0x2598) != 0) {
        t578 = field<uint32_t>(in_edi, 0x2598);
        --g_00EAF02C;
        free(t578);
        field<uint32_t>(in_edi, 0x2598) = 0;
    }
    if (field<uint32_t>(in_edi, 0x259c) != 0) {
        t580 = field<uint32_t>(in_edi, 0x259c);
        --g_00EAF02C;
        free(t580);
        field<uint32_t>(in_edi, 0x259c) = 0;
    }
    if (field<uint32_t>(in_edi, 0x261c) != 0) {
        t582 = field<uint32_t>(in_edi, 0x261c);
        --g_00EAF02C;
        free(t582);
        field<uint32_t>(in_edi, 0x261c) = 0;
    }
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0;
    if (field<uint32_t>(in_edi, 0x2620) > 0) {
        do {
            if (gmem<uint32_t>(field<uint32_t>(in_edi, 0x2628) + edx_unk * 4 * 1) != 0) {
                invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk)), 1);
                gmem<uint32_t>(esi_unk) = 0;
            }
            if (gmem<uint32_t>(field<uint32_t>(in_edi, 0x2624) + edx_unk * 4) != 0) {
                if (gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(in_edi, 0x2624) + edx_unk * 4) + 0x58)) == gmem<uint32_t>(field<uint32_t>(in_edi, 0x2624) + edx_unk * 4)) {
                    gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(in_edi, 0x2624) + edx_unk * 4) + 0x58)) = gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(in_edi, 0x2624) + edx_unk * 4) + 4);
                }
                if (field<uint32_t>(ecx_unk, 0x4) == eax_unk) {
                    field<uint32_t>(ecx_unk, 0x4) = gmem<uint32_t>(eax_unk);
                }
                if (gmem<uint32_t>(eax_unk) != 0) {
                    gmem<uint32_t>(gmem<uint32_t>(eax_unk) + 4) = field<uint32_t>(eax_unk, 0x4);
                }
                if (field<uint32_t>(eax_unk, 0x4) != 0) {
                    field<uint32_t>(eax_unk, 0x4) = gmem<uint32_t>(eax_unk);
                }
                --g_00EAF02C;
                free(eax_unk);
                gmem<uint32_t>(esi_unk) = 0;
            }
            field<uint32_t>(ebp_unk, 0xfffffffc) = edx_unk + 1;
        } while (edx_unk + 1 < field<uint32_t>(in_edi, 0x2620));
    }
    if (field<uint32_t>(in_edi, 0x2628) != 0) {
        t597 = field<uint32_t>(in_edi, 0x2628);
        --g_00EAF02C;
        free(t597);
        field<uint32_t>(in_edi, 0x2628) = 0;
    }
    if (field<uint32_t>(in_edi, 0x2624) != 0) {
        t599 = field<uint32_t>(in_edi, 0x2624);
        --g_00EAF02C;
        free(t599);
        field<uint32_t>(in_edi, 0x2624) = 0;
    }
    field<uint32_t>(in_edi, 0x2620) = 0;
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0;
    if (field<uint32_t>(in_edi, 0x262c) > 0) {
        do {
            if (gmem<uint32_t>(field<uint32_t>(in_edi, 0x2634) + (field<uint32_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(ebp_unk, 0xfffffffc) + (field<uint32_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(ebp_unk, 0xfffffffc))) * 1) != 0) {
                invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(in_edi, 0x2634) + (field<uint32_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(ebp_unk, 0xfffffffc) + (field<uint32_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(ebp_unk, 0xfffffffc))) * 1))), 1);
                gmem<uint32_t>(field<uint32_t>(in_edi, 0x2634) + (field<uint32_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(ebp_unk, 0xfffffffc) + (field<uint32_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(ebp_unk, 0xfffffffc))) * 1) = 0;
            }
            if (gmem<uint32_t>(field<uint32_t>(in_edi, 0x2630) + ebx_unk * 1) != 0) {
                if (gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(in_edi, 0x2630) + ebx_unk * 1) + 0x58)) == gmem<uint32_t>(field<uint32_t>(in_edi, 0x2630) + ebx_unk * 1)) {
                    gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(in_edi, 0x2630) + ebx_unk * 1) + 0x58)) = gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(in_edi, 0x2630) + ebx_unk * 1) + 4);
                }
                if (field<uint32_t>(ecx_unk, 0x4) == eax_unk) {
                    field<uint32_t>(ecx_unk, 0x4) = gmem<uint32_t>(eax_unk);
                }
                if (gmem<uint32_t>(eax_unk) != 0) {
                    gmem<uint32_t>(gmem<uint32_t>(eax_unk) + 4) = field<uint32_t>(eax_unk, 0x4);
                }
                if (field<uint32_t>(eax_unk, 0x4) != 0) {
                    field<uint32_t>(eax_unk, 0x4) = gmem<uint32_t>(eax_unk);
                }
                --g_00EAF02C;
                free(eax_unk);
                gmem<uint32_t>(esi_unk + ebx_unk * 1) = 0;
            }
            t614 = field<uint32_t>(ebp_unk, 0xfffffffc) + 1;
            ++field<uint32_t>(ebp_unk, 0xfffffffc);
        } while (t614 < field<uint32_t>(in_edi, 0x262c));
    }
    if (field<uint32_t>(in_edi, 0x2634) != 0) {
        t615 = field<uint32_t>(in_edi, 0x2634);
        --g_00EAF02C;
        free(t615);
        field<uint32_t>(in_edi, 0x2634) = 0;
    }
    if (field<uint32_t>(in_edi, 0x2630) != 0) {
        t617 = field<uint32_t>(in_edi, 0x2630);
        --g_00EAF02C;
        free(t617);
        field<uint32_t>(in_edi, 0x2630) = 0;
    }
    field<uint32_t>(in_edi, 0x262c) = 0;
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0;
    if (field<uint32_t>(in_edi, 0x2638) > 0) {
        goto L_0073E6B0;
        do {
            if (gmem<uint32_t>(field<uint32_t>(in_edi, 0x2640) + (field<uint32_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(ebp_unk, 0xfffffffc) + (field<uint32_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(ebp_unk, 0xfffffffc))) * 1) != 0) {
                invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(in_edi, 0x2640) + (field<uint32_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(ebp_unk, 0xfffffffc) + (field<uint32_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(ebp_unk, 0xfffffffc))) * 1))), 1);
                gmem<uint32_t>(field<uint32_t>(in_edi, 0x2640) + (field<uint32_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(ebp_unk, 0xfffffffc) + (field<uint32_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(ebp_unk, 0xfffffffc))) * 1) = 0;
            }
            if (gmem<uint32_t>(field<uint32_t>(in_edi, 0x263c) + ebx_unk * 1) != 0) {
                if (gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(in_edi, 0x263c) + ebx_unk * 1) + 0x58)) == gmem<uint32_t>(field<uint32_t>(in_edi, 0x263c) + ebx_unk * 1)) {
                    gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(in_edi, 0x263c) + ebx_unk * 1) + 0x58)) = gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(in_edi, 0x263c) + ebx_unk * 1) + 4);
                }
                if (field<uint32_t>(ecx_unk, 0x4) == eax_unk) {
                    field<uint32_t>(ecx_unk, 0x4) = gmem<uint32_t>(eax_unk);
                }
                if (gmem<uint32_t>(eax_unk) != 0) {
                    gmem<uint32_t>(gmem<uint32_t>(eax_unk) + 4) = field<uint32_t>(eax_unk, 0x4);
                }
                if (field<uint32_t>(eax_unk, 0x4) != 0) {
                    field<uint32_t>(eax_unk, 0x4) = gmem<uint32_t>(eax_unk);
                }
                --g_00EAF02C;
                free(eax_unk);
                gmem<uint32_t>(esi_unk + ebx_unk * 1) = 0;
            }
            t632 = field<uint32_t>(ebp_unk, 0xfffffffc) + 1;
            ++field<uint32_t>(ebp_unk, 0xfffffffc);
        } while (t632 < field<uint32_t>(in_edi, 0x2638));
    }
    if (field<uint32_t>(in_edi, 0x2640) != 0) {
        t633 = field<uint32_t>(in_edi, 0x2640);
        --g_00EAF02C;
        free(t633);
        field<uint32_t>(in_edi, 0x2640) = 0;
    }
    if (field<uint32_t>(in_edi, 0x263c) != 0) {
        t635 = field<uint32_t>(in_edi, 0x263c);
        --g_00EAF02C;
        free(t635);
        field<uint32_t>(in_edi, 0x263c) = 0;
    }
    field<uint32_t>(in_edi, 0x2638) = 0;
    t637 = field<uint32_t>(g_00EAD0B8, 0x480);
    t638 = field<uint32_t>(g_00EAD0B8, 0x484);
    field<uint32_t>(ebp_unk, 0xfffffff8) = g_00EAD0B8;
    if (t637 != t638) {
        r639 = sub_00414FA0(field<uint32_t>(ebp_unk, 0xfffffff8));
        field<uint32_t>(g_00EAD0B8, 0x484) = r639;
    }
    if (field<uint32_t>(esi_unk, 0x4d4) != field<uint32_t>(esi_unk, 0x4d8)) {
        if (field<uint32_t>(esi_unk, 0x4d8) != field<uint32_t>(esi_unk, 0x4d8)) {
            do {
                gmem<uint32_t>(ecx_unk) = gmem<uint32_t>(eax_unk);
                field<uint32_t>(ecx_unk, 0x4) = field<uint32_t>(eax_unk, 0x4);
            } while (eax_unk + 8 != edx_unk);
        }
        field<uint32_t>(esi_unk, 0x4d8) = ecx_unk;
    }
    sub_00412AB0(0);
    t644 = field<uint32_t>(g_00EAD0BC, 0x240);
    t645 = field<uint32_t>(g_00EAD0BC, 0x244);
    field<uint32_t>(ebp_unk, 0xfffffff8) = field<uint32_t>(g_00EAD0BC, 0x240);
    field<uint32_t>(ebp_unk, 0xfffffffc) = g_00EAD0BC + 0x244;
    if (t644 != t645) {
        if (esi_unk != esi_unk) {
            do {
                gmem<uint32_t>(eax_unk) = field<uint32_t>(ecx_unk, 0xffffffec);
                field<uint32_t>(eax_unk, 0x4) = field<uint32_t>(ecx_unk, 0xfffffff0);
                field<uint32_t>(eax_unk, 0x8) = field<uint32_t>(ecx_unk, 0xfffffff4);
                field<uint32_t>(eax_unk, 0xc) = gmem<uint32_t>(edx_unk + eax_unk * 1 + 12);
                _fp0 = field<uint32_t>(ecx_unk, 0xfffffffc);
                field<uint32_t>(eax_unk, 0x10) = f2u(_fp0);
                t650 = gmem<uint32_t>(ecx_unk);
                field<uint32_t>(eax_unk, 0x14) = gmem<uint32_t>(ecx_unk);
                field<uint8_t>(eax_unk, 0x18) = (uint8_t)(t650 & 0xFFFFFF00 | field<uint8_t>(ecx_unk, 0x4) & 0xFF);
            } while (ecx_unk + 0x1C - 0x14 != esi_unk);
        }
        gmem<uint32_t>(ecx_unk) = eax_unk;
    }
    sub_0060DA30();
    invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x267c), 0x1c), 0);
    if (in_edi + 0x18C8FC != 0) {
        WaitForSingleObject(gmem<uint32_t>(gmem<uint32_t>(g_00EC29D4) + 0x18), gmem<uint32_t>(gmem<uint32_t>(g_00EC29D4) + 0x18), 0xFFFFFFFF);
        if (gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(g_00EC29D4) + 4)) == gmem<uint32_t>(gmem<uint32_t>(g_00EC29D4) + 4)) goto L_0073E8F6;
        L_0073E8A0:;
        if (in_edi + 0x18C8FC == field<uint32_t>(ecx_unk, 0x28)) {
            if (field<uint8_t>(ecx_unk, 0x35) != 0) goto L_0073E8E7;
            if (field<uint8_t>(field<uint32_t>(ecx_unk, 0x8), 0x35) != 0) {
                if (gmem<uint8_t>(gmem<uint32_t>(eax_unk) + 0x35) != 0) goto L_0073E8E7;
                do {
                } while (gmem<uint8_t>(gmem<uint32_t>(eax_unk) + 0x35) == 0);
            } else {
                if (field<uint8_t>(field<uint32_t>(ecx_unk, 0x4), 0x35) == 0) {
                    do {
                        if (ecx_unk != field<uint32_t>(eax_unk, 0x8)) goto L_0073E8E5;
                    } while (field<uint8_t>(field<uint32_t>(eax_unk, 0x4), 0x35) == 0);
                }
            }
            if (ecx_unk != gmem<uint32_t>(gmem<uint32_t>(g_00EC29D4) + 4)) goto L_0073E8A0;
        } else {
            --field<uint32_t>(ecx_unk, 0x2c);
            if (field<uint32_t>(ecx_unk, 0x2c) - 1 != 0) goto L_0073E8F6;
            ++field<uint32_t>(esi_unk, 0x10);
        }
        ReleaseMutex(field<uint32_t>(esi_unk, 0x18));
    }
    invoke(field<uint32_t>(field<uint32_t>(in_edi, 0xc77bc), 0x1c), 0);
    if (in_edi + 0x18CA40 != 0) {
        WaitForSingleObject(gmem<uint32_t>(gmem<uint32_t>(g_00EC29D4) + 0x18), gmem<uint32_t>(gmem<uint32_t>(g_00EC29D4) + 0x18), 0xFFFFFFFF);
        if (gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(g_00EC29D4) + 4)) == gmem<uint32_t>(gmem<uint32_t>(g_00EC29D4) + 4)) goto L_0073E996;
        L_0073E940:;
        if (in_edi + 0x18CA40 == field<uint32_t>(ecx_unk, 0x28)) {
            if (field<uint8_t>(ecx_unk, 0x35) != 0) goto L_0073E987;
            if (field<uint8_t>(field<uint32_t>(ecx_unk, 0x8), 0x35) != 0) {
                if (gmem<uint8_t>(gmem<uint32_t>(eax_unk) + 0x35) != 0) goto L_0073E987;
                do {
                } while (gmem<uint8_t>(gmem<uint32_t>(eax_unk) + 0x35) == 0);
            } else {
                if (field<uint8_t>(field<uint32_t>(ecx_unk, 0x4), 0x35) == 0) {
                    do {
                        if (ecx_unk != field<uint32_t>(eax_unk, 0x8)) goto L_0073E985;
                    } while (field<uint8_t>(field<uint32_t>(eax_unk, 0x4), 0x35) == 0);
                }
            }
            if (ecx_unk != gmem<uint32_t>(gmem<uint32_t>(g_00EC29D4) + 4)) goto L_0073E940;
        } else {
            --field<uint32_t>(ecx_unk, 0x2c);
            if (field<uint32_t>(ecx_unk, 0x2c) - 1 != 0) goto L_0073E996;
            ++field<uint32_t>(esi_unk, 0x10);
        }
        ReleaseMutex(field<uint32_t>(esi_unk, 0x18));
    }
    field<uint32_t>(in_edi, 0x14) = 0x16;
    field<uint32_t>(in_edi, 0x18) = 6;
    if (field<uint32_t>(in_edi, 0x2658) > 0) {
        goto L_0073E9C0;
        do {
            gmem<uint32_t>(field<uint32_t>(in_edi, 0x2650) + eax_unk * 4) = 0;
        } while (eax_unk + 1 < field<uint32_t>(in_edi, 0x2658));
        field<uint8_t>(in_edi, 0x265c) = 0;
    return guest_undefined();
    }
    field<uint8_t>(in_edi, 0x265c) = 0;
    return 0;
    L_0073E230:;
    L_0073E2CE:;
    L_0073E310:;
    L_0073E37A:;
    L_0073E41D:;
    L_0073E6B0:;
    L_0073E8E5:;
    L_0073E8E7:;
    L_0073E8F6:;
    L_0073E985:;
    L_0073E987:;
    L_0073E996:;
    L_0073E9C0:;
}
    }
}
