// ---------------------------------------------------------------------------
// clTankLocalStep5_Broke.cpp - reconstructed glue sources, group "clTankLocalStep5_Broke" (13 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clTankLocalStep5_Broke.h"
#include "mkdx/glue/gameeffect.h"
#include "mkdx/glue/length_error.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x006280D0 - clTankLocalStep5_Broke__member_006280D0
// symbol-map: class clTankLocalStep5_Broke, likely, thiscall
// member of clTankLocalStep5_Broke inferred from its field signature (no role recovered)
// @lift 006280D0
// @this ecx
// @branches 3
// @indirect 0
uint32_t clTankLocalStep5_Broke__member_006280D0(uint32_t in_eax, uint32_t self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    uint32_t t13;
    uint32_t ecx_unk = guest_undefined();
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    if (field<uint8_t>(in_eax, 0x8) == 0) {
        if (self != 0) {
            gmem<uint32_t>(in_eax) = self;
        }
        t13 = gmem<uint32_t>(in_eax);
        field<uint32_t>(in_eax, 0x4) = 0;
        field<uint8_t>(in_eax, 0x8) = 1;
        if (field<uint32_t>(t13, 0xc08) <= 0) {
            field<uint32_t>(field<uint32_t>(ecx_unk, 0xcc), 0x4dc) = 0;
            field<uint8_t>(field<uint32_t>(field<uint32_t>(ecx_unk, 0xcc), 0x6c), 0x518) = 1;
        }
        ++gmem<uint32_t>(gmem<uint32_t>(in_eax) + 0xC08);
    }
    return guest_undefined();
}
// 0x00629E80 - clTankLocalStep5_Broke__member_00629E80
// symbol-map: class clTankLocalStep5_Broke, likely, thiscall, 4 args
// member of clTankLocalStep5_Broke inferred from its field signature (no role recovered)
// @lift 00629E80
// @this ecx
// @branches 2
// @indirect 0
uint32_t clTankLocalStep5_Broke__member_00629E80(uint32_t self, uint32_t a0)
{
    double _fp0;
    double _fp1;
    uint32_t c = guest_undefined();
    uint32_t t19;
    _fp0 = 0.0;
    field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xcc), 0x6c), 0x564) = f2u(_fp0);
    field<uint32_t>(a0, 0x9e4) |= 0x20;
    field<uint32_t>(a0, 0x844) |= 2;
    field<uint32_t>(a0, 0x814) |= c << 1;
    field<uint32_t>(a0, 0x594) = f2u(_fp0);
    field<uint32_t>(a0, 0x590) = f2u(_fp0);
    field<uint32_t>(a0, 0x58c) = f2u(_fp0);
    field<uint32_t>(a0, 0x588) = f2u(_fp0);
    field<uint32_t>(a0, 0x580) = f2u(_fp0);
    field<uint32_t>(a0, 0x57c) = f2u(_fp0);
    field<uint32_t>(a0, 0x578) = f2u(_fp0);
    field<uint32_t>(a0, 0x574) = f2u(_fp0);
    field<uint32_t>(a0, 0x56c) = f2u(_fp0);
    field<uint32_t>(a0, 0x568) = f2u(_fp0);
    field<uint32_t>(a0, 0x564) = f2u(_fp0);
    field<uint32_t>(a0, 0x560) = f2u(_fp0);
    _fp1 = 1.0;
    field<uint32_t>(a0, 0x598) = f2u(_fp1);
    field<uint32_t>(a0, 0x584) = f2u(_fp1);
    field<uint32_t>(a0, 0x570) = f2u(_fp1);
    field<uint32_t>(a0, 0x55c) = f2u(_fp1);
    if (field<uint8_t>(a0, 0x348) != 0) {
        if (field<uint32_t>(g_00EAEEB8, 0x27c) >= 0xFF) goto L_00629F40;
        ++field<uint32_t>(g_00EAEEB8, 0x27c);
    }
    _fp0 = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xcc), 0x6c), 0x4e0);
    _fp0 = _fp0 * field<uint32_t>(field<uint32_t>(a0, 0xcc), 0x72c);
    t19 = field<uint32_t>(a0, 0xcc);
    field<uint32_t>(self, 0x34) = f2u(_fp0);
    return t19;
    L_00629F40:;
}
// 0x00629F60 - clTankLocalStep5_Broke__member_00629F60
// symbol-map: class clTankLocalStep5_Broke, likely, thiscall, 4 args
// member of clTankLocalStep5_Broke inferred from its field signature (no role recovered)
// @lift 00629F60
// @this ecx
// @branches 0
// @indirect 0
uint32_t clTankLocalStep5_Broke__member_00629F60(uint32_t self, uint32_t a0)
{
    uint32_t c = guest_undefined();
    double _fp0;
    double _fp1;
    (void)self;
    _fp0 = 0.0;
    field<uint32_t>(a0, 0x844) &= 0xFFFFFFFD;
    field<uint32_t>(a0, 0x814) &= ~(c << 1);
    field<uint32_t>(a0, 0x594) = f2u(_fp0);
    field<uint32_t>(a0, 0x590) = f2u(_fp0);
    field<uint32_t>(a0, 0x58c) = f2u(_fp0);
    field<uint32_t>(a0, 0x588) = f2u(_fp0);
    field<uint32_t>(a0, 0x580) = f2u(_fp0);
    field<uint32_t>(a0, 0x57c) = f2u(_fp0);
    field<uint32_t>(a0, 0x578) = f2u(_fp0);
    field<uint32_t>(a0, 0x574) = f2u(_fp0);
    field<uint32_t>(a0, 0x56c) = f2u(_fp0);
    field<uint32_t>(a0, 0x568) = f2u(_fp0);
    field<uint32_t>(a0, 0x564) = f2u(_fp0);
    field<uint32_t>(a0, 0x560) = f2u(_fp0);
    _fp1 = 1.0;
    field<uint32_t>(a0, 0x598) = f2u(_fp1);
    field<uint32_t>(a0, 0x584) = f2u(_fp1);
    field<uint32_t>(a0, 0x570) = f2u(_fp1);
    field<uint32_t>(a0, 0x55c) = f2u(_fp1);
    field<uint32_t>(a0, 0x9e4) &= 0xFFFFFFDF;
    return a0;
}
// 0x006399D0 - clTankLocalStep5_Broke__vtable_init_006399D0
// symbol-map: class clTankLocalStep5_Broke, confirmed, thiscall, 12 args
// installs the clTankLocalStep5_Broke vtable 0x9bdba4 (constructor/destructor)
// @lift 006399D0
// @branches 0
// @indirect 1
// @calls 006280D0
uint32_t sub_006399D0(uint32_t d0, uint32_t in_esi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    double _fp0;
    double _fp1;
    g_exceptionList = frame - 12;
    _fp0 = a1;
    field<uint32_t>(a0, 0x4) = f2u(_fp0);
    _fp1 = 0.0;
    field<uint8_t>(a0, 0xc) = 0;
    field<uint32_t>(a0, 0x8) = f2u(_fp1);
    field<uint32_t>(a0, 0x10) = 0xFFFFFFFF;
    field<uint32_t>(a0, 0x14) = f2u(_fp1);
    field<uint32_t>(a0, 0x18) = a2;
    field<uint32_t>(a0, 0x1c) = d0;
    v_m8 = 0;
    gmem<uint32_t>(a0) = 0x9BDBA4;
    field<uint32_t>(a0, 0x20) = 0;
    field<uint32_t>(a0, 0x24) = 0;
    gmem<uint32_t>(a0 + 0x24 + 4) = 0;
    gmem<uint8_t>(a0 + 0x24 + 8) = 0;
    v_m8 = 1;
    sub_006280D0(field<uint32_t>(a0, 0x1c), g_00A57ABC ^ frame, in_esi, g_exceptionList, 0x8F5553, 0xFFFFFFFF, a4);
    invoke(field<uint32_t>(field<uint32_t>(a0, 0x18), 0x60), field<uint32_t>(a0, 0x1c));
    g_exceptionList = v_m10;
    return a0;
}
// 0x00639A60 - clTankLocalStep5_Broke__vtable_init_00639A60
// symbol-map: class clTankLocalStep5_Broke, confirmed, cdecl
// installs the clTankLocalStep5_Broke vtable 0x9bdba4 (constructor/destructor)
// @lift 00639A60
// @this ecx
// @branches 3
// @indirect 0
// @calls 006277D0
uint32_t sub_00639A60(uint32_t self, uint32_t in_esi, uint32_t a0, uint32_t a1)
{
    uint32_t t9;
    uint32_t t10;
    double _fp0;
    double _fp1;
    (void)self;
    (void)a0;
    (void)a1;
    _fp0 = 0.0;
    t9 = field<uint32_t>(in_esi, 0x1c);
    gmem<uint32_t>(in_esi) = 0x9BDBA4;
    field<uint32_t>(t9, 0x844) &= 0xFFFFFFFD;
    t10 = field<uint32_t>(in_esi, 0x1c);
    field<uint32_t>(field<uint32_t>(in_esi, 0x1c), 0x594) = f2u(_fp0);
    field<uint32_t>(t10, 0x590) = f2u(_fp0);
    field<uint32_t>(t10, 0x58c) = f2u(_fp0);
    field<uint32_t>(t10, 0x588) = f2u(_fp0);
    field<uint32_t>(t10, 0x580) = f2u(_fp0);
    field<uint32_t>(t10, 0x57c) = f2u(_fp0);
    field<uint32_t>(t10, 0x578) = f2u(_fp0);
    field<uint32_t>(t10, 0x574) = f2u(_fp0);
    field<uint32_t>(t10, 0x56c) = f2u(_fp0);
    field<uint32_t>(t10, 0x568) = f2u(_fp0);
    field<uint32_t>(t10, 0x564) = f2u(_fp0);
    field<uint32_t>(t10, 0x560) = f2u(_fp0);
    _fp1 = 1.0;
    field<uint32_t>(t10, 0x598) = f2u(_fp1);
    field<uint32_t>(t10, 0x584) = f2u(_fp1);
    field<uint32_t>(t10, 0x570) = f2u(_fp1);
    field<uint32_t>(t10, 0x55c) = f2u(_fp1);
    if (field<uint32_t>(in_esi, 0x24) != 0) {
        if (field<uint8_t>(in_esi, 0x2c) == 0) goto L_00639AFF;
        --field<uint32_t>(field<uint32_t>(in_esi, 0x24), 0xc08);
        if ((int32_t)field<uint32_t>(field<uint32_t>(in_esi, 0x24), 0xc08) <= 0) {
            sub_006277D0();
        }
        field<uint8_t>(in_esi, 0x2c) = 0;
    }
    gmem<uint32_t>(in_esi) = 0x9BDBB4;
    return guest_undefined();
    L_00639AFF:;
}
// 0x00639B10 - clTankLocalStep5_Broke__vslot2_009BDBA4
// symbol-map: class clTankLocalStep5_Broke, confirmed, thiscall, 4 args
// vtable slot 2 of clTankLocalStep5_Broke (RTTI vftable 0x9bdba4)
// @lift 00639B10
// @this ecx
// @branches 13
// @indirect 1
// @calls 0063BA80, 004B7D00, 0067B890, 0076A420, 00690940, 00657390, 00627820, 008C68A1
uint32_t clTankLocalStep5_Broke__vslot2_009BDBA4(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t fpu_sw;
    uint32_t r77;
    uint32_t fpu_top = guest_undefined();
    uint32_t t80;
    uint32_t t81;
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t83;
    uint32_t t85;
    uint32_t __df__ = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t esp_after_call32 = guest_undefined();
    uint32_t _cb = guest_undefined();
    uint32_t t91;
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t t95;
    uint32_t t98;
    double _fp0;
    double _fp1;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x4C + 0x48) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x4C;
    _fp0 = field<uint32_t>(self, 0x8);
    fpu_sw = fcompare(_fp0, g_00A17738);
    if (parity8((uint8_t)(((g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x4C) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) {
        if (field<uint32_t>(self, 0x20) != 0) goto L_00639D36;
        invoke(field<uint32_t>(field<uint32_t>(self, 0x18), 0x64), field<uint32_t>(self, 0x1c));
        r77 = sub_0063BA80();
        if ((uint8_t)r77 != 0) {
            if (field<uint8_t>(field<uint32_t>(self, 0x18), 0x14d) == 0) goto L_00639B87;
            if (g_00EC2A34 == 0) goto L_00639B80;
            sub_004B7D00(g_00EC2A34, 0);
        }
        field<uint8_t>(field<uint32_t>(self, 0x18), 0x14d) = 0;
        L_00639B87:;
        _ft0 = fpu_top;
        _fp0 = 0.0;
        t80 = field<uint32_t>(self, 0x1c);
        field<uint32_t>(field<uint32_t>(self, 0x1c), 0x550) = f2u(_fp0);
        field<uint32_t>(t80, 0x558) = 0;
        field<uint32_t>(t80, 0x54c) = f2u(_fp0);
        field<uint32_t>(t80, 0x548) = f2u(_fp0);
        field<uint32_t>(t80, 0x544) = f2u(_fp0);
        field<uint32_t>(t80, 0x53c) = f2u(_fp0);
        field<uint32_t>(t80, 0x538) = f2u(_fp0);
        field<uint32_t>(t80, 0x534) = f2u(_fp0);
        field<uint32_t>(t80, 0x530) = f2u(_fp0);
        field<uint32_t>(t80, 0x528) = f2u(_fp0);
        field<uint32_t>(t80, 0x524) = f2u(_fp0);
        field<uint32_t>(t80, 0x520) = f2u(_fp0);
        field<uint32_t>(t80, 0x51c) = f2u(_fp0);
        _fp1 = 1.0;
        field<uint32_t>(t80, 0x554) = f2u(_fp1);
        field<uint32_t>(t80, 0x540) = f2u(_fp1);
        field<uint32_t>(t80, 0x52c) = f2u(_fp1);
        field<uint32_t>(t80, 0x518) = f2u(_fp1);
        t81 = field<uint32_t>(self, 0x1c);
        field<uint32_t>(field<uint32_t>(self, 0x1c), 0x5a4) = f2u(_fp0);
        field<uint32_t>(t81, 0x5a0) = f2u(_fp0);
        field<uint32_t>(t81, 0x59c) = f2u(_fp0);
        if (field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x1c), 0xd0), 0x4) != 0) {
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = g_00996E80;
            t83 = field<uint32_t>(self, 0x1c);
            gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp1);
            sub_0067B890(t83, field<uint32_t>(self, 0x1c));
            _ft0 = _ft0 + 1 & 7;
            _fp0 = 1.0;
        }
        _fp0 = field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x1c), 0xcc), 0x6c), 0x1c);
        _fp1 = g_00A17740;
        _fp0 = _fp0 * _fp1;
        t85 = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x1c), 0xcc), 0x6c);
        field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x1c), 0xcc), 0x6c), 0x1c) = f2u(_fp0);
        _fp1 = _fp1 * field<uint32_t>(t85, 0x24);
        field<uint32_t>(t85, 0x24) = f2u(_fp1);
        if ((field<uint32_t>(field<uint32_t>(self, 0x1c), 0x810) & 0x200) != 0) {
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            sub_0076A420(field<uint32_t>(self, 0x1c) + 0xB08, 0x1C, 4);
            if (!__df__) {
                if (_n) {
                    if (esp_after_call32 + 0x18 - (field<uint32_t>(self, 0x1c) + 0x5E8) >= _cb && field<uint32_t>(self, 0x1c) + 0x5E8 - (esp_after_call32 + 0x18) >= _cb) {
                        t91 = field<uint32_t>(self, 0x1c) + 0x5E8;
                        guest_memcpy(esp_after_call32 + 0x18, field<uint32_t>(self, 0x1c) + 0x5E8, _cb);
                    }
                    __l_loop92:;
                    if (_n) {
                        gmem<uint32_t>(esp_after_call32 + 0x18 + _cb) = gmem<uint32_t>(t91 + _cb);
                        goto __l_loop92;
                    }
                }
            }
            __l_loop93:;
            if (0) {
                gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
                goto __l_loop93;
            }
            sub_00690940(esp_after_call32 + 0x18, esp_after_call32 + 0x18, 1);
            _ft0 = _ft0 + 1 & 7;
            _fp0 = 1.0;
        }
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        t95 = field<uint32_t>(self, 0x1c);
        gmem<uint32_t>(esp_unk - 0x14 + 0x10) = f2u(_fp0);
        gmem<uint32_t>(esp_unk - 0x14 + 12) = f2u(_fp0);
        gmem<uint32_t>(esp_unk - 0x14 + 8) = f2u(_fp0);
        gmem<uint32_t>(esp_unk - 0x14 + 4) = f2u(_fp0);
        gmem<uint32_t>(esp_unk - 0x14) = f2u(_fp0);
        sub_00657390(t95);
        _fp0 = 0.0;
        field<uint32_t>(field<uint32_t>(self, 0x1c), 0x844) |= 2;
        t98 = field<uint32_t>(self, 0x1c);
        field<uint32_t>(field<uint32_t>(self, 0x1c), 0x594) = f2u(_fp0);
        field<uint32_t>(t98, 0x590) = f2u(_fp0);
        field<uint32_t>(t98, 0x58c) = f2u(_fp0);
        field<uint32_t>(t98, 0x588) = f2u(_fp0);
        field<uint32_t>(t98, 0x580) = f2u(_fp0);
        field<uint32_t>(t98, 0x57c) = f2u(_fp0);
        field<uint32_t>(t98, 0x578) = f2u(_fp0);
        field<uint32_t>(t98, 0x574) = f2u(_fp0);
        field<uint32_t>(t98, 0x56c) = f2u(_fp0);
        field<uint32_t>(t98, 0x568) = f2u(_fp0);
        field<uint32_t>(t98, 0x564) = f2u(_fp0);
        field<uint32_t>(t98, 0x560) = f2u(_fp0);
        _fp1 = 1.0;
        field<uint32_t>(t98, 0x598) = f2u(_fp1);
        field<uint32_t>(t98, 0x584) = f2u(_fp1);
        field<uint32_t>(t98, 0x570) = f2u(_fp1);
        field<uint32_t>(t98, 0x55c) = f2u(_fp1);
        ++field<uint32_t>(self, 0x20);
    }
    if (field<uint8_t>(self, 0x2c) != 0) {
        sub_00627820(field<uint32_t>(self, 0x24), field<uint32_t>(self, 0x24), field<uint32_t>(self, 0x28));
    }
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x54) ^ esp_after_call0 + 12);
    L_00639B80:;
    L_00639D36:;
}
// 0x00639D60 - clTankLocalStep5_Broke__dtor_009BDBA4
// symbol-map: class clTankLocalStep5_Broke, confirmed, thiscall, 4 args
// vtable slot 0 of clTankLocalStep5_Broke (RTTI vftable 0x9bdba4)
// @lift 00639D60
// @this ecx
// @branches 1
// @indirect 1
// @calls 00639A60
uint32_t clTankLocalStep5_Broke__dtor_009BDBA4(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_00639A60(self, guest_undefined(), in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x00680250 - clTankLocalStep5_Broke__member_00680250
// symbol-map: class clTankLocalStep5_Broke, likely, stdcall, 12 args
// member of clTankLocalStep5_Broke inferred from its field signature (no role recovered)
// @lift 00680250
// @branches 19
// @indirect 6
// @calls 00680AA0, 00680740
uint32_t clTankLocalStep5_Broke__member_00680250(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t fpu_top = guest_undefined();
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t t107;
    uint32_t t108 = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t112;
    uint32_t t113 = guest_undefined();
    uint32_t t116;
    uint32_t t117 = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t t121;
    uint32_t t122 = guest_undefined();
    uint32_t t126;
    uint32_t t127 = guest_undefined();
    uint32_t t130;
    uint32_t t131 = guest_undefined();
    uint32_t __pf__ = guest_undefined();
    uint32_t __df__ = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t _cb = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t v_m18;
    uint32_t fpu_sw;
    double _fp0;
    double _fp1;
    double _fp2;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    _ft0 = fpu_top;
    _fp0 = a2;
    if (field<uint32_t>(a0, 0x8) != 0) {
        if (field<uint8_t>(field<uint32_t>(a0, 0x8), 0x19) != 0) {
            if (field<uint32_t>(field<uint32_t>(a0, 0x8), 0x8) == 0) goto L_00680284;
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            t107 = field<uint32_t>(field<uint32_t>(a0, 0x8), 0x8);
            v_m18 = _fp0;
            invoke(t108, field<uint32_t>(field<uint32_t>(a0, 0x8), 0x8), 0);
            _ft0 = _ft0 + 1 & 7;
            _fp0 = a2;
        }
        if (gmem<uint32_t>(edi_unk) != 0) {
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            t112 = gmem<uint32_t>(edi_unk);
            gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
            invoke(t113, gmem<uint32_t>(edi_unk));
            _ft0 = _ft0 + 1 & 7;
            _fp0 = a2;
        }
        if (field<uint32_t>(edi_unk, 0x4) == 0) goto L_006802B1;
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        t116 = field<uint32_t>(edi_unk, 0x4);
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
        invoke(t117, ecx_unk);
        _ft0 = _ft0 + 1 & 7;
        _fp0 = a2;
    }
    if (field<uint32_t>(a0, 0x28) != 0) {
        if (field<uint8_t>(field<uint32_t>(a0, 0x28), 0x19) != 0) {
            if (field<uint32_t>(field<uint32_t>(a0, 0x28), 0x8) == 0) goto L_006802D7;
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            t121 = field<uint32_t>(field<uint32_t>(a0, 0x28), 0x8);
            gmem<uint32_t>(esp_after_call0 + -8) = f2u(_fp0);
            invoke(t122, field<uint32_t>(field<uint32_t>(a0, 0x28), 0x8), 0);
            _ft0 = _ft0 + 1 & 7;
            _fp0 = a2;
        }
        if (gmem<uint32_t>(edi_unk) != 0) {
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            t126 = gmem<uint32_t>(edi_unk);
            gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
            invoke(t127, gmem<uint32_t>(edi_unk));
            _ft0 = _ft0 + 1 & 7;
            _fp0 = a2;
        }
        if (field<uint32_t>(edi_unk, 0x4) == 0) goto L_00680302;
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        t130 = field<uint32_t>(edi_unk, 0x4);
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
        invoke(t131, field<uint32_t>(edi_unk, 0x4));
        _ft0 = _ft0 + 1 & 7;
        _fp0 = a2;
    }
    if (gmem<uint32_t>(a0) - 1 != 0) {
        if (gmem<uint32_t>(a0) - 1 - 1 != 0) goto L_00680386;
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
        sub_00680AA0(in_eax, ecx_unk);
        _fp0 = field<uint32_t>(a0, 0x578);
        _fp1 = field<uint32_t>(a0, 0x57c);
        fpu_sw = fcompare(_fp1, _fp0);
        if (!__pf__) goto L_00680388;
        _fp0 = field<uint32_t>(a0, 0x578);
        _fp0 = _fp0 + a2;
        a2 = _fp0;
        _fp1 = _fp0;
        field<uint32_t>(a0, 0x578) = f2u(_fp1);
        _fp2 = field<uint32_t>(a0, 0x57c);
        fpu_sw = fcompare(_fp2, _fp1);
        if (__pf__) goto L_00680388;
        _fp0 = field<uint32_t>(a0, 0x57c);
        field<uint32_t>(a0, 0x578) = f2u(_fp0);
    return guest_undefined();
    }
    _ft0 = _ft0 + 7 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    if (!__df__) {
        if (_n) {
            if (a0 + 0x52C - in_eax >= _cb && in_eax - (a0 + 0x52C) >= _cb) {
                guest_memcpy(a0 + 0x52C, in_eax, _cb);
            }
            __l_loop138:;
            if (_n) {
                gmem<uint32_t>(a0 + 0x52C + _cb) = gmem<uint32_t>(in_eax + _cb);
                goto __l_loop138;
            }
        }
    }
    __l_loop139:;
    if (0) {
        gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
        goto __l_loop139;
    }
    gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
    return sub_00680740(a0, a1, ecx_unk);
    L_00680386:;
    _ft0 = _ft0 + 7 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    L_00680388:;
    return guest_undefined();
    L_00680284:;
    L_006802B1:;
    L_006802D7:;
    L_00680302:;
}
// 0x006806E0 - clTankLocalStep5_Broke__member_006806E0
// symbol-map: class clTankLocalStep5_Broke, likely, cdecl
// member of clTankLocalStep5_Broke inferred from its field signature (no role recovered)
// @lift 006806E0
// @branches 1
// @indirect 0
// @calls 006807C0
uint32_t clTankLocalStep5_Broke__member_006806E0(uint32_t in_esi, uint32_t a1)
{
    double _fp0;
    double _fp1;
    uint32_t v_m14;
    uint32_t v_m10;
    uint32_t v_mC;
    uint32_t v_m8;
    (void)a1;
    _fp0 = 0.0;
    v_m14 = _fp0;
    v_m10 = _fp0;
    _fp1 = 1.0;
    v_mC = _fp1;
    sub_006807C0(in_esi);
    _fp0 = g_0098BCD8;
    v_m8 = _fp0;
    if (g_00EAEE9C + 0x160 != 0) {
        _fp0 = gmem<uint32_t>(g_00EAEE9C + 0x160 + 0x24);
        v_m8 = _fp0;
    }
    _fp0 = _fp0 * g_00A17738;
    field<uint32_t>(in_esi, 0x57c) = f2u(_fp0);
    _fp1 = 0.0;
    field<uint32_t>(in_esi, 0x578) = f2u(_fp1);
    return g_00EAEE9C + 0x160;
}
// 0x00680740 - clTankLocalStep5_Broke__member_00680740
// symbol-map: class clTankLocalStep5_Broke, likely, thiscall, 8 args
// member of clTankLocalStep5_Broke inferred from its field signature (no role recovered)
// @lift 00680740
// @this ecx
// @branches 3
// @indirect 0
// @calls 0076A420
uint32_t clTankLocalStep5_Broke__member_00680740(uint32_t in_eax, uint32_t self, uint32_t a4, uint32_t a0, uint32_t a1)
{
    double _fp1;
    double _fp0;
    double _fp2;
    uint32_t __pf__ = guest_undefined();
    uint32_t fpu_sw;
    (void)a4;
    _fp0 = field<uint32_t>(self, 0x578);
    _fp1 = field<uint32_t>(self, 0x57c);
    fpu_sw = fcompare(_fp1, _fp0);
    if (__pf__) {
        _fp0 = a1;
        _fp0 = _fp0 + field<uint32_t>(self, 0x578);
        a1 = _fp0;
        _fp1 = _fp0;
        field<uint32_t>(self, 0x578) = f2u(_fp1);
        _fp2 = field<uint32_t>(self, 0x57c);
        fpu_sw = fcompare(_fp2, _fp1);
        if (!parity8((uint8_t)(((in_eax & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) {
            _fp0 = field<uint32_t>(self, 0x57c);
            field<uint32_t>(self, 0x578) = f2u(_fp0);
        }
        _fp0 = field<uint32_t>(self, 0x578);
        _fp1 = field<uint32_t>(self, 0x57c);
        fpu_sw = fcompare(_fp1, _fp0);
        if (__pf__) goto L_006807B2;
        sub_0076A420(a0 + 0xB08, 6, 10);
    }
    return guest_undefined();
    L_006807B2:;
}
// 0x006807C0 - clTankLocalStep5_Broke__effect_update
// symbol-map: class clTankLocalStep5_Broke, likely, stdcall, 4 args
// tank local step-5 effect update: randomizes and advances the effect
// @lift 006807C0
// @branches 9
// @indirect 10
// @calls 00849C90, 004122B0, 006E5900, 0040F960, 0040FA40
uint32_t clTankLocalStep5_Broke__effect_update(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0)
{
    uint32_t t90;
    uint32_t t92;
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t ebp_unk = guest_undefined();
    uint32_t r95;
    uint32_t edi_unk = guest_undefined();
    uint32_t t96;
    uint32_t r104;
    uint32_t __zf__ = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t r105;
    uint32_t t107;
    uint32_t t106;
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t esp_after_call60 = guest_undefined();
    uint32_t r111;
    uint32_t eax_unk = guest_undefined();
    uint32_t t114;
    uint32_t r115;
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t t116 = guest_undefined();
    uint32_t v_m28;
    uint32_t v_m20;
    uint32_t v_m24;
    uint32_t v_m1C;
    uint32_t v_m18;
    uint32_t v_m14;
    uint32_t v_mC;
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp4;
    double _fp5;
    double _fp6;
    double _fp7;
    double _fp8;
    int64_t _n = guest_undefined();
    int32_t _d = guest_undefined();
    (void)a5;
    (void)a0;
    t90 = field<uint32_t>(in_eax, 0x8);
    t92 = field<uint32_t>(in_eax, 0x4);
    v_m28 = gmem<uint32_t>(in_eax);
    v_m20 = t90;
    v_m24 = t92;
    sub_00849C90(frame - 0x30, in_edi, in_esi, in_ebx);
    _fp0 = 0.0;
    v_m1C = _fp0;
    _fp1 = 1.0;
    v_m18 = _fp1;
    v_m14 = _fp0;
    sub_004122B0(frame - 0x18, frame - 0x30);
    v_mC = 10;
    do {
        r95 = sub_006E5900(field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0x4));
        t96 = gmem<uint32_t>(r95);
        field<uint32_t>(edi_unk, 0xffffffe0) = gmem<uint32_t>(r95);
        field<uint32_t>(edi_unk, 0xffffffe4) = field<uint32_t>(r95, 0x4);
        field<uint32_t>(edi_unk, 0xffffffe8) = field<uint32_t>(r95, 0x8);
        rand(t96);
        field<uint32_t>(ebp_unk, 0xfffffffc) = _n % _d;
        _fp0 = field<uint32_t>(ebp_unk, 0xfffffffc);
        _fp0 = _fp0 * g_00A17908;
        field<uint32_t>(ebp_unk, 0xfffffff4) = f2u(_fp0);
        rand(0x168);
        field<uint32_t>(ebp_unk, 0xfffffffc) = _n % _d;
        _fp0 = field<uint32_t>(ebp_unk, 0xfffffffc);
        _fp0 = _fp0 * g_00A17908;
        field<uint32_t>(ebp_unk, 0xfffffffc) = f2u(_fp0);
        _fp1 = 0.0;
        field<uint32_t>(edi_unk, 0xffffffec) = f2u(_fp1);
        _fp2 = field<uint32_t>(ebp_unk, 0xfffffff4);
        field<uint32_t>(edi_unk, 0xfffffff0) = f2u(_fp2);
        _fp3 = field<uint32_t>(ebp_unk, 0xfffffffc);
        field<uint32_t>(edi_unk, 0xfffffff4) = f2u(_fp3);
        rand(0x168);
        field<uint32_t>(ebp_unk, 0xfffffff4) = _n % _d;
        _fp0 = field<uint32_t>(ebp_unk, 0xfffffff4);
        _fp0 = _fp0 * g_00A17F00;
        _fp0 = _fp0 + g_00A176D0;
        field<uint32_t>(edi_unk, 0xfffffff8) = f2u(_fp0);
        _fp1 = 0.0;
        field<uint32_t>(edi_unk, 0x4) = f2u(_fp1);
        gmem<uint32_t>(edi_unk) = f2u(_fp1);
        field<uint32_t>(edi_unk, 0xfffffffc) = f2u(_fp1);
        rand(0x64);
        field<uint32_t>(ebp_unk, 0xfffffff4) = _n % _d;
        _fp0 = field<uint32_t>(ebp_unk, 0xfffffff4);
        _fp0 = _fp0 * g_00A17F18;
        _fp0 = _fp0 - g_00A176D0;
        field<uint32_t>(ebp_unk, 0xfffffff4) = f2u(_fp0);
        _fp1 = field<uint32_t>(ebp_unk, 0xfffffff4);
        _fp1 = _fp1 + gmem<uint32_t>(edi_unk);
        gmem<uint32_t>(edi_unk) = f2u(_fp1);
        _fp2 = u2f(g_00EAEDF8);
        _fp2 = g_00A17C60 - _fp2;
        _fp2 = _fp2 / g_00A178D0;
        field<uint32_t>(ebp_unk, 0xfffffffc) = f2u(_fp2);
        rand(0x64);
        field<uint32_t>(ebp_unk, 0xfffffff4) = _n % _d;
        _fp0 = field<uint32_t>(ebp_unk, 0xfffffff4);
        _fp0 = _fp0 * field<uint32_t>(ebp_unk, 0xfffffffc);
        _fp0 = _fp0 + u2f(g_00EAEDF8);
        field<uint32_t>(ebp_unk, 0xfffffffc) = f2u(_fp0);
        r104 = rand(0x64);
        if ((int32_t)(r104 & 0x80000001) >= 0) goto L_00680904;
        L_00680904:;
        if (!__zf__) {
            _fp0 = field<uint32_t>(ebp_unk, 0xfffffffc);
            _fp0 = -_fp0;
            field<uint32_t>(ebp_unk, 0xfffffffc) = f2u(_fp0);
        }
        _fp0 = field<uint32_t>(ebp_unk, 0xfffffffc);
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
        r105 = sub_0040F960(ebp_unk - 0x3C, ecx_clobber);
        _fp0 = gmem<uint32_t>(r105);
        _fp0 = _fp0 + field<uint32_t>(edi_unk, 0xfffffffc);
        t106 = field<uint32_t>(ebp_unk, 0xffffffe4);
        t107 = field<uint32_t>(ebp_unk, 0xffffffdc);
        field<uint32_t>(edi_unk, 0xfffffffc) = f2u(_fp0);
        field<uint32_t>(ebp_unk, 0xffffffe8) = t107;
        _fp1 = field<uint32_t>(r105, 0x4);
        field<uint32_t>(ebp_unk, 0xfffffff0) = t106;
        _fp1 = _fp1 + gmem<uint32_t>(edi_unk);
        gmem<uint32_t>(edi_unk) = f2u(_fp1);
        _fp2 = field<uint32_t>(r105, 0x8);
        _fp2 = _fp2 + field<uint32_t>(edi_unk, 0x4);
        field<uint32_t>(ebp_unk, 0xffffffec) = field<uint32_t>(ebp_unk, 0xffffffe0);
        field<uint32_t>(edi_unk, 0x4) = f2u(_fp2);
        _fp3 = field<uint32_t>(edi_unk, 0xfffffffc);
        field<uint32_t>(edi_unk, 0xfffffffc) = f2u(_fp3);
        _fp4 = gmem<uint32_t>(edi_unk);
        gmem<uint32_t>(edi_unk) = f2u(_fp4);
        _fp5 = field<uint32_t>(edi_unk, 0x4);
        field<uint32_t>(edi_unk, 0x4) = f2u(_fp5);
        sub_0040FA40(t106);
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        rand();
        field<uint32_t>(ebp_unk, 0xfffffff4) = _n % _d;
        _fp0 = field<uint32_t>(ebp_unk, 0xfffffff4);
        _fp0 = _fp0 * g_00A17750;
        _fp0 = _fp0 - g_00A176D0;
        field<uint32_t>(ebp_unk, 0xfffffff4) = f2u(_fp0);
        _fp1 = field<uint32_t>(ebp_unk, 0xffffffe8);
        _fp2 = field<uint32_t>(ebp_unk, 0xfffffff4);
        _fp3 = _fp2;
        _fp1 = _fp1 * _fp3;
        field<uint32_t>(ebp_unk, 0xffffffe8) = f2u(_fp1);
        _fp4 = field<uint32_t>(ebp_unk, 0xffffffec);
        _fp4 = _fp4 * _fp2;
        field<uint32_t>(ebp_unk, 0xffffffec) = f2u(_fp4);
        _fp2 = _fp2 * field<uint32_t>(ebp_unk, 0xfffffff0);
        field<uint32_t>(ebp_unk, 0xfffffff0) = f2u(_fp2);
        _fp5 = field<uint32_t>(ebp_unk, 0xffffffe8);
        _fp5 = _fp5 + field<uint32_t>(edi_unk, 0xfffffffc);
        field<uint32_t>(edi_unk, 0xfffffffc) = f2u(_fp5);
        _fp6 = field<uint32_t>(ebp_unk, 0xffffffec);
        _fp6 = _fp6 + gmem<uint32_t>(edi_unk);
        gmem<uint32_t>(edi_unk) = f2u(_fp6);
        _fp7 = field<uint32_t>(edi_unk, 0x4);
        _fp7 = _fp7 + field<uint32_t>(ebp_unk, 0xfffffff0);
        field<uint32_t>(edi_unk, 0x4) = f2u(_fp7);
        _fp8 = g_00992688;
        gmem<uint32_t>(esp_after_call60 + -4) = f2u(_fp8);
        r111 = sub_0040F960(ebp_unk - 0x24, 0x64);
        _fp0 = gmem<uint32_t>(r111);
        _fp0 = _fp0 + field<uint32_t>(edi_unk, 0xfffffffc);
        field<uint32_t>(edi_unk, 0xfffffffc) = f2u(_fp0);
        _fp1 = field<uint32_t>(r111, 0x4);
        _fp1 = _fp1 + gmem<uint32_t>(edi_unk);
        gmem<uint32_t>(edi_unk) = f2u(_fp1);
        _fp2 = field<uint32_t>(r111, 0x8);
        _fp2 = _fp2 + field<uint32_t>(edi_unk, 0x4);
        field<uint32_t>(edi_unk, 0x4) = f2u(_fp2);
        rand();
        field<uint32_t>(ebp_unk, 0xfffffff4) = _n % _d;
        _fp0 = field<uint32_t>(ebp_unk, 0xfffffff4);
        _fp0 = _fp0 * g_00A17740;
        _fp0 = _fp0 + g_00A17910;
        --field<uint32_t>(ebp_unk, 0xfffffff8);
        _fp0 = _fp0 * g_00A17908;
        field<uint32_t>(ebp_unk, 0xfffffff4) = f2u(_fp0);
        _fp1 = 0.0;
        gmem<uint32_t>(edi_unk + 0x7C - 0x74) = f2u(_fp1);
        _fp2 = field<uint32_t>(ebp_unk, 0xfffffff4);
        gmem<uint32_t>(edi_unk + 0x7C - 0x70) = f2u(_fp2);
        gmem<uint32_t>(edi_unk + 0x7C - 0x6C) = f2u(_fp2);
        gmem<uint8_t>(edi_unk + 0x7C - 0x24) = 0;
        gmem<uint32_t>(edi_unk + 0x7C - 0x28) = f2u(_fp1);
    } while (field<uint32_t>(ebp_unk, 0xfffffff8) - 1 != 0);
    if ((int32_t)field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0x524) >= 0x5DC) {
        if ((int32_t)field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0x520) > 0x5DC) goto L_00680A51;
    }
    t114 = field<uint32_t>(ebp_unk, 0x8);
    field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0x51c) = eax_unk;
    field<uint8_t>(t114, 0x528) = 0;
    if (field<uint32_t>(t114, 0x28) != 0) {
        if (gmem<uint32_t>(eax_unk) != 0) {
            r115 = invoke(gmem<uint32_t>(gmem<uint32_t>(eax_unk) + 0x1C));
            if (r115 == 0) goto L_00680A95;
        }
        if (field<uint32_t>(esi_unk, 0x28) == 0) goto L_00680A95;
        _fp0 = g_00946780;
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
        invoke(t116, ecx_unk);
    }
    return guest_undefined();
    L_00680A51:;
    L_00680A95:;
}
// 0x0069EA20 - clTankLocalStep5_Broke__member_0069EA20
// symbol-map: class clTankLocalStep5_Broke, likely, cdecl
// member of clTankLocalStep5_Broke inferred from its field signature (no role recovered)
// @lift 0069EA20
// @this ecx
// @branches 7
// @indirect 7
// @calls 006A0860, 005F4C20, 0046EDA0, 0046F630
uint32_t clTankLocalStep5_Broke__member_0069EA20(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t v_m8 = guest_undefined();
    uint32_t t52;
    (void)in_ebx;
    (void)in_esi;
    (void)a2;
    if (field<uint32_t>(in_edi, 0x273c) != 0) {
        --g_00EAF02C;
        free(self);
    }
    field<uint32_t>(in_edi, 0x273c) = 0;
    field<uint32_t>(in_edi, 0x2740) = 0;
    field<uint32_t>(in_edi, 0x2744) = 0;
    if (field<uint32_t>(in_edi, 0x2728) != 0) {
        --g_00EAF02C;
        free();
    }
    field<uint32_t>(in_edi, 0x2728) = 0;
    field<uint32_t>(in_edi, 0x272c) = 0;
    field<uint32_t>(in_edi, 0x2730) = 0;
    if (field<uint32_t>(in_edi, 0x2714) != 0) {
        --g_00EAF02C;
        free();
    }
    field<uint32_t>(in_edi, 0x2714) = 0;
    field<uint32_t>(in_edi, 0x2718) = 0;
    field<uint32_t>(in_edi, 0x271c) = 0;
    if (field<uint32_t>(in_edi, 0x2704) != 0) {
        --g_00EAF02C;
        free();
    }
    field<uint32_t>(in_edi, 0x2704) = 0;
    field<uint32_t>(in_edi, 0x2708) = 0;
    field<uint32_t>(in_edi, 0x270c) = 0;
    if (field<uint32_t>(in_edi, 0x588) != 0) {
        --g_00EAF02C;
        free();
    }
    field<uint32_t>(in_edi, 0x588) = 0;
    field<uint32_t>(in_edi, 0x58c) = 0;
    field<uint32_t>(in_edi, 0x590) = 0;
    if (field<uint32_t>(in_edi, 0x578) != 0) {
        --g_00EAF02C;
        free();
    }
    field<uint32_t>(in_edi, 0x578) = 0;
    field<uint32_t>(in_edi, 0x57c) = 0;
    field<uint32_t>(in_edi, 0x580) = 0;
    if (field<uint32_t>(in_edi, 0x568) != 0) {
        sub_006A0860(v_m8, field<uint32_t>(in_edi, 0x56c), v_m8);
        t52 = field<uint32_t>(in_edi, 0x568);
        --g_00EAF02C;
        free(t52);
    }
    field<uint32_t>(in_edi, 0x568) = 0;
    field<uint32_t>(in_edi, 0x56c) = 0;
    field<uint32_t>(in_edi, 0x570) = 0;
    sub_005F4C20();
    sub_005F4C20();
    sub_0046EDA0();
    return sub_0046F630();
}
// 0x0069F6E0 - clTankLocalStep5_Broke__member_0069F6E0
// symbol-map: class clTankLocalStep5_Broke, likely, thiscall, 4 args
// member of clTankLocalStep5_Broke inferred from its field signature (no role recovered)
// @lift 0069F6E0
// @branches 17
// @indirect 0
// @calls 008B2BC6, 00856EE0
uint32_t clTankLocalStep5_Broke__member_0069F6E0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t c = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t eax_unk = guest_undefined();
    uint32_t t30;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    if ((int32_t)c >> field<uint32_t>(g_00EAEE5C, 0x57c) - field<uint32_t>(g_00EAEE5C, 0x578) > 0) {
        goto L_0069F710;
        do {
            if (gmem<uint32_t>(edx_unk) == a0) goto L_0069F7F1;
        } while (ecx_unk + 1 < (int32_t)c >> field<uint32_t>(g_00EAEE5C, 0x57c) - field<uint32_t>(g_00EAEE5C, 0x578));
    }
    if (frame + 8 < gmem<uint32_t>(g_00EAEE5C + 0x578 + 4)) {
        if (field<uint32_t>(g_00EAEE5C, 0x578) > frame + 8) goto L_0069F799;
        if (gmem<uint32_t>(g_00EAEE5C + 0x578 + 4) == gmem<uint32_t>(g_00EAEE5C + 0x578 + 8)) {
            if ((int32_t)c >> gmem<uint32_t>(g_00EAEE5C + 0x578 + 4) - field<uint32_t>(g_00EAEE5C, 0x578) > 0x3FFFFFFE) {
                sub_008B2BC6(gmem<uint32_t>(g_00EAEE5C + 0x578 + 8), guest_undefined(), guest_undefined(), 0x99C72C);
            }
            if (eax_unk + 1 <= (int32_t)c >> ecx_unk - edx_unk) goto L_0069F780;
            if (0x3FFFFFFF - (c >> ((int32_t)c >> ecx_unk - edx_unk)) < (int32_t)c >> ecx_unk - edx_unk) {
            }
            if (ecx_unk >= eax_unk + 1) goto L_0069F77A;
            L_0069F77A:;
            sub_00856EE0(ecx_unk);
        }
        if (gmem<uint32_t>(g_00EAEE5C + 0x578 + 4) == 0) goto L_0069F7EC;
        t30 = gmem<uint32_t>(g_00EAEE5C + 0x578 + 4);
        gmem<uint32_t>(gmem<uint32_t>(g_00EAEE5C + 0x578 + 4)) = gmem<uint32_t>(field<uint32_t>(g_00EAEE5C, 0x578) + ((int32_t)c >> frame + 8 - field<uint32_t>(g_00EAEE5C, 0x578)) * 4);
        gmem<uint32_t>(g_00EAEE5C + 0x578 + 4) += 4;
        return t30;
    }
    if (gmem<uint32_t>(g_00EAEE5C + 0x578 + 4) == gmem<uint32_t>(g_00EAEE5C + 0x578 + 8)) {
        if ((int32_t)c >> gmem<uint32_t>(g_00EAEE5C + 0x578 + 4) - field<uint32_t>(g_00EAEE5C, 0x578) > 0x3FFFFFFE) {
            sub_008B2BC6(gmem<uint32_t>(g_00EAEE5C + 0x578 + 8), guest_undefined(), guest_undefined(), 0x99C72C);
        }
        if (eax_unk + 1 <= (int32_t)c >> ecx_unk - edx_unk) goto L_0069F7E3;
        if (0x3FFFFFFF - (c >> ((int32_t)c >> ecx_unk - edx_unk)) < (int32_t)c >> ecx_unk - edx_unk) {
        }
        if (ecx_unk >= eax_unk + 1) goto L_0069F7DD;
        L_0069F7DD:;
        sub_00856EE0(ecx_unk);
    }
    if (gmem<uint32_t>(g_00EAEE5C + 0x578 + 4) != 0) {
        gmem<uint32_t>(gmem<uint32_t>(g_00EAEE5C + 0x578 + 4)) = a0;
    }
    gmem<uint32_t>(g_00EAEE5C + 0x578 + 4) += 4;
    L_0069F7F1:;
    return guest_undefined();
    L_0069F710:;
    L_0069F780:;
    L_0069F799:;
    L_0069F7E3:;
    L_0069F7EC:;
}
    }
}
