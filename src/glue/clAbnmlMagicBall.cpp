// ---------------------------------------------------------------------------
// clAbnmlMagicBall.cpp - reconstructed glue sources, group "clAbnmlMagicBall" (16 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clAbnmlMagicBall.h"
#include "mkdx/glue/clAbnmlCndRubs.h"
#include "mkdx/glue/draw.h"
#include "mkdx/glue/gameeffect.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00644280 - clAbnmlMagicBall__vtable_init_00644280
// symbol-map: class clAbnmlMagicBall, confirmed, thiscall
// installs the clAbnmlMagicBall vtable 0x9be014 (constructor/destructor)
// @lift 00644280
// @this ecx
// @branches 0
// @indirect 0
uint32_t sub_00644280(uint32_t in_eax, uint32_t self, uint32_t d0)
{
    double _fp0;
    double _fp1;
    field<uint32_t>(in_eax, 0x4) = self;
    _fp0 = 0.0;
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
    field<uint32_t>(in_eax, 0x3c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x40) = f2u(_fp0);
    gmem<uint32_t>(in_eax) = 0x9BE014;
    field<uint32_t>(in_eax, 0x44) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x50) = 0;
    field<uint32_t>(in_eax, 0x54) = 0;
    _fp1 = 1.0;
    field<uint32_t>(in_eax, 0x48) = f2u(_fp1);
    field<uint32_t>(in_eax, 0x4c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x60) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x5c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x58) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x6c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x68) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x64) = f2u(_fp0);
    field<uint32_t>(in_eax, 0xa8) = f2u(_fp0);
    field<uint32_t>(in_eax, 0xa4) = f2u(_fp0);
    field<uint32_t>(in_eax, 0xa0) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x9c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x94) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x90) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x8c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x88) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x80) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x7c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x78) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x74) = f2u(_fp0);
    field<uint32_t>(in_eax, 0xac) = f2u(_fp1);
    field<uint32_t>(in_eax, 0x98) = f2u(_fp1);
    field<uint32_t>(in_eax, 0x84) = f2u(_fp1);
    field<uint32_t>(in_eax, 0x70) = f2u(_fp1);
    field<uint32_t>(in_eax, 0xb8) = f2u(_fp0);
    field<uint32_t>(in_eax, 0xb4) = f2u(_fp0);
    field<uint32_t>(in_eax, 0xb0) = f2u(_fp0);
    field<uint32_t>(in_eax, 0xc4) = f2u(_fp0);
    field<uint32_t>(in_eax, 0xc0) = f2u(_fp0);
    field<uint32_t>(in_eax, 0xbc) = f2u(_fp0);
    field<uint32_t>(in_eax, 0xd0) = f2u(_fp0);
    field<uint32_t>(in_eax, 0xcc) = f2u(_fp0);
    field<uint32_t>(in_eax, 0xc8) = f2u(_fp0);
    field<uint32_t>(in_eax, 0xdc) = f2u(_fp0);
    field<uint32_t>(in_eax, 0xd8) = f2u(_fp0);
    field<uint32_t>(in_eax, 0xd4) = f2u(_fp0);
    field<uint32_t>(in_eax, 0xe0) = f2u(_fp0);
    field<uint32_t>(in_eax, 0xe4) = f2u(_fp0);
    field<uint32_t>(in_eax, 0xe8) = f2u(_fp0);
    field<uint32_t>(in_eax, 0xf4) = f2u(_fp0);
    field<uint32_t>(in_eax, 0xf0) = f2u(_fp0);
    field<uint32_t>(in_eax, 0xec) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x100) = f2u(_fp0);
    field<uint32_t>(in_eax, 0xfc) = f2u(_fp0);
    field<uint32_t>(in_eax, 0xf8) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x104) = 0;
    field<uint32_t>(in_eax, 0x140) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x13c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x138) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x134) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x12c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x128) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x124) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x120) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x118) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x114) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x110) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x10c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x144) = f2u(_fp1);
    field<uint32_t>(in_eax, 0x130) = f2u(_fp1);
    field<uint32_t>(in_eax, 0x11c) = f2u(_fp1);
    field<uint32_t>(in_eax, 0x108) = f2u(_fp1);
    field<uint32_t>(in_eax, 0x150) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x14c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x148) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x154) = f2u(_fp0);
    return in_eax;
}
// 0x00644440 - clAbnmlMagicBall__dtor_009BE014
// symbol-map: class clAbnmlMagicBall, confirmed, thiscall, 4 args
// vtable slot 0 of clAbnmlMagicBall (RTTI vftable 0x9be014)
// @lift 00644440
// @this ecx
// @branches 1
// @indirect 1
// @calls 00644470
uint32_t clAbnmlMagicBall__dtor_009BE014(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_00644470(self, guest_undefined(), guest_undefined(), guest_undefined(), in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x00644470 - clAbnmlMagicBall__vtable_init_00644470
// symbol-map: class clAbnmlMagicBall, confirmed, thiscall
// installs the clAbnmlMagicBall vtable 0x9be014 (constructor/destructor)
// @lift 00644470
// @this ecx
// @branches 3
// @indirect 1
// @calls 005E3880, 005E3E60, 006416E0
uint32_t sub_00644470(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1)
{
    uint32_t t22;
    uint32_t eax_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)a0;
    (void)a1;
    t22 = field<uint32_t>(self, 0x104);
    gmem<uint32_t>(self) = 0x9BE014;
    if (t22 != 0) {
        sub_005E3880(self, gmem<uint32_t>(eax_unk), in_edi);
        if (field<uint32_t>(self, 0x104) != 0) {
            if (field<uint32_t>(self, 0x104) != 0) {
                sub_005E3E60();
                field<uint32_t>(self, 0x104) = 0;
            }
            --g_00EAF02C;
            free(edi_unk);
            field<uint32_t>(self, 0x104) = 0;
        }
    }
    return sub_006416E0(self);
}
// 0x006444D0 - clAbnmlMagicBall__vslot2_009BE014
// symbol-map: class clAbnmlMagicBall, confirmed, thiscall, 4 args
// vtable slot 2 of clAbnmlMagicBall (RTTI vftable 0x9be014)
// @lift 006444D0
// @this ecx
// @branches 9
// @indirect 1
// @calls 00641850, 00830CA0, 0065E8F0, 00690760, 006696F0, 00669500
uint32_t clAbnmlMagicBall__vslot2_009BE014(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t r29;
    uint32_t r30;
    uint32_t eax_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t fpu_top = guest_undefined();
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t r34;
    uint32_t ebx_unk = guest_undefined();
    double _fp0;
    double _fp1;
    sub_00641850(self, a0, in_edi, in_esi, in_ebx, a3);
    r29 = sub_00830CA0(4);
    if (r29 == 0) {
        r30 = sub_00830CA0(0x14);
        if (r30 != 0) {
            gmem<uint32_t>(eax_unk) = 0;
            field<uint32_t>(eax_unk, 0x4) = 0;
            field<uint32_t>(eax_unk, 0x8) = 0;
            field<uint8_t>(eax_unk, 0x10) = 0;
            gmem<uint32_t>(edi_unk) = eax_unk;
            goto L_00644518;
        }
        gmem<uint32_t>(edi_unk) = 0;
    }
    _ft0 = fpu_top;
    _fp0 = 1.0;
    field<uint32_t>(self, 0x104) = edi_unk;
    field<uint32_t>(a0, 0x810) |= 0x800;
    field<uint32_t>(a0, 0xc04) |= 1;
    field<uint32_t>(a0, 0x860) = f2u(_fp0);
    field<uint32_t>(a0, 0x864) = f2u(_fp0);
    _fp1 = 0.0;
    field<uint32_t>(a0, 0x878) = 9;
    field<uint32_t>(a0, 0x868) = f2u(_fp1);
    field<uint32_t>(a0, 0x86c) = f2u(_fp1);
    field<uint32_t>(a0, 0x870) = f2u(_fp1);
    if (field<uint8_t>(a0, 0x874) == 0) {
        if (field<uint32_t>(g_00EAD0B0, 0x4498) == 0) goto L_0064457F;
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(field<uint32_t>(g_00EAD0B0, 0x4498), 0x380) = f2u(_fp0);
    } else {
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    }
    if (field<uint32_t>(a0, 0xd0) == 0) {
        if (field<uint32_t>(a0, 0xc3c) != 5) goto L_006445CC;
        sub_0065E8F0(a0);
        if (gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc) + field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc), 0x8a4) * 4 + 0x894) + 0x108)) != 0) {
            invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc) + field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc), 0x8a4) * 4 + 0x894) + 0x108))) + 0x70), eax_unk);
            goto L_006445CE;
        }
    }
    if (g_00EAEE68 != 0) {
        r34 = sub_00690760();
        if ((uint8_t)r34 != 0) goto L_00644607;
        sub_006696F0(field<uint32_t>(a0, 0xf8) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(a0, 0xf8), 0x348) & 0xFF, field<uint32_t>(a0, 0xf8), a0 + 0x6D8, ebx_unk, 1);
    }
    return sub_00669500(field<uint32_t>(a0, 0xf8), field<uint32_t>(a0, 0xf8));
    L_00644518:;
    L_0064457F:;
    L_006445CC:;
    L_006445CE:;
    L_00644607:;
}
// 0x00644620 - clAbnmlMagicBall__effect_update
// symbol-map: class clAbnmlMagicBall, likely, thiscall, 4 args
// magic-ball effect update: loads the magicball bin and advances the effect anchors
// @lift 00644620
// @this ecx
// @branches 22
// @indirect 1
// @calls 00607A30, 00677380, 00677420, 00410140, 0040F960, 00658EB0, 00690940, 005E3D40, 008C68A1
uint32_t clAbnmlMagicBall__effect_update(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t160;
    uint32_t t161;
    uint32_t eax_unk = guest_undefined();
    uint32_t fpu_top = guest_undefined();
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t t162;
    uint32_t edi_unk = guest_undefined();
    uint32_t t163;
    uint32_t ebp_unk = guest_undefined();
    uint32_t t168;
    uint32_t t170;
    uint32_t t171;
    uint32_t t173;
    uint32_t t174;
    uint32_t t175;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t r176;
    uint32_t r177;
    uint32_t t178;
    uint32_t t179;
    uint32_t t180;
    uint32_t __df__ = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t _cb = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t t181;
    uint32_t t190;
    uint32_t r194;
    uint32_t edx_clobber = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t t210;
    uint32_t v_mC;
    uint32_t v_m184;
    uint32_t v_m194;
    uint32_t v_m180;
    uint32_t v_m174;
    uint32_t v_m170;
    uint32_t v_m16C;
    uint32_t v_m178;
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
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    v_mC = g_00A57ABC ^ frame;
    t160 = field<uint32_t>(self, 0xd0);
    v_m184 = g_00EAED9C + 0x1BA8;
    t161 = field<uint32_t>(t160, 0x4);
    v_m194 = self;
    if (t161 != 0) {
    }
    if (field<uint32_t>(eax_unk, 0x8a4) != 0) {
        _ft0 = fpu_top;
        _fp0 = gmem<uint32_t>(field<uint32_t>(eax_unk, 0x220) * 4 + 0xA90960);
    } else {
        _ft0 = fpu_top;
        _fp0 = 1.0;
    }
    _ft0 = _ft0 + 7 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    t162 = field<uint32_t>(ecx_unk, 0x4);
    v_m180 = _fp0;
    if (t162 != 0) {
    }
    v_m174 = g_00A90AE0;
    t163 = field<uint32_t>(edi_unk, 0x228);
    v_m170 = g_00A90AE4;
    v_m16C = 0;
    v_m178 = g_00A90ADC;
    sub_00607A30(t163, g_00A90ADC, gmem<uint32_t>(t163 * 4 + 0xA90A28));
    v_m178 = frame - 0x168;
    if (field<uint32_t>(edi_unk, 0x8e8) == 0) {
        if (ecx_unk == 0) goto L_0064471A;
        sub_00677380(edi_unk + 0x8E8, ecx_unk, 0);
    }
    gmem<uint8_t>(edi_unk + 0x8E8 + 8) = 1;
    L_0064471A:;
    if (field<uint32_t>(edi_unk, 0x220) == 0) {
        if (field<uint32_t>(edi_unk, 0x22c) == field<uint32_t>(edi_unk, 0x220)) goto L_00644744;
    }
    sub_00677420((field<uint32_t>(edi_unk, 0x22c) + field<uint32_t>(edi_unk, 0x220) * 4) * 4 + 0xA90B30, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), edi_unk + 0x8E8, 0);
    L_00644744:;
    if (field<uint32_t>(field<uint32_t>(self, 0xd0), 0x4) != 0) {
    }
    _fp0 = 0.0;
    t168 = field<uint32_t>(eax_unk, 0x8e8);
    field<uint32_t>(ebp_unk, 0xffffffe8) = f2u(_fp0);
    field<uint32_t>(ebp_unk, 0xffffffe4) = f2u(_fp0);
    field<uint32_t>(ebp_unk, 0xffffffe0) = f2u(_fp0);
    field<uint32_t>(ebp_unk, 0xfffffff4) = f2u(_fp0);
    field<uint32_t>(ebp_unk, 0xfffffff0) = f2u(_fp0);
    field<uint32_t>(ebp_unk, 0xffffffec) = f2u(_fp0);
    invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(t168)) + 0x74), 0, ebp_unk - 0x20, ebp_unk - 0x14);
    _ft0 = _ft0 + 1 & 7;
    _fp0 = field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffe80), 0x4);
    t170 = field<uint32_t>(ebp_unk, 0xfffffe80);
    field<uint32_t>(ebp_unk, 0xfffffe74) = f2u(_fp0);
    _fp1 = field<uint32_t>(t170, 0x4);
    field<uint32_t>(ebp_unk, 0xfffffe78) = f2u(_fp1);
    _fp2 = field<uint32_t>(t170, 0x4);
    t171 = field<uint32_t>(field<uint32_t>(self, 0xd0), 0x4);
    field<uint32_t>(ebp_unk, 0xfffffe7c) = f2u(_fp2);
    _fp3 = field<uint32_t>(ebp_unk, 0xfffffe74);
    field<uint32_t>(ebp_unk, 0xfffffe64) = f2u(_fp3);
    _fp4 = field<uint32_t>(ebp_unk, 0xfffffe78);
    field<uint32_t>(ebp_unk, 0xfffffe68) = f2u(_fp4);
    _fp5 = field<uint32_t>(ebp_unk, 0xfffffe7c);
    field<uint32_t>(ebp_unk, 0xfffffe6c) = f2u(_fp5);
    if (t171 != 0) {
    }
    _ft0 = _ft0 + 7 & 7;
    _fp5 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp0 = field<uint32_t>(ebp_unk, 0xfffffe68);
    t173 = field<uint32_t>(ebp_unk, 0xfffffe68);
    field<uint32_t>(eax_unk, 0x910) = field<uint32_t>(ebp_unk, 0xfffffe64);
    t174 = field<uint32_t>(ebp_unk, 0xfffffe6c);
    field<uint32_t>(eax_unk, 0x914) = t173;
    field<uint32_t>(eax_unk, 0x918) = t174;
    field<uint32_t>(a0, 0x48) = f2u(_fp0);
    _fp1 = field<uint32_t>(self, 0x5a8);
    _fp1 = _fp1 * field<uint32_t>(a0, 0x44);
    t175 = field<uint32_t>(ebp_unk, 0xfffffe80);
    field<uint32_t>(ebp_unk, 0xfffffe88) = f2u(_fp1);
    _fp2 = 0.0;
    gmem<uint32_t>(self + 0x498 + 0x30) = f2u(_fp2);
    _fp3 = field<uint32_t>(ebp_unk, 0xfffffe88);
    gmem<uint32_t>(self + 0x498 + 0x34) = f2u(_fp3);
    gmem<uint32_t>(self + 0x498 + 0x38) = f2u(_fp2);
    _fp4 = field<uint32_t>(ebp_unk, 0xfffffff0);
    _fp4 = _fp4 - field<uint32_t>(ebp_unk, 0xffffffe4);
    _fp4 = _fp4 * g_00A177D8;
    _fp5 = _fp5 * _fp4;
    _fp5 = _fp5 * g_00A18008;
    field<uint32_t>(ebp_unk, 0xfffffe88) = f2u(_fp5);
    _fp6 = field<uint32_t>(ebp_unk, 0xfffffe88);
    _fp6 = _fp6 * field<uint32_t>(ebp_unk, 0xfffffe84);
    field<uint32_t>(ebp_unk, 0xfffffe88) = f2u(_fp6);
    _fp7 = field<uint32_t>(ebp_unk, 0xfffffe88);
    field<uint32_t>(a0, 0x40) = f2u(_fp7);
    field<uint32_t>(a0, 0x44) = f2u(_fp7);
    _fp7 = _fp7 * g_00A17A50;
    field<uint32_t>(ebp_unk, 0xfffffe88) = f2u(_fp7);
    _fp8 = field<uint32_t>(ebp_unk, 0xfffffe88);
    field<uint32_t>(ebp_unk, 0xfffffe88) = f2u(_fp8);
    field<uint32_t>(ebp_unk, 0xfffffe84) = f2u(_fp8);
    field<uint32_t>(a0, 0xec) = f2u(_fp8);
    _fp9 = field<uint32_t>(ebp_unk, 0xfffffe88);
    gmem<uint32_t>(a0 + 0xEC + 4) = f2u(_fp9);
    _fp10 = field<uint32_t>(ebp_unk, 0xfffffe84);
    gmem<uint32_t>(a0 + 0xEC + 8) = f2u(_fp10);
    _fp11 = field<uint32_t>(a0, 0x44);
    field<uint32_t>(ebp_unk, 0xfffffe74) = f2u(_fp11);
    _fp12 = field<uint32_t>(a0, 0x44);
    field<uint32_t>(ebp_unk, 0xfffffe78) = f2u(_fp12);
    _fp13 = field<uint32_t>(a0, 0x44);
    field<uint32_t>(ebp_unk, 0xfffffe7c) = f2u(_fp13);
    _fp14 = field<uint32_t>(t175, 0x3c);
    gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp14);
    r176 = sub_00410140(a0 + 0xEC, ebp_unk - 0x18C, a0 + 0xEC);
    r177 = sub_0040F960(r176);
    _fp0 = 0.0;
    t178 = gmem<uint32_t>(r177);
    field<uint32_t>(ebp_unk, 0xffffffc8) = f2u(_fp0);
    field<uint32_t>(ebp_unk, 0xffffffc0) = f2u(_fp0);
    field<uint32_t>(a0, 0xf8) = t178;
    t179 = field<uint32_t>(r177, 0x4);
    field<uint32_t>(ebp_unk, 0xffffffbc) = f2u(_fp0);
    field<uint32_t>(ebp_unk, 0xffffffb8) = f2u(_fp0);
    field<uint32_t>(a0, 0xfc) = t179;
    t180 = field<uint32_t>(r177, 0x8);
    field<uint32_t>(ebp_unk, 0xffffffb4) = f2u(_fp0);
    field<uint32_t>(ebp_unk, 0xffffffac) = f2u(_fp0);
    field<uint32_t>(a0, 0x100) = t180;
    field<uint32_t>(ebp_unk, 0xffffffa8) = f2u(_fp0);
    field<uint32_t>(ebp_unk, 0xffffffa4) = f2u(_fp0);
    field<uint32_t>(ebp_unk, 0xffffffa0) = f2u(_fp0);
    _fp1 = 1.0;
    field<uint32_t>(ebp_unk, 0xffffffd8) = f2u(_fp1);
    field<uint32_t>(ebp_unk, 0xffffff9c) = f2u(_fp1);
    field<uint32_t>(ebp_unk, 0xffffffb0) = f2u(_fp1);
    field<uint32_t>(ebp_unk, 0xffffffc4) = f2u(_fp1);
    field<uint32_t>(ebp_unk, 0xffffffcc) = f2u(_fp0);
    _fp2 = field<uint32_t>(a0, 0x44);
    field<uint32_t>(ebp_unk, 0xffffffd0) = f2u(_fp2);
    t181 = field<uint32_t>(ebp_unk, 0xfffffe70);
    field<uint32_t>(ebp_unk, 0xffffffd4) = f2u(_fp0);
    if (!__df__) {
        if (_n) {
            if (self + 0x498 - (ebp_unk - 0x64) >= _cb && ebp_unk - 0x64 - (self + 0x498) >= _cb) {
                guest_memcpy(self + 0x498, ebp_unk - 0x64, _cb);
            }
            __l_loop185:;
            if (_n) {
                gmem<uint32_t>(self + 0x498 + _cb) = gmem<uint32_t>(ebp_unk - 0x64 + _cb);
                goto __l_loop185;
            }
        }
    }
    __l_loop186:;
    if (0) {
        gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
        goto __l_loop186;
    }
    field<uint32_t>(t181, 0x844) |= 4;
    field<uint32_t>(a0, 0x58) = field<uint32_t>(t181, 0x36c);
    field<uint32_t>(a0, 0x5c) = field<uint32_t>(t181, 0x370);
    field<uint32_t>(a0, 0x60) = field<uint32_t>(t181, 0x374);
    t190 = field<uint32_t>(field<uint32_t>(t181, 0xcc), 0x6c);
    field<uint32_t>(a0, 0x64) = field<uint32_t>(field<uint32_t>(field<uint32_t>(t181, 0xcc), 0x6c), 0x28);
    field<uint32_t>(a0, 0x68) = field<uint32_t>(t190, 0x2c);
    field<uint32_t>(a0, 0x6c) = field<uint32_t>(t190, 0x30);
    r194 = sub_00658EB0(t181);
    if (!__df__) {
        if (_n) {
            if (a0 + 0x70 - r194 >= _cb && r194 - (a0 + 0x70) >= _cb) {
                guest_memcpy(a0 + 0x70, r194, _cb);
            }
            __l_loop198:;
            if (_n) {
                gmem<uint32_t>(a0 + 0x70 + _cb) = gmem<uint32_t>(r194 + _cb);
                goto __l_loop198;
            }
        }
    }
    __l_loop199:;
    if (0) {
        gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
        goto __l_loop199;
    }
    field<uint32_t>(a0, 0xb0) = field<uint32_t>(a0, 0x80);
    field<uint32_t>(a0, 0xb4) = field<uint32_t>(a0, 0x84);
    field<uint32_t>(a0, 0xb8) = field<uint32_t>(a0, 0x88);
    field<uint32_t>(a0, 0xbc) = field<uint32_t>(a0, 0x90);
    field<uint32_t>(a0, 0xc0) = field<uint32_t>(a0, 0x94);
    field<uint32_t>(a0, 0xc4) = field<uint32_t>(a0, 0x98);
    _fp0 = field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffe80), 0xc);
    _fp0 = _fp0 * g_00A177D8;
    field<uint32_t>(a0, 0x68) = f2u(_fp0);
    _fp1 = field<uint32_t>(edx_clobber, 0xac4);
    field<uint32_t>(a0, 0x3c) = f2u(_fp1);
    field<uint32_t>(edx_clobber, 0x810) |= 0x4000000;
    if (field<uint8_t>(edx_clobber, 0x348) == 0) {
        if (field<uint32_t>(a0, 0x104) == 0) goto L_00644A7E;
        _fp0 = 0.0;
        gmem<uint32_t>(a0 + 0x108 + 0x38) = f2u(_fp0);
        gmem<uint32_t>(a0 + 0x108 + 0x34) = f2u(_fp0);
        gmem<uint32_t>(a0 + 0x108 + 0x30) = f2u(_fp0);
        gmem<uint32_t>(a0 + 0x108 + 0x2C) = f2u(_fp0);
        gmem<uint32_t>(a0 + 0x108 + 0x24) = f2u(_fp0);
        gmem<uint32_t>(a0 + 0x108 + 0x20) = f2u(_fp0);
        gmem<uint32_t>(a0 + 0x108 + 0x1C) = f2u(_fp0);
        gmem<uint32_t>(a0 + 0x108 + 0x18) = f2u(_fp0);
        gmem<uint32_t>(a0 + 0x108 + 0x10) = f2u(_fp0);
        gmem<uint32_t>(a0 + 0x108 + 12) = f2u(_fp0);
        gmem<uint32_t>(a0 + 0x108 + 8) = f2u(_fp0);
        gmem<uint32_t>(a0 + 0x108 + 4) = f2u(_fp0);
        _fp1 = 1.0;
        gmem<uint32_t>(a0 + 0x108 + 0x3C) = f2u(_fp1);
        gmem<uint32_t>(a0 + 0x108 + 0x28) = f2u(_fp1);
        gmem<uint32_t>(a0 + 0x108 + 0x14) = f2u(_fp1);
        field<uint32_t>(a0, 0x108) = f2u(_fp1);
        sub_00690940(a0 + 0x70, 0);
        sub_005E3D40(a0 + 0x70, field<uint32_t>(a0, 0x104), a0 + 0x70, a0 + 0x108);
    }
    field<uint32_t>(field<uint32_t>(field<uint32_t>(edx_unk, 0xd0), 0x4), 0x10) |= 2;
    if (field<uint32_t>(field<uint32_t>(edx_unk, 0xd0), 0x4) != 0) {
    }
    t210 = field<uint32_t>(ebp_unk, 0xfffffff8);
    field<uint8_t>(eax_unk, 0x21b) = 1;
    field<uint32_t>(a0, 0x50) = 1;
    return sub_008C68A1(t210 ^ ebp_unk);
    L_00644A7E:;
}
// 0x00644AC0 - clAbnmlMagicBall__vslot3_009BE014
// symbol-map: class clAbnmlMagicBall, confirmed, thiscall, 4 args
// vtable slot 3 of clAbnmlMagicBall (RTTI vftable 0x9be014)
// @lift 00644AC0
// @this ecx
// @branches 7
// @indirect 1
// @calls 00641D90, 00607A30, 0065E8F0, 00690760, 006696F0, 00669500, 008C68A1
uint32_t clAbnmlMagicBall__vslot3_009BE014(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t ebx_unk = guest_undefined();
    uint32_t t38;
    uint32_t eax_unk = guest_undefined();
    uint32_t t41;
    uint32_t r45;
    uint32_t v_m8;
    uint32_t v_m110;
    uint32_t v_m10C;
    uint32_t v_m108;
    uint32_t v_m114;
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp4;
    double _fp5;
    (void)a3;
    v_m8 = g_00A57ABC ^ frame;
    sub_00641D90(self, a0, in_edi, in_esi, in_ebx);
    if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) != 0) {
    }
    v_m110 = g_00A90AE0;
    t38 = field<uint32_t>(ebx_unk, 0x228);
    v_m10C = g_00A90AE4;
    v_m108 = 0;
    v_m114 = g_00A90ADC;
    sub_00607A30(t38, g_00A90ADC, gmem<uint32_t>(t38 * 4 + 0xA90A28));
    field<uint8_t>(ebx_unk, 0x8f0) = 0;
    field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0x10) &= 0xFFFFFFFD;
    if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) != 0) {
    }
    _fp0 = 0.0;
    field<uint8_t>(eax_unk, 0x21b) = 0;
    field<uint32_t>(a0, 0x4d0) = f2u(_fp0);
    field<uint32_t>(a0, 0x4cc) = f2u(_fp0);
    field<uint32_t>(a0, 0x4c8) = f2u(_fp0);
    field<uint32_t>(a0, 0x4c4) = f2u(_fp0);
    field<uint32_t>(a0, 0x4bc) = f2u(_fp0);
    field<uint32_t>(a0, 0x4b8) = f2u(_fp0);
    field<uint32_t>(a0, 0x4b4) = f2u(_fp0);
    field<uint32_t>(a0, 0x4b0) = f2u(_fp0);
    field<uint32_t>(a0, 0x4a8) = f2u(_fp0);
    field<uint32_t>(a0, 0x4a4) = f2u(_fp0);
    field<uint32_t>(a0, 0x4a0) = f2u(_fp0);
    field<uint32_t>(a0, 0x49c) = f2u(_fp0);
    _fp1 = 1.0;
    field<uint32_t>(a0, 0x4d4) = f2u(_fp1);
    field<uint32_t>(a0, 0x4c0) = f2u(_fp1);
    field<uint32_t>(a0, 0x4ac) = f2u(_fp1);
    field<uint32_t>(a0, 0x498) = f2u(_fp1);
    field<uint32_t>(a0, 0x810) &= 0xFBFFF7FF;
    field<uint32_t>(a0, 0xc04) &= 0xFFFFFFFE;
    _fp2 = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xcc), 0x6c), 0x64);
    _fp2 = _fp2 / g_00A17AD0;
    _fp3 = g_00A17AC8;
    _fp3 = _fp2 / _fp3;
    _fp4 = field<uint32_t>(self, 0x64);
    _fp4 = _fp4 * _fp3;
    t41 = field<uint32_t>(field<uint32_t>(a0, 0xcc), 0x6c);
    field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xcc), 0x6c), 0x1c) = f2u(_fp4);
    _fp5 = field<uint32_t>(self, 0x68);
    _fp2 = _fp2 * _fp5;
    field<uint32_t>(t41, 0x20) = f2u(_fp2);
    _fp3 = _fp3 * field<uint32_t>(self, 0x6c);
    field<uint32_t>(t41, 0x24) = f2u(_fp3);
    if (field<uint32_t>(a0, 0xd0) == 0) {
        if (field<uint32_t>(a0, 0xc3c) != 5) goto L_00644C64;
        sub_0065E8F0(a0);
        if (gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc) + field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc), 0x8a4) * 4 + 0x894) + 0x108)) != 0) {
            invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc) + field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc), 0x8a4) * 4 + 0x894) + 0x108))) + 0x70), eax_unk);
            goto L_00644C66;
        }
    }
    if (g_00EAEE68 != 0) {
        r45 = sub_00690760();
        if ((uint8_t)r45 != 0) goto L_00644C9F;
        sub_006696F0(field<uint32_t>(a0, 0xf8) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(a0, 0xf8), 0x348) & 0xFF, field<uint32_t>(a0, 0xf8), a0 + 0x6D8, ebx_unk, 1);
    }
    sub_00669500(field<uint32_t>(a0, 0xf8), field<uint32_t>(a0, 0xf8));
    return sub_008C68A1(g_00A57ABC);
    L_00644C64:;
    L_00644C66:;
    L_00644C9F:;
}
// 0x00644CC0 - clAbnmlMagicBall__vslot12_009BE014
// symbol-map: class clAbnmlMagicBall, confirmed, thiscall, 8 args
// vtable slot 12 of clAbnmlMagicBall (RTTI vftable 0x9be014)
// @lift 00644CC0
// @this ecx
// @branches 76
// @indirect 0
// @calls 00641FD0, 00644620, 00430150, 00433D40, 0040F960, 0040F9C0, 00410140, 006441D0, 00646A90, 00645FB0, 00646890, 0076A420, 008745D0, 0040FA40, 00410120, 008F1BFA, 00433D20, 006465E0, 0041F220, 004315A0, 00658EB0, 004122B0, 00617C60, 004188E0, 00690940, 008F1C0C, 00838050, 00837CA0, 008F1C06, 008F1C00, 00838240, 005E3AE0, 008C68A1
uint32_t clAbnmlMagicBall__vslot12_009BE014(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_after_call204 = guest_undefined();
    uint32_t fpu_top = guest_undefined();
    uint32_t t535;
    uint32_t esp_unk = guest_undefined();
    uint32_t t542;
    uint32_t t540;
    uint32_t t541;
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t r543;
    uint32_t esp_after_call207 = guest_undefined();
    uint32_t fpu_sw;
    uint32_t t544;
    uint32_t t545;
    uint32_t t546;
    uint32_t eax_unk = guest_undefined();
    uint32_t r547;
    uint32_t r548;
    uint32_t esp_after_call209 = guest_undefined();
    uint32_t r549;
    uint32_t esp_after_call210 = guest_undefined();
    uint32_t esp_after_call211 = guest_undefined();
    uint32_t r553;
    uint32_t esp_after_call212 = guest_undefined();
    uint32_t __pf__ = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t r555;
    uint32_t esp_after_call213 = guest_undefined();
    uint32_t r557;
    uint32_t esp_after_call216 = guest_undefined();
    uint32_t r560;
    uint32_t esp_after_call219 = guest_undefined();
    uint32_t r562;
    uint32_t t564;
    uint32_t t565;
    uint32_t ecx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t esp_after_call220 = guest_undefined();
    uint32_t t570;
    uint32_t t571;
    uint32_t r573;
    uint32_t esp_after_call221 = guest_undefined();
    uint32_t esp_after_call222 = guest_undefined();
    uint32_t t568;
    uint32_t r574;
    uint32_t edi_unk = guest_undefined();
    uint32_t esp_after_call223 = guest_undefined();
    uint32_t t577;
    uint32_t esp_after_call224 = guest_undefined();
    uint32_t r578;
    uint32_t t581;
    uint32_t t579;
    uint32_t esp_after_call225 = guest_undefined();
    uint32_t r583;
    uint32_t esp_after_call228 = guest_undefined();
    uint32_t t587;
    uint32_t t586;
    uint32_t t588;
    uint32_t r589;
    uint32_t esp_after_call229 = guest_undefined();
    uint32_t esp_after_call230 = guest_undefined();
    uint32_t r592;
    uint32_t r593;
    uint32_t r594;
    uint32_t esp_after_call233 = guest_undefined();
    uint32_t r595;
    uint32_t esp_after_call234 = guest_undefined();
    uint32_t esp_after_call235 = guest_undefined();
    uint32_t r600;
    uint32_t r605;
    uint32_t r609;
    uint32_t r610;
    uint32_t t613;
    uint32_t esp_after_call240 = guest_undefined();
    uint32_t r614;
    uint32_t r615;
    uint32_t r616;
    uint32_t __df__ = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t _cb = guest_undefined();
    uint32_t t621;
    uint32_t t620;
    uint32_t r624;
    uint32_t r625;
    uint32_t esp_after_call244 = guest_undefined();
    uint32_t t626;
    uint32_t t628;
    uint32_t esp_after_call245 = guest_undefined();
    uint32_t r630;
    uint32_t esp_after_call246 = guest_undefined();
    uint32_t t631;
    uint32_t t633;
    uint32_t esp_after_call247 = guest_undefined();
    uint32_t esp_after_call248 = guest_undefined();
    uint32_t r635;
    uint32_t esp_after_call250 = guest_undefined();
    uint32_t esp_after_call251 = guest_undefined();
    uint32_t esp_after_call252 = guest_undefined();
    uint32_t r644;
    uint32_t t651;
    uint32_t r652;
    uint32_t r653;
    uint32_t esp_after_call255 = guest_undefined();
    uint32_t r654;
    uint32_t r655;
    uint32_t esp_after_call258 = guest_undefined();
    uint32_t esp_after_call259 = guest_undefined();
    uint32_t r659;
    uint32_t t662;
    uint32_t t663;
    uint32_t t664;
    uint32_t t665;
    uint32_t esp_after_call262 = guest_undefined();
    uint32_t t668;
    uint32_t t669;
    uint32_t t671;
    uint32_t esp_after_call263 = guest_undefined();
    uint32_t t673;
    uint32_t t674;
    uint32_t esp_after_call264 = guest_undefined();
    uint32_t r676;
    uint32_t t677;
    uint32_t esp_after_call265 = guest_undefined();
    uint32_t esp_after_call266 = guest_undefined();
    uint32_t r679;
    uint32_t r685;
    uint32_t esp_after_call267 = guest_undefined();
    uint32_t t686;
    uint32_t t688;
    uint32_t t689;
    uint32_t t691;
    uint32_t t692;
    uint32_t t693;
    uint32_t esp_after_call268 = guest_undefined();
    uint32_t esp_after_call269 = guest_undefined();
    uint32_t r695;
    uint32_t t696;
    uint32_t t697;
    uint32_t t698;
    uint32_t r699;
    uint32_t esp_after_call270 = guest_undefined();
    uint32_t t703;
    double _fp0;
    double _fp2;
    double _fp1;
    double _fp3;
    double _fp5;
    double _fp4;
    double _fp6;
    double _fp7;
    double _fp8;
    double _fp9;
    double _fp10;
    double _fp11;
    double _fp12;
    double _fp14;
    double _fp13;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x204 + 0x200) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x204;
    _fp0 = a0;
    gmem<uint32_t>(esp_after_call204 + -20) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call204 + -20 + 0x30) = a1;
    sub_00641FD0(self, self, a1, in_edi, in_esi, in_ebx, a4);
    if (field<uint32_t>(a1, 0x814) == 0) {
        if (field<uint32_t>(self, 0x50) == 0) {
            sub_00644620(a1, self);
        }
        _ft0 = fpu_top;
        _fp0 = 0.0;
        _fp1 = 0.0;
        t535 = field<uint32_t>(field<uint32_t>(a1, 0xcc), 0x7c);
        field<uint32_t>(a1, 0x378) = field<uint32_t>(a1, 0x36c);
        field<uint32_t>(esp_unk, 0x10) = t535 + 4;
        field<uint32_t>(a1, 0x37c) = field<uint32_t>(a1, 0x370);
        field<uint32_t>(a1, 0x380) = field<uint32_t>(a1, 0x374);
        t540 = field<uint32_t>(a1, 0x370);
        t541 = field<uint32_t>(a1, 0x374);
        t542 = field<uint32_t>(a1, 0x36c);
        field<uint32_t>(esp_unk, 0x2c) = g_00EAED9C + 0x1BA8;
        field<uint8_t>(esp_unk, 0x26) = 0;
        field<uint8_t>(esp_unk, 0x27) = 0;
        field<uint32_t>(esp_unk, 0x30) = t542;
        field<uint32_t>(esp_unk, 0x34) = t540;
        field<uint32_t>(esp_unk, 0x38) = t541;
        if (field<uint8_t>(a1, 0xc78) != 0) {
            _ft0 = _ft0 + 6 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = _fp0;
            r543 = sub_00430150(field<uint32_t>(a1, 0xcc));
            _ft0 = _ft0 + 2 & 7;
            _fp0 = field<uint32_t>(r543, 0x4);
            gmem<uint32_t>(esp_after_call207 + 0x34) = f2u(_fp0);
            _fp1 = field<uint32_t>(self, 0x68);
            _fp2 = 0.0;
            fpu_sw = fcompare(_fp2, _fp1);
            _fp1 = _fp2;
            _fp3 = 0.0;
            if (!parity8((uint8_t)((r543 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) {
                _ft0 = _ft0 + 6 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                field<uint32_t>(self, 0x68) = f2u(_fp0);
            }
            _ft0 = _ft0 + 6 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
        }
        _ft0 = _ft0 + 6 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
        t544 = field<uint32_t>(self, 0x68);
        field<uint32_t>(esp_unk, 0x68) = f2u(_fp1);
        t545 = field<uint32_t>(self, 0x64);
        field<uint32_t>(esp_unk, 0x64) = f2u(_fp1);
        t546 = field<uint32_t>(self, 0x6c);
        field<uint32_t>(esp_unk, 0x60) = f2u(_fp1);
        field<uint32_t>(esp_unk, 0x40) = t544;
        field<uint32_t>(esp_unk, 0x50) = f2u(_fp1);
        field<uint32_t>(esp_unk, 0x3c) = t545;
        field<uint32_t>(esp_unk, 0x4c) = f2u(_fp1);
        field<uint32_t>(esp_unk, 0x44) = t546;
        field<uint32_t>(esp_unk, 0x48) = f2u(_fp1);
        field<uint32_t>(esp_unk, 0x98) = f2u(_fp1);
        field<uint32_t>(esp_unk, 0x94) = f2u(_fp1);
        field<uint32_t>(esp_unk, 0x90) = f2u(_fp1);
        field<uint32_t>(esp_unk, 0x5c) = f2u(_fp1);
        field<uint32_t>(esp_unk, 0x58) = f2u(_fp1);
        field<uint32_t>(esp_unk, 0x54) = f2u(_fp1);
        _fp2 = field<uint32_t>(self, 0x40);
        field<uint32_t>(self, 0x44) = f2u(_fp2);
        _fp3 = field<uint32_t>(a1, 0x5a8);
        _fp3 = _fp3 * field<uint32_t>(self, 0x40);
        field<uint32_t>(esp_unk, 0x18) = f2u(_fp3);
        _fp4 = field<uint32_t>(self, 0xe4);
        _fp5 = _fp1;
        fpu_sw = fcompare(_fp5, _fp4);
        if (parity8((uint8_t)((t544 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x44)) {
            _ft0 = _ft0 + 6 & 7;
            _fp0 = field<uint32_t>(self, 0xe8);
            _fp1 = 1.0;
            _fp0 = _fp0 + _fp1;
            field<uint32_t>(esp_unk, 0x14) = f2u(_fp0);
            _fp2 = field<uint32_t>(esp_unk, 0x14);
            field<uint32_t>(self, 0xe8) = f2u(_fp2);
            _fp3 = gmem<uint32_t>(g_00EAED9C + 0x1BA8 + 8);
            field<uint32_t>(esp_unk, 0xc) = f2u(_fp3);
            _fp4 = g_00A17748;
            fpu_sw = fcompare(_fp4, _fp2);
            if (parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41)) {
                _ft0 = _ft0 + 5 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 3 & 7) * 4);
                fpu_sw = fcompare(_fp1, field<uint32_t>(self, 0x68));
                if (parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) goto L_00644EB3;
                _ft0 = _ft0 + 1 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 + 2 & 7) * 4);
                _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                _fp3 = gmem<uint32_t>(cpu_st + (_ft0 + 3 & 7) * 4);
                _fp0 = _fp1 - _fp0;
                _fp0 = _fp0 / g_00A17A68;
                fpu_sw = fcompare(_fp0, _fp3);
                if (parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) {
                    _ft0 = _ft0 + 1 & 7;
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    _fp1 = _fp0;
                    _fp2 = g_00A177D8;
                    fpu_sw = fcompare(_fp2, _fp1);
                    if (parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) goto L_00644EA3;
                    _ft0 = _ft0 + 1 & 7;
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                    _fp1 = _fp0;
                    _fp1 = _fp1 + _fp2;
                    _fp1 = _fp1 * field<uint32_t>(esp_unk, 0xc);
                    field<uint32_t>(esp_unk, 0xc) = f2u(_fp1);
                    goto L_00644EBB;
                }
                _ft0 = _ft0 + 1 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 2 & 7) * 4);
                _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                _fp1 = _fp1 + _fp2;
                _fp1 = _fp1 * field<uint32_t>(esp_unk, 0xc);
                field<uint32_t>(esp_unk, 0xc) = f2u(_fp1);
            } else {
                _ft0 = _ft0 + 5 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp1 = _fp0;
                L_00644EB3:;
                _ft0 = _ft0 + 1 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                _fp3 = gmem<uint32_t>(cpu_st + (_ft0 + 2 & 7) * 4);
                _fp2 = _fp1;
            }
            _fp0 = 1.0;
            gmem<uint32_t>(esp_unk - 8 + 4) = f2u(_fp0);
            _fp1 = g_00992374;
            gmem<uint32_t>(esp_unk - 8) = f2u(_fp1);
            r547 = sub_00433D40(esp_unk - 8 + 0x44);
            r548 = sub_0040F960(r547);
            r549 = sub_0040F9C0(r548, esp_after_call209 + 0x30);
            field<uint32_t>(self, 0x58) = gmem<uint32_t>(r549);
            gmem<uint32_t>(self + 0x58 + 4) = field<uint32_t>(r549, 0x4);
            gmem<uint32_t>(self + 0x58 + 8) = field<uint32_t>(r549, 0x8);
            r553 = sub_00410140(esp_after_call210 + -4 + 0x34, self + 0x58);
            _fp0 = field<uint32_t>(self, 0x68);
            _fp1 = gmem<uint32_t>(esp_after_call211 + 12);
            _fp1 = _fp1 / g_00A17738;
            _fp0 = _fp0 - _fp1;
            field<uint32_t>(self, 0x68) = f2u(_fp0);
            _fp2 = 0.0;
            fpu_sw = fcompare(_fp2, field<uint32_t>(self, 0x4c));
            if (((uint8_t)((r553 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) {
                sub_006441D0(field<uint32_t>(esp_unk, 0x28));
                if (gmem<uint8_t>(esp_after_call212 + 0x128) == 0) goto L_0064500D;
                _fp0 = field<uint32_t>(esp_unk, 0x144);
                _fp0 = _fp0 * field<uint32_t>(self, 0x64);
                _fp1 = field<uint32_t>(esp_unk, 0x148);
                _fp1 = _fp1 * gmem<uint32_t>(self + 0x64 + 4);
                _fp0 = _fp0 + _fp1;
                _fp2 = field<uint32_t>(esp_unk, 0x14c);
                _fp2 = _fp2 * gmem<uint32_t>(self + 0x64 + 8);
                _fp0 = _fp0 + _fp2;
                field<uint32_t>(esp_unk, 0x14) = f2u(_fp0);
                _fp3 = 0.0;
                _fp4 = field<uint32_t>(esp_unk, 0x14);
                fpu_sw = fcompare(_fp4, _fp3);
                _fp3 = _fp4;
                if (__pf__) goto L_0064500B;
                _ft0 = _ft0 + 7 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp0 = _fp0 * g_00A18690;
                gmem<uint32_t>(esp_after_call0 + -4 + 0x18) = f2u(_fp0);
                _fp1 = gmem<uint32_t>(esp_after_call0 + -4 + 0x18);
                gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp1);
                r555 = sub_0040F960(esp_after_call0 + -4 + 0x148, ecx_clobber);
                _fp0 = field<uint32_t>(self, 0x64);
                _fp0 = _fp0 - gmem<uint32_t>(r555);
                field<uint32_t>(self, 0x64) = f2u(_fp0);
                _fp1 = gmem<uint32_t>(self + 0x64 + 4);
                _fp1 = _fp1 - field<uint32_t>(r555, 0x4);
                gmem<uint32_t>(self + 0x64 + 4) = f2u(_fp1);
                _fp2 = gmem<uint32_t>(self + 0x64 + 8);
                _fp2 = _fp2 - field<uint32_t>(r555, 0x8);
                gmem<uint32_t>(self + 0x64 + 8) = f2u(_fp2);
                _fp3 = field<uint32_t>(self, 0x4c);
                _fp3 = _fp3 + g_00A17858;
                field<uint32_t>(self, 0x4c) = f2u(_fp3);
                sub_00646A90(esp_after_call213 + 0x144);
            } else {
                _fp0 = field<uint32_t>(self, 0x4c);
                _fp0 = _fp0 - g_00A176D0;
                field<uint32_t>(self, 0x4c) = f2u(_fp0);
                goto L_0064500D;
                L_0064500B:;
                _ft0 = _ft0 + 7 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            }
            _fp0 = field<uint32_t>(esp_unk, 0x18);
            gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
            r557 = sub_00645FB0(esp_after_call0 + -16 + 0x64, self + 0x64, esp_after_call0 + -8 + 0x98, esp_after_call0 + -4 + 0x70, ecx_clobber);
            if ((uint8_t)r557 != 0) {
                _fp0 = field<uint32_t>(field<uint32_t>(esp_unk, 0x2c), 0x10);
                gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
                sub_00646890(esp_after_call0 + -4 + 0x94, ecx_clobber);
                field<uint32_t>(self, 0x54) |= 2;
                r560 = sub_00646A90(esp_after_call216 + 0x90);
                _fp0 = field<uint32_t>(self, 0x154);
                fpu_sw = fcompare(_fp0, g_00A176A0);
                if (parity8((uint8_t)((r560 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41)) goto L_00645099;
                sub_0076A420(field<uint32_t>(esp_unk, 0x28) + 0xB08, 0x11C, 0xFFFFFFFF);
                _fp0 = g_0098CF10;
                field<uint32_t>(self, 0x154) = f2u(_fp0);
            }
            _fp0 = g_0098CF10;
            gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
            r562 = sub_008745D0(0, self + 0x58, ecx_clobber);
            _fp0 = gmem<uint32_t>(esp_after_call219 + 0x134);
            _fp1 = _fp0;
            _fp2 = g_00A17F38;
            fpu_sw = fcompare(_fp2, _fp1);
            if (!parity8((uint8_t)((r562 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x44)) goto L_006456FC;
            _ft0 = _ft0 + 7 & 7;
            _fp0 = field<uint32_t>(esp_unk, 0x140);
            _fp1 = _fp0;
            _fp1 = _fp1 * field<uint32_t>(self, 0x64);
            _fp2 = field<uint32_t>(esp_unk, 0x144);
            t564 = field<uint32_t>(esp_unk, 0x144);
            t565 = field<uint32_t>(esp_unk, 0x148);
            field<uint32_t>(esp_unk, 0x60) = field<uint32_t>(esp_unk, 0x140);
            _fp2 = _fp2 * field<uint32_t>(self, 0x68);
            field<uint32_t>(esp_unk, 0x64) = t564;
            field<uint32_t>(esp_unk, 0x68) = t565;
            _fp1 = _fp1 + _fp2;
            _fp3 = field<uint32_t>(esp_unk, 0x148);
            _fp3 = _fp3 * field<uint32_t>(self, 0x6c);
            _fp1 = _fp1 + _fp3;
            field<uint32_t>(esp_unk, 0x18) = f2u(_fp1);
            _fp4 = field<uint32_t>(esp_unk, 0x18);
            fpu_sw = fcompare(_fp4, g_00946774);
            if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) == 0) goto L_006456FA;
            _ft0 = _ft0 + 7 & 7;
            _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            _fp3 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp0 = field<uint32_t>(field<uint32_t>(esp_unk, 0x28), 0x5a8);
            _fp0 = _fp0 + _fp0;
            field<uint32_t>(esp_unk, 0x18) = f2u(_fp0);
            _fp1 = field<uint32_t>(esp_unk, 0x18);
            _fp2 = _fp2 + _fp1;
            field<uint64_t>(esp_unk, 0x18) = _fp2;
            _fp4 = field<uint32_t>(self, 0x5c);
            fpu_sw = fcompare(_fp4, _fp2);
            if (__pf__) goto L_006456FC;
            _ft0 = _ft0 + 1 & 7;
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp0 = g_00A179A8;
            _fp1 = _fp1 * _fp0;
            t568 = field<uint32_t>(field<uint32_t>(field<uint32_t>(esp_unk, 0x28), 0xcc), 0x7c);
            field<uint32_t>(esp_unk, 0x30) = ecx_unk;
            field<uint32_t>(esp_unk, 0x30) = f2u(_fp1);
            field<uint32_t>(esp_unk, 0x38) = esi_unk;
            _fp0 = _fp0 * field<uint32_t>(esp_unk, 0x38);
            field<uint32_t>(esp_unk, 0x34) = edx_unk;
            field<uint32_t>(esp_unk, 0x38) = f2u(_fp0);
            sub_0040FA40();
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = gmem<uint64_t>(esp_after_call220 + 0x18);
            t570 = gmem<uint32_t>(esp_after_call220 + 0x28);
            field<uint32_t>(self, 0x5c) = f2u(_fp1);
            _fp2 = field<uint32_t>(field<uint32_t>(t570, 0xcc), 0x730);
            _fp2 = _fp2 * g_00A176C0;
            t571 = gmem<uint32_t>(esp_after_call220 + 0x2C);
            gmem<uint32_t>(esp_after_call220 + -4 + 0x1C) = f2u(_fp2);
            _fp3 = gmem<uint32_t>(esp_after_call220 + -4 + 0x1C);
            _fp3 = _fp3 * field<uint32_t>(t571, 0x28);
            _fp3 = _fp3 / g_00A17A58;
            gmem<uint32_t>(esp_after_call220 + -4 + 0x18) = f2u(_fp3);
            _fp4 = gmem<uint32_t>(esp_after_call220 + -4 + 0x34);
            _fp4 = _fp4 * field<uint32_t>(self, 0x64);
            _fp5 = gmem<uint32_t>(esp_after_call220 + -4 + 0x38);
            _fp5 = _fp5 * gmem<uint32_t>(self + 0x64 + 4);
            _fp4 = _fp4 + _fp5;
            _fp6 = gmem<uint32_t>(esp_after_call220 + -4 + 0x3C);
            _fp6 = _fp6 * gmem<uint32_t>(self + 0x64 + 8);
            _fp4 = _fp4 + _fp6;
            gmem<uint32_t>(esp_after_call220 + -4 + 0x1C) = f2u(_fp4);
            _fp7 = gmem<uint32_t>(esp_after_call220 + -4 + 0x1C);
            gmem<uint32_t>(esp_after_call220 + -4) = f2u(_fp7);
            r573 = sub_0040F960(esp_after_call220 + -4 + 0x34, gmem<uint32_t>(esp_after_call220 + 0x2C));
            _fp0 = field<uint32_t>(self, 0x64);
            _fp0 = _fp0 - gmem<uint32_t>(r573);
            field<uint32_t>(self, 0x64) = f2u(_fp0);
            _fp1 = gmem<uint32_t>(self + 0x64 + 4);
            _fp1 = _fp1 - field<uint32_t>(r573, 0x4);
            gmem<uint32_t>(self + 0x64 + 4) = f2u(_fp1);
            _fp2 = gmem<uint32_t>(self + 0x64 + 8);
            _fp2 = _fp2 - field<uint32_t>(r573, 0x8);
            gmem<uint32_t>(esp_after_call221 + -4 + 0x1C) = f2u(_fp2);
            _fp3 = gmem<uint32_t>(esp_after_call221 + -4 + 0x1C);
            gmem<uint32_t>(self + 0x64 + 8) = f2u(_fp3);
            _fp4 = gmem<uint32_t>(self + 0x64 + 4);
            _fp5 = field<uint32_t>(self, 0x64);
            _fp5 = _fp5 * _fp5;
            _fp6 = _fp4;
            _fp4 = _fp4 * _fp6;
            _fp4 = _fp4 + _fp5;
            _fp7 = _fp3;
            _fp3 = _fp3 * _fp7;
            _fp3 = _fp3 + _fp4;
            gmem<uint32_t>(esp_after_call221 + -4 + 0x1C) = f2u(_fp3);
            _fp8 = gmem<uint32_t>(esp_after_call221 + -4 + 0x1C);
            gmem<uint32_t>(esp_after_call221 + -4) = f2u(_fp8);
            r574 = sub_00410120(ecx_clobber);
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            gmem<uint32_t>(esp_after_call222 + 0x10) = f2u(_fp0);
            _fp1 = field<uint32_t>(t568, 0x30);
            _fp1 = _fp1 * gmem<uint32_t>(esp_after_call222 + 4 + 0x14);
            gmem<uint32_t>(esp_after_call222 + 4 + 0x18) = f2u(_fp1);
            _fp2 = gmem<uint32_t>(esp_after_call222 + 4 + 12);
            _fp3 = gmem<uint32_t>(esp_after_call222 + 4 + 0x18);
            fpu_sw = fcompare(_fp3, _fp2);
            if (((uint8_t)((r574 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                _ft0 = _ft0 + 7 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                _fp0 = _fp0 - _fp1;
                _fp0 = _fp0 * field<uint32_t>(field<uint32_t>(esp_unk, 0x2c), 0x2c);
                _fp1 = _fp1 + _fp0;
            } else {
                _ft0 = _ft0 + 7 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                _fp1 = _fp1 * field<uint32_t>(field<uint32_t>(esp_unk, 0x2c), 0x30);
            }
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            field<uint32_t>(esp_unk, 0xc) = f2u(_fp0);
            _fp1 = field<uint32_t>(edi_unk, 0x38);
            fpu_sw = fcompare(_fp1, g_00A177F0);
            if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
                _fp0 = field<uint32_t>(field<uint32_t>(esp_unk, 0x2c), 0x34);
                _fp0 = _fp0 * field<uint32_t>(edi_unk, 0x38);
                _fp1 = 1.0;
                _fp0 = _fp1 - _fp0;
                _fp0 = _fp0 * field<uint32_t>(esp_unk, 0xc);
                field<uint32_t>(esp_unk, 0xc) = f2u(_fp0);
            }
            sub_0040FA40();
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = gmem<uint32_t>(esp_after_call223 + 12);
            _fp2 = _fp1;
            _fp2 = _fp2 * field<uint32_t>(self, 0x64);
            t577 = gmem<uint32_t>(esp_after_call223 + 0x2C);
            gmem<uint32_t>(esp_after_call223 + -4 + 0x18) = f2u(_fp2);
            _fp3 = gmem<uint32_t>(esp_after_call223 + -4 + 0x18);
            field<uint32_t>(self, 0x64) = f2u(_fp3);
            _fp4 = _fp1;
            _fp4 = _fp4 * gmem<uint32_t>(self + 0x64 + 4);
            gmem<uint32_t>(esp_after_call223 + -4 + 0x1C) = f2u(_fp4);
            _fp5 = gmem<uint32_t>(esp_after_call223 + -4 + 0x1C);
            gmem<uint32_t>(self + 0x64 + 4) = f2u(_fp5);
            _fp1 = _fp1 * gmem<uint32_t>(self + 0x64 + 8);
            gmem<uint32_t>(self + 0x64 + 8) = f2u(_fp1);
            _fp6 = field<uint32_t>(t577, 0xc);
            gmem<uint32_t>(esp_after_call223 + -4) = f2u(_fp6);
            r578 = sub_0040F960(esp_after_call223 + -4 + 0x34, ecx_clobber);
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(esp_after_call224 + 0x14);
            _fp0 = _fp0 + gmem<uint32_t>(r578);
            field<uint32_t>(self, 0x64) = f2u(_fp0);
            _fp1 = field<uint32_t>(r578, 0x4);
            _fp1 = _fp1 + gmem<uint32_t>(esp_after_call224 + 0x18);
            gmem<uint32_t>(self + 0x64 + 4) = f2u(_fp1);
            _fp2 = field<uint32_t>(r578, 0x8);
            _fp2 = _fp2 + gmem<uint32_t>(self + 0x64 + 8);
            gmem<uint32_t>(self + 0x64 + 8) = f2u(_fp2);
            _fp3 = gmem<uint32_t>(esp_after_call224 + 12);
            _fp3 = _fp3 * g_00A17990;
            _fp3 = _fp3 + field<uint32_t>(t577, 0xc);
            gmem<uint32_t>(esp_after_call224 + 0x18) = f2u(_fp3);
            _fp4 = gmem<uint32_t>(self + 0x64 + 4);
            _fp5 = gmem<uint32_t>(esp_after_call224 + 0x18);
            fpu_sw = fcompare(_fp5, _fp4);
            _fp4 = _fp5;
            if (__pf__) {
                _ft0 = _ft0 + 7 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                gmem<uint32_t>(self + 0x64 + 4) = f2u(_fp0);
            } else {
                _ft0 = _ft0 + 7 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            }
            _fp0 = field<uint32_t>(edi_unk, 0x14);
            t579 = field<uint32_t>(esp_unk, 0x12c);
            t581 = field<uint32_t>(esp_unk, 0x128);
            gmem<uint32_t>(esp_after_call0 + -4 + 0x54) = field<uint32_t>(esp_unk, 0x130);
            gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
            gmem<uint32_t>(esp_after_call0 + -4 + 0x4C) = t581;
            gmem<uint32_t>(esp_after_call0 + -4 + 0x50) = t579;
            gmem<uint8_t>(esp_after_call0 + -4 + 0x2A) = 1;
            sub_00646890(esp_after_call0 + -4 + 0x64, field<uint32_t>(esp_unk, 0x130));
            field<uint32_t>(self, 0x54) |= 5;
            r583 = sub_00646A90(esp_after_call225 + 0x60);
            _fp0 = field<uint32_t>(self, 0x154);
            fpu_sw = fcompare(_fp0, g_00A176A0);
            if (parity8((uint8_t)((r583 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41)) goto L_006456FE;
            sub_0076A420(field<uint32_t>(esp_unk, 0x28) + 0xB08, 0x11C, 0xFFFFFFFF);
            _fp0 = g_0098CF10;
            field<uint32_t>(self, 0x154) = f2u(_fp0);
        } else {
            _ft0 = _ft0 + 6 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            _fp1 = field<uint32_t>(self, 0xe0);
            _fp1 = _fp1 / field<uint32_t>(self, 0xe4);
            fpu_sw = fcompare(_fp1, _fp2);
            _fp3 = 1.0;
            if (__pf__) {
                _ft0 = _ft0 + 7 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp1 = _fp0;
            } else {
                _ft0 = _ft0 + 7 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                _fp1 = _fp0;
                fpu_sw = fcompare(_fp2, _fp1);
                if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
                    _ft0 = _ft0 + 1 & 7;
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    goto L_006453FA;
                }
                _ft0 = _ft0 + 1 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp1 = _fp0;
            }
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp0 = _fp0 * g_00A17730;
            field<uint32_t>(esp_unk, 0x14) = f2u(_fp0);
            _fp1 = field<uint32_t>(esp_unk, 0x14);
            sub_008F1BFA();
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            gmem<uint32_t>(esp_after_call228 + 0x14) = f2u(_fp0);
            _fp1 = gmem<uint32_t>(esp_after_call228 + 0x14);
            t586 = field<uint32_t>(self, 0x64);
            t587 = gmem<uint32_t>(self + 0x64 + 4);
            gmem<uint32_t>(esp_after_call228 + 0x14) = f2u(_fp1);
            _fp2 = field<uint32_t>(self, 0xcc);
            t588 = gmem<uint32_t>(self + 0x64 + 8);
            gmem<uint32_t>(esp_after_call228 + 0x40) = t587;
            _fp2 = _fp2 * gmem<uint32_t>(esp_after_call228 + 0x40);
            gmem<uint32_t>(esp_after_call228 + 0x3C) = t586;
            _fp3 = gmem<uint32_t>(esp_after_call228 + 0x3C);
            _fp3 = _fp3 * field<uint32_t>(self, 0xc8);
            gmem<uint32_t>(esp_after_call228 + 0x44) = t588;
            _fp2 = _fp2 + _fp3;
            _fp4 = gmem<uint32_t>(self + 0xC8 + 8);
            _fp4 = _fp4 * gmem<uint32_t>(esp_after_call228 + -4 + 0x48);
            _fp2 = _fp2 + _fp4;
            gmem<uint32_t>(esp_after_call228 + -4 + 0x10) = f2u(_fp2);
            _fp5 = gmem<uint32_t>(esp_after_call228 + -4 + 0x10);
            gmem<uint32_t>(esp_after_call228 + -4) = f2u(_fp5);
            r589 = sub_00433D20(self + 0xC8, self + 0xC8);
            sub_00410140(r589, esp_after_call229 + 4 + 0x3C);
            _fp0 = gmem<uint32_t>(gmem<uint32_t>(esp_after_call230 + 0x2C) + 0x38);
            _fp0 = _fp0 * gmem<uint32_t>(esp_after_call230 - 12 + 0x20);
            _fp1 = 1.0;
            _fp0 = _fp1 - _fp0;
            gmem<uint32_t>(esp_after_call230 - 12 + 0x18) = f2u(_fp0);
            _fp2 = gmem<uint32_t>(esp_after_call230 - 12 + 0x18);
            gmem<uint32_t>(esp_after_call230 - 12 + 8) = f2u(_fp2);
            _fp3 = 1.0;
            gmem<uint32_t>(esp_after_call230 - 12 + 4) = f2u(_fp3);
            _fp4 = g_00992374;
            gmem<uint32_t>(esp_after_call230 - 12) = f2u(_fp4);
            r592 = sub_00433D40(esp_after_call230 - 12 + 0x78);
            r593 = sub_0040F960(r592);
            r594 = sub_0040F960(r593);
            r595 = sub_0040F9C0(r594, esp_after_call233 + 0x30);
            field<uint32_t>(self, 0x58) = gmem<uint32_t>(r595);
            gmem<uint32_t>(self + 0x58 + 4) = field<uint32_t>(r595, 0x4);
            gmem<uint32_t>(self + 0x58 + 8) = field<uint32_t>(r595, 0x8);
            sub_00410140(esp_after_call234 + -4 + 0x34, self + 0x58);
            _fp0 = gmem<uint32_t>(esp_after_call235 + 0x18);
            gmem<uint32_t>(esp_after_call235 + -4) = f2u(_fp0);
            r600 = sub_00645FB0(esp_after_call235 + -16 + 0x64, self + 0x64, esp_after_call235 + -8 + 0x98, esp_after_call235 + -4 + 0x40, ecx_clobber);
            if ((uint8_t)r600 != 0) {
                field<uint32_t>(self, 0xd4) = field<uint32_t>(self, 0x58);
                field<uint32_t>(self, 0xd8) = gmem<uint32_t>(self + 0x58 + 4);
                field<uint32_t>(self, 0xdc) = gmem<uint32_t>(self + 0x58 + 8);
                if (((uint8_t)field<uint32_t>(self, 0x54) & 4) == 0) goto L_00645552;
                field<uint32_t>(self, 0x54) = field<uint32_t>(self, 0x54) & 0xFFFFFFFB | 2;
            }
            r605 = sub_006465E0(esp_after_call0 + -16 + 0x7C, self + 0x58, esp_after_call0 + -16 + 0x7C, field<uint32_t>(esp_unk, 0x28), field<uint32_t>(esp_unk, 0x2c), 0, esp_unk + 0x48);
            if ((uint8_t)r605 != 0) {
                field<uint32_t>(self, 0xd4) = field<uint32_t>(self, 0x58);
                field<uint32_t>(self, 0xd8) = gmem<uint32_t>(self + 0x58 + 4);
                field<uint32_t>(self, 0xdc) = gmem<uint32_t>(self + 0x58 + 8);
            }
            _fp0 = field<uint32_t>(self, 0xe0);
            _fp0 = _fp0 + g_00A176D0;
            field<uint32_t>(self, 0xe0) = f2u(_fp0);
            _fp1 = field<uint32_t>(esi_unk, 0x18);
            _fp1 = _fp1 * gmem<uint32_t>(esp_after_call0 + -4 + 0x18);
            gmem<uint32_t>(esp_after_call0 + -4 + 0x10) = f2u(_fp1);
            _fp2 = gmem<uint32_t>(esp_after_call0 + -4 + 0x10);
            gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp2);
            r609 = sub_00433D20(self + 0xC8, ecx_unk);
            r610 = sub_0040F9C0(r609, self + 0xD4);
            field<uint32_t>(self, 0x58) = gmem<uint32_t>(r610);
            gmem<uint32_t>(self + 0x58 + 4) = field<uint32_t>(r610, 0x4);
            t613 = field<uint32_t>(r610, 0x8);
            gmem<uint32_t>(self + 0x58 + 8) = field<uint32_t>(r610, 0x8);
            _fp0 = field<uint32_t>(self, 0xe0);
            _fp1 = field<uint32_t>(self, 0xe4);
            fpu_sw = fcompare(_fp1, _fp0);
            if (!parity8((uint8_t)((t613 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41)) {
                _fp0 = 0.0;
                field<uint32_t>(self, 0xe4) = f2u(_fp0);
            }
            _fp0 = field<uint32_t>(self, 0xe0);
            _fp1 = field<uint32_t>(self, 0xe4);
            _fp1 = _fp1 * g_00A17AE8;
            fpu_sw = fcompare(_fp1, _fp0);
            if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
                field<uint8_t>(esp_unk, 0x27) = 1;
            }
            _fp0 = field<uint32_t>(self, 0xcc);
            gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
            r614 = sub_0041F220(ecx_unk);
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            fpu_sw = fcompare(_fp0, g_00A17740);
            _fp1 = field<uint32_t>(self, 0x44);
            _fp2 = gmem<uint32_t>(esp_after_call240 + 4 + 12);
            _fp3 = _fp2;
            if (parity8((uint8_t)((r614 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) {
                _ft0 = _ft0 + 6 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 + 2 & 7) * 4);
                _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                _fp0 = _fp0 - _fp1;
                field<uint32_t>(esp_unk, 0x3c) = f2u(_fp0);
                _fp2 = _fp2 + field<uint32_t>(self, 0x44);
                field<uint32_t>(esp_unk, 0xc) = f2u(_fp2);
                _fp3 = field<uint32_t>(esp_unk, 0xc);
                field<uint32_t>(esp_unk, 0x40) = f2u(_fp3);
            } else {
                _ft0 = _ft0 + 6 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 + 2 & 7) * 4);
                _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                _fp0 = _fp0 + _fp1;
                field<uint32_t>(esp_unk, 0xc) = f2u(_fp0);
                _fp3 = field<uint32_t>(esp_unk, 0xc);
                field<uint32_t>(esp_unk, 0x3c) = f2u(_fp3);
                _fp4 = field<uint32_t>(self, 0x44);
                _fp2 = _fp4 - _fp2;
                field<uint32_t>(esp_unk, 0x40) = f2u(_fp2);
            }
            _ft0 = _ft0 + 2 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            field<uint32_t>(esp_unk, 0x44) = f2u(_fp0);
            if (field<uint8_t>(esp_unk, 0x27) != 0) {
                _fp0 = g_00A17774;
                gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
                r615 = sub_00410140(self + 0xEC, esp_after_call0 + -4 + 0x40, ecx_clobber);
                r616 = sub_0040F960(r615);
                _fp0 = gmem<uint32_t>(r616);
                _fp0 = _fp0 + field<uint32_t>(self, 0xec);
                field<uint32_t>(self, 0xec) = f2u(_fp0);
                _fp1 = field<uint32_t>(r616, 0x4);
                _fp1 = _fp1 + field<uint32_t>(self, 0xf0);
                field<uint32_t>(self, 0xf0) = f2u(_fp1);
                _fp2 = field<uint32_t>(r616, 0x8);
                _fp2 = _fp2 + field<uint32_t>(self, 0xf4);
                field<uint32_t>(self, 0xf4) = f2u(_fp2);
            }
            _fp0 = 0.0;
            field<uint8_t>(esp_unk, 0x26) = 1;
            field<uint32_t>(self, 0xe8) = f2u(_fp0);
            goto L_006456FE;
            L_006456FA:;
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            L_006456FC:;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        }
        if (field<uint32_t>(self, 0x54) != 0) {
            if (!__df__) {
                if (_n) {
                    if (esp_unk + 0xE8 - (field<uint32_t>(esp_unk, 0x28) + 0x5A8) >= _cb && field<uint32_t>(esp_unk, 0x28) + 0x5A8 - (esp_unk + 0xE8) >= _cb) {
                        t620 = field<uint32_t>(self, 0x54);
                        t621 = field<uint32_t>(esp_unk, 0x28) + 0x5A8;
                        guest_memcpy(esp_unk + 0xE8, field<uint32_t>(esp_unk, 0x28) + 0x5A8, _cb);
                    }
                    __l_loop622:;
                    if (_n) {
                        gmem<uint32_t>(esp_unk + 0xE8 + _cb) = gmem<uint32_t>(t621 + _cb);
                        goto __l_loop622;
                    }
                }
            }
            __l_loop623:;
            if (0) {
                gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
                goto __l_loop623;
            }
            if (((uint8_t)t620 & 1) == 0) {
                r624 = sub_004315A0(esp_unk + 0x48);
                if ((uint8_t)r624 != 0) goto L_00645845;
                _fp0 = field<uint32_t>(self, 0xe4);
                _fp0 = _fp0 * g_00A18688;
                _fp1 = field<uint32_t>(self, 0xe0);
                fpu_sw = fcompare(_fp1, _fp0);
                if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                    _fp0 = field<uint32_t>(self, 0xe4);
                    _fp1 = 0.0;
                    fpu_sw = fcompare(_fp1, _fp0);
                    if (__pf__) goto L_006458F7;
                }
                r625 = sub_00658EB0(field<uint32_t>(esp_unk, 0x28));
                t626 = field<uint32_t>(r625, 0x24);
                gmem<uint32_t>(esp_after_call244 + 0x54) = field<uint32_t>(r625, 0x20);
                t628 = field<uint32_t>(r625, 0x28);
                gmem<uint32_t>(esp_after_call244 + 0x58) = t626;
                gmem<uint32_t>(esp_after_call244 + -4 + 0x60) = t628;
                sub_004122B0(esp_after_call244 + -4 + 0x58, esp_after_call244 + 0x60);
                r630 = sub_004122B0(esp_after_call245 + -4 + 0x64, esp_after_call245 + 0x6C);
                t631 = field<uint32_t>(r630, 0x4);
                gmem<uint32_t>(esp_after_call246 + 0x54) = gmem<uint32_t>(r630);
                t633 = field<uint32_t>(r630, 0x8);
                gmem<uint32_t>(esp_after_call246 + 0x58) = t631;
                gmem<uint32_t>(esp_after_call246 + 0x5C) = t633;
                sub_00617C60(esp_after_call246 + -4 + 0x58, esp_after_call246 + 0xA8);
                r635 = sub_004188E0(esp_after_call247 + -4 + 0xAC, esp_after_call247 + 0xE8);
                _fp0 = gmem<uint32_t>(esp_after_call248 + 0x48);
                if (!__df__) {
                    if (_n) {
                        if (esp_after_call248 + 0xA8 - r635 >= _cb && r635 - (esp_after_call248 + 0xA8) >= _cb) {
                            guest_memcpy(esp_after_call248 + 0xA8, r635, _cb);
                        }
                        __l_loop639:;
                        if (_n) {
                            gmem<uint32_t>(esp_after_call248 + 0xA8 + _cb) = gmem<uint32_t>(r635 + _cb);
                            goto __l_loop639;
                        }
                    }
                }
                __l_loop640:;
                if (0) {
                    gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
                    goto __l_loop640;
                }
                gmem<uint32_t>(esp_after_call248 + 0xD8) = f2u(_fp0);
                _fp1 = gmem<uint32_t>(esp_after_call248 + 0x4C);
                gmem<uint32_t>(esp_after_call248 + 0xDC) = f2u(_fp1);
                _fp2 = gmem<uint32_t>(esp_after_call248 + 0x50);
                gmem<uint32_t>(esp_after_call248 + 0xE0) = f2u(_fp2);
                sub_00690940(esp_after_call248 + 0xA8, 0);
                field<uint32_t>(self, 0x54) &= 0xFFFFFFFE;
            } else {
                if ((field<uint8_t>(self, 0x54) & 2) == 0) goto L_006458F7;
                _fp0 = 0.0;
                field<uint32_t>(esp_unk, 0x44) = f2u(_fp0);
                gmem<uint32_t>(esp_after_call0 + -4 + 0x40) = f2u(_fp0);
                _fp1 = 1.0;
                gmem<uint32_t>(esp_after_call0 + -4 + 0x44) = f2u(_fp1);
                sub_004122B0(esp_after_call0 + -4 + 0x94, esp_unk + 0x3C);
                sub_00617C60(esp_after_call250 + -4 + 0x40, esp_after_call250 + 0xA8);
                r644 = sub_004188E0(esp_after_call251 + -4 + 0xAC, esp_after_call251 + 0xE8);
                _fp0 = gmem<uint32_t>(esp_after_call252 + 0x54);
                if (!__df__) {
                    if (_n) {
                        if (esp_after_call252 + 0xA8 - r644 >= _cb && r644 - (esp_after_call252 + 0xA8) >= _cb) {
                            guest_memcpy(esp_after_call252 + 0xA8, r644, _cb);
                        }
                        __l_loop648:;
                        if (_n) {
                            gmem<uint32_t>(esp_after_call252 + 0xA8 + _cb) = gmem<uint32_t>(r644 + _cb);
                            goto __l_loop648;
                        }
                    }
                }
                __l_loop649:;
                if (0) {
                    gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
                    goto __l_loop649;
                }
                gmem<uint32_t>(esp_after_call252 + 0xD8) = f2u(_fp0);
                _fp1 = gmem<uint32_t>(esp_after_call252 + 0x58);
                gmem<uint32_t>(esp_after_call252 + 0xDC) = f2u(_fp1);
                _fp2 = gmem<uint32_t>(esp_after_call252 + 0x5C);
                gmem<uint32_t>(esp_after_call252 + 0xE0) = f2u(_fp2);
                sub_00690940(esp_after_call252 + 0xA8, 0);
                field<uint32_t>(self, 0x54) &= 0xFFFFFFF9;
            }
            _fp0 = field<uint32_t>(self, 0xe4);
            _fp1 = 0.0;
            fpu_sw = fcompare(_fp1, _fp0);
            if (__pf__) goto L_0064590F;
            field<uint32_t>(self, 0x54) = 0;
        }
        _fp0 = field<uint32_t>(self, 0x44);
        t651 = gmem<uint32_t>(esp_after_call0 + -4 + 0x30);
        gmem<uint32_t>(esp_after_call0 + -4 + 0x40) = f2u(_fp0);
        _fp1 = field<uint32_t>(self, 0x44);
        gmem<uint32_t>(esp_after_call0 + -4 + 0x44) = f2u(_fp1);
        _fp2 = field<uint32_t>(self, 0x44);
        gmem<uint32_t>(esp_after_call0 + -4 + 0x48) = f2u(_fp2);
        _fp3 = field<uint32_t>(t651, 0x3c);
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp3);
        r652 = sub_00410140(self + 0xEC, esp_after_call0 + -4 + 0x40, ecx_unk);
        r653 = sub_0040F960(r652);
        _fp0 = field<uint32_t>(self, 0xf8);
        _fp0 = _fp0 + gmem<uint32_t>(r653);
        field<uint32_t>(self, 0xf8) = f2u(_fp0);
        _fp1 = field<uint32_t>(r653, 0x4);
        _fp1 = _fp1 + field<uint32_t>(self, 0xfc);
        field<uint32_t>(self, 0xfc) = f2u(_fp1);
        _fp2 = field<uint32_t>(r653, 0x8);
        _fp2 = _fp2 + field<uint32_t>(self, 0x100);
        field<uint32_t>(self, 0x100) = f2u(_fp2);
        if (gmem<uint8_t>(esp_after_call255 + 0x27) == 0) {
            _fp0 = g_0099A710;
            gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
            r654 = sub_0040F960(self + 0xF8, ecx_clobber);
            _fp0 = gmem<uint32_t>(r654);
            _fp0 = _fp0 + field<uint32_t>(self, 0xec);
            field<uint32_t>(self, 0xec) = f2u(_fp0);
            _fp1 = field<uint32_t>(r654, 0x4);
            _fp1 = _fp1 + field<uint32_t>(self, 0xf0);
            field<uint32_t>(self, 0xf0) = f2u(_fp1);
            _fp2 = field<uint32_t>(r654, 0x8);
            _fp2 = _fp2 + field<uint32_t>(self, 0xf4);
            field<uint32_t>(self, 0xf4) = f2u(_fp2);
        }
        _fp0 = field<uint32_t>(self, 0x44);
        gmem<uint32_t>(esp_unk - 8 + 4) = f2u(_fp0);
        _fp1 = field<uint32_t>(self, 0x48);
        gmem<uint32_t>(esp_unk - 8) = f2u(_fp1);
        r655 = sub_0040F960(self + 0xEC);
        sub_00433D40(r655);
        if (gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(esp_after_call258 + 0x28) + 0xD0) + 4) != 0) {
        }
        _ft0 = _ft0 + 1 & 7;
        _fp0 = g_00A17DF8;
        field<uint32_t>(ecx_unk, 0x910) = edx_unk;
        _fp1 = 1.0;
        field<uint32_t>(ecx_unk, 0x914) = esi_unk;
        field<uint32_t>(ecx_unk, 0x918) = eax_unk;
        sub_008F1C0C();
        _ft0 = _ft0 + 6 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(esp_after_call259 + 0x18) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call259 + 0x18);
        gmem<uint32_t>(esp_after_call259 + 0x18) = f2u(_fp1);
        _fp2 = field<uint32_t>(self, 0xf8);
        _fp3 = gmem<uint32_t>(esp_after_call259 + 0x18);
        _fp4 = _fp3;
        _fp2 = _fp2 * _fp4;
        field<uint32_t>(self, 0xf8) = f2u(_fp2);
        _fp5 = field<uint32_t>(self, 0xfc);
        _fp5 = _fp5 * _fp3;
        field<uint32_t>(self, 0xfc) = f2u(_fp5);
        _fp3 = _fp3 * field<uint32_t>(self, 0x100);
        field<uint32_t>(self, 0x100) = f2u(_fp3);
        if (gmem<uint8_t>(esp_after_call259 + 0x26) == 0) {
            _ft0 = _ft0 + 1 & 7;
            _fp0 = field<uint32_t>(field<uint32_t>(esp_unk, 0x10), 0x20);
            _fp0 = _fp0 * field<uint32_t>(field<uint32_t>(esp_unk, 0x2c), 0x20);
        } else {
            _ft0 = _ft0 + 1 & 7;
            _fp0 = field<uint32_t>(field<uint32_t>(esp_unk, 0x10), 0x20);
            _fp0 = _fp0 * field<uint32_t>(field<uint32_t>(esp_unk, 0x2c), 0x1c);
        }
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(esp_unk, 0x10) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call0 + -4 + 0x14);
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp1);
        sub_00838050(ecx_unk);
        r659 = sub_00837CA0(esp_after_call0 + -4 + 0xEC);
        _ft0 = _ft0 + 1 & 7;
        field<uint32_t>(self, 0x64) = gmem<uint32_t>(r659);
        field<uint32_t>(self, 0x68) = field<uint32_t>(r659, 0x4);
        t662 = field<uint32_t>(r659, 0x8);
        field<uint32_t>(self, 0x6c) = field<uint32_t>(r659, 0x8);
        _fp0 = field<uint32_t>(self, 0x148);
        _fp1 = 0.0;
        _fp2 = _fp1;
        fpu_sw = fcompare(_fp2, _fp0);
        _fp0 = _fp1;
        if (!parity8((uint8_t)((t662 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x44)) {
            _ft0 = _ft0 + 7 & 7;
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp0 = field<uint32_t>(self, 0x14c);
            _fp2 = _fp1;
            fpu_sw = fcompare(_fp2, _fp0);
            if (parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x44)) goto L_00645B0F;
            _ft0 = _ft0 + 7 & 7;
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp0 = field<uint32_t>(self, 0x150);
            _fp2 = _fp1;
            fpu_sw = fcompare(_fp2, _fp0);
            if (!__pf__) goto L_00645C04;
        }
        _ft0 = _ft0 + 7 & 7;
        _fp0 = field<uint32_t>(self, 0x64);
        _fp0 = _fp0 + field<uint32_t>(self, 0x148);
        t663 = field<uint32_t>(esp_unk, 0x28);
        t664 = field<uint32_t>(esp_unk, 0x2c);
        field<uint32_t>(self, 0x64) = f2u(_fp0);
        _fp1 = field<uint32_t>(self, 0x14c);
        _fp1 = _fp1 + field<uint32_t>(self, 0x68);
        field<uint32_t>(self, 0x68) = f2u(_fp1);
        _fp2 = field<uint32_t>(self, 0x150);
        _fp2 = _fp2 + field<uint32_t>(self, 0x6c);
        field<uint32_t>(self, 0x6c) = f2u(_fp2);
        _fp3 = field<uint32_t>(field<uint32_t>(t663, 0xcc), 0x730);
        _fp3 = _fp3 * g_00A176C0;
        t665 = field<uint32_t>(t663, 0xcc);
        field<uint32_t>(esp_unk, 0x10) = f2u(_fp3);
        _fp4 = field<uint32_t>(esp_unk, 0x10);
        _fp4 = _fp4 * field<uint32_t>(t664, 0x28);
        _fp4 = _fp4 / g_00A17A58;
        field<uint32_t>(esp_unk, 0x10) = f2u(_fp4);
        _fp5 = field<uint32_t>(self, 0x68);
        _fp6 = field<uint32_t>(self, 0x64);
        _fp7 = field<uint32_t>(self, 0x6c);
        _fp8 = _fp5;
        _fp5 = _fp5 * _fp8;
        _fp9 = _fp6;
        _fp6 = _fp6 * _fp9;
        _fp6 = _fp6 + _fp5;
        _fp10 = _fp7;
        _fp7 = _fp7 * _fp10;
        _fp7 = _fp7 + _fp6;
        field<uint32_t>(esp_unk, 0x18) = f2u(_fp7);
        _fp11 = field<uint32_t>(esp_unk, 0x10);
        _fp12 = _fp11;
        _fp13 = field<uint32_t>(esp_unk, 0x18);
        _fp14 = _fp12;
        _fp12 = _fp12 * _fp14;
        fpu_sw = fcompare(_fp13, _fp12);
        _fp12 = _fp13;
        if (((uint8_t)((t665 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
            _ft0 = _ft0 + 6 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            _fp1 = _fp0;
            field<uint64_t>(esp_unk, 0x18) = _fp2;
            sub_008F1C06();
            _ft0 = _ft0 + 2 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            gmem<uint32_t>(esp_after_call262 + 0x10) = f2u(_fp0);
            _fp1 = gmem<uint32_t>(esp_after_call262 + 0x10);
            _fp1 = gmem<uint64_t>(esp_after_call262 + 0x18) / _fp1;
            gmem<uint32_t>(esp_after_call262 + 0x10) = f2u(_fp1);
            _fp2 = field<uint32_t>(self, 0x64);
            _fp3 = gmem<uint32_t>(esp_after_call262 + 0x10);
            _fp4 = _fp3;
            _fp2 = _fp2 * _fp4;
            field<uint32_t>(self, 0x64) = f2u(_fp2);
            _fp5 = _fp3;
            _fp5 = _fp5 * field<uint32_t>(self, 0x68);
            field<uint32_t>(self, 0x68) = f2u(_fp5);
            _fp3 = _fp3 * field<uint32_t>(self, 0x6c);
            field<uint32_t>(self, 0x6c) = f2u(_fp3);
            _fp6 = 0.0;
        } else {
            _ft0 = _ft0 + 6 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = _fp0;
        }
        _fp0 = field<uint32_t>(self, 0x68);
        _fp1 = field<uint32_t>(esi_unk, 0xc);
        fpu_sw = fcompare(_fp1, _fp0);
        if (!__pf__) {
            _fp0 = field<uint32_t>(esi_unk, 0xc);
            field<uint32_t>(self, 0x68) = f2u(_fp0);
        }
        _ft0 = _ft0 + 2 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(self, 0x148) = f2u(_fp0);
        field<uint32_t>(self, 0x14c) = f2u(_fp0);
        field<uint32_t>(self, 0x150) = f2u(_fp0);
        L_00645C04:;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        t668 = field<uint32_t>(field<uint32_t>(esp_unk, 0x28), 0x3a4);
        t669 = field<uint32_t>(field<uint32_t>(field<uint32_t>(esp_unk, 0x28), 0x3a4), 0xc);
        field<uint32_t>(esp_unk, 0x48) = field<uint32_t>(field<uint32_t>(field<uint32_t>(esp_unk, 0x28), 0x3a4), 0x8);
        t671 = field<uint32_t>(t668, 0x10);
        field<uint32_t>(esp_unk, 0x4c) = t669;
        field<uint32_t>(esp_unk, 0x4c) = f2u(_fp0);
        field<uint32_t>(esp_unk, 0x50) = t671;
        sub_0040FA40(t669);
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        t673 = field<uint32_t>(self, 0x64);
        t674 = field<uint32_t>(self, 0x68);
        gmem<uint32_t>(esp_after_call263 + 0x38) = field<uint32_t>(self, 0x6c);
        _fp1 = gmem<uint32_t>(esp_after_call263 + 0x38);
        gmem<uint32_t>(esp_after_call263 + 0x30) = t673;
        _fp2 = gmem<uint32_t>(esp_after_call263 + 0x30);
        _fp3 = _fp1;
        gmem<uint32_t>(esp_after_call263 + 0x34) = t674;
        _fp1 = _fp1 * _fp3;
        _fp2 = _fp2 * _fp2;
        _fp1 = _fp1 + _fp2;
        gmem<uint32_t>(esp_after_call263 + 0x10) = f2u(_fp1);
        _fp4 = gmem<uint32_t>(esp_after_call263 + 0x10);
        r676 = sub_008F1C06(t674);
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(esp_after_call264 + 0x10) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call264 + 0x10);
        gmem<uint32_t>(esp_after_call264 + 0x10) = f2u(_fp1);
        _fp2 = gmem<uint32_t>(esp_after_call264 + 0x10);
        fpu_sw = fcompare(_fp2, g_00A17E10);
        if (((uint8_t)((r676 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
            _ft0 = _ft0 + 1 & 7;
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp0 = field<uint32_t>(esp_unk, 0x30);
            _fp0 = _fp0 / _fp1;
            t677 = field<uint32_t>(esp_unk, 0x2c);
            field<uint32_t>(esp_unk, 0x30) = f2u(_fp0);
            _fp1 = field<uint32_t>(esp_unk, 0x38) / _fp1;
            field<uint32_t>(esp_unk, 0x38) = f2u(_fp1);
            _fp2 = field<uint32_t>(esp_unk, 0x48);
            _fp2 = _fp2 * field<uint32_t>(esp_unk, 0x30);
            _fp3 = field<uint32_t>(esp_unk, 0x4c);
            _fp3 = _fp3 * g_00A176A0;
            _fp2 = _fp2 + _fp3;
            _fp4 = field<uint32_t>(esp_unk, 0x50);
            _fp4 = _fp4 * field<uint32_t>(esp_unk, 0x38);
            _fp2 = _fp2 + _fp4;
            field<uint32_t>(esp_unk, 0x18) = f2u(_fp2);
            _fp5 = field<uint32_t>(esp_unk, 0x18);
            field<uint32_t>(esp_unk, 0x14) = f2u(_fp5);
            _fp6 = field<uint32_t>(t677, 0x24);
            sub_008F1C00();
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            gmem<uint32_t>(esp_after_call265 + 0x18) = f2u(_fp0);
            _fp1 = gmem<uint32_t>(esp_after_call265 + 0x18);
            _fp2 = gmem<uint32_t>(esp_after_call265 + 0x14);
            fpu_sw = fcompare(_fp2, _fp1);
            if (__pf__) goto L_00645D72;
            _ft0 = _ft0 + 1 & 7;
            _fp0 = field<uint32_t>(esp_unk, 0x50);
            _fp0 = _fp0 * gmem<uint32_t>(esp_after_call0 + -4 + 0x34);
            _fp1 = gmem<uint32_t>(esp_after_call0 + -4 + 0x4C);
            _fp1 = _fp1 * gmem<uint32_t>(esp_after_call0 + -4 + 0x3C);
            _fp0 = _fp0 - _fp1;
            fpu_sw = fcompare(_fp0, g_00A176A0);
            _fp2 = field<uint32_t>(esi_unk, 0x24);
            if (!__pf__) {
                _ft0 = _ft0 + 7 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp0 = -_fp0;
            }
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            gmem<uint32_t>(esp_unk) = f2u(_fp0);
            r679 = sub_00838050();
            if (!__df__) {
                if (_n) {
                    if (esp_after_call266 + -4 + 0xEC - r679 >= _cb && r679 - (esp_after_call266 + -4 + 0xEC) >= _cb) {
                        guest_memcpy(esp_after_call266 + -4 + 0xEC, r679, _cb);
                    }
                    __l_loop683:;
                    if (_n) {
                        gmem<uint32_t>(esp_after_call266 + -4 + 0xEC + _cb) = gmem<uint32_t>(r679 + _cb);
                        goto __l_loop683;
                    }
                }
            }
            __l_loop684:;
            if (0) {
                gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
                goto __l_loop684;
            }
            r685 = sub_00837CA0(esp_after_call266 + 4 + 0xE8);
            t686 = field<uint32_t>(r685, 0x8);
            t688 = field<uint32_t>(r685, 0x4);
            gmem<uint32_t>(esp_after_call267 + 0x30) = gmem<uint32_t>(r685);
            _fp0 = gmem<uint32_t>(esp_after_call267 + 0x30);
            gmem<uint32_t>(esp_after_call267 + 0x38) = t686;
            _fp1 = gmem<uint32_t>(esp_after_call267 + 0x10);
            gmem<uint32_t>(esp_after_call267 + 0x34) = t688;
            _fp2 = _fp1;
            _fp0 = _fp0 * _fp2;
            field<uint32_t>(self, 0x64) = f2u(_fp0);
            _fp1 = _fp1 * gmem<uint32_t>(esp_after_call267 + 0x38);
            field<uint32_t>(self, 0x6c) = f2u(_fp1);
        } else {
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        }
        _fp0 = 0.0;
        t689 = field<uint32_t>(field<uint32_t>(esp_unk, 0x28), 0x3a4);
        field<uint32_t>(esp_unk, 0x50) = f2u(_fp0);
        t691 = field<uint32_t>(t689, 0x8);
        field<uint32_t>(esp_unk, 0x48) = f2u(_fp0);
        _fp1 = 1.0;
        t692 = field<uint32_t>(t689, 0xc);
        field<uint32_t>(esp_unk, 0x54) = t691;
        field<uint32_t>(esp_unk, 0x4c) = f2u(_fp1);
        t693 = field<uint32_t>(t689, 0x10);
        field<uint32_t>(esp_unk, 0x58) = t692;
        gmem<uint32_t>(esp_after_call0 + -4 + 0x60) = t693;
        sub_004122B0(esp_after_call0 + -4 + 0x58, esp_unk + 0x48);
        r695 = sub_004122B0(esp_after_call268 + -4 + 0x40, esp_after_call268 + 0x54);
        _fp0 = gmem<uint32_t>(esp_after_call269 + 0x3C);
        t696 = gmem<uint32_t>(r695);
        gmem<uint32_t>(esp_after_call269 + 0xA8) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call269 + 0x40);
        t697 = field<uint32_t>(r695, 0x4);
        gmem<uint32_t>(esp_after_call269 + 0xAC) = f2u(_fp1);
        gmem<uint32_t>(esp_after_call269 + 0x48) = t696;
        _fp2 = gmem<uint32_t>(esp_after_call269 + 0x44);
        t698 = field<uint32_t>(r695, 0x8);
        gmem<uint32_t>(esp_after_call269 + 0xB0) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call269 + 0x4C) = t697;
        _fp3 = gmem<uint32_t>(esp_after_call269 + 0x48);
        gmem<uint32_t>(esp_after_call269 + 0x50) = t698;
        gmem<uint32_t>(esp_after_call269 + 0xB8) = f2u(_fp3);
        _fp4 = gmem<uint32_t>(esp_after_call269 - 8 + 0x54);
        gmem<uint32_t>(esp_after_call269 - 8 + 0xC4) = f2u(_fp4);
        _fp5 = gmem<uint32_t>(esp_after_call269 - 8 + 0x58);
        gmem<uint32_t>(esp_after_call269 - 8 + 0xC8) = f2u(_fp5);
        _fp6 = gmem<uint32_t>(esp_after_call269 - 8 + 0x5C);
        gmem<uint32_t>(esp_after_call269 - 8 + 0xD0) = f2u(_fp6);
        _fp7 = gmem<uint32_t>(esp_after_call269 - 8 + 0x60);
        gmem<uint32_t>(esp_after_call269 - 8 + 0xD4) = f2u(_fp7);
        _fp8 = gmem<uint32_t>(esp_after_call269 - 8 + 0x64);
        gmem<uint32_t>(esp_after_call269 - 8 + 0xD8) = f2u(_fp8);
        _fp9 = 0.0;
        gmem<uint32_t>(esp_after_call269 - 8 + 0xE8) = f2u(_fp9);
        gmem<uint32_t>(esp_after_call269 - 8 + 0xE4) = f2u(_fp9);
        gmem<uint32_t>(esp_after_call269 - 8 + 0xE0) = f2u(_fp9);
        gmem<uint32_t>(esp_after_call269 - 8 + 0xDC) = f2u(_fp9);
        gmem<uint32_t>(esp_after_call269 - 8 + 0xCC) = f2u(_fp9);
        gmem<uint32_t>(esp_after_call269 - 8 + 0xBC) = f2u(_fp9);
        _fp10 = 1.0;
        gmem<uint32_t>(esp_after_call269 - 8 + 0xEC) = f2u(_fp10);
        gmem<uint32_t>(esp_after_call269 - 8 + 4) = f2u(_fp9);
        _fp11 = g_0099318C;
        gmem<uint32_t>(esp_after_call269 - 8) = f2u(_fp11);
        r699 = sub_00838240(t697, self + 0x70, esp_after_call269 - 8 + 0xB0);
        _ft0 = _ft0 + 1 & 7;
        if (!__df__) {
            if (_n) {
                if (self + 0x70 - r699 >= _cb && r699 - (self + 0x70) >= _cb) {
                    t703 = gmem<uint32_t>(esp_after_call270 + 0x38);
                    guest_memcpy(self + 0x70, r699, _cb);
                }
                __l_loop704:;
                if (_n) {
                    gmem<uint32_t>(self + 0x70 + _cb) = gmem<uint32_t>(r699 + _cb);
                    goto __l_loop704;
                }
            }
        }
        __l_loop705:;
        if (0) {
            gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
            goto __l_loop705;
        }
        _fp0 = field<uint32_t>(self, 0x58);
        field<uint32_t>(self, 0xa0) = f2u(_fp0);
        _fp1 = field<uint32_t>(self, 0x5c);
        field<uint32_t>(self, 0xa4) = f2u(_fp1);
        _fp2 = field<uint32_t>(self, 0x60);
        field<uint32_t>(self, 0xa8) = f2u(_fp2);
        _fp3 = field<uint32_t>(t703, 0x5a8);
        _fp3 = _fp3 * field<uint32_t>(self, 0x44);
        gmem<uint32_t>(esp_after_call270 + 0x20) = f2u(_fp3);
        _fp4 = 0.0;
        field<uint32_t>(t703, 0x4c8) = f2u(_fp4);
        _fp5 = gmem<uint32_t>(esp_after_call270 + 0x10 + 0x10);
        field<uint32_t>(t703, 0x4cc) = f2u(_fp5);
        field<uint32_t>(t703, 0x4d0) = f2u(_fp4);
        if (field<uint32_t>(self, 0x104) != 0) {
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            sub_005E3AE0(field<uint32_t>(self, 0x104));
            _ft0 = _ft0 + 1 & 7;
            _fp0 = 0.0;
        }
        if (field<uint32_t>(self, 0x104) != 0) {
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            field<uint32_t>(eax_unk, 0x110) = 0;
            field<uint32_t>(eax_unk, 0x120) = f2u(_fp0);
            field<uint32_t>(eax_unk, 0x124) = f2u(_fp0);
            field<uint32_t>(eax_unk, 0x128) = f2u(_fp0);
            field<uint32_t>(eax_unk, 0x114) = 0;
            field<uint32_t>(eax_unk, 0x12c) = f2u(_fp0);
            field<uint32_t>(eax_unk, 0x130) = f2u(_fp0);
            field<uint32_t>(eax_unk, 0x134) = f2u(_fp0);
            field<uint32_t>(eax_unk, 0x118) = 0;
            field<uint32_t>(eax_unk, 0x138) = f2u(_fp0);
            field<uint32_t>(eax_unk, 0x13c) = f2u(_fp0);
            field<uint32_t>(eax_unk, 0x140) = f2u(_fp0);
            field<uint32_t>(eax_unk, 0x11c) = 0;
            field<uint32_t>(eax_unk, 0x144) = f2u(_fp0);
            field<uint32_t>(eax_unk, 0x148) = f2u(_fp0);
            field<uint32_t>(eax_unk, 0x14c) = f2u(_fp0);
        }
        _fp0 = field<uint32_t>(self, 0x154);
        fpu_sw = fcompare(_fp0, g_00A176A0);
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = field<uint32_t>(self, 0x154);
            _fp1 = _fp1 - g_00A176D0;
        }
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(self, 0x154) = f2u(_fp0);
    }
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x20c) ^ esp_after_call0 + 12);
    L_00644EA3:;
    L_00644EBB:;
    L_0064500D:;
    L_00645099:;
    L_006453FA:;
    L_00645552:;
    L_006456FE:;
    L_00645845:;
    L_006458F7:;
    L_0064590F:;
    L_00645B0F:;
    L_00645D72:;
}
// 0x00645FB0 - helper_clAbnmlMagicBall_00645FB0
// symbol-map: class clAbnmlMagicBall, likely, thiscall, 16 args
// helper in the clAbnmlMagicBall call-graph cluster
// @lift 00645FB0
// @this ecx
// @branches 9
// @indirect 0
// @calls 0040FA40, 0040F960, 0061CE60, 008C6F7E, 008F1BFA, 008F1C00, 00837BC0, 00410140, 00874160, 006383A0, 00849C90, 008F1C06, 0040F9C0, 00837CA0, 008C68A1
uint32_t helper_clAbnmlMagicBall_00645FB0(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a6, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_after_call87 = guest_undefined();
    uint32_t fpu_top = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0;
    uint32_t esp_after_call88 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t esp_after_call91 = guest_undefined();
    uint32_t esp_after_call92 = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t esp_after_call93 = guest_undefined();
    uint32_t esp_after_call94 = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t edx_clobber = guest_undefined();
    uint32_t esp_after_call96 = guest_undefined();
    uint32_t esp_after_call97 = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t r132;
    uint32_t esp_after_call98 = guest_undefined();
    uint32_t fpu_sw;
    uint32_t esp_after_call99 = guest_undefined();
    uint32_t esp_after_call100 = guest_undefined();
    uint32_t esp_after_call101 = guest_undefined();
    uint32_t esp_after_call102 = guest_undefined();
    uint32_t r138;
    uint32_t esp_after_call103 = guest_undefined();
    uint32_t r139;
    uint32_t t137;
    uint32_t esp_after_call104 = guest_undefined();
    uint32_t t141;
    uint32_t r143;
    uint32_t esp_after_call105 = guest_undefined();
    uint32_t t144;
    uint32_t t146;
    uint32_t t145;
    uint32_t t147;
    uint32_t eax_unk = guest_undefined();
    uint32_t t148;
    uint32_t t150;
    uint32_t esp_after_call106 = guest_undefined();
    uint32_t esp_after_call107 = guest_undefined();
    uint32_t esp_after_call108 = guest_undefined();
    uint32_t esp_after_call109 = guest_undefined();
    uint32_t esp_after_call110 = guest_undefined();
    uint32_t esp_after_call111 = guest_undefined();
    uint32_t esp_after_call112 = guest_undefined();
    uint32_t esp_after_call113 = guest_undefined();
    uint32_t r159;
    uint32_t esp_after_call114 = guest_undefined();
    uint32_t esp_after_call115 = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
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
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x2A4 + 0x2A0) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x2A4;
    _fp0 = a3;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x2A4 + 0x28) = f2u(_fp0);
    _fp1 = u2f(g_00A5C384);
    gmem<uint32_t>(esp_after_call87 + -4 + 0x10) = f2u(_fp1);
    _fp2 = g_00A177D0;
    g_00A5C384 = f2u(_fp2);
    _fp3 = gmem<uint32_t>(a0);
    gmem<uint32_t>(esp_after_call87 + -12 + 0x28) = f2u(_fp3);
    gmem<uint32_t>(esp_after_call87 + -12 + 0x14) = d0;
    _fp4 = 0.0;
    gmem<uint32_t>(esp_after_call87 + -12 + 0x24) = a1;
    gmem<uint32_t>(esp_after_call87 + -12 + 0x2C) = f2u(_fp4);
    gmem<uint32_t>(esp_after_call87 + -12 + 0x10) = self;
    _fp5 = field<uint32_t>(a0, 0x8);
    gmem<uint32_t>(esp_after_call87 + -12 + 0x30) = f2u(_fp5);
    sub_0040FA40(self, in_edi, in_esi, in_ebx, a6);
    _ft0 = fpu_top;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp1 = gmem<uint32_t>(esp_after_call88 + 0x34);
    gmem<uint32_t>(esp_after_call88 + -4) = f2u(_fp1);
    sub_0040F960(esp_after_call87 + -12 + 0x28, ecx_clobber);
    sub_0061CE60();
    sub_0061CE60();
    sub_008C6F7E(esp_after_call91 + -4 + 0xE4, 0, 0x94);
    _fp0 = g_00A17D70;
    gmem<uint32_t>(esp_after_call92 + 12 + 0x1C) = f2u(_fp0);
    goto L_00646074;
    do {
        L_00646074:;
        _ft0 = _ft0 + 1 & 7;
        field<uint32_t>(esp_unk, 0xc) = esi_unk - 4;
        _fp0 = field<uint32_t>(esp_unk, 0xc);
        _fp0 = _fp0 * g_00A17FD0;
        field<uint32_t>(esp_unk, 0xc) = f2u(_fp0);
        _fp1 = field<uint32_t>(esp_unk, 0xc);
        sub_008F1BFA();
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(esp_after_call93 + 0x20) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call93 + 0x20);
        gmem<uint32_t>(esp_after_call93 + 0x50) = f2u(_fp1);
        _fp2 = gmem<uint32_t>(esp_after_call93 + 12);
        sub_008F1C00();
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(esp_after_call94 + 0x20) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call94 + 0x20);
        gmem<uint32_t>(esp_after_call94 + 0x20) = f2u(_fp1);
        _fp2 = 0.0;
        gmem<uint32_t>(esp_after_call94 + -4 + 0xD0) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call94 + -4 + 0xC8) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call94 + -4 + 0xC0) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call94 + -4 + 0xBC) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call94 + -4 + 0xB4) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call94 + -4 + 0xB0) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call94 + -4 + 0xA8) = f2u(_fp2);
        _fp3 = 1.0;
        gmem<uint32_t>(esp_after_call94 + -4 + 0xE0) = f2u(_fp3);
        gmem<uint32_t>(esp_after_call94 + -4 + 0xB8) = f2u(_fp3);
        _fp4 = gmem<uint32_t>(esp_after_call94 + -4 + 0x24);
        gmem<uint32_t>(esp_after_call94 + -4 + 0xA4) = f2u(_fp4);
        _fp5 = gmem<uint32_t>(esp_after_call94 + -4 + 0x54);
        _fp6 = _fp5;
        _fp6 = -_fp6;
        gmem<uint32_t>(esp_after_call94 + -4 + 0xAC) = f2u(_fp6);
        gmem<uint32_t>(esp_after_call94 + -4 + 0xC4) = f2u(_fp5);
        gmem<uint32_t>(esp_after_call94 + -4 + 0xCC) = f2u(_fp4);
        _fp7 = gmem<uint32_t>(edi_unk);
        gmem<uint32_t>(esp_after_call94 + -4 + 0xD4) = f2u(_fp7);
        _fp8 = gmem<uint32_t>(esp_after_call94 + -4 + 0x38);
        _fp8 = _fp8 + field<uint32_t>(edi_unk, 0x4);
        gmem<uint32_t>(esp_after_call94 + -4 + 0xD8) = f2u(_fp8);
        _fp9 = field<uint32_t>(edi_unk, 0x8);
        gmem<uint32_t>(esp_after_call94 + -4 + 0xDC) = f2u(_fp9);
        sub_00837BC0(esp_after_call94 + -4 + 0x48, esp_after_call94 + 0xA0);
        sub_00410140(a2, edx_clobber);
        sub_00874160(esp_after_call96 + -4 + 0x2C, esp_after_call96 + -4 + 0x2C, esp_after_call96 + 0x38);
        if (gmem<uint8_t>(esp_after_call97 + 8 + 0x19C) != 0) {
            r132 = sub_00410140(esp_after_call0 + -4 + 0x2C, edi_unk);
            _fp0 = field<uint32_t>(r132, 0x4);
            _fp1 = gmem<uint32_t>(r132);
            _fp2 = field<uint32_t>(r132, 0x8);
            _fp3 = _fp1;
            _fp1 = _fp1 * _fp3;
            _fp4 = _fp0;
            _fp0 = _fp0 * _fp4;
            _fp0 = _fp0 + _fp1;
            _fp2 = _fp2 * _fp2;
            _fp0 = _fp0 + _fp2;
            gmem<uint32_t>(esp_after_call98 + 12) = f2u(_fp0);
            _fp5 = gmem<uint32_t>(esp_after_call98 + 12);
            _fp6 = gmem<uint32_t>(esp_after_call98 + 0x1C);
            fpu_sw = fcompare(_fp6, _fp5);
            if (((uint8_t)((r132 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_006461D7;
            sub_006383A0();
            _fp0 = gmem<uint32_t>(esp_after_call99 + 12);
            gmem<uint32_t>(esp_after_call99 + 0x1C) = f2u(_fp0);
        }
    } while ((int32_t)(esi_unk + 1) <= 8);
    _fp0 = field<uint32_t>(esp_unk, 0x18);
    g_00A5C384 = f2u(_fp0);
    if (field<uint8_t>(esp_unk, 0x104) == 0) {
        sub_00849C90(esp_unk + 0x44);
        sub_00410140(a2, gmem<uint32_t>(esp_after_call100 + 0x14));
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(esp_after_call101 + 0x1C);
        sub_008F1C06();
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        t137 = gmem<uint32_t>(esp_after_call100 + 0x14);
        gmem<uint32_t>(esp_after_call102 + 0x18) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call102 + 0x18);
        gmem<uint32_t>(esp_after_call102 + -4) = f2u(_fp1);
        r138 = sub_0040F960(esp_after_call102 + -4 + 0x48, ecx_clobber);
        r139 = sub_0040F9C0(r138, esp_after_call103 + 0x38);
        gmem<uint32_t>(t137) = gmem<uint32_t>(r139);
        t141 = field<uint32_t>(r139, 0x4);
        field<uint32_t>(t137, 0x4) = field<uint32_t>(r139, 0x4);
        field<uint32_t>(t137, 0x8) = field<uint32_t>(r139, 0x8);
        _fp0 = field<uint32_t>(a0, 0x4);
        _fp0 = _fp0 * gmem<uint32_t>(esp_after_call104 + 0xFC);
        _fp1 = gmem<uint32_t>(a0);
        _fp1 = _fp1 * gmem<uint32_t>(esp_after_call104 + -4 + 0xFC);
        _fp0 = _fp0 + _fp1;
        _fp2 = gmem<uint32_t>(esp_after_call104 + -4 + 0x104);
        _fp2 = _fp2 * field<uint32_t>(a0, 0x8);
        _fp0 = _fp0 + _fp2;
        gmem<uint32_t>(esp_after_call104 + -4 + 0x1C) = f2u(_fp0);
        _fp3 = gmem<uint32_t>(esp_after_call104 + -4 + 0x1C);
        _fp3 = _fp3 + _fp3;
        gmem<uint32_t>(esp_after_call104 + -4 + 0x1C) = f2u(_fp3);
        _fp4 = gmem<uint32_t>(esp_after_call104 + -4 + 0x1C);
        gmem<uint32_t>(esp_after_call104 + -4) = f2u(_fp4);
        r143 = sub_0040F960(esp_after_call104 + -4 + 0xFC, t141);
        _fp0 = gmem<uint32_t>(a0);
        _fp0 = _fp0 - gmem<uint32_t>(r143);
        t144 = gmem<uint32_t>(esp_after_call105 + 0xF8);
        t145 = gmem<uint32_t>(esp_after_call105 + 0xFC);
        gmem<uint32_t>(a0) = f2u(_fp0);
        _fp1 = field<uint32_t>(a0, 0x4);
        _fp1 = _fp1 - field<uint32_t>(r143, 0x4);
        field<uint32_t>(a0, 0x4) = f2u(_fp1);
        _fp2 = field<uint32_t>(a0, 0x8);
        _fp2 = _fp2 - field<uint32_t>(r143, 0x8);
        t146 = gmem<uint32_t>(esp_after_call105 + 0x24);
        field<uint32_t>(a0, 0x8) = f2u(_fp2);
        gmem<uint32_t>(t146) = t144;
        t147 = gmem<uint32_t>(esp_after_call105 + 0x100);
        field<uint32_t>(t146, 0x4) = t145;
        field<uint32_t>(t146, 0x8) = t147;
        if (gmem<uint32_t>(esp_after_call105 + 0x10) == 0) goto L_00646304;
        t148 = field<uint32_t>(esp_unk, 0xe4);
        gmem<uint32_t>(eax_unk) = field<uint32_t>(esp_unk, 0xe0);
        t150 = field<uint32_t>(esp_unk, 0xe8);
        field<uint32_t>(eax_unk, 0x4) = t148;
        field<uint32_t>(eax_unk, 0x8) = t150;
    }
    _fp0 = field<uint32_t>(esp_unk, 0x34);
    gmem<uint32_t>(esp_after_call0 + -4 + 0x3C) = f2u(_fp0);
    _fp1 = 0.0;
    gmem<uint32_t>(esp_after_call0 + -8 + 0x44) = f2u(_fp1);
    gmem<uint32_t>(esp_after_call0 + -12 + 0x4C) = f2u(_fp1);
    sub_008C6F7E(esp_after_call0 + -4 + 0x214, 0, 0x94);
    _fp0 = g_00A17D70;
    gmem<uint32_t>(esp_after_call106 + 12 + 0x1C) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call106 + 12 + 12) = 0;
    do {
        _ft0 = _ft0 + 1 & 7;
        _fp0 = field<uint32_t>(esp_unk, 0xc);
        _fp0 = _fp0 * g_00A178E8;
        _fp0 = _fp0 + _fp0;
        _fp0 = _fp0 * g_00A17730;
        field<uint32_t>(esp_unk, 0x14) = f2u(_fp0);
        _fp1 = field<uint32_t>(esp_unk, 0x14);
        sub_008F1BFA();
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(esp_after_call107 + 0x10) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call107 + 0x10);
        gmem<uint32_t>(esp_after_call107 + 0x24) = f2u(_fp1);
        _fp2 = gmem<uint32_t>(esp_after_call107 + 0x14);
        sub_008F1C00();
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(esp_after_call108 + 0x10) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call108 + 0x10);
        gmem<uint32_t>(esp_after_call108 + 0x10) = f2u(_fp1);
        _fp2 = 0.0;
        gmem<uint32_t>(esp_after_call108 + 0xCC) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call108 + 0xC4) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call108 + 0xBC) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call108 + 0xB8) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call108 + 0xB0) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call108 + 0xAC) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call108 + 0xA4) = f2u(_fp2);
        _fp3 = 1.0;
        gmem<uint32_t>(esp_after_call108 + 0xDC) = f2u(_fp3);
        gmem<uint32_t>(esp_after_call108 + 0xB4) = f2u(_fp3);
        _fp4 = gmem<uint32_t>(esp_after_call108 + 0x10);
        gmem<uint32_t>(esp_after_call108 + 0xA0) = f2u(_fp4);
        _fp5 = gmem<uint32_t>(esp_after_call108 + 0x24);
        _fp6 = _fp5;
        _fp6 = -_fp6;
        gmem<uint32_t>(esp_after_call108 + 0xA8) = f2u(_fp6);
        gmem<uint32_t>(esp_after_call108 + 0xC0) = f2u(_fp5);
        gmem<uint32_t>(esp_after_call108 + 0xC8) = f2u(_fp4);
        _fp7 = gmem<uint32_t>(esp_after_call108 + 0x14);
        _fp7 = _fp7 + g_00A17730;
        gmem<uint32_t>(esp_after_call108 + 12) = f2u(_fp7);
        _fp8 = gmem<uint32_t>(esp_after_call108 + 12);
        sub_008F1BFA();
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(esp_after_call109 + 0x10) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call109 + 0x10);
        gmem<uint32_t>(esp_after_call109 + 0x24) = f2u(_fp1);
        _fp2 = gmem<uint32_t>(esp_after_call109 + 12);
        sub_008F1C00();
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(esp_after_call110 + 0x10) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call110 + 0x10);
        gmem<uint32_t>(esp_after_call110 + 0x10) = f2u(_fp1);
        _fp2 = 0.0;
        gmem<uint32_t>(esp_after_call110 + -4 + 0x9C) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call110 + -4 + 0x98) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call110 + -4 + 0x94) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call110 + -4 + 0x90) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call110 + -4 + 0x88) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call110 + -4 + 0x80) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call110 + -4 + 0x7C) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call110 + -4 + 0x74) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call110 + -4 + 0x70) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call110 + -4 + 0x68) = f2u(_fp2);
        _fp3 = 1.0;
        gmem<uint32_t>(esp_after_call110 + -4 + 0xA0) = f2u(_fp3);
        gmem<uint32_t>(esp_after_call110 + -4 + 0x78) = f2u(_fp3);
        _fp4 = gmem<uint32_t>(esp_after_call110 + -4 + 0x14);
        gmem<uint32_t>(esp_after_call110 + -4 + 0x64) = f2u(_fp4);
        _fp5 = gmem<uint32_t>(esp_after_call110 + -4 + 0x28);
        _fp6 = _fp5;
        _fp6 = -_fp6;
        gmem<uint32_t>(esp_after_call110 + -4 + 0x6C) = f2u(_fp6);
        gmem<uint32_t>(esp_after_call110 + -4 + 0x84) = f2u(_fp5);
        gmem<uint32_t>(esp_after_call110 + -4 + 0x8C) = f2u(_fp4);
        _fp7 = gmem<uint32_t>(esi_unk);
        gmem<uint32_t>(esp_after_call110 + -4 + 0xD4) = f2u(_fp7);
        _fp8 = gmem<uint32_t>(esp_after_call110 + -4 + 0x38);
        _fp8 = _fp8 + field<uint32_t>(esi_unk, 0x4);
        gmem<uint32_t>(esp_after_call110 + -4 + 0xD8) = f2u(_fp8);
        _fp9 = field<uint32_t>(esi_unk, 0x8);
        gmem<uint32_t>(esp_after_call110 + -4 + 0xDC) = f2u(_fp9);
        sub_00837BC0(esp_after_call110 + -4 + 0x3C, esp_after_call110 + 0xA0);
        sub_00837CA0(esp_after_call111 + 0x60);
        _fp0 = gmem<uint32_t>(esp_after_call112 + 0xD0);
        _fp0 = _fp0 + gmem<uint32_t>(esp_after_call112 + 0x28);
        gmem<uint32_t>(esp_after_call112 + -4 + 0x2C) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call112 + -8 + 0x34);
        _fp1 = _fp1 + gmem<uint32_t>(esp_after_call112 + -8 + 0xDC);
        gmem<uint32_t>(esp_after_call112 + -8 + 0x34) = f2u(_fp1);
        _fp2 = gmem<uint32_t>(esp_after_call112 + -8 + 0x38);
        _fp2 = _fp2 + gmem<uint32_t>(esp_after_call112 + -8 + 0xE0);
        gmem<uint32_t>(esp_after_call112 + -8 + 0x38) = f2u(_fp2);
        sub_00874160(esp_after_call112 + -4 + 0x2C, esp_after_call112 + -4 + 0x2C, esp_after_call112 + 0x44);
        if (gmem<uint8_t>(esp_after_call113 + 8 + 0x19C) != 0) {
            r159 = sub_00410140(esp_after_call0 + -4 + 0x2C, edi_unk);
            _fp0 = field<uint32_t>(r159, 0x4);
            _fp1 = gmem<uint32_t>(r159);
            _fp2 = field<uint32_t>(r159, 0x8);
            _fp3 = _fp1;
            _fp1 = _fp1 * _fp3;
            _fp4 = _fp0;
            _fp0 = _fp0 * _fp4;
            _fp0 = _fp0 + _fp1;
            _fp2 = _fp2 * _fp2;
            _fp0 = _fp0 + _fp2;
            gmem<uint32_t>(esp_after_call114 + 12) = f2u(_fp0);
            _fp5 = gmem<uint32_t>(esp_after_call114 + 12);
            _fp6 = gmem<uint32_t>(esp_after_call114 + 0x1C);
            fpu_sw = fcompare(_fp6, _fp5);
            if (((uint8_t)((r159 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_00646574;
            sub_006383A0();
            _fp0 = gmem<uint32_t>(esp_after_call115 + 12);
            gmem<uint32_t>(esp_after_call115 + 0x1C) = f2u(_fp0);
        }
        field<uint32_t>(esp_unk, 0xc) = ebx_unk + 1;
    } while ((int32_t)(ebx_unk + 1) < 8);
    if (field<uint8_t>(esp_unk, 0x234) != 0) {
        _fp0 = gmem<uint32_t>(esi_unk);
        _fp0 = _fp0 - field<uint32_t>(esp_unk, 0x228);
        gmem<uint32_t>(esi_unk) = f2u(_fp0);
        _fp1 = field<uint32_t>(esi_unk, 0x4);
        _fp1 = _fp1 - field<uint32_t>(esp_unk, 0x22c);
        field<uint32_t>(esi_unk, 0x4) = f2u(_fp1);
        _fp2 = field<uint32_t>(esi_unk, 0x8);
        _fp2 = _fp2 - field<uint32_t>(esp_unk, 0x230);
        field<uint32_t>(esi_unk, 0x8) = f2u(_fp2);
    }
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x2ac) ^ esp_after_call0 + 12);
    L_006461D7:;
    L_00646304:;
    L_00646574:;
}
// 0x00646890 - helper_clAbnmlMagicBall_00646890
// symbol-map: class clAbnmlMagicBall, likely, stdcall, 4 args
// helper in the clAbnmlMagicBall call-graph cluster
// @lift 00646890
// @this ecx
// @branches 0
// @indirect 0
// @calls 0061EE60
uint32_t helper_clAbnmlMagicBall_00646890(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    double _fp0;
    double _fp1;
    uint32_t r8;
    uint32_t t14;
    (void)self;
    (void)a2;
    _fp0 = a0;
    field<uint32_t>(in_esi, 0xe4) = f2u(_fp0);
    _fp1 = 0.0;
    field<uint32_t>(in_esi, 0xe0) = f2u(_fp1);
    r8 = sub_0061EE60();
    field<uint32_t>(in_esi, 0xc8) = gmem<uint32_t>(r8);
    field<uint32_t>(in_esi, 0xcc) = field<uint32_t>(r8, 0x4);
    field<uint32_t>(in_esi, 0xd0) = field<uint32_t>(r8, 0x8);
    field<uint32_t>(in_esi, 0xd4) = field<uint32_t>(in_esi, 0x58);
    field<uint32_t>(in_esi, 0xd8) = field<uint32_t>(in_esi, 0x5c);
    t14 = field<uint32_t>(in_esi, 0x60);
    field<uint32_t>(in_esi, 0xdc) = field<uint32_t>(in_esi, 0x60);
    return t14;
}
// 0x006468F0 - clAbnmlMagicBall__vslot10_009BE014
// symbol-map: class clAbnmlMagicBall, confirmed, thiscall, 4 args
// vtable slot 10 of clAbnmlMagicBall (RTTI vftable 0x9be014)
// @lift 006468F0
// @this ecx
// @branches 5
// @indirect 0
// @calls 008F1C06
uint32_t clAbnmlMagicBall__vslot10_009BE014(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t fpu_top = guest_undefined();
    uint32_t __df__ = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t _cb = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t esp_after_call1 = guest_undefined();
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t esp_after_call2 = guest_undefined();
    uint32_t t17;
    uint32_t t16;
    uint32_t t18;
    double _fp1;
    double _fp0;
    double _fp2;
    double _fp3;
    double _fp4;
    double _fp5;
    double _fp6;
    double _fp7;
    _ft0 = fpu_top;
    if (!__df__) {
        if (_n) {
            if (self + 0x70 - a0 >= _cb && a0 - (self + 0x70) >= _cb) {
                guest_memcpy(self + 0x70, a0, _cb);
            }
            __l_loop13:;
            if (_n) {
                gmem<uint32_t>(self + 0x70 + _cb) = gmem<uint32_t>(a0 + _cb);
                goto __l_loop13;
            }
        }
    }
    __l_loop14:;
    if (0) {
        gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
        goto __l_loop14;
    }
    _fp0 = field<uint32_t>(self, 0x6c);
    _fp1 = field<uint32_t>(self, 0x64);
    _fp1 = _fp1 * _fp1;
    _fp2 = _fp0;
    _fp0 = _fp0 * _fp2;
    _fp0 = _fp0 + _fp1;
    gmem<uint32_t>(esp_after_call1 + -12 + 0x10) = f2u(_fp0);
    _fp3 = gmem<uint32_t>(esp_after_call1 + -12 + 0x10);
    sub_008F1C06(in_edi, in_esi, in_ebx, a2);
    _ft0 = _ft0 + 7 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    t16 = field<uint32_t>(self, 0x90);
    t17 = field<uint32_t>(self, 0x94);
    gmem<uint32_t>(esp_after_call2 + 0x10) = f2u(_fp0);
    _fp1 = gmem<uint32_t>(esp_after_call2 + 0x10);
    t18 = field<uint32_t>(self, 0x98);
    gmem<uint32_t>(esp_after_call2 + 0x10) = f2u(_fp1);
    gmem<uint32_t>(esp_after_call2 + 0x18) = t17;
    _fp2 = gmem<uint32_t>(esp_after_call2 + 0x18);
    gmem<uint32_t>(esp_after_call2 + 0x14) = t16;
    _fp3 = gmem<uint32_t>(esp_after_call2 + 0x10);
    gmem<uint32_t>(esp_after_call2 + 0x1C) = t18;
    _fp4 = _fp3;
    _fp2 = _fp2 * _fp4;
    _fp5 = field<uint32_t>(self, 0x68);
    _fp2 = _fp2 + _fp5;
    gmem<uint32_t>(esp_after_call2 + 8 + 8) = f2u(_fp2);
    _fp6 = gmem<uint32_t>(esp_after_call2 + 8 + 12);
    _fp6 = _fp6 * _fp3;
    field<uint32_t>(self, 0x64) = f2u(_fp6);
    _fp7 = gmem<uint32_t>(esp_after_call2 + 8 + 8);
    field<uint32_t>(self, 0x68) = f2u(_fp7);
    _fp3 = _fp3 * gmem<uint32_t>(esp_after_call2 + 8 + 0x14);
    field<uint32_t>(self, 0x6c) = f2u(_fp3);
    return t16;
}
// 0x00646990 - clAbnmlMagicBall__vslot11_009BE014
// symbol-map: class clAbnmlMagicBall, confirmed, thiscall, 4 args
// vtable slot 11 of clAbnmlMagicBall (RTTI vftable 0x9be014)
// @lift 00646990
// @this ecx
// @branches 0
// @indirect 0
uint32_t clAbnmlMagicBall__vslot11_009BE014(uint32_t self, uint32_t a0)
{
    uint32_t t6;
    field<uint32_t>(self, 0x148) = gmem<uint32_t>(a0);
    field<uint32_t>(self, 0x14c) = field<uint32_t>(a0, 0x4);
    t6 = field<uint32_t>(a0, 0x8);
    field<uint32_t>(self, 0x150) = field<uint32_t>(a0, 0x8);
    return t6;
}
// 0x006469C0 - clAbnmlMagicBall__dtor_delete_009BE014
// symbol-map: class clAbnmlMagicBall, confirmed, thiscall, 8 args
// vtable slot 1 of clAbnmlMagicBall (RTTI vftable 0x9be014)
// @lift 006469C0
// @this ecx
// @branches 1
// @indirect 0
// @calls 0087E2D0, 00410140, 008F1C06
uint32_t clAbnmlMagicBall__dtor_delete_009BE014(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a1)
{
    uint32_t t26;
    uint32_t fpu_top = guest_undefined();
    uint32_t esp_after_call11 = guest_undefined();
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t esp_after_call12 = guest_undefined();
    double _fp1;
    double _fp0;
    double _fp2;
    double _fp3;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    if (field<uint32_t>(self, 0x50) != 0) {
        sub_0087E2D0(field<uint32_t>(field<uint32_t>(a1, 0xcc), 0x6c), field<uint32_t>(field<uint32_t>(a1, 0xcc), 0x6c), self + 0x70);
        t26 = field<uint32_t>(a1, 0xcc);
        field<uint32_t>(field<uint32_t>(a1, 0xcc), 0x800) = field<uint32_t>(self, 0x80);
        field<uint32_t>(t26, 0x804) = field<uint32_t>(self, 0x84);
        field<uint32_t>(t26, 0x808) = field<uint32_t>(self, 0x88);
        sub_00410140(a1 + 0x378, self + 0xA0);
        _ft0 = fpu_top;
        _fp0 = gmem<uint32_t>(esp_after_call11 + 0x14);
        _fp1 = gmem<uint32_t>(esp_after_call11 + 0x1C);
        _fp1 = _fp1 * _fp1;
        _fp2 = _fp0;
        _fp0 = _fp0 * _fp2;
        _fp0 = _fp0 + _fp1;
        gmem<uint32_t>(esp_after_call11 + 0x10) = f2u(_fp0);
        _fp3 = gmem<uint32_t>(esp_after_call11 + 0x10);
        sub_008F1C06();
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(esp_after_call12 + 0x10) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call12 + 0x10);
        _fp1 = _fp1 * g_00A18318;
        _fp1 = _fp1 / g_00A176C0;
        gmem<uint32_t>(esp_after_call12 + 0x10) = f2u(_fp1);
        _fp2 = gmem<uint32_t>(esp_after_call12 + 0x10);
        _fp2 = _fp2 - field<uint32_t>(self, 0x3c);
        _fp2 = _fp2 * g_00A17AE8;
        _fp2 = _fp2 + field<uint32_t>(a1, 0xac4);
        gmem<uint32_t>(esp_after_call12 + 0x10) = f2u(_fp2);
        _fp3 = gmem<uint32_t>(esp_after_call12 + 0x10);
        field<uint32_t>(a1, 0xac4) = f2u(_fp3);
        field<uint32_t>(self, 0x3c) = f2u(_fp3);
    }
    return guest_undefined();
}
// 0x00646A90 - helper_clAbnmlMagicBall_00646A90
// symbol-map: class clAbnmlMagicBall, likely, stdcall, 4 args
// helper in the clAbnmlMagicBall call-graph cluster
// @lift 00646A90
// @branches 0
// @indirect 0
// @calls 00849C90, 004122B0, 00690940, 008C68A1
uint32_t helper_clAbnmlMagicBall_00646A90(uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m54 = guest_undefined();
    uint32_t v_m5C = guest_undefined();
    uint32_t v_m58 = guest_undefined();
    uint32_t v_m74 = guest_undefined();
    uint32_t v_m70 = guest_undefined();
    uint32_t v_m6C = guest_undefined();
    uint32_t v_mC;
    uint32_t v_m68;
    uint32_t v_m64;
    uint32_t v_m60;
    uint32_t v_m50;
    uint32_t v_m4C;
    uint32_t v_m48;
    uint32_t v_m3C;
    uint32_t v_m40;
    uint32_t v_m38;
    uint32_t v_m30;
    uint32_t v_m2C;
    uint32_t v_m28;
    uint32_t v_m24;
    uint32_t v_m34;
    uint32_t v_m44;
    uint32_t v_m14;
    uint32_t v_m20;
    uint32_t v_m1C;
    uint32_t v_m18;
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
    (void)a2;
    (void)a0;
    v_mC = g_00A57ABC ^ frame;
    sub_00849C90(frame - 0x58);
    _fp0 = v_m54;
    _fp0 = -_fp0;
    v_m68 = _fp0;
    _fp1 = v_m5C;
    v_m64 = _fp1;
    _fp2 = v_m58;
    v_m60 = _fp2;
    sub_004122B0(frame - 0x58, frame - 0x64);
    v_m50 = _fp0;
    _fp1 = v_m5C;
    v_m4C = _fp1;
    _fp2 = v_m58;
    v_m48 = _fp2;
    v_m3C = _fp2;
    v_m40 = _fp1;
    _fp3 = v_m54;
    v_m38 = _fp3;
    _fp4 = v_m74;
    v_m30 = _fp4;
    _fp5 = v_m70;
    v_m2C = _fp5;
    _fp6 = v_m6C;
    v_m28 = _fp6;
    _fp7 = 0.0;
    v_m24 = _fp7;
    v_m34 = _fp7;
    v_m44 = _fp7;
    _fp8 = 1.0;
    v_m14 = _fp8;
    _fp9 = gmem<uint32_t>(in_esi);
    v_m20 = _fp9;
    _fp10 = field<uint32_t>(in_esi, 0x4);
    v_m1C = _fp10;
    _fp11 = field<uint32_t>(in_esi, 0x8);
    v_m18 = _fp11;
    sub_00690940(frame - 0x4C, frame - 0x4C, 0);
    return sub_008C68A1(g_00A57ABC);
}
// 0x00677420 - clAbnmlMagicBall__helper_00677420
// symbol-map: class clAbnmlMagicBall, likely, thiscall, 8 args
// helper used only by clAbnmlMagicBall methods (1/1 named callers)
// @lift 00677420
// @this ecx
// @branches 10
// @indirect 10
// @calls 00830CA0, 008C6920, 00836CD0
uint32_t sub_00677420(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t __of__ = guest_undefined();
    uint32_t r60;
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t r64;
    uint32_t edi_unk = guest_undefined();
    uint32_t r68;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint64_t _p = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    (void)a1;
    g_exceptionList = frame - 12;
    if (field<uint32_t>(a0, 0x4) == 0) {
        r60 = sub_00830CA0((0 - (__of__ & 0xFF) | _p) + 4, 0 - (field<uint32_t>(a0, 0x4) < 0 & 0xFF) | (0 - (__of__ & 0xFF) | _p) + 4);
        a0 = r60;
        v_m8 = 0;
        if (r60 != 0) {
            gmem<uint32_t>(eax_unk) = 1;
            sub_008C6920(0, eax_unk + 4, 0x144, 1, 0x836AD0, 0x836B40);
        }
        field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
        field<uint32_t>(a0, 0x4) = ecx_unk;
        if (field<uint8_t>(ebp_unk, 0xc) == 0) {
            sub_00836CD0();
        } else {
            invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 12), gmem<uint32_t>(self));
        }
        field<uint32_t>(a0, 0x3c) = 1;
        ++g_00EAF02C;
        r64 = malloc(0 - (__of__ & 0xFF) | _p, 0 - (__of__ & 0xFF) | _p);
        if (r64 == 0) {
            ChangeDisplaySettingsW(eax_unk, eax_unk);
            sprintf(0xEAB8A0, 0xA10178, 0 - (__of__ & 0xFF) | _p, g_00EAF02C);
            MessageBoxA(edi_unk, 0xEAB8A0, 0xA10168, 0x51000);
        }
        ++g_00EAF02C;
        field<uint32_t>(a0, 0x38) = edi_unk;
        r68 = malloc(0 - (__of__ & 0xFF) | _p, 0 - (__of__ & 0xFF) | _p);
        if (r68 == 0) {
            ChangeDisplaySettingsW(eax_unk, eax_unk);
            sprintf(0xEAB8A0, 0xA10178, 0 - (__of__ & 0xFF) | _p, g_00EAF02C);
            MessageBoxA(edi_unk, 0xEAB8A0, 0xA10168, 0x51000);
        }
        field<uint32_t>(a0, 0x34) = edi_unk;
        if (field<uint32_t>(a0, 0x3c) > 0) {
            do {
                gmem<uint32_t>(field<uint32_t>(a0, 0x38) + eax_unk * 8 + 4) = eax_unk;
                gmem<uint32_t>(field<uint32_t>(a0, 0x38) + eax_unk * 8) = gmem<uint32_t>(eax_unk * 4 + 0xA90ACC);
                gmem<uint32_t>(field<uint32_t>(a0, 0x34) + eax_unk * 4) = field<uint32_t>(a0, 0x4) + ecx_unk;
            } while (eax_unk + 1 < field<uint32_t>(a0, 0x3c));
        }
        if (field<uint8_t>(ebp_unk, 0xc) != 0) goto L_0067760B;
    }
    if (gmem<uint32_t>(gmem<uint32_t>(a0)) != 0) {
        invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(a0))) + 0x10C), 0, a0 + 0x34);
    }
    if (gmem<uint32_t>(gmem<uint32_t>(a0)) != 0) {
        gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(a0)) + 0x310) = 0;
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return guest_undefined();
    L_0067760B:;
}
// 0x006B21F0 - clAbnmlMagicBall__member_006B21F0
// symbol-map: class clAbnmlMagicBall, likely, cdecl
// member of clAbnmlMagicBall inferred from its field signature (no role recovered)
// @lift 006B21F0
// @branches 11
// @indirect 1
// @calls 00410140, 00410120
uint32_t clAbnmlMagicBall__member_006B21F0(uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    double _fp0;
    double _fp1;
    double _fp3;
    double _fp4;
    double _fp2;
    double _fp5;
    uint32_t esi_unk = guest_undefined();
    uint32_t r10;
    uint32_t r11;
    uint32_t esp_after_call11 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t fpu_top = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0;
    uint32_t v_m8;
    (void)in_esi;
    (void)a1;
    if ((field<uint32_t>(field<uint32_t>(in_edi, 0x8), 0x810) & 0x600) != 0) {
        if ((field<uint32_t>(field<uint32_t>(in_edi, 0x8), 0x9e4) & 0x2000) == 0) goto L_006B223F;
        if ((field<uint32_t>(field<uint32_t>(in_edi, 0x150), 0x810) & 0x600) == 0) goto L_006B223F;
        if ((field<uint32_t>(field<uint32_t>(in_edi, 0x150), 0x9e4) & 0x2000) == 0) goto L_006B223F;
        if ((field<uint32_t>(field<uint32_t>(in_edi, 0x8), 0x810) & 0x200) != 0) goto L_006B223F;
    }
    _fp0 = 0.0;
    v_m8 = _fp0;
    if (field<uint32_t>(g_00EAEE80, 0x38) != 0) {
        if ((int32_t)field<uint32_t>(field<uint32_t>(g_00EAEE80, 0x38), 0xc) > 3) {
            L_006B225A:;
            if (field<uint8_t>(in_edi, 0x68) != 0) goto L_006B22B3;
        }
        if (esi_unk != 0) {
            r10 = invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EAEE90) + 0x20));
            r11 = sub_00410140(r10 + 0x354, esi_unk + 0x354);
            _fp0 = field<uint32_t>(r11, 0x4);
            _fp1 = gmem<uint32_t>(r11);
            _fp2 = field<uint32_t>(r11, 0x8);
            _fp3 = _fp1;
            _fp1 = _fp1 * _fp3;
            _fp4 = _fp0;
            _fp0 = _fp0 * _fp4;
            _fp0 = _fp0 + _fp1;
            _fp2 = _fp2 * _fp2;
            _fp0 = _fp0 + _fp2;
            v_m8 = _fp0;
            _fp5 = _fp0;
            gmem<uint32_t>(esp_after_call11 + -4) = f2u(_fp5);
            sub_00410120(ecx_clobber);
            _ft0 = fpu_top;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            v_m8 = _fp0;
        }
    return guest_undefined();
    }
    if (field<uint32_t>(g_00EAEE80, 0x44) == 0) goto L_006B2260;
    if ((uint8_t)(g_00EAEE80 & 0xFFFFFF00 | field<uint32_t>(g_00EAEE80, 0x44) == field<uint32_t>(g_00EAEE80, 0x3c) & 0xFF) != 0) goto L_006B225A;
    goto L_006B2260;
    L_006B223F:;
    L_006B2260:;
    L_006B22B3:;
}
// 0x007D1790 - clAbnmlMagicBall__state_update
// symbol-map: class clAbnmlMagicBall, likely
// integrates the magic-ball state: 0x18 substeps of velocity/position with plane collision and
//   damping against the 0xEAFDDC world vectors, writing the pose at +0xE0..+0xF8
// @lift 007D1790
// @branches 7
// @indirect 0
// @calls 0040F960, 0040F9C0, 00433D40, 00410140, 00433D20
uint32_t clAbnmlMagicBall__state_update(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t t142;
    uint32_t ebx_unk = guest_undefined();
    uint32_t t148;
    uint32_t t146;
    uint32_t t150;
    uint32_t t151;
    uint32_t t152;
    uint32_t t149;
    uint32_t esp_unk = guest_undefined();
    uint32_t esp_after_call43 = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t ecx_clobber = guest_undefined();
    uint32_t r153;
    uint32_t r154;
    uint32_t r155;
    uint32_t r156;
    uint32_t t159;
    uint32_t t157;
    uint32_t v_m1C_unk = guest_undefined();
    uint32_t v_m18_unk = guest_undefined();
    uint32_t fpu_sw;
    uint32_t v_mC_unk = guest_undefined();
    uint32_t t161;
    uint32_t v_m10_unk = guest_undefined();
    uint32_t t162;
    uint32_t v_m8_unk = guest_undefined();
    uint32_t __pf__ = guest_undefined();
    uint32_t r163;
    uint32_t r164;
    uint32_t r165;
    uint32_t esp_after_call49 = guest_undefined();
    uint32_t r166;
    uint32_t r167;
    uint32_t t168;
    uint32_t t170;
    uint32_t esp_after_call51 = guest_undefined();
    uint32_t r171;
    uint32_t r172;
    uint32_t r173;
    uint32_t t174;
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t r177;
    uint32_t r178;
    uint32_t v_m20_unk = guest_undefined();
    uint32_t v_m28_unk = guest_undefined();
    uint32_t t180;
    uint32_t t181;
    uint32_t t182;
    uint32_t t183;
    uint32_t t184;
    uint32_t v_m28;
    uint32_t v_m20;
    uint32_t v_m1C;
    uint32_t v_m18;
    uint32_t v_m10;
    uint32_t v_mC;
    uint32_t v_m8;
    uint32_t v_m2C;
    uint32_t v_m34;
    uint32_t v_m30;
    uint32_t v_m14;
    uint32_t v_m24;
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp4;
    double _fp3;
    double _fp5;
    (void)in_ebx;
    (void)in_esi;
    (void)a3;
    if (field<uint8_t>(in_edi, 0xd8) != 0) {
        field<uint32_t>(in_edi, 0xe0) = field<uint32_t>(in_edi, 0x40);
        field<uint32_t>(in_edi, 0xe4) = field<uint32_t>(in_edi, 0x44);
        field<uint32_t>(in_edi, 0xe8) = field<uint32_t>(in_edi, 0x48);
        t142 = field<uint32_t>(in_edi, 0x4c);
        field<uint32_t>(in_edi, 0xec) = field<uint32_t>(in_edi, 0x4c);
        field<uint32_t>(in_edi, 0xf0) = field<uint32_t>(in_edi, 0x50);
        field<uint32_t>(in_edi, 0xf4) = field<uint32_t>(in_edi, 0x54);
        field<uint8_t>(in_edi, 0xf8) = (uint8_t)(t142 & 0xFFFFFF00 | field<uint8_t>(in_edi, 0xd9) & 0xFF);
        v_m28 = 0x18;
        do {
            t146 = field<uint32_t>(in_edi, 0xe8);
            t148 = field<uint32_t>(in_edi, 0xe4);
            t149 = ebx_unk & 0xFFFFFF00 | field<uint8_t>(in_edi, 0xf8) & 0xFF;
            v_m20 = field<uint32_t>(in_edi, 0xe0);
            t150 = field<uint32_t>(in_edi, 0xec);
            v_m1C = t148;
            t151 = field<uint32_t>(in_edi, 0xf0);
            v_m18 = t146;
            t152 = field<uint32_t>(in_edi, 0xf4);
            v_m10 = t150;
            v_mC = t151;
            v_m8 = t152;
            if ((uint8_t)t149 == 0) {
                _fp0 = g_00992264;
                gmem<uint32_t>(esp_unk - 8 + 4) = f2u(_fp0);
                _fp1 = g_00A177CC;
                gmem<uint32_t>(esp_unk - 8) = f2u(_fp1);
                r153 = sub_0040F960(0xEAFDF4);
                _fp0 = g_0098BE38;
                gmem<uint32_t>(esp_after_call43 + -4) = f2u(_fp0);
                r154 = sub_0040F960(frame - 12, ecx_clobber);
                r155 = sub_0040F9C0(r153, r154);
                r156 = sub_00433D40(r155);
                t157 = field<uint32_t>(r156, 0x8);
                t159 = field<uint32_t>(r156, 0x4);
                v_m10 = gmem<uint32_t>(r156);
                _fp0 = gmem<uint32_t>(r156);
                _fp0 = _fp0 + field<uint32_t>(in_edi, 0xe0);
                v_mC = t159;
                v_m8 = t157;
                v_m20 = _fp0;
                _fp1 = v_m1C_unk;
                _fp1 = _fp1 + t159;
                v_m1C = _fp1;
                _fp2 = t157;
                _fp2 = _fp2 + v_m18_unk;
                v_m18 = _fp2;
                _fp3 = _fp0;
                _fp4 = u2f(g_00EAF000);
                fpu_sw = fcompare(_fp4, _fp3);
                if (((uint8_t)((t157 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_007D1B3D;
            } else {
                _fp0 = v_mC_unk;
                _fp0 = _fp0 - g_00A180C8;
                t161 = field<uint32_t>(in_edi, 0xe0);
                t162 = field<uint32_t>(in_edi, 0xe4);
                v_m2C = field<uint32_t>(in_edi, 0xe8);
                v_mC = _fp0;
                v_m34 = t161;
                _fp1 = v_m10_unk;
                v_m30 = t162;
                _fp1 = _fp1 + field<uint32_t>(in_edi, 0xe0);
                v_m20 = _fp1;
                _fp2 = v_m1C_unk;
                _fp2 = _fp2 + _fp0;
                v_m1C = _fp2;
                _fp3 = v_m8_unk;
                _fp3 = _fp3 + v_m18_unk;
                v_m18 = _fp3;
                _fp4 = _fp1;
                _fp5 = u2f(g_00EAF000);
                fpu_sw = fcompare(_fp5, _fp4);
                if (__pf__) goto L_007D1B3D;
                r163 = sub_00410140(0xEAFDE8, frame - 0x1C);
                _fp0 = field<uint32_t>(r163, 0x4);
                _fp0 = _fp0 * u2f(g_00EAFDE0);
                _fp1 = gmem<uint32_t>(r163);
                _fp1 = _fp1 * u2f(g_00EAFDDC);
                _fp0 = _fp0 + _fp1;
                _fp2 = field<uint32_t>(r163, 0x8);
                _fp2 = _fp2 * u2f(g_00EAFDE4);
                _fp0 = _fp0 + _fp2;
                v_m14 = _fp0;
                _fp3 = _fp0;
                fpu_sw = fcompare(_fp3, g_00946774);
                if (__pf__) goto L_007D1B3D;
                r164 = sub_00410140(0xEAFDE8, frame - 0x30);
                _fp0 = field<uint32_t>(r164, 0x4);
                _fp0 = _fp0 * u2f(g_00EAFDE0);
                _fp1 = gmem<uint32_t>(r164);
                _fp1 = _fp1 * u2f(g_00EAFDDC);
                _fp0 = _fp0 + _fp1;
                _fp2 = field<uint32_t>(r164, 0x8);
                _fp2 = _fp2 * u2f(g_00EAFDE4);
                _fp0 = _fp0 + _fp2;
                v_m14 = _fp0;
                r165 = sub_00410140(0xEAFDE8, frame - 0x1C);
                _fp1 = field<uint32_t>(r165, 0x4);
                _fp1 = _fp1 * u2f(g_00EAFDE0);
                _fp2 = gmem<uint32_t>(r165);
                _fp2 = _fp2 * u2f(g_00EAFDDC);
                _fp1 = _fp1 + _fp2;
                _fp3 = field<uint32_t>(r165, 0x8);
                _fp3 = _fp3 * u2f(g_00EAFDE4);
                _fp1 = _fp1 + _fp3;
                v_m14 = _fp1;
                _fp4 = _fp1;
                _fp4 = _fp0 - _fp4;
                v_m14 = _fp4;
                _fp0 = _fp0 / _fp4;
                v_m14 = _fp0;
                _fp5 = _fp0;
                gmem<uint32_t>(esp_after_call49 + -4) = f2u(_fp5);
                r166 = sub_0040F960(frame - 12, ecx_clobber);
                r167 = sub_0040F9C0(r166, frame - 0x30);
                _fp0 = v_m10_unk;
                _fp0 = _fp0 * u2f(g_00EAFDDC);
                _fp1 = u2f(g_00EAFDE0);
                _fp1 = _fp1 * _fp0;
                t168 = field<uint32_t>(r167, 0x4);
                v_m20 = gmem<uint32_t>(r167);
                _fp0 = _fp0 + _fp1;
                t170 = field<uint32_t>(r167, 0x8);
                v_m1C = t168;
                _fp2 = u2f(g_00EAFDE4);
                _fp2 = _fp2 * v_m8_unk;
                v_m18 = t170;
                _fp0 = _fp0 + _fp2;
                v_m24 = _fp0;
                _fp3 = _fp0;
                gmem<uint32_t>(esp_after_call51 - 8 + 4) = f2u(_fp3);
                _fp4 = g_00948D5C;
                gmem<uint32_t>(esp_after_call51 - 8) = f2u(_fp4);
                r171 = sub_00433D20(0xEAFDDC);
                r172 = sub_0040F960(r171);
                r173 = sub_00410140(r172, frame - 12);
                t174 = field<uint32_t>(r173, 0x4);
                v_m10 = gmem<uint32_t>(r173);
                v_mC = t174;
                _fp0 = gmem<uint32_t>(r173);
                _fp0 = _fp0 * g_00A180C0;
                v_m8 = field<uint32_t>(r173, 0x8);
                v_m10 = _fp0;
                _fp1 = t174;
                fpu_sw = fcompare(_fp1, g_00A180C8);
                if (!__pf__) {
                    _ft0 = _ft0 + 7 & 7;
                    _fp2 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    _fp0 = _fp0 * u2f(g_00EAFDDC);
                    _fp1 = u2f(g_00EAFDE0);
                    _fp2 = _fp2 * _fp1;
                    _fp2 = _fp2 + _fp0;
                    _fp3 = u2f(g_00EAFDE4);
                    _fp3 = _fp3 * v_m8_unk;
                    _fp2 = _fp2 + _fp3;
                    v_m24 = _fp2;
                    _fp4 = _fp2;
                    gmem<uint32_t>(esp_unk) = f2u(_fp4);
                    r177 = sub_0040F960(0xEAFDDC);
                    _fp0 = _fp0 - gmem<uint32_t>(r177);
                    v_m10 = _fp0;
                    _fp1 = v_mC_unk;
                    _fp1 = _fp1 - field<uint32_t>(r177, 0x4);
                    v_mC = _fp1;
                    _fp2 = v_m8_unk;
                    _fp2 = _fp2 - field<uint32_t>(r177, 0x8);
                    v_m8 = _fp2;
                    goto L_007D1B3D;
                }
                _ft0 = _ft0 + 7 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp1 = _fp0;
                _fp2 = 1.0;
                _fp1 = _fp2 - _fp1;
                v_m24 = _fp1;
                _fp3 = _fp1;
                gmem<uint32_t>(esp_unk) = f2u(_fp3);
                r178 = sub_0040F960(frame - 12);
                _fp0 = gmem<uint32_t>(r178);
                _fp0 = _fp0 + v_m20_unk;
                v_m20 = _fp0;
                _fp1 = field<uint32_t>(r178, 0x4);
                _fp1 = _fp1 + v_m1C_unk;
                v_m1C = _fp1;
                _fp2 = field<uint32_t>(r178, 0x8);
                _fp2 = _fp2 + v_m18_unk;
                v_m18 = _fp2;
            }
            v_m28 = v_m28_unk - 1;
            t180 = v_m1C_unk;
            t181 = v_m18_unk;
            field<uint32_t>(in_edi, 0xe0) = v_m20_unk;
            t182 = v_m10_unk;
            field<uint32_t>(in_edi, 0xe4) = t180;
            t183 = v_mC_unk;
            field<uint32_t>(in_edi, 0xe8) = t181;
            t184 = v_m8_unk;
            field<uint32_t>(in_edi, 0xec) = t182;
            field<uint32_t>(in_edi, 0xf0) = t183;
            field<uint32_t>(in_edi, 0xf4) = t184;
            field<uint8_t>(in_edi, 0xf8) = (uint8_t)ebx_unk;
        } while (v_m28_unk - 1 != 0);
    }
    return guest_undefined();
    L_007D1B3D:;
}
    }
}
