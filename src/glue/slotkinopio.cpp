// ---------------------------------------------------------------------------
// slotkinopio.cpp - reconstructed glue sources, group "slotkinopio" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/slotkinopio.h"
#include "mkdx/glue/gameeffect.h"
#include "mkdx/glue/mat4.h"
namespace mkdx {
    namespace glue {
// 0x007D4D00 - slotkinopio__007D4D00
// symbol-map: confirmed, stdcall, 8 args
// member of ..\Menu\Model\SlotKinopio.cpp (function-local source path)
// @lift 007D4D00
// @this ecx
// @branches 51
// @indirect 12
// @calls 0068D240, 0060D9F0, 0068D2A0, 00838180, 00837340, 00433D20, 0040F9C0, 00838050, 005E3EB0, 00837920, 008379F0, 008380C0, 0068D510, 00690940, 008386E0, 004C1920, 00410120, 008C68A1
uint32_t slotkinopio__007D4D00(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r241;
    uint32_t r242;
    uint32_t r243;
    uint32_t esp_after_call115 = guest_undefined();
    uint32_t t245;
    uint32_t esp_after_call116 = guest_undefined();
    uint32_t __df__ = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t r248;
    uint32_t _cb = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t r254;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t r260;
    uint32_t esp_after_call119 = guest_undefined();
    uint32_t esp_after_call120 = guest_undefined();
    uint32_t t263;
    uint32_t t264;
    uint32_t esp_after_call121 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t r266;
    uint32_t esp_after_call123 = guest_undefined();
    uint32_t esp_after_call124 = guest_undefined();
    uint32_t t274;
    uint32_t t273;
    uint32_t esp_after_call126 = guest_undefined();
    uint32_t r283;
    uint32_t esp_after_call128 = guest_undefined();
    uint32_t esp_after_call129 = guest_undefined();
    uint32_t t291;
    uint32_t t290 = guest_undefined();
    uint32_t esp_after_call134 = guest_undefined();
    uint32_t t294;
    uint32_t ebp_unk = guest_undefined();
    uint32_t t297;
    uint32_t t296 = guest_undefined();
    uint32_t t302;
    uint32_t t301 = guest_undefined();
    uint32_t t306;
    uint32_t t305 = guest_undefined();
    uint32_t r312;
    uint32_t r313;
    uint32_t r314;
    uint32_t r315;
    uint32_t fpu_top = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0;
    uint32_t r319;
    uint32_t fpu_sw;
    uint32_t eax_unk = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp4;
    double _fp3;
    double _fp5;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x74 + 0x70) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x74;
    if (gmem<uint32_t>(a0) != 0) {
        r241 = sub_0068D240();
        if ((uint8_t)r241 == 0) {
            if (gmem<uint32_t>(gmem<uint32_t>(a0) + 0x134) != 2) goto L_007D5041;
            if (field<uint32_t>(a0, 0x4) == 0) goto L_007D5041;
            if (field<uint32_t>(a0, 0x4) == 0) goto L_007D5041;
            r242 = invoke(field<uint32_t>(field<uint32_t>(a0, 0x4), 0x20));
            if (r242 != 0) goto L_007D5041;
            r243 = sub_0060D9F0();
            if (r243 == 0) goto L_007D5041;
            if (field<uint8_t>(a0, 0x114) == 0) {
                sub_0068D2A0(0, gmem<uint32_t>(a0), 0, 1, 1);
                _fp0 = 0.0;
                t245 = field<uint32_t>(a0, 0x4);
                gmem<uint32_t>(esp_after_call115 + 0x34) = f2u(_fp0);
                gmem<uint32_t>(esp_after_call115 + 0x30) = f2u(_fp0);
                gmem<uint32_t>(esp_after_call115 + -4 + 0x30) = f2u(_fp0);
                invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(t245)) + 0x78), 0, esp_after_call115 + -4 + 0x30, 0);
                r248 = sub_00838180(esp_after_call116 + -4 + 0x30, esp_after_call116 + 0x38);
                if (!__df__) {
                    if (_n) {
                        if (a0 + 8 - r248 >= _cb && r248 - (a0 + 8) >= _cb) {
                            guest_memcpy(a0 + 8, r248, _cb);
                        }
                        __l_loop252:;
                        if (_n) {
                            gmem<uint32_t>(a0 + 8 + _cb) = gmem<uint32_t>(r248 + _cb);
                            goto __l_loop252;
                        }
                    }
                }
                __l_loop253:;
                if (0) {
                    gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
                    goto __l_loop253;
                }
                r254 = sub_00837340();
                if (!__df__) {
                    if (_n) {
                        if (a0 + 8 - r254 >= _cb && r254 - (a0 + 8) >= _cb) {
                            guest_memcpy(a0 + 8, r254, _cb);
                        }
                        __l_loop258:;
                        if (_n) {
                            gmem<uint32_t>(a0 + 8 + _cb) = gmem<uint32_t>(r254 + _cb);
                            goto __l_loop258;
                        }
                    }
                }
                __l_loop259:;
                if (0) {
                    gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
                    goto __l_loop259;
                }
                field<uint8_t>(a0, 0x114) = 1;
            }
            _fp0 = field<uint32_t>(a0, 0xec);
            gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
            r260 = sub_00433D20(a0 + 0xD4, ecx_unk);
            _fp0 = gmem<uint32_t>(r260);
            _fp0 = _fp0 + field<uint32_t>(a0, 0xc8);
            field<uint32_t>(a0, 0xc8) = f2u(_fp0);
            _fp1 = field<uint32_t>(r260, 0x4);
            _fp1 = _fp1 + gmem<uint32_t>(a0 + 0xC8 + 4);
            gmem<uint32_t>(a0 + 0xC8 + 4) = f2u(_fp1);
            _fp2 = field<uint32_t>(r260, 0x8);
            _fp2 = _fp2 + gmem<uint32_t>(a0 + 0xC8 + 8);
            gmem<uint32_t>(a0 + 0xC8 + 8) = f2u(_fp2);
            _fp3 = field<uint32_t>(a0, 0xe0);
            _fp4 = field<uint32_t>(a0, 0xf0);
            _fp4 = _fp4 * field<uint32_t>(a0, 0xd4);
            _fp3 = _fp3 - _fp4;
            field<uint32_t>(a0, 0xe0) = f2u(_fp3);
            _fp5 = field<uint32_t>(a0, 0xd4);
            _fp5 = _fp5 * g_00A17A28;
            gmem<uint32_t>(esp_after_call119 + -4 + 0x14) = f2u(_fp5);
            sub_0040F9C0(a0 + 0xC8, a0 + 0xF8);
            t263 = field<uint32_t>(a0, 0x108);
            t264 = field<uint32_t>(a0, 0x10c);
            gmem<uint32_t>(esp_after_call120 + 0x2C) = field<uint32_t>(a0, 0x104);
            _fp0 = gmem<uint32_t>(esp_after_call120 + 0x2C);
            _fp0 = _fp0 * field<uint32_t>(a0, 0xd4);
            gmem<uint32_t>(esp_after_call120 + 0x30) = t263;
            gmem<uint32_t>(esp_after_call120 + -4 + 0x30) = f2u(_fp0);
            gmem<uint32_t>(esp_after_call120 + -4 + 0x38) = t264;
            sub_0040F9C0(esp_after_call120 + -4 + 0x30, esp_after_call120 + 0x14);
            _fp0 = 0.0;
            gmem<uint32_t>(a0 + 0x48 + 0x38) = f2u(_fp0);
            gmem<uint32_t>(a0 + 0x48 + 0x34) = f2u(_fp0);
            gmem<uint32_t>(a0 + 0x48 + 0x30) = f2u(_fp0);
            gmem<uint32_t>(a0 + 0x48 + 0x2C) = f2u(_fp0);
            gmem<uint32_t>(a0 + 0x48 + 0x24) = f2u(_fp0);
            gmem<uint32_t>(a0 + 0x48 + 0x20) = f2u(_fp0);
            gmem<uint32_t>(a0 + 0x48 + 0x1C) = f2u(_fp0);
            gmem<uint32_t>(a0 + 0x48 + 0x18) = f2u(_fp0);
            gmem<uint32_t>(a0 + 0x48 + 0x10) = f2u(_fp0);
            gmem<uint32_t>(a0 + 0x48 + 12) = f2u(_fp0);
            gmem<uint32_t>(a0 + 0x48 + 8) = f2u(_fp0);
            gmem<uint32_t>(a0 + 0x48 + 4) = f2u(_fp0);
            _fp1 = 1.0;
            gmem<uint32_t>(a0 + 0x48 + 0x3C) = f2u(_fp1);
            gmem<uint32_t>(a0 + 0x48 + 0x28) = f2u(_fp1);
            gmem<uint32_t>(a0 + 0x48 + 0x14) = f2u(_fp1);
            field<uint32_t>(a0, 0x48) = f2u(_fp1);
            _fp2 = gmem<uint32_t>(esp_after_call121 + -4 + 0x14);
            _fp2 = _fp2 * g_00A17908;
            gmem<uint32_t>(esp_after_call121 + -4 + 0x14) = f2u(_fp2);
            _fp3 = gmem<uint32_t>(esp_after_call121 + -4 + 0x14);
            gmem<uint32_t>(esp_after_call121 + -4) = f2u(_fp3);
            r266 = sub_00838050(ecx_clobber);
            sub_005E3EB0(r266);
            _fp0 = field<uint32_t>(a0, 0xe4);
            gmem<uint32_t>(esp_after_call123 - 12 + 8) = f2u(_fp0);
            _fp1 = field<uint32_t>(a0, 0xe4);
            gmem<uint32_t>(esp_after_call123 - 12 + 4) = f2u(_fp1);
            _fp2 = field<uint32_t>(a0, 0xe4);
            gmem<uint32_t>(esp_after_call123 - 12) = f2u(_fp2);
            sub_00837920(a0 + 0x48);
            sub_008379F0(esp_after_call124 + -4 + 0x18, a0 + 0x48);
            _fp0 = 0.0;
            if (!__df__) {
                if (_n) {
                    if (gmem<uint32_t>(a0) + 0x44 - (a0 + 0x48) >= _cb && a0 + 0x48 - (gmem<uint32_t>(a0) + 0x44) >= _cb) {
                        t273 = gmem<uint32_t>(a0);
                        t274 = gmem<uint32_t>(a0) + 0x44;
                        guest_memcpy(gmem<uint32_t>(a0) + 0x44, a0 + 0x48, _cb);
                    }
                    __l_loop275:;
                    if (_n) {
                        gmem<uint32_t>(t274 + _cb) = gmem<uint32_t>(a0 + 0x48 + _cb);
                        goto __l_loop275;
                    }
                }
            }
            __l_loop276:;
            if (0) {
                gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
                goto __l_loop276;
            }
            if (!__df__) {
                if (_n) {
                    if (t273 + 4 - (a0 + 0x48) >= _cb && a0 + 0x48 - (t273 + 4) >= _cb) {
                        guest_memcpy(t273 + 4, a0 + 0x48, _cb);
                    }
                    __l_loop280:;
                    if (_n) {
                        gmem<uint32_t>(t273 + 4 + _cb) = gmem<uint32_t>(a0 + 0x48 + _cb);
                        goto __l_loop280;
                    }
                }
            }
            __l_loop281:;
            if (0) {
                gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
                goto __l_loop281;
            }
            field<uint32_t>(a0, 0xc0) = f2u(_fp0);
            field<uint32_t>(a0, 0xbc) = f2u(_fp0);
            field<uint32_t>(a0, 0xb8) = f2u(_fp0);
            field<uint32_t>(a0, 0xb4) = f2u(_fp0);
            field<uint32_t>(a0, 0xac) = f2u(_fp0);
            field<uint32_t>(a0, 0xa8) = f2u(_fp0);
            field<uint32_t>(a0, 0xa4) = f2u(_fp0);
            field<uint32_t>(a0, 0xa0) = f2u(_fp0);
            field<uint32_t>(a0, 0x98) = f2u(_fp0);
            field<uint32_t>(a0, 0x94) = f2u(_fp0);
            field<uint32_t>(a0, 0x90) = f2u(_fp0);
            gmem<uint32_t>(a0 + 0x88 + 4) = f2u(_fp0);
            _fp1 = 1.0;
            gmem<uint32_t>(a0 + 0x88 + 0x3C) = f2u(_fp1);
            gmem<uint32_t>(a0 + 0x88 + 0x28) = f2u(_fp1);
            gmem<uint32_t>(a0 + 0x88 + 0x14) = f2u(_fp1);
            field<uint32_t>(a0, 0x88) = f2u(_fp1);
            sub_005E3EB0(a0 + 8);
            _fp0 = field<uint32_t>(a0, 0xe0);
            gmem<uint32_t>(esp_after_call126 + -4) = f2u(_fp0);
            r283 = sub_008380C0(ecx_clobber);
            sub_005E3EB0(r283);
            _fp0 = field<uint32_t>(a0, 0xe8);
            gmem<uint32_t>(esp_after_call128 - 12 + 8) = f2u(_fp0);
            _fp1 = field<uint32_t>(a0, 0xe8);
            gmem<uint32_t>(esp_after_call128 - 12 + 4) = f2u(_fp1);
            _fp2 = field<uint32_t>(a0, 0xe8);
            gmem<uint32_t>(esp_after_call128 - 12) = f2u(_fp2);
            sub_00837920(a0 + 0x88);
            sub_008379F0(esp_after_call129 + -4 + 0x24, a0 + 0x88);
            if (field<uint32_t>(a0, 0x4) != 0) {
                invoke(field<uint32_t>(field<uint32_t>(a0, 0x4), 0xe8), a0 + 0x88);
            }
            if (field<uint32_t>(field<uint32_t>(a0, 0x4), 0x4) != 0) {
                invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x4), 0x4), 0xe8), a0 + 0x88);
            }
            if (field<uint32_t>(field<uint32_t>(a0, 0x4), 0x8) == 0) goto L_007D5041;
            invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x4), 0x8), 0x5c), a0 + 0x88);
        }
        if (gmem<uint32_t>(a0) == 0) goto L_007D5064;
        _fp0 = a1;
        t291 = gmem<uint32_t>(a0);
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
        invoke(t290, gmem<uint32_t>(a0));
        _fp0 = a1;
        t294 = gmem<uint32_t>(a0);
        gmem<uint32_t>(esp_after_call134 + -4) = f2u(_fp0);
        sub_0068D510(t294, t294, ecx_clobber);
    }
    if (field<uint32_t>(a0, 0x4) != 0) {
        if (field<uint8_t>(field<uint32_t>(a0, 0x4), 0x19) != 0) {
            if (field<uint32_t>(field<uint32_t>(a0, 0x4), 0x8) == 0) goto L_007D508A;
            _fp0 = field<uint32_t>(ebp_unk, 0xc);
            t297 = field<uint32_t>(field<uint32_t>(a0, 0x4), 0x8);
            gmem<uint32_t>(esp_after_call0 + -8) = f2u(_fp0);
            invoke(t296, field<uint32_t>(field<uint32_t>(a0, 0x4), 0x8), 0);
        }
        if (gmem<uint32_t>(esi_unk) != 0) {
            _fp0 = field<uint32_t>(ebp_unk, 0xc);
            t302 = gmem<uint32_t>(esi_unk);
            gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
            invoke(t301, gmem<uint32_t>(esi_unk));
        }
        if (field<uint32_t>(esi_unk, 0x4) != 0) {
            _fp0 = field<uint32_t>(ebp_unk, 0xc);
            t306 = field<uint32_t>(esi_unk, 0x4);
            gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
            invoke(t305, ecx_unk);
        }
        if (field<uint32_t>(a0, 0x4) != 0) {
            invoke(field<uint32_t>(field<uint32_t>(a0, 0x4), 0x54));
        }
        if (field<uint32_t>(field<uint32_t>(a0, 0x4), 0x4) == 0) goto L_007D50D9;
        invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x4), 0x4), 0x54));
    }
    if (gmem<uint32_t>(a0) != 0) {
        r312 = sub_0068D240();
        if ((uint8_t)r312 != 0) goto L_007D51FB;
        if (gmem<uint32_t>(gmem<uint32_t>(a0) + 0x134) != 2) goto L_007D51FB;
        if (field<uint32_t>(a0, 0x4) == 0) goto L_007D51FB;
        if (field<uint32_t>(a0, 0x4) == 0) goto L_007D51FB;
        r313 = invoke(field<uint32_t>(field<uint32_t>(a0, 0x4), 0x20));
        if (r313 != 0) goto L_007D51FB;
        r314 = sub_0060D9F0();
        if (r314 == 0) goto L_007D51FB;
        if (field<uint8_t>(a0, 0x115) == 0) goto L_007D51FB;
        if (field<uint8_t>(a0, 0x116) != 0) goto L_007D51FB;
        if (field<uint32_t>(a0, 0x110) != 0) {
            r315 = sub_00690940(a0 + 0x48, 0);
            field<uint32_t>(a0, 0x110) = r315;
        } else {
            sub_008386E0(0x8B);
            sub_004C1920(field<uint32_t>(a0, 0x110), field<uint32_t>(a0, 0x110));
        }
        _fp0 = field<uint32_t>(a0, 0xcc);
        _fp1 = field<uint32_t>(a0, 0xc8);
        _fp2 = field<uint32_t>(a0, 0xd0);
        _fp3 = _fp1;
        _fp1 = _fp1 * _fp3;
        _fp4 = _fp0;
        _fp0 = _fp0 * _fp4;
        _fp0 = _fp0 + _fp1;
        _fp2 = _fp2 * _fp2;
        _fp0 = _fp0 + _fp2;
        gmem<uint32_t>(esp_after_call0 + -4 + 0x14) = f2u(_fp0);
        _fp5 = gmem<uint32_t>(esp_after_call0 + -4 + 0x14);
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp5);
        r319 = sub_00410120(ecx_clobber);
        _ft0 = fpu_top;
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp0 = field<uint32_t>(a0, 0xf4);
        fpu_sw = fcompare(_fp0, _fp1);
        if (parity8((uint8_t)((r319 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41)) goto L_007D51FB;
        _fp0 = 0.0;
        fpu_sw = fcompare(_fp0, field<uint32_t>(a0, 0xc8));
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
            _ft0 = _ft0 + 1 & 7;
            _fp0 = 1.0;
        } else {
            _ft0 = _ft0 + 1 & 7;
            _fp0 = g_00992668;
        }
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(a0, 0xd4) = f2u(_fp0);
    }
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x7c) ^ esp_after_call0 + 12);
    L_007D5041:;
    L_007D5064:;
    L_007D508A:;
    L_007D50D9:;
    L_007D51FB:;
}
    }
}
