// ---------------------------------------------------------------------------
// clAbnmlCndRubs.cpp - reconstructed glue sources, group "clAbnmlCndRubs" (9 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clAbnmlCndRubs.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00641850 - clAbnmlCndRubs__effect_update
// symbol-map: class clAbnmlCndRubs, likely, thiscall, 4 args
// condition-rubs effect update: creates the per-condition effect object and advances its
//   animation
// @lift 00641850
// @this ecx
// @branches 74
// @indirect 4
// @calls 00837340, 00837BC0, 0066A230, 006CE390, 006CE460, 006CECD0, 00830CA0, 0065E8F0, 00690760, 006696F0, 004B75D0, 00625990, 00642CF0, 008C68A1
uint32_t clAbnmlCndRubs__effect_update(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7, uint32_t a3, uint32_t a4)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t c = guest_undefined();
    uint32_t esp_after_call78 = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t fpu_top = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t fpu_sw;
    uint32_t __df__ = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t _cb = guest_undefined();
    uint32_t t208;
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t t207;
    uint32_t t211;
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t t218;
    uint32_t t220;
    uint32_t esp_after_call79 = guest_undefined();
    uint32_t r226;
    uint32_t esp_after_call80 = guest_undefined();
    uint32_t r232;
    uint32_t t233;
    uint32_t edx_unk = guest_undefined();
    uint32_t r236;
    uint32_t r237;
    uint32_t edx_clobber = guest_undefined();
    uint32_t r238;
    uint32_t r239;
    uint32_t r240;
    uint32_t r241;
    uint32_t __pf__ = guest_undefined();
    uint32_t r243;
    uint32_t t244;
    uint32_t r248;
    uint32_t _jt;
    uint32_t r259;
    uint32_t t261;
    uint32_t esp_after_call102 = guest_undefined();
    uint32_t t265;
    uint32_t t263;
    uint32_t t266;
    uint32_t esp_after_call0 = guest_undefined();
    double _fp0;
    double _fp1;
    double _fp3;
    double _fp2;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    (void)a1;
    (void)a7;
    (void)a3;
    (void)a4;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x24C + 0x248) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x24C;
    field<uint32_t>(self, 0x8) = g_00EAED9C + ((c << field<uint32_t>(self, 0x4)) + field<uint32_t>(self, 0x4)) * 4 + 0x4F0;
    gmem<uint32_t>(esp_after_call78 + -12 + 12) = a0;
    if ((int32_t)(g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x24C) < 0) {
        if (eax_unk <= 5) goto L_006418AC;
    }
    _ft0 = fpu_top;
    _fp0 = gmem<uint32_t>(ecx_unk + eax_unk * 4 + 0x28);
    field<uint32_t>(self, 0x14) = f2u(_fp0);
    _fp1 = 0.0;
    field<uint32_t>(self, 0xc) = f2u(_fp1);
    _fp2 = field<uint32_t>(ecx_unk, 0x14);
    _fp3 = _fp1;
    fpu_sw = fcompare(_fp3, _fp2);
    if (parity8((uint8_t)((ecx_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x44)) {
        if (!__df__) {
            if (_n) {
                if (esp_unk + 0x30 - (field<uint32_t>(a0, 0xcc) + 0x20) >= _cb && field<uint32_t>(a0, 0xcc) + 0x20 - (esp_unk + 0x30) >= _cb) {
                    t207 = field<uint32_t>(a0, 0xcc);
                    t208 = field<uint32_t>(a0, 0xcc) + 0x20;
                    guest_memcpy(esp_unk + 0x30, field<uint32_t>(a0, 0xcc) + 0x20, _cb);
                }
                __l_loop209:;
                if (_n) {
                    gmem<uint32_t>(esp_unk + 0x30 + _cb) = gmem<uint32_t>(t208 + _cb);
                    goto __l_loop209;
                }
            }
        }
        __l_loop210:;
        if (0) {
            gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
            goto __l_loop210;
        }
        _fp0 = field<uint32_t>(field<uint32_t>(self, 0x8), 0x14);
        _fp0 = _fp0 * field<uint32_t>(esp_unk, 0xbc);
        t211 = gmem<uint32_t>(t207) + 0x4E0;
        field<uint32_t>(esp_unk, 0xbc) = f2u(_fp0);
        if (!__df__) {
            if (_n) {
                if (t211 - (esp_unk + 0x30) >= _cb && esp_unk + 0x30 - t211 >= _cb) {
                    guest_memcpy(t211, esp_unk + 0x30, _cb);
                }
                __l_loop215:;
                if (_n) {
                    gmem<uint32_t>(t211 + _cb) = gmem<uint32_t>(esp_unk + 0x30 + _cb);
                    goto __l_loop215;
                }
            }
        }
        __l_loop216:;
        if (0) {
            gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
            goto __l_loop216;
        }
    }
    _ft0 = _ft0 + 7 & 7;
    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp0 = field<uint32_t>(field<uint32_t>(self, 0x8), 0x18);
    fpu_sw = fcompare(_fp0, _fp1);
    if (parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x44)) {
        t218 = field<uint32_t>(a0, 0x770);
        field<uint32_t>(esp_unk, 0x10) = field<uint32_t>(field<uint32_t>(a0, 0xcc), 0x7c) + 4;
        field<uint32_t>(esp_unk, 0x18) = field<uint32_t>(a0, 0x76c);
        t220 = field<uint32_t>(a0, 0x774);
        field<uint32_t>(esp_unk, 0x1c) = t218;
        field<uint32_t>(esp_unk, 0x20) = t220;
        if (!__df__) {
            if (_n) {
                if (esp_unk + 0x1D0 - (a0 + 0x5E8) >= _cb && a0 + 0x5E8 - (esp_unk + 0x1D0) >= _cb) {
                    guest_memcpy(esp_unk + 0x1D0, a0 + 0x5E8, _cb);
                }
                __l_loop224:;
                if (_n) {
                    gmem<uint32_t>(esp_unk + 0x1D0 + _cb) = gmem<uint32_t>(a0 + 0x5E8 + _cb);
                    goto __l_loop224;
                }
            }
        }
        __l_loop225:;
        if (0) {
            gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
            goto __l_loop225;
        }
        r226 = sub_00837340();
        if (!__df__) {
            if (_n) {
                if (esp_after_call79 + 0x1D0 - r226 >= _cb && r226 - (esp_after_call79 + 0x1D0) >= _cb) {
                    guest_memcpy(esp_after_call79 + 0x1D0, r226, _cb);
                }
                __l_loop230:;
                if (_n) {
                    gmem<uint32_t>(esp_after_call79 + 0x1D0 + _cb) = gmem<uint32_t>(r226 + _cb);
                    goto __l_loop230;
                }
            }
        }
        __l_loop231:;
        if (0) {
            gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
            goto __l_loop231;
        }
        r232 = sub_00837BC0(esp_after_call79 + -4 + 0x1C, esp_after_call79 + 0x1D0);
        _fp0 = gmem<uint32_t>(esp_after_call80 + 0x24);
        field<uint32_t>(self, 0x1c) = f2u(_fp0);
        _fp1 = 0.0;
        fpu_sw = fcompare(_fp1, _fp0);
        if (parity8((uint8_t)((r232 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) {
            _ft0 = _ft0 + 1 & 7;
            _fp0 = field<uint32_t>(field<uint32_t>(self, 0x8), 0x18);
        } else {
            _ft0 = _ft0 + 1 & 7;
            _fp0 = field<uint32_t>(field<uint32_t>(self, 0x8), 0x18);
            _fp0 = -_fp0;
        }
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        t233 = field<uint32_t>(esp_unk, 0x10);
        field<uint32_t>(esp_unk, 0x14) = f2u(_fp0);
        _fp1 = field<uint32_t>(esp_unk, 0x14);
        field<uint32_t>(t233, 0x3c) = f2u(_fp1);
    }
    if (field<uint8_t>(field<uint32_t>(self, 0x8), 0x1c) != 0) {
        sub_0066A230(field<uint32_t>(edx_unk, 0xf8), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), 1);
    }
    r236 = sub_006CE390();
    if (r236 != gmem<uint32_t>(field<uint32_t>(self, 0x4) * 4 + 0x996AD0)) goto L_00641A0D;
    r237 = sub_006CE460(guest_undefined());
    if (r237 != gmem<uint32_t>(field<uint32_t>(self, 0x4) * 4 + 0x996AD0)) goto L_00641A0D;
    if (gmem<uint32_t>(field<uint32_t>(self, 0x4) * 4 + 0x996AD0) == 0x50) goto L_00641A0D;
    if (gmem<uint32_t>(field<uint32_t>(self, 0x4) * 4 + 0x996AD0) != 0x6D) {
        L_00641A0D:;
        if (field<uint32_t>(self, 0x34) == 0) goto L_00641A62;
        if (field<uint32_t>(field<uint32_t>(self, 0x34), 0x48) >= 0) goto L_00641A1E;
        L_00641A1E:;
        if (g_00EAEE9C == 0) goto L_00641ABC;
        if ((int32_t)edi_unk <= 0xFFFFFFFF) goto L_00641ABC;
        if (field<uint32_t>(edx_clobber, 0x804) == 0) goto L_00641ABC;
        r238 = invoke(field<uint32_t>(field<uint32_t>(edx_clobber, 0x804), 0x78));
        if ((uint8_t)r238 == 0) goto L_00641AB8;
        r239 = sub_006CECD0(field<uint32_t>(field<uint32_t>(edx_clobber, 0x804), 0xc40));
        if ((int32_t)r239 <= 1) goto L_00641AB8;
    } else {
        if (g_00EAEE9C == 0) goto L_00641ABC;
        if ((int32_t)gmem<uint32_t>(field<uint32_t>(self, 0x4) * 4 + 0x996AD0) <= 0xFFFFFFFF) goto L_00641ABC;
        if (field<uint32_t>(edx_clobber, 0x804) == 0) goto L_00641ABC;
        r240 = invoke(field<uint32_t>(field<uint32_t>(edx_clobber, 0x804), 0x78));
        if ((uint8_t)r240 == 0) goto L_00641AB8;
        r241 = sub_006CECD0(field<uint32_t>(field<uint32_t>(edx_clobber, 0x804), 0xc40));
        if ((int32_t)r241 <= 1) goto L_00641AB8;
    }
    if (field<uint32_t>(g_00EAEE9C, 0x158) + ecx_unk * 4 != 0) {
        _fp0 = gmem<uint32_t>(field<uint32_t>(g_00EAEE9C, 0x158) + ecx_unk * 4 + 8);
        _fp0 = _fp0 + field<uint32_t>(self, 0x14);
        field<uint32_t>(self, 0x14) = f2u(_fp0);
    }
    L_00641ABC:;
    _fp0 = field<uint32_t>(field<uint32_t>(self, 0x8), 0x20);
    _fp1 = 1.0;
    fpu_sw = fcompare(_fp1, _fp0);
    if (__pf__) {
        r243 = sub_00830CA0(field<uint32_t>(self, 0x8), 0x18);
        if (r243 == 0) {
            _fp0 = field<uint32_t>(field<uint32_t>(self, 0x8), 0x24);
            t244 = field<uint32_t>(self, 0x8);
            field<uint32_t>(esp_unk, 0x10) = f2u(_fp0);
            _fp1 = field<uint32_t>(t244, 0x20);
            gmem<uint32_t>(eax_unk) = f2u(_fp1);
            _fp2 = field<uint32_t>(esp_unk, 0x10);
            field<uint32_t>(eax_unk, 0x4) = f2u(_fp2);
            _fp3 = 0.0;
            field<uint32_t>(eax_unk, 0x8) = f2u(_fp3);
            field<uint32_t>(eax_unk, 0xc) = f2u(_fp3);
            field<uint32_t>(eax_unk, 0x10) = f2u(_fp3);
            field<uint32_t>(eax_unk, 0x14) = f2u(_fp3);
        }
        field<uint32_t>(self, 0x28) = eax_unk;
    }
    if (field<uint32_t>(self, 0x30) == 0) {
        if (field<uint32_t>(self, 0x4) != 0x25) goto L_00641BC2;
        if (field<uint32_t>(edx_unk, 0xd0) == 0) {
            if (field<uint32_t>(edx_unk, 0xc3c) != 5) goto L_00641B78;
            sub_0065E8F0(field<uint32_t>(esp_unk, 0xc));
            if (gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(edx_unk, 0xd0), 0x4), 0xc) + field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(edx_unk, 0xd0), 0x4), 0xc), 0x8a4) * 4 + 0x894) + 0x108)) != 0) {
                invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(edx_unk, 0xd0), 0x4), 0xc) + field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(edx_unk, 0xd0), 0x4), 0xc), 0x8a4) * 4 + 0x894) + 0x108))) + 0x70), eax_unk);
                goto L_00641B7A;
            }
        }
        if (g_00EAEE68 == 0) {
            r248 = sub_00690760();
            if ((uint8_t)r248 != 0) goto L_00641BBD;
            sub_006696F0(field<uint32_t>(edx_unk, 0xf8) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(edx_unk, 0xf8), 0x348) & 0xFF, field<uint32_t>(edx_unk, 0xf8), edx_unk + 0x6D8, edi_unk, 1);
        }
        field<uint32_t>(self, 0x30) = eax_unk;
    }
    if (field<uint8_t>(edx_unk, 0x348) != 0) {
        if (field<uint32_t>(self, 0x24) >= 0) goto L_00641CC0;
        if (field<uint32_t>(self, 0x4) - 3 > 0x27) goto L_00641CC0;
        _jt = gmem<uint32_t>(gmem<uint8_t>(field<uint32_t>(self, 0x4) - 3 + 0x641D64) * 4 + 0x641D44);
        if (_jt == 0x641BF6) goto L_00641BF6;
        if (_jt == 0x641C17) {
            if (_jt == 0x641C38) goto L_00641C38;
            if (_jt == 0x641C52) goto L_00641C52;
            if (_jt == 0x641C6C) goto L_00641C6C;
            if (_jt == 0x641C86) goto L_00641C86;
            if (_jt == 0x641CA0) goto L_00641CA0;
            if (_jt == 0x641CC0) goto L_00641CC0;
    return invoke(_jt, a0);
            L_00641BF6:;
            if (g_00EC2A34 == 0) goto L_00641CBA;
            sub_004B75D0(0, g_00EC2A34, 0x1EE);
        } else {
            if (g_00EC2A34 != 0) {
                sub_004B75D0(0, g_00EC2A34, 0x73B);
                goto L_00641CBD;
                L_00641C38:;
                if (g_00EC2A34 == 0) goto L_00641CBA;
                sub_004B75D0(0, g_00EC2A34, 0xA9);
                goto L_00641CBD;
                L_00641C52:;
                if (g_00EC2A34 == 0) goto L_00641CC0;
                sub_004B75D0(0, g_00EC2A34, 0x235);
                goto L_00641CC0;
                L_00641C6C:;
                if (g_00EC2A34 == 0) goto L_00641CBA;
                sub_004B75D0(0, g_00EC2A34, 0x37E);
                goto L_00641CBD;
                L_00641C86:;
                if (g_00EC2A34 == 0) goto L_00641CBA;
                sub_004B75D0(0, g_00EC2A34, 0x3AD);
                goto L_00641CBD;
                L_00641CA0:;
                if (g_00EC2A34 == 0) goto L_00641CBA;
                sub_004B75D0(0, g_00EC2A34, 0x15B);
                goto L_00641CBD;
            }
        }
        field<uint32_t>(self, 0x24) = eax_unk;
    }
    if (field<uint32_t>(self, 0x4) != 0x4A) {
        if (field<uint32_t>(self, 0x4) == 5) goto L_00641CD2;
        if (field<uint32_t>(self, 0x4) != 11) goto L_00641D2A;
    }
    r259 = sub_00830CA0(12);
    if (r259 == 0) {
        _fp0 = 0.0;
        t261 = field<uint32_t>(field<uint32_t>(esp_unk, 0xc), 0x390);
        field<uint32_t>(edi_unk, 0x8) = f2u(_fp0);
        field<uint32_t>(edi_unk, 0x4) = f2u(_fp0);
        gmem<uint32_t>(edi_unk) = f2u(_fp0);
        sub_00625990(t261);
        t263 = gmem<uint32_t>(esp_after_call102 + 0x20);
        t265 = gmem<uint32_t>(esp_after_call102 + 0x1C);
        gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esp_after_call102 + 0x18);
        field<uint32_t>(edi_unk, 0x4) = t265;
        field<uint32_t>(edi_unk, 0x8) = t263;
    }
    t266 = field<uint32_t>(esp_unk, 0xc);
    field<uint32_t>(self, 0x2c) = edi_unk;
    sub_00642CF0(t266, field<uint32_t>(esp_unk, 0xc));
    L_00641D2A:;
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x254) ^ esp_after_call0 + 12);
    L_006418AC:;
    L_00641A62:;
    L_00641AB8:;
    L_00641B78:;
    L_00641B7A:;
    L_00641BBD:;
    L_00641BC2:;
    L_00641CBA:;
    L_00641CBD:;
    L_00641CC0:;
    L_00641CD2:;
}
// 0x00641D90 - clAbnmlCndRubs__sound_update
// symbol-map: class clAbnmlCndRubs, likely, thiscall, 4 args
// condition-rubs sound update: maps the rubs state to the sound id and starts/stops it
// @lift 00641D90
// @this ecx
// @branches 33
// @indirect 0
// @calls 00669830, 0076B8B0, 0076A540, 004B75D0, 00642DD0
uint32_t clAbnmlCndRubs__sound_update(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7, uint32_t a3)
{
    uint32_t fpu_top = guest_undefined();
    uint32_t t151;
    uint32_t fpu_sw;
    uint32_t __df__ = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t _cb = guest_undefined();
    uint32_t t156;
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t t155;
    uint32_t t162;
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t t169;
    uint32_t _d;
    uint32_t c = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t178;
    uint32_t t177;
    uint32_t t184;
    uint32_t edx_unk = guest_undefined();
    uint32_t t193;
    uint32_t t196;
    uint32_t v_m8;
    double _fp1;
    double _fp2;
    double _fp0;
    uint64_t _n = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    (void)a1;
    (void)a7;
    (void)a3;
    _ft0 = fpu_top;
    _fp0 = field<uint32_t>(field<uint32_t>(self, 0x8), 0x14);
    _fp1 = 0.0;
    _fp2 = _fp1;
    fpu_sw = fcompare(_fp2, _fp0);
    t151 = field<uint32_t>(self, 0x8);
    v_m8 = self;
    _fp0 = _fp1;
    if (parity8((uint8_t)((t151 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x44)) {
        if (!__df__) {
            if (_n) {
                if (frame - 0x1A0 - (field<uint32_t>(a0, 0xcc) + 0x20) >= _cb && field<uint32_t>(a0, 0xcc) + 0x20 - (frame - 0x1A0) >= _cb) {
                    t155 = field<uint32_t>(a0, 0xcc);
                    t156 = field<uint32_t>(a0, 0xcc) + 0x20;
                    guest_memcpy(frame - 0x1A0, field<uint32_t>(a0, 0xcc) + 0x20, _cb);
                }
                __l_loop157:;
                if (_n) {
                    gmem<uint32_t>(frame - 0x1A0 + _cb) = gmem<uint32_t>(t156 + _cb);
                    goto __l_loop157;
                }
            }
        }
        __l_loop158:;
        if (0) {
            gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
            goto __l_loop158;
        }
        if (!__df__) {
            if (_n) {
                if (gmem<uint32_t>(t155) + 0x4E0 - (frame - 0x1A0) >= _cb && frame - 0x1A0 - (gmem<uint32_t>(t155) + 0x4E0) >= _cb) {
                    t162 = gmem<uint32_t>(t155) + 0x4E0;
                    guest_memcpy(gmem<uint32_t>(t155) + 0x4E0, frame - 0x1A0, _cb);
                }
                __l_loop163:;
                if (_n) {
                    gmem<uint32_t>(t162 + _cb) = gmem<uint32_t>(frame - 0x1A0 + _cb);
                    goto __l_loop163;
                }
            }
        }
        __l_loop164:;
        if (0) {
            gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
            goto __l_loop164;
        }
    }
    _ft0 = _ft0 + 7 & 7;
    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp0 = field<uint32_t>(field<uint32_t>(self, 0x8), 0x18);
    _fp2 = _fp1;
    fpu_sw = fcompare(_fp2, _fp0);
    if (!parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x44)) {
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xcc), 0x7c), 0x40) = f2u(_fp0);
    } else {
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    }
    if (field<uint8_t>(field<uint32_t>(self, 0x8), 0x1c) != 0) {
        _d = field<uint32_t>(field<uint32_t>(a0, 0xf8), 0xa0);
        t169 = field<uint32_t>(field<uint32_t>(a0, 0xf8), 0x9c);
        a0 = 1;
        if ((gmem<uint32_t>(t169 + _n / _d * 4) & c << 1) != 0) {
            sub_00669830(_n % _d, esi_unk, 0x16);
        }
        _d = field<uint32_t>(esi_unk, 0xa0);
        gmem<uint32_t>(field<uint32_t>(esi_unk, 0x9c) + _n / _d * 4) &= ~(c << 1);
    }
    if (field<uint8_t>(a0, 0x348) != 0) {
        if (g_00EAEEA8 == 0) goto L_00641ED3;
        field<uint32_t>(g_00EAEEA8, 0x4) = 0x86;
        field<uint32_t>(g_00EAEEA8, 0x8) = 0;
        field<uint32_t>(g_00EAEEA8, 0xc) = 0;
        field<uint32_t>(g_00EAEEA8, 0x10) = 0;
        field<uint32_t>(g_00EAEEA8, 0x14) = 0;
        field<uint32_t>(g_00EAEEA8, 0x18) = 0;
        field<uint32_t>(g_00EAEEA8, 0x1c) = 0;
        field<uint32_t>(g_00EAEEA8, 0x20) = 0;
        field<uint32_t>(g_00EAEEA8, 0x24) = 0;
        field<uint32_t>(g_00EAEEA8, 0x28) = 0;
        field<uint32_t>(g_00EAEEA8, 0xa8) = 0;
        field<uint32_t>(g_00EC2A08, 0x138) = 0x1E0028;
        field<uint16_t>(g_00EC2A08, 0x136) = 0;
        field<uint8_t>(g_00EC2A08, 0x13c) = 0;
        sub_0076B8B0(0);
    }
    if (!__df__) {
        if (_n) {
            if (ebp_unk - 0x1A0 - (field<uint32_t>(a0, 0xcc) + 0x20) >= _cb && field<uint32_t>(a0, 0xcc) + 0x20 - (ebp_unk - 0x1A0) >= _cb) {
                t177 = field<uint32_t>(a0, 0xcc);
                t178 = field<uint32_t>(a0, 0xcc) + 0x20;
                guest_memcpy(ebp_unk - 0x1A0, field<uint32_t>(a0, 0xcc) + 0x20, _cb);
            }
            __l_loop179:;
            if (_n) {
                gmem<uint32_t>(ebp_unk - 0x1A0 + _cb) = gmem<uint32_t>(t178 + _cb);
                goto __l_loop179;
            }
        }
    }
    __l_loop180:;
    if (0) {
        gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
        goto __l_loop180;
    }
    _fp0 = field<uint32_t>(ebp_unk, 0xfffffeac);
    if (!__df__) {
        if (_n) {
            if (gmem<uint32_t>(t177) + 0x4E0 - (ebp_unk - 0x1A0) >= _cb && ebp_unk - 0x1A0 - (gmem<uint32_t>(t177) + 0x4E0) >= _cb) {
                t184 = gmem<uint32_t>(t177) + 0x4E0;
                guest_memcpy(gmem<uint32_t>(t177) + 0x4E0, ebp_unk - 0x1A0, _cb);
            }
            __l_loop185:;
            if (_n) {
                gmem<uint32_t>(t184 + _cb) = gmem<uint32_t>(ebp_unk - 0x1A0 + _cb);
                goto __l_loop185;
            }
        }
    }
    __l_loop186:;
    if (0) {
        gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
        goto __l_loop186;
    }
    field<uint32_t>(field<uint32_t>(a0, 0xcc), 0xc0) = f2u(_fp0);
    _fp1 = field<uint32_t>(ebp_unk, 0xfffffeb0);
    field<uint32_t>(field<uint32_t>(a0, 0xcc), 0xc4) = f2u(_fp1);
    if (field<uint32_t>(edx_unk, 0x30) != 0) {
        _d = field<uint32_t>(field<uint32_t>(edx_unk, 0x30), 0x4c);
        t193 = field<uint32_t>(edx_unk, 0x30);
        gmem<uint32_t>(field<uint32_t>(field<uint32_t>(edx_unk, 0x30), 0x48) + _n / _d * 4) |= c << 1;
        if (field<uint8_t>(t193, 0x8) != 0) {
            gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(edi_unk)) + 0xC0) + 0x130) |= 1;
        }
        t196 = field<uint32_t>(ebp_unk, 0xfffffffc);
        field<uint8_t>(edi_unk, 0x9) = 0;
        field<uint32_t>(t196, 0x30) = 0;
    }
    if (field<uint8_t>(a0, 0x348) != 0) {
        if ((int32_t)field<uint32_t>(edx_unk, 0x24) >= 0) {
            sub_0076A540(0);
            field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffffc), 0x24) = 0xFFFFFFFF;
        }
        if (field<uint32_t>(edx_unk, 0x4) != 0x11) goto L_00641FB6;
        if (g_00EC2A34 == 0) goto L_00641FB6;
        sub_004B75D0(0, g_00EC2A34, 0x238);
    }
    if (field<uint32_t>(edx_unk, 0x2c) != 0) {
        sub_00642DD0(a0);
    }
    return guest_undefined();
    L_00641ED3:;
    L_00641FB6:;
}
// 0x00642630 - clAbnmlCndRubs__vtable_init_00642630
// symbol-map: class clAbnmlCndRubs, confirmed, thiscall
// installs the clAbnmlCndRubs vtable 0x9bde24 (constructor/destructor)
// @lift 00642630
// @this ecx
// @branches 0
// @indirect 0
uint32_t sub_00642630(uint32_t in_eax, uint32_t self, uint32_t d0)
{
    double _fp0;
    _fp0 = 0.0;
    field<uint32_t>(in_eax, 0x4) = self;
    field<uint32_t>(in_eax, 0xc) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x10) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x8) = 0;
    field<uint32_t>(in_eax, 0x14) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x18) = 0;
    field<uint32_t>(in_eax, 0x1c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x28) = 0;
    field<uint32_t>(in_eax, 0x2c) = 0;
    field<uint32_t>(in_eax, 0x30) = 0;
    field<uint32_t>(in_eax, 0x34) = 0;
    field<uint32_t>(in_eax, 0x38) = 0;
    field<uint32_t>(in_eax, 0x20) = d0 | 0xFFFFFFFF;
    field<uint32_t>(in_eax, 0x24) = d0 | 0xFFFFFFFF;
    gmem<uint32_t>(in_eax) = 0x9BDE24;
    field<uint32_t>(in_eax, 0x3c) = 0;
    field<uint32_t>(in_eax, 0x40) = 0;
    field<uint32_t>(in_eax, 0x44) = 0;
    field<uint32_t>(in_eax, 0x48) = 0;
    field<uint32_t>(in_eax, 0x4c) = 0;
    field<uint32_t>(in_eax, 0x50) = 0;
    field<uint32_t>(in_eax, 0x54) = 0;
    field<uint32_t>(in_eax, 0x58) = 0;
    field<uint32_t>(in_eax, 0x5c) = 0;
    field<uint32_t>(in_eax, 0x60) = 0;
    field<uint32_t>(in_eax, 0x64) = 0;
    field<uint32_t>(in_eax, 0x68) = 0;
    return in_eax;
}
// 0x006426D0 - clAbnmlCndRubs__vslot16_009BDE24
// symbol-map: class clAbnmlCndRubs, confirmed, thiscall, 4 args
// vtable slot 16 of clAbnmlCndRubs (RTTI vftable 0x9bde24)
// @lift 006426D0
// @this ecx
// @branches 0
// @indirect 1
// @calls 00641850
uint32_t clAbnmlCndRubs__vslot16_009BDE24(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    double _fp0;
    uint32_t t7 = guest_undefined();
    uint32_t v_m8;
    _fp0 = field<uint32_t>(self, 0x14);
    v_m8 = _fp0;
    sub_00641850(self, a0, in_edi, in_esi, self, a2);
    field<uint32_t>(self, 0x14) = f2u(_fp0);
    return invoke(t7, a0);
}
// 0x00642700 - table_dispatch_00642700
// symbol-map: class clAbnmlCndRubs, likely, thiscall, 4 args
// address appears in a run of function pointers (indirect dispatch table)
// @lift 00642700
// @this ecx
// @branches 3
// @indirect 1
uint32_t table_dispatch_00642700(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t r4;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    do {
        if (field<uint32_t>(eax_unk, 0xfffffffc) == 0) {
            if (gmem<uint32_t>(eax_unk) == 0) goto L_0064272A;
        }
    } while ((int32_t)(esi_unk + 1) < 6);
    return guest_undefined();
    L_0064272A:;
    r4 = invoke(gmem<uint32_t>(gmem<uint32_t>(self) + 0x48), a0, in_ebx);
    gmem<uint32_t>(self + esi_unk * 8 + 0x3C) = a0;
    gmem<uint32_t>(self + esi_unk * 8 + 0x40) = r4;
    return r4;
}
// 0x00642750 - table_dispatch_00642750
// symbol-map: class clAbnmlCndRubs, likely, thiscall, 4 args
// address appears in a run of function pointers (indirect dispatch table)
// @lift 00642750
// @this ecx
// @branches 5
// @indirect 0
uint32_t table_dispatch_00642750(uint32_t self, uint32_t a0)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t _d;
    uint32_t c = guest_undefined();
    uint32_t t14;
    uint32_t edi_unk = guest_undefined();
    uint32_t v_m8;
    uint64_t _n = guest_undefined();
    v_m8 = self;
    do {
        if (gmem<uint32_t>(eax_unk) != 0) {
            if (field<uint32_t>(eax_unk, 0x4) == 0) goto L_00642771;
            if (edx_unk == a0) goto L_00642782;
        }
    } while ((int32_t)(ebx_unk + 1) < 6);
    return guest_undefined();
    L_00642782:;
    _d = gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(self + ebx_unk * 8 + 0x40)) + 0x4C);
    t14 = gmem<uint32_t>(self + ebx_unk * 8 + 0x40);
    gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(self + ebx_unk * 8 + 0x40)) + 0x48) + _n / _d * 4) |= c << 1;
    if (field<uint8_t>(t14, 0x8) != 0) {
        gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(edi_unk)) + 0xC0) + 0x130) |= 1;
    }
    field<uint8_t>(edi_unk, 0x9) = 0;
    gmem<uint32_t>(self + ebx_unk * 8 + 0x40) = 0;
    gmem<uint32_t>(self + ebx_unk * 8 + 0x3C) = 0;
    return self;
    L_00642771:;
}
// 0x00643920 - clAbnmlCndRubs__vtable_init_00643920
// symbol-map: class clAbnmlCndRubs, confirmed, thiscall, 4 args
// installs the clAbnmlCndRubs vtable 0x9bde24 (constructor/destructor)
// @lift 00643920
// @this ecx
// @branches 1
// @indirect 1
// @calls 006416E0
uint32_t sub_00643920(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    gmem<uint32_t>(self) = 0x9BDE24;
    sub_006416E0(self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x0066A230 - clAbnmlCndRubs__helper_0066A230
// symbol-map: class clAbnmlCndRubs, likely, stdcall, 4 args
// helper used only by clAbnmlCndRubs methods (1/1 named callers)
// @lift 0066A230
// @this ecx
// @branches 9
// @indirect 1
// @calls 0065E8F0, 00669830, 006696F0
uint32_t sub_0066A230(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint64_t _n = guest_undefined();
    uint32_t _d;
    uint32_t c = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t r25;
    uint32_t t27;
    uint32_t t28;
    (void)self;
    (void)in_edi;
    (void)a4;
    _d = field<uint32_t>(in_esi, 0xa0);
    if ((gmem<uint32_t>(field<uint32_t>(in_esi, 0x9c) + _n / _d * 4) & c << 1) != 0) {
        if ((uint8_t)(in_ebx & 0xFFFFFF00 | a0 & 0xFF) == 0) goto L_0066A2E9;
        if (gmem<uint32_t>(gmem<uint32_t>(in_esi) + 0xD0) == 0) {
            if (gmem<uint32_t>(gmem<uint32_t>(in_esi) + 0xC3C) != 5) goto L_0066A2B6;
            sub_0065E8F0(gmem<uint32_t>(in_esi));
            if (gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(in_esi) + 0xD0) + 4) + 12) + gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(in_esi) + 0xD0) + 4) + 12) + 0x8A4) * 4 + 0x894) + 0x108)) != 0) {
                invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(in_esi) + 0xD0) + 4) + 12) + gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(in_esi) + 0xD0) + 4) + 12) + 0x8A4) * 4 + 0x894) + 0x108))) + 0x70), eax_unk);
                goto L_0066A2B8;
            }
        }
        sub_00669830(in_esi, 0x16);
        r25 = sub_006696F0(ecx_clobber & 0xFFFFFF00 | gmem<uint8_t>(gmem<uint32_t>(in_esi) + 0x348) & 0xFF, in_esi, gmem<uint32_t>(in_esi) + 0x6D8, edi_unk, 1);
        field<uint32_t>(in_esi, 0x60) = r25;
        if (r25 == 0) goto L_0066A310;
        field<uint8_t>(eax_unk, 0x9) = 1;
    } else {
        _d = field<uint32_t>(in_esi, 0xa0);
        if ((gmem<uint32_t>(field<uint32_t>(in_esi, 0x9c) + _n / _d * 4) & c << 1) == 0) goto L_0066A310;
        if ((uint8_t)(in_ebx & 0xFFFFFF00 | a0 & 0xFF) != 0) goto L_0066A314;
        sub_00669830(_n % _d, in_esi, 0x16);
    }
    if ((uint8_t)(in_ebx & 0xFFFFFF00 | a0 & 0xFF) != 0) {
        L_0066A314:;
        _d = field<uint32_t>(in_esi, 0xa0);
        t27 = field<uint32_t>(in_esi, 0x9c) + _n / _d * 4;
        gmem<uint32_t>(field<uint32_t>(in_esi, 0x9c) + _n / _d * 4) |= c << 1;
        return t27;
    }
    _d = field<uint32_t>(in_esi, 0xa0);
    t28 = field<uint32_t>(in_esi, 0x9c) + _n / _d * 4;
    gmem<uint32_t>(field<uint32_t>(in_esi, 0x9c) + _n / _d * 4) &= ~(c << 1);
    return t28;
    L_0066A2B6:;
    L_0066A2B8:;
    L_0066A2E9:;
    L_0066A310:;
}
// 0x006CE460 - clAbnmlCndRubs__helper_006CE460
// symbol-map: class clAbnmlCndRubs, likely, cdecl
// helper with a clAbnmlCndRubs plurality among named callers (1/2)
// @lift 006CE460
// @branches 15
// @indirect 1
uint32_t sub_006CE460(uint32_t in_eax)
{
    uint32_t _jt;
    if (in_eax - 0x14 <= 0x2C) {
        _jt = gmem<uint32_t>(gmem<uint8_t>(in_eax - 0x14 + 0x6CE4FC) * 4 + 0x6CE4C4);
        if (_jt != 0x6CE476) {
            if (_jt == 0x6CE47C) goto L_006CE47C;
            if (_jt == 0x6CE482) goto L_006CE482;
            if (_jt == 0x6CE488) goto L_006CE488;
            if (_jt == 0x6CE48E) goto L_006CE48E;
            if (_jt == 0x6CE494) goto L_006CE494;
            if (_jt == 0x6CE49A) goto L_006CE49A;
            if (_jt == 0x6CE4A0) goto L_006CE4A0;
            if (_jt == 0x6CE4A6) goto L_006CE4A6;
            if (_jt == 0x6CE4AC) goto L_006CE4AC;
            if (_jt == 0x6CE4B2) goto L_006CE4B2;
            if (_jt == 0x6CE4B8) goto L_006CE4B8;
            if (_jt == 0x6CE4BE) goto L_006CE4BE;
            if (_jt == 0x6CE4C3) goto L_006CE4C3;
    return invoke(_jt);
        }
        return 0x12;
        L_006CE47C:;
        return 0x13;
        L_006CE482:;
        return 0x16;
        L_006CE488:;
        return 0x18;
        L_006CE48E:;
        return 0x21;
        L_006CE494:;
        return 0x25;
        L_006CE49A:;
        return 0x2C;
        L_006CE4A0:;
        return 0x2E;
        L_006CE4A6:;
        return 0x33;
        L_006CE4AC:;
        return 0x36;
        L_006CE4B2:;
        return 0x38;
        L_006CE4B8:;
        return 0x3A;
        L_006CE4BE:;
    }
    return guest_undefined();
    L_006CE4C3:;
}
    }
}
