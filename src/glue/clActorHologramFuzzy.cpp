// ---------------------------------------------------------------------------
// clActorHologramFuzzy.cpp - reconstructed glue sources, group "clActorHologramFuzzy" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clActorHologramFuzzy.h"
#include "mkdx/glue/clActorHologram.h"
#include "mkdx/glue/clActorKameck.h"
#include "mkdx/glue/clActorMagic.h"
#include "mkdx/glue/clActorWarp.h"
namespace mkdx {
    namespace glue {
// 0x007393C0 - clActorHologramFuzzy__vtable_init_007393C0
// symbol-map: class clActorHologramFuzzy, confirmed, stdcall, 4 args
// installs the clActorHologramFuzzy vtable 0x9f06e8 (constructor/destructor)
// @lift 007393C0
// @branches 7
// @indirect 0
// @calls 00830CA0, 004BA630, 0073AB10, 0072E5E0, 0073ACE0, 00739E70, 0073A280, 0073A480
uint32_t sub_007393C0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t _d;
    uint32_t c = guest_undefined();
    uint32_t r73;
    uint32_t eax_unk = guest_undefined();
    uint32_t r75;
    uint32_t edi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t r78;
    uint32_t r81;
    uint32_t r84;
    uint32_t r90;
    uint32_t esi_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint64_t _n = guest_undefined();
    double _fp0;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    g_exceptionList = frame - 12;
    _d = field<uint32_t>(a0, 0x20);
    if ((gmem<uint32_t>(field<uint32_t>(a0, 0x1c) + _n / _d * 4) & c << 1) == 0) {
        r73 = sub_00830CA0(_n % _d, 0x20);
        a0 = r73;
        if (r73 == 0) {
            _fp0 = 0.0;
            gmem<uint32_t>(eax_unk) = 0;
            field<uint32_t>(eax_unk, 0x4) = 0;
            field<uint32_t>(eax_unk, 0xc) = f2u(_fp0);
            field<uint32_t>(eax_unk, 0x8) = 0;
            field<uint32_t>(eax_unk, 0x14) = 0;
            field<uint32_t>(eax_unk, 0x1c) = 0;
            field<uint32_t>(eax_unk, 0x18) = 0x20;
            sub_004BA630();
        }
        gmem<uint32_t>(a0) = eax_unk;
        r75 = sub_00830CA0(0x140);
        a0 = r75;
        v_m8 = 0;
        if (r75 == 0) {
            sub_0073AB10(eax_unk, guest_undefined(), guest_undefined());
        }
        field<uint32_t>(ebp_unk, 0xfffffffc) = edi_unk | 0xFFFFFFFF;
        field<uint32_t>(a0, 0x4) = eax_unk;
        sub_0072E5E0(0x9F0358, eax_unk);
        r78 = sub_00830CA0(0x140);
        field<uint32_t>(ebp_unk, 0x8) = r78;
        field<uint32_t>(ebp_unk, 0xfffffffc) = 1;
        if (r78 == 0) {
            sub_0073ACE0(eax_unk, guest_undefined(), guest_undefined());
        }
        field<uint32_t>(ebp_unk, 0xfffffffc) = edi_unk | 0xFFFFFFFF;
        field<uint32_t>(a0, 0x8) = eax_unk;
        sub_0072E5E0(0x9F0394, eax_unk);
        r81 = sub_00830CA0(0x240);
        if (r81 == 0) {
            sub_00739E70(guest_undefined(), guest_undefined());
        }
        field<uint32_t>(a0, 0xc) = eax_unk;
        sub_0072E5E0(0x9F03D0, eax_unk);
        r84 = sub_00830CA0(0x20C);
        if (r84 == 0) {
            sub_0073A280(guest_undefined(), guest_undefined());
        }
        sub_0073A480(0, edi_unk);
        sub_0073A480(1, edi_unk);
        sub_0073A480(2, edi_unk);
        sub_0072E5E0(0x9F0470, edi_unk);
        field<uint32_t>(a0, 0x10) = edi_unk;
        r90 = sub_00830CA0(0x20C);
        if (r90 != 0) {
            sub_0073A280(guest_undefined(), guest_undefined());
            gmem<uint32_t>(edi_unk) = 0x9F06E8;
        }
        sub_0073A480(0, esi_unk);
        sub_0073A480(1, esi_unk);
        sub_0073A480(2, esi_unk);
        sub_0072E5E0(0x9F0470, esi_unk);
        field<uint32_t>(a0, 0x14) = esi_unk;
        _d = field<uint32_t>(a0, 0x20);
        gmem<uint32_t>(field<uint32_t>(a0, 0x1c) + _n / _d * 4) |= c << 1;
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return guest_undefined();
}
// 0x00739860 - clActorHologramFuzzy__helper_00739860
// symbol-map: likely
// Hologram-actor init helper: sets +0x28/+0x30/+0xB0/+0x130 and runs the racemap-object
//   initializer 0072EC90.
// @lift 00739860
// @this ecx
// @branches 1
// @indirect 2
// @calls 0072EC90, 008C68A1
uint32_t sub_00739860(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    uint32_t fpu_top = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t t15;
    uint32_t esp_after_call11 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t v_mC;
    uint32_t v_m18;
    uint32_t v_m1C;
    uint32_t v_m20;
    uint32_t v_m24;
    uint32_t v_m2C;
    uint32_t v_m30;
    uint32_t v_m34;
    uint32_t v_m38;
    uint32_t v_m40;
    uint32_t v_m44;
    uint32_t v_m48;
    uint32_t v_m4C;
    uint32_t v_m14;
    uint32_t v_m28;
    uint32_t v_m3C;
    uint32_t v_m50;
    uint32_t v_m54;
    double _fp0;
    double _fp1;
    double _fp2;
    (void)a2;
    (void)a0;
    _ft0 = fpu_top;
    v_mC = g_00A57ABC ^ frame;
    _fp0 = 0.0;
    v_m18 = _fp0;
    v_m1C = _fp0;
    v_m20 = _fp0;
    v_m24 = _fp0;
    v_m2C = _fp0;
    v_m30 = _fp0;
    v_m34 = _fp0;
    v_m38 = _fp0;
    v_m40 = _fp0;
    v_m44 = _fp0;
    v_m48 = _fp0;
    v_m4C = _fp0;
    _fp1 = 1.0;
    v_m14 = _fp1;
    v_m28 = _fp1;
    v_m3C = _fp1;
    _fp2 = g_00992668;
    v_m50 = _fp2;
    if (field<uint8_t>(in_esi, 0x28) == 0) {
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        t15 = field<uint32_t>(in_esi, 0x4);
        v_m54 = _fp0;
        sub_0072EC90(self, t15, self);
        _fp0 = 1.0;
        gmem<uint32_t>(esp_after_call11 + -4) = f2u(_fp0);
        sub_0072EC90(field<uint32_t>(in_esi, 0x8), field<uint32_t>(in_esi, 0x8), ecx_clobber);
        field<uint8_t>(field<uint32_t>(in_esi, 0xc), 0xb0) = 1;
        invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0xc), 0x8), 0x130), 1);
    } else {
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    }
    invoke(field<uint32_t>(field<uint32_t>(in_esi, 0xc), 0x30), field<uint32_t>(ebp_unk, 0x8), ebp_unk + 12);
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffff8) ^ ebp_unk);
}
// 0x00739920 - clActorHologramFuzzy__matrix_update_00739920
// symbol-map: likely
// Builds the actor's local matrix block (+0x8..+0x30) with mat4_mul.
// @lift 00739920
// @this ecx
// @branches 6
// @indirect 2
// @calls 004188E0, 008C68A1
uint32_t clActorHologramFuzzy__matrix_update_00739920(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t __df__ = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t r28;
    uint32_t _cb = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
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
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    v_m8 = g_00A57ABC ^ frame;
    if (field<uint8_t>(a0, 0x28) != 0) {
        _fp0 = 0.0;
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
        r28 = sub_004188E0(frame - 0x88, frame + 0x10);
        if (!__df__) {
            if (_n) {
                if (frame + 0x10 - r28 >= _cb && r28 - (frame + 0x10) >= _cb) {
                    guest_memcpy(frame + 0x10, r28, _cb);
                }
                __l_loop32:;
                if (_n) {
                    gmem<uint32_t>(frame + 0x10 + _cb) = gmem<uint32_t>(r28 + _cb);
                    goto __l_loop32;
                }
            }
        }
        __l_loop33:;
        if (0) {
            gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
            goto __l_loop33;
        }
    }
    invoke(field<uint32_t>(field<uint32_t>(a0, 0x10), 0x30), a1, frame + 0x10);
    invoke(field<uint32_t>(field<uint32_t>(a0, 0x14), 0x30), a1, frame + 0x10);
    return sub_008C68A1(g_00A57ABC);
}
// 0x0073A9E0 - clActorHologramFuzzy__vslot13_009F06E8
// symbol-map: class clActorHologramFuzzy, confirmed, thiscall, 4 args
// vtable slot 13 of clActorHologramFuzzy (RTTI vftable 0x9f06e8)
// @lift 0073A9E0
// @this ecx
// @branches 9
// @indirect 1
// @calls 0072EC90, 0073A5D0
uint32_t clActorHologramFuzzy__vslot13_009F06E8(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t _jt;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t r26;
    uint32_t r27;
    uint32_t r28;
    uint32_t t31;
    double _fp0;
    double _fp1;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    if (a0 - 5 <= 4) {
        _jt = gmem<uint32_t>((a0 - 5) * 4 + 0x73AAFC);
        if (_jt != 0x73AA03) {
            if (_jt == 0x73AA32) goto L_0073AA32;
            if (_jt == 0x73AA61) goto L_0073AA61;
            if (_jt == 0x73AA90) goto L_0073AA90;
            if (_jt == 0x73AAD5) goto L_0073AAD5;
    return invoke(_jt, a0);
        }
        _fp0 = field<uint32_t>(self, 0x5c);
        _fp0 = _fp0 * g_00A17C50;
        gmem<uint32_t>(esp_after_call0 + -4 + 0x10) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call0 + -4 + 0x10);
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp1);
        r26 = sub_0072EC90(self, ecx_unk);
        field<uint32_t>(self, 0xc4) = a0;
        return r26;
        L_0073AA32:;
        _fp0 = field<uint32_t>(self, 0x5c);
        _fp0 = _fp0 * g_00A17C50;
        gmem<uint32_t>(esp_after_call0 + -4 + 0x10) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call0 + -4 + 0x10);
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp1);
        r27 = sub_0072EC90(self, ecx_unk);
        field<uint32_t>(self, 0xc4) = a0;
        return r27;
        L_0073AA61:;
        _fp0 = field<uint32_t>(self, 0x5c);
        _fp0 = _fp0 * g_00A17C50;
        gmem<uint32_t>(esp_after_call0 + -4 + 0x10) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call0 + -4 + 0x10);
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp1);
        r28 = sub_0072EC90(self, ecx_unk);
        field<uint32_t>(self, 0xc4) = a0;
        return r28;
        L_0073AA90:;
        if (field<uint32_t>(self, 0x8) != 0) {
            if (field<uint32_t>(self, 0x8) == 0) goto L_0073AAA9;
            _fp0 = g_0099318C;
            field<uint32_t>(field<uint32_t>(self, 0x8), 0x148) = f2u(_fp0);
        }
        _fp0 = g_00990F8C;
        gmem<uint32_t>(esp_after_call0 + -8) = f2u(_fp0);
        sub_0073A5D0(ecx_unk, 0);
        if (field<uint32_t>(self, 0x8) != 0) {
            t31 = field<uint32_t>(self, 0x8);
            field<uint8_t>(field<uint32_t>(self, 0x8), 0x18) = 1;
            field<uint32_t>(self, 0xc4) = a0;
            return t31;
            L_0073AAD5:;
            _fp0 = g_00990F8C;
            gmem<uint32_t>(esp_after_call0 + -8) = f2u(_fp0);
            sub_0073A5D0(ecx_unk, 0);
        }
        field<uint32_t>(self, 0xc4) = a0;
    }
    return guest_undefined();
    L_0073AAA9:;
}
// 0x00745D40 - clActorHologramFuzzy__create_00745D40
// symbol-map: likely
// Allocates and constructs the hologram-fuzzy actor (operator_new + 007393C0 vtable init) and
//   initializes its matrix/racemap sub-objects.
// @lift 00745D40
// @branches 14
// @indirect 0
// @calls 00830CA0, 00739370, 007393C0, 00739860, 00739920
uint32_t clActorHologramFuzzy__create_00745D40(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t r106;
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t t109;
    uint32_t esp_unk = guest_undefined();
    uint32_t __df__ = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t t113;
    uint32_t _cb = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t t112;
    uint32_t t120;
    uint32_t t126;
    uint32_t t130;
    uint32_t t129;
    uint32_t t137;
    uint32_t t138;
    double _fp0;
    double _fp1;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    if (field<uint32_t>(a0, 0x410) == 0) {
        r106 = sub_00830CA0(0x2C);
        if (r106 == 0) {
            sub_00739370(eax_unk);
        }
        field<uint32_t>(a0, 0x410) = eax_unk;
        sub_007393C0(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), eax_unk);
    }
    if (field<uint32_t>(field<uint32_t>(ebp_unk, 0x10), 0x4) == 9) {
        t109 = field<uint32_t>(ebp_unk, 0x10);
        field<uint8_t>(field<uint32_t>(a0, 0x410), 0x28) = (uint8_t)(edx_unk & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(ebp_unk, 0x10), 0x34) & 0xFF);
        t112 = field<uint32_t>(ebp_unk, 0xc);
        t113 = field<uint32_t>(t109, 0x8);
        field<uint32_t>(ebp_unk, 0x8) = esp_unk - 0x40;
        if (!__df__) {
            if (_n) {
                if (esp_unk - 0x40 - t113 >= _cb && t113 - (esp_unk - 0x40) >= _cb) {
                    guest_memcpy(esp_unk - 0x40, t113, _cb);
                }
                __l_loop117:;
                if (_n) {
                    gmem<uint32_t>(esp_unk - 0x40 + _cb) = gmem<uint32_t>(t113 + _cb);
                    goto __l_loop117;
                }
            }
        }
        __l_loop118:;
        if (0) {
            gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
            goto __l_loop118;
        }
        sub_00739860(guest_undefined(), guest_undefined(), guest_undefined(), t112);
        _fp0 = field<uint32_t>(field<uint32_t>(ebp_unk, 0x10), 0xc);
        t120 = field<uint32_t>(ebp_unk, 0x10);
        field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x410), 0xc), 0x5c) = f2u(_fp0);
        field<uint32_t>(field<uint32_t>(a0, 0x410), 0x18) = field<uint32_t>(t120, 0x20);
        return t120;
    }
    if (field<uint32_t>(field<uint32_t>(ebp_unk, 0x10), 0x4) == 10) {
        t126 = field<uint32_t>(ebp_unk, 0x10);
        field<uint8_t>(field<uint32_t>(a0, 0x410), 0x28) = (uint8_t)(edx_unk & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(ebp_unk, 0x10), 0x34) & 0xFF);
        t129 = field<uint32_t>(ebp_unk, 0xc);
        t130 = field<uint32_t>(t126, 0x8);
        field<uint32_t>(ebp_unk, 0x8) = esp_unk - 0x40;
        if (!__df__) {
            if (_n) {
                if (esp_unk - 0x40 - t130 >= _cb && t130 - (esp_unk - 0x40) >= _cb) {
                    guest_memcpy(esp_unk - 0x40, t130, _cb);
                }
                __l_loop134:;
                if (_n) {
                    gmem<uint32_t>(esp_unk - 0x40 + _cb) = gmem<uint32_t>(t130 + _cb);
                    goto __l_loop134;
                }
            }
        }
        __l_loop135:;
        if (0) {
            gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
            goto __l_loop135;
        }
        sub_00739920(field<uint32_t>(a0, 0x410), field<uint32_t>(a0, 0x410), t129);
        _fp0 = field<uint32_t>(field<uint32_t>(ebp_unk, 0x10), 0xc);
        t137 = field<uint32_t>(field<uint32_t>(a0, 0x410), 0x10);
        t138 = field<uint32_t>(field<uint32_t>(a0, 0x410), 0x14);
        field<uint32_t>(ebp_unk, 0x10) = f2u(_fp0);
        _fp1 = field<uint32_t>(ebp_unk, 0x10);
        field<uint32_t>(t137, 0x5c) = f2u(_fp1);
        field<uint32_t>(t138, 0x5c) = f2u(_fp1);
    }
    return guest_undefined();
}
    }
}
