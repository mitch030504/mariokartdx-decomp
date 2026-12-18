// ---------------------------------------------------------------------------
// clJugemu.cpp - reconstructed glue sources, group "clJugemu" (9 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clJugemu.h"
#include "mkdx/glue/jugemu.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x006F6EC0 - clJugemu__vslot6_009ECD84
// symbol-map: class clJugemu, confirmed, thiscall
// vtable slot 6 of clJugemu (RTTI vftable 0x9ecd84)
// @lift 006F6EC0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clJugemu__vslot6_009ECD84(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0x2c) == 0) {
        sub_00833670(self, 0x9ECA40, in_esi);
    }
    if (field<uint32_t>(self, 0x30) < 0x10) goto L_006F6EE7;
    L_006F6EE7:;
    return guest_undefined();
}
// 0x006F6FF0 - clJugemu__dtor_009ECD84
// symbol-map: class clJugemu, confirmed, thiscall, 4 args
// vtable slot 0 of clJugemu (RTTI vftable 0x9ecd84)
// @lift 006F6FF0
// @this ecx
// @branches 1
// @indirect 1
// @calls 006F7020
uint32_t clJugemu__dtor_009ECD84(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_006F7020(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x006F7020 - clJugemu__vtable_init_006F7020
// symbol-map: class clJugemu, confirmed, stdcall, 4 args
// installs the clJugemu vtable 0x9ecd84 (constructor/destructor)
// @lift 006F7020
// @this ecx
// @branches 6
// @indirect 2
// @calls 006F7420
uint32_t sub_006F7020(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t39;
    uint32_t t41;
    uint32_t t43;
    uint32_t eax_unk = guest_undefined();
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)a1;
    (void)a2;
    g_exceptionList = frame - 12;
    gmem<uint32_t>(a0) = 0x9ECD84;
    v_m8 = 2;
    sub_006F7420(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), g_00A57ABC ^ frame, in_edi, in_esi, in_ebx, g_exceptionList, 0x8F3EAE, 0xFFFFFFFF, a3);
    if (field<uint32_t>(a0, 0x5c) != 0) {
        t39 = field<uint32_t>(a0, 0x5c);
        --g_00EAF02C;
        free(t39);
        field<uint32_t>(a0, 0x5c) = 0;
    }
    field<uint32_t>(a0, 0x64) = 0;
    if (field<uint32_t>(a0, 0x30) >= 0x10) {
        t41 = field<uint32_t>(a0, 0x1c);
        --g_00EAF02C;
        free(t41);
    }
    field<uint32_t>(a0, 0x30) = 15;
    field<uint32_t>(a0, 0x2c) = 0;
    field<uint8_t>(a0, 0x1c) = 0;
    t43 = field<uint32_t>(a0, 0x4);
    gmem<uint32_t>(a0) = 0xA101D0;
    if (gmem<uint32_t>(field<uint32_t>(g_00EC3740, 0x8) + (t43 + t43 * 2) * 4) == a0) {
        gmem<uint32_t>(eax_unk) = field<uint32_t>(a0, 0x10);
    }
    if (field<uint32_t>(eax_unk, 0x4) == a0) {
        field<uint32_t>(eax_unk, 0x4) = field<uint32_t>(a0, 0xc);
    }
    if (field<uint32_t>(a0, 0xc) != 0) {
        field<uint32_t>(field<uint32_t>(a0, 0xc), 0x10) = field<uint32_t>(a0, 0x10);
    }
    if (field<uint32_t>(a0, 0x10) != 0) {
        field<uint32_t>(field<uint32_t>(a0, 0x10), 0xc) = field<uint32_t>(a0, 0xc);
    }
    g_exceptionList = v_m10;
    return guest_undefined();
}
// 0x006F7420 - clJugemu__helper_006F7420
// symbol-map: class clJugemu, likely, cdecl
// helper used only by clJugemu methods (1/1 named callers)
// @lift 006F7420
// @branches 10
// @indirect 5
// @calls 006F7BB0
uint32_t sub_006F7420(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7)
{
    uint64_t _n = guest_undefined();
    uint32_t _d;
    uint32_t c = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t t37;
    uint32_t t39;
    uint32_t ecx_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    _d = field<uint32_t>(in_eax, 0x60);
    if ((gmem<uint32_t>(field<uint32_t>(in_eax, 0x5c) + _n / _d * 4) & c << 1) != 0) {
        if ((int32_t)g_00EB8FA8 < 3) {
            if (g_00EB8F8C != 2) goto L_006F74DB;
        }
        goto L_006F7460;
        do {
            invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(esi_unk + field<uint32_t>(in_eax, 0x80) * 1)) + 4));
            if (gmem<uint32_t>(field<uint32_t>(in_eax, 0x80) + esi_unk * 1) != 0) {
                if (gmem<uint32_t>(field<uint32_t>(in_eax, 0x80) + esi_unk * 1) != 0) {
                    invoke(gmem<uint32_t>(gmem<uint32_t>(eax_unk)), 1);
                }
                gmem<uint32_t>(esi_unk + field<uint32_t>(in_eax, 0x80) * 1) = 0;
            }
        } while ((int32_t)(esi_unk + 4) < 12);
        if (field<uint32_t>(in_eax, 0x84) != 0) {
            t37 = field<uint32_t>(in_eax, 0x84);
            --g_00EAF02C;
            free(t37);
            field<uint32_t>(in_eax, 0x84) = 0;
        }
        if (field<uint32_t>(in_eax, 0x80) != 0) {
            t39 = field<uint32_t>(in_eax, 0x80);
            --g_00EAF02C;
            free(t39);
            field<uint32_t>(in_eax, 0x80) = 0;
        }
        sub_006F7BB0();
        do {
            if (gmem<uint32_t>(esi_unk) != 0) {
                invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk)), 1);
                gmem<uint32_t>(esi_unk) = 0;
            }
        } while (ebx_unk - 1 != 0);
        field<uint32_t>(in_eax, 0x48) = 0;
        field<uint32_t>(in_eax, 0x4c) = 0;
        _d = field<uint32_t>(in_eax, 0x60);
        gmem<uint32_t>(field<uint32_t>(in_eax, 0x5c) + _n / _d * 4) &= ~(c << 1);
        _d = field<uint32_t>(in_eax, 0x60);
        gmem<uint32_t>(field<uint32_t>(in_eax, 0x5c) + _n / _d * 4) &= ~(c << 1);
    }
    return eax_unk & 0xFFFFFF00 | 1;
    L_006F7460:;
    L_006F74DB:;
}
// 0x006F7550 - clJugemu__vslot2_009ECD84
// symbol-map: class clJugemu, confirmed, thiscall, 4 args
// vtable slot 2 of clJugemu (RTTI vftable 0x9ecd84)
// @lift 006F7550
// @this ecx
// @branches 8
// @indirect 3
// @calls 0068D240, 0068D0A0
uint32_t clJugemu__vslot2_009ECD84(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t ebx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t46;
    uint32_t t47 = guest_undefined();
    uint32_t t50;
    uint32_t t51 = guest_undefined();
    uint32_t t54;
    uint32_t t55 = guest_undefined();
    uint32_t r57;
    uint32_t ebp_unk = guest_undefined();
    uint32_t v_m8;
    double _fp0;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    v_m8 = 4;
    do {
        if (gmem<uint32_t>(gmem<uint32_t>(ebx_unk) + 0x134) - 1 == 0) {
            if (field<uint32_t>(edi_unk, 0x108) != 0) {
                if (field<uint8_t>(esi_unk, 0x19) != (uint8_t)eax_unk) {
                    if (field<uint32_t>(esi_unk, 0x8) == eax_unk) goto L_006F7592;
                    _fp0 = 0.0;
                    t46 = field<uint32_t>(esi_unk, 0x8);
                    gmem<uint32_t>(esp_after_call0 + -8) = f2u(_fp0);
                    invoke(t47, field<uint32_t>(esi_unk, 0x8), 0);
                }
                if (gmem<uint32_t>(esi_unk) != 0) {
                    _fp0 = 0.0;
                    t50 = gmem<uint32_t>(esi_unk);
                    gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
                    invoke(t51, gmem<uint32_t>(esi_unk));
                }
                if (field<uint32_t>(esi_unk, 0x4) == 0) goto L_006F75BB;
                _fp0 = 0.0;
                t54 = field<uint32_t>(esi_unk, 0x4);
                gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
                invoke(t55, field<uint32_t>(esi_unk, 0x4));
            }
            r57 = sub_0068D240();
            if ((uint8_t)r57 != 0) goto L_006F75D5;
            sub_0068D0A0();
            field<uint32_t>(edi_unk, 0x134) = 2;
        }
        --field<uint32_t>(ebp_unk, 0xfffffffc);
    } while (field<uint32_t>(ebp_unk, 0xfffffffc) - 1 != 0);
    return guest_undefined();
    L_006F7592:;
    L_006F75BB:;
    L_006F75D5:;
}
// 0x006F75F0 - clJugemu__vslot3_009ECD84
// symbol-map: class clJugemu, confirmed, thiscall, 4 args
// vtable slot 3 of clJugemu (RTTI vftable 0x9ecd84)
// @lift 006F75F0
// @this ecx
// @branches 13
// @indirect 3
// @calls 006F77E0, 006F7E50, 006F7D50, 0068D510, 005E3EB0, 008C68A1
uint32_t clJugemu__vslot3_009ECD84(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t _n = guest_undefined();
    uint32_t _d;
    uint32_t c = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t94;
    uint32_t ecx_unk = guest_undefined();
    uint32_t esp_after_call37 = guest_undefined();
    uint32_t t98;
    uint32_t t97 = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t t101;
    uint32_t t103;
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t __df__ = guest_undefined();
    uint32_t esp_after_call41 = guest_undefined();
    uint32_t _cb = guest_undefined();
    uint32_t t111;
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t t114;
    uint32_t esp_after_call42 = guest_undefined();
    uint32_t t117;
    uint32_t t116 = guest_undefined();
    double _fp0;
    double _fp1;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x4C + 0x48) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x4C;
    _d = field<uint32_t>(self, 0x60);
    if ((gmem<uint32_t>(field<uint32_t>(self, 0x5c) + _n / _d * 4) & c << 1) != 0) {
        if (field<uint32_t>(self, 0x68) == 0) goto L_006F764E;
        if (field<uint32_t>(self, 0x68) == 0) {
            if (field<uint32_t>(self, 0x68) != 0) {
                if (field<uint32_t>(self, 0x68) != 0) goto L_006F764E;
                sub_006F77E0(self);
                goto L_006F764E;
            }
            sub_006F7E50(self, guest_undefined());
        } else {
            sub_006F7D50(guest_undefined(), _n % _d, guest_undefined(), guest_undefined());
        }
        _fp0 = a0;
        t94 = field<uint32_t>(self, 0x38);
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
        sub_0068D510(t94, ecx_unk);
        _fp0 = a0;
        t98 = field<uint32_t>(self, 0x38);
        gmem<uint32_t>(esp_after_call37 + -4) = f2u(_fp0);
        invoke(t97, field<uint32_t>(self, 0x38));
        if (field<uint32_t>(self, 0x4c) != 0) {
            _fp0 = 0.0;
            t101 = field<uint32_t>(field<uint32_t>(self, 0x48), 0x108);
            field<uint32_t>(esp_unk, 0x48) = f2u(_fp0);
            t103 = gmem<uint32_t>(t101);
            field<uint32_t>(esp_unk, 0x44) = f2u(_fp0);
            field<uint32_t>(esp_unk, 0x40) = f2u(_fp0);
            field<uint32_t>(esp_unk, 0x3c) = f2u(_fp0);
            field<uint32_t>(esp_unk, 0x34) = f2u(_fp0);
            field<uint32_t>(esp_unk, 0x30) = f2u(_fp0);
            field<uint32_t>(esp_unk, 0x2c) = f2u(_fp0);
            field<uint32_t>(esp_unk, 0x28) = f2u(_fp0);
            field<uint32_t>(esp_unk, 0x20) = f2u(_fp0);
            field<uint32_t>(esp_unk, 0x1c) = f2u(_fp0);
            field<uint32_t>(esp_unk, 0x18) = f2u(_fp0);
            field<uint32_t>(esp_unk, 0x14) = f2u(_fp0);
            _fp1 = 1.0;
            field<uint32_t>(esp_unk, 0x4c) = f2u(_fp1);
            field<uint32_t>(esp_unk, 0x38) = f2u(_fp1);
            field<uint32_t>(esp_unk, 0x24) = f2u(_fp1);
            field<uint32_t>(esp_unk, 0x10) = f2u(_fp1);
            if (t103 == 0) {
                invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x70), edx_unk);
            }
            sub_005E3EB0(eax_unk);
            sub_005E3EB0(field<uint32_t>(self, 0x48) + 0xC4);
            if (!__df__) {
                if (_n) {
                    if (field<uint32_t>(self, 0x4c) + 0x44 - (esp_after_call41 + 0x10) >= _cb && esp_after_call41 + 0x10 - (field<uint32_t>(self, 0x4c) + 0x44) >= _cb) {
                        t111 = field<uint32_t>(self, 0x4c) + 0x44;
                        guest_memcpy(field<uint32_t>(self, 0x4c) + 0x44, esp_after_call41 + 0x10, _cb);
                    }
                    __l_loop112:;
                    if (_n) {
                        gmem<uint32_t>(t111 + _cb) = gmem<uint32_t>(esp_after_call41 + 0x10 + _cb);
                        goto __l_loop112;
                    }
                }
            }
            __l_loop113:;
            if (0) {
                gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
                goto __l_loop113;
            }
        }
        do {
            _fp0 = a0;
            t114 = gmem<uint32_t>(ebx_unk);
            gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
            sub_0068D510(t114, ecx_unk);
            _fp0 = a0;
            t117 = gmem<uint32_t>(ebx_unk);
            gmem<uint32_t>(esp_after_call42 + -4) = f2u(_fp0);
            invoke(t116, gmem<uint32_t>(ebx_unk));
        } while (self + 0x3C != 0);
    }
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x54) ^ esp_after_call0 + 12);
    L_006F764E:;
}
// 0x006F7BB0 - clJugemu__reset_006F7BB0
// symbol-map: likely
// clears the Jugemu asset slots and sub-object flags and frees the three registry nodes at
//   +0x50/+0x54/+0x58
// @lift 006F7BB0
// @this ecx
// @branches 3
// @indirect 0
// @calls 005E5CB0
uint32_t clJugemu__reset_006F7BB0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint64_t _n = guest_undefined();
    uint32_t _d;
    uint32_t c = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    field<uint32_t>(in_edi, 0x68) = 0;
    _d = field<uint32_t>(in_edi, 0x60);
    gmem<uint32_t>(field<uint32_t>(in_edi, 0x5c) + _n / _d * 4) &= ~(c << 1);
    field<uint8_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x38), 0x108), 0x18) = 0;
    field<uint8_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x3c), 0x108), 0x18) = 0;
    field<uint8_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x40), 0x108), 0x18) = 0;
    field<uint8_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x44), 0x108), 0x18) = 0;
    if (field<uint32_t>(in_edi, 0x50) != 0) {
        sub_005E5CB0();
        field<uint32_t>(in_edi, 0x50) = 0;
    }
    if (field<uint32_t>(in_edi, 0x54) != 0) {
        sub_005E5CB0();
        field<uint32_t>(in_edi, 0x54) = 0;
    }
    if (field<uint32_t>(in_edi, 0x58) != 0) {
        sub_005E5CB0();
        field<uint32_t>(in_edi, 0x58) = 0;
    }
    return guest_undefined();
}
// 0x006F7D50 - clJugemu__helper_006F7D50
// symbol-map: class clJugemu, likely, cdecl
// helper used only by clJugemu methods (1/1 named callers)
// @lift 006F7D50
// @this ecx
// @branches 9
// @indirect 1
// @calls 006F7BB0
uint32_t sub_006F7D50(uint32_t in_eax, uint32_t self, uint32_t in_edi, uint32_t a2)
{
    uint32_t fpu_top = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t fpu_sw;
    uint32_t ecx_unk = guest_undefined();
    uint32_t r14;
    uint32_t _d;
    uint32_t c = guest_undefined();
    uint32_t t15;
    uint32_t t16;
    uint32_t v_m8;
    double _fp0;
    double _fp1;
    uint64_t _n = guest_undefined();
    (void)self;
    (void)in_edi;
    (void)a2;
    if (field<uint32_t>(field<uint32_t>(in_eax, 0x48), 0x12c) == 0) {
        L_006F7D6F:;
        _ft0 = fpu_top;
        _fp0 = gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x48), 0x114) + eax_unk * 4) + 0x1C);
        if (gmem<uint8_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x48), 0x114) + eax_unk * 4) + 4) == 0) goto L_006F7D9F;
        _ft0 = _ft0 + 7 & 7;
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp0 = field<uint32_t>(eax_unk, 0x20);
        fpu_sw = fcompare(_fp0, _fp1);
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) == 0) goto L_006F7DAB;
        L_006F7D87:;
        L_006F7D89:;
        if ((uint8_t)eax_unk == 0) goto L_006F7DAF;
    return sub_006F7BB0(field<uint32_t>(in_eax, 0x48));
    }
    goto L_006F7D6F;
    L_006F7D9F:;
    _ft0 = _ft0 + 7 & 7;
    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp0 = field<uint32_t>(eax_unk, 0x24);
    fpu_sw = fcompare(_fp0, _fp1);
    if (parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41)) goto L_006F7D87;
    L_006F7DAB:;
    goto L_006F7D89;
    L_006F7DAF:;
    if (field<uint32_t>(field<uint32_t>(in_eax, 0x48), 0x12c) == 0) {
    }
    r14 = invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x34));
    _ft0 = _ft0 + 1 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    v_m8 = _fp0;
    _fp1 = _fp0;
    fpu_sw = fcompare(_fp1, g_00A17840);
    if (((uint8_t)((r14 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) {
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        fpu_sw = fcompare(_fp0, g_0098FE1C);
        if (parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) goto L_006F7E05;
    } else {
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        L_006F7E05:;
    }
    if ((uint8_t)eax_unk != 0) {
        _d = field<uint32_t>(in_eax, 0x60);
        t15 = field<uint32_t>(in_eax, 0x5c) + _n / _d * 4;
        gmem<uint32_t>(field<uint32_t>(in_eax, 0x5c) + _n / _d * 4) |= c << 1;
        return t15;
    }
    _d = field<uint32_t>(in_eax, 0x60);
    t16 = field<uint32_t>(in_eax, 0x5c) + _n / _d * 4;
    gmem<uint32_t>(field<uint32_t>(in_eax, 0x5c) + _n / _d * 4) &= ~(c << 1);
    return t16;
}
// 0x006F7E50 - clJugemu__helper_006F7E50
// symbol-map: class clJugemu, likely, thiscall
// helper used only by clJugemu methods (1/1 named callers)
// @lift 006F7E50
// @this ecx
// @branches 5
// @indirect 0
// @calls 006F7BB0, 006F77E0
uint32_t sub_006F7E50(uint32_t self, uint32_t in_edi)
{
    uint32_t fpu_top = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t fpu_sw;
    double _fp0;
    double _fp1;
    (void)in_edi;
    if (field<uint32_t>(field<uint32_t>(self, 0x48), 0x12c) == 0) {
        L_006F7E63:;
        _ft0 = fpu_top;
        _fp0 = gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x48), 0x114) + edx_unk * 4) + 0x1C);
        if (gmem<uint8_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x48), 0x114) + edx_unk * 4) + 4) == 0) goto L_006F7E98;
        _ft0 = _ft0 + 7 & 7;
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp0 = field<uint32_t>(eax_unk, 0x20);
        fpu_sw = fcompare(_fp0, _fp1);
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) == 0) goto L_006F7EA4;
        L_006F7E81:;
        L_006F7E83:;
        if ((uint8_t)eax_unk == 0) goto L_006F7EA8;
    return sub_006F7BB0(self);
    }
    goto L_006F7E63;
    L_006F7E98:;
    _ft0 = _ft0 + 7 & 7;
    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp0 = field<uint32_t>(eax_unk, 0x24);
    fpu_sw = fcompare(_fp0, _fp1);
    if (parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41)) goto L_006F7E81;
    L_006F7EA4:;
    goto L_006F7E83;
    L_006F7EA8:;
    return sub_006F77E0(self);
}
    }
}
