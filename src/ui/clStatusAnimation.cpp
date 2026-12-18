// ---------------------------------------------------------------------------
// clStatusAnimation.cpp - reconstructed runtime sources, group "clStatusAnimation" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clStatusAnimation.h"
namespace mkdx {
    namespace ui {
// 0x007B21F0 - clStatusAnimation__dtor_delete_009FB100
// @lift 007B21F0
// @this ecx
// @branches 1
// @indirect 0
// @calls 007B2220
uint32_t clStatusAnimation__dtor_delete_009FB100(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007B2220(self, guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007B2220 - clStatusAnimation__vtable_init_007B2220
// @lift 007B2220
// @this ecx
// @branches 0
// @indirect 0
// @calls 00606C50, 0060D900, 00402CD0
uint32_t sub_007B2220(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t r12;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)a4;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0x9FB100;
    v_m8 = 3;
    sub_00606C50(a0 + 0xB4, g_00A57ABC ^ frame, in_esi, g_exceptionList, 0x9113DF, 0xFFFFFFFF, a1);
    v_m8 = 2;
    sub_00606C50(a0 + 0xAC);
    v_m8 = 1;
    sub_00606C50(a0 + 0xA4);
    v_m8 = 0;
    sub_00606C50(a0 + 0x9C);
    a0 = 0x9DAB14;
    v_m8 = 4;
    sub_0060D900(a0 + 0x84);
    v_m8 = 0xFFFFFFFF;
    r12 = sub_00402CD0(a0 + 12);
    g_exceptionList = v_m10;
    return r12;
}
// 0x007B2740 - clStatusAnimation__vslot2_009FB100
// @lift 007B2740
// @this ecx
// @branches 5
// @indirect 0
uint32_t clStatusAnimation__vslot2_009FB100(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r13;
    uint32_t r14;
    uint32_t r15;
    uint32_t r16;
    uint32_t eax_unk = guest_undefined();
    (void)in_esi;
    if (field<uint8_t>(self, 0x80) == 0) goto L_007B2794;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x9c), 0x4);
    r13 = invoke(_ct);
    if ((uint8_t)r13 == 0) goto L_007B2794;
    _ct = field<uint32_t>(field<uint32_t>(self, 0xa4), 0x4);
    r14 = invoke(_ct);
    if ((uint8_t)r14 == 0) goto L_007B2794;
    _ct = field<uint32_t>(field<uint32_t>(self, 0xac), 0x4);
    r15 = invoke(_ct);
    if ((uint8_t)r15 == 0) goto L_007B2794;
    _ct = field<uint32_t>(field<uint32_t>(self, 0xb4), 0x4);
    r16 = invoke(_ct);
    if ((uint8_t)r16 != 0) {
        return eax_unk & 0xFFFFFF00 | 1;
    }
    return eax_unk & 0xFFFFFF00;
    L_007B2794:;
}
// 0x007B27A0 - clStatusAnimation__dtor_009FB100
// @lift 007B27A0
// @this ecx
// @branches 46
// @indirect 0
// @calls 004032E0, 007BF870, 0071D870, 008C68A1
uint32_t clStatusAnimation__dtor_009FB100(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_after_call112 = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t t317;
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t _ct;
    uint32_t r318;
    uint32_t r320;
    uint32_t eax_unk = guest_undefined();
    uint32_t t322;
    uint32_t esp_after_call118 = guest_undefined();
    uint32_t t326;
    uint32_t ecx_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t esp_after_call119 = guest_undefined();
    uint32_t esp_after_call120 = guest_undefined();
    uint32_t t330;
    uint32_t r331;
    uint32_t r333;
    uint32_t esp_after_call123 = guest_undefined();
    uint32_t r334;
    uint32_t t336;
    uint32_t t339;
    uint32_t t340;
    uint32_t t341;
    uint32_t t342;
    uint32_t edi_unk = guest_undefined();
    uint32_t t345;
    uint32_t t346;
    uint32_t t347;
    uint32_t t344;
    uint32_t t348;
    uint32_t r349;
    uint32_t esp_after_call127 = guest_undefined();
    uint32_t t352;
    uint32_t t350;
    uint32_t t353;
    uint32_t t354;
    uint32_t t355;
    uint32_t t356;
    uint32_t t357;
    uint32_t t359;
    uint32_t t358;
    uint32_t r360;
    uint32_t esp_after_call128 = guest_undefined();
    uint32_t t363;
    uint32_t t361;
    uint32_t t364;
    uint32_t t365;
    uint32_t t366;
    uint32_t r367;
    uint32_t edx_clobber = guest_undefined();
    uint32_t r368;
    uint32_t r369;
    uint32_t t377;
    uint32_t t379;
    uint32_t esi_unk = guest_undefined();
    uint32_t r381;
    uint32_t esp_after_call138 = guest_undefined();
    uint32_t t384;
    uint32_t t382;
    uint32_t t383;
    uint32_t t385;
    uint32_t t386;
    uint32_t t387;
    uint32_t t391;
    uint32_t t390;
    uint32_t t393;
    uint32_t t392;
    uint32_t r396;
    uint32_t esp_after_call139 = guest_undefined();
    uint32_t t398;
    uint32_t t397;
    uint32_t t400;
    uint32_t t401;
    uint32_t t402;
    uint32_t t404;
    uint32_t t405;
    uint32_t esp_after_call140 = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t r411;
    uint32_t r414;
    uint32_t r415;
    uint32_t esp_after_call0 = guest_undefined();
    double _fp0;
    double _fp1;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x84 + 0x80) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x84;
    gmem<uint32_t>(esp_after_call112 + -12 + 0x34) = self;
    if (field<uint8_t>(self, 0x80) != 0) {
        t317 = field<uint32_t>(self, 0x64c);
        field<uint32_t>(esp_unk, 0x30) = field<uint32_t>(self, 0x64c);
        if (t317 != 0xFFFFFFFF) {
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x18);
            r318 = invoke(_ct, 0x7F7116A8);
            if (r318 == 1) {
                _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
                invoke(_ct, 0x7F7116A8, 2);
            }
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x18);
            r320 = invoke(_ct, 0x55DD5C43);
            if (r320 == 2) {
                _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
                invoke(_ct, 0x55DD5C43, 1);
            }
            t322 = eax_unk & 0xFFFFFF00 | field<uint8_t>(self, 0x649) & 0xFF;
            field<uint8_t>(esp_unk, 0x17) = (uint8_t)(eax_unk & 0xFFFFFF00 | field<uint8_t>(self, 0x649) & 0xFF);
            if ((uint8_t)t322 != 0) goto L_007B299D;
            if (gmem<uint32_t>(field<uint32_t>(esp_unk, 0x30) * 4 + 0x98F618) != 0xFFFFFFFF) {
                sub_004032E0(field<uint32_t>(field<uint32_t>(self, 0xb4), 0x40), g_00A784E8, field<uint32_t>(field<uint32_t>(self, 0xb4), 0x40) + (gmem<uint32_t>(field<uint32_t>(esp_unk, 0x30) * 4 + 0x98F618) + gmem<uint32_t>(field<uint32_t>(esp_unk, 0x30) * 4 + 0x98F618) * 4) * 4);
            }
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, g_00A9C860, 1);
            t326 = gmem<uint32_t>(esp_after_call118 + 0x30) * 8 + 2;
            gmem<uint32_t>(esp_after_call118 + 0x2C) = 0;
            gmem<uint32_t>(esp_after_call118 + 0x10) = 1;
            gmem<uint32_t>(esp_after_call118 + 0xC) = t326;
            L_007B28A7:;
            if (gmem<uint8_t>(field<uint32_t>(esp_unk, 0xc) + g_00EAEE5C * 1 + 0x5D0) == 0) goto L_007B2945;
            do {
                if (gmem<uint32_t>(ecx_unk) == field<uint32_t>(esp_unk, 0x30)) {
                    if (field<uint32_t>(ecx_unk, 0x4) == field<uint32_t>(esp_unk, 0x10)) goto L_007B28E5;
                }
            } while (ecx_unk + 0x24 < 0x98EAC0);
            goto L_007B2945;
            L_007B28E5:;
            if (eax_unk != 0xFFFFFFFF) {
                sub_004032E0(field<uint32_t>(field<uint32_t>(self, 0xb4), 0x40) + (gmem<uint32_t>((eax_unk + eax_unk * 8) * 4 + 0x98F190) + gmem<uint32_t>((eax_unk + eax_unk * 8) * 4 + 0x98F190) * 4) * 4, gmem<uint32_t>(ebx_unk * 4 + 0xA784EC), field<uint32_t>(field<uint32_t>(self, 0xb4), 0x40) + (gmem<uint32_t>((eax_unk + eax_unk * 8) * 4 + 0x98F190) + gmem<uint32_t>((eax_unk + eax_unk * 8) * 4 + 0x98F190) * 4) * 4);
                _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
                invoke(_ct, gmem<uint32_t>(gmem<uint32_t>(esp_after_call119 + 0x2C) * 4 + 0xA9C864), gmem<uint8_t>(gmem<uint32_t>(esp_after_call119 + 0xC) + g_00EAEE5C * 1 + 0x5D1) == 0 & 0xFF);
                gmem<uint32_t>(esp_after_call120 + 0x2C) = gmem<uint32_t>(esp_after_call119 + 0x2C) + 1;
            }
            t330 = field<uint32_t>(esp_unk, 0x10);
            field<uint32_t>(esp_unk, 0xc) += 2;
            field<uint32_t>(esp_unk, 0x10) = t330 + 1;
            if ((int32_t)(t330 + 1) < 4) goto L_007B28A7;
            if ((int32_t)ebx_unk > 0) {
                _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x18);
                r331 = invoke(_ct, 0x85FE8D01);
                if (r331 != 1) {
                    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
                    invoke(_ct, 0x85FE8D01, 1);
                }
                _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
                r333 = invoke(_ct, 0x5EB9C910, ebx_unk);
                if ((uint8_t)(r333 & 0xFFFFFF00 | gmem<uint8_t>(esp_after_call123 + 0x17) & 0xFF) == 0) goto L_007B29C5;
            }
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x18);
            r334 = invoke(_ct, 0x85FE8D01);
            if (r334 == 1) {
                _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
                invoke(_ct, 0x85FE8D01, 0);
                goto L_007B29C7;
            }
            L_007B29C7:;
            if (field<uint8_t>(self, 0x649) == 0) {
                field<uint32_t>(esp_unk, 0x54) = 2;
                field<uint32_t>(esp_unk, 0x60) = 2;
                field<uint32_t>(esp_unk, 0x6c) = 2;
                field<uint32_t>(esp_unk, 0x84) = 2;
                t336 = field<uint32_t>(esp_unk, 0x30);
                field<uint32_t>(esp_unk, 0x44) = 3;
                field<uint32_t>(esp_unk, 0x48) = 3;
                field<uint32_t>(esp_unk, 0x58) = 3;
                field<uint32_t>(esp_unk, 0x64) = 3;
                field<uint32_t>(esp_unk, 0x68) = 3;
                field<uint32_t>(esp_unk, 0x40) = 1;
                field<uint32_t>(esp_unk, 0x4c) = 1;
                field<uint32_t>(esp_unk, 0x5c) = 1;
                field<uint32_t>(esp_unk, 0x74) = 4;
                field<uint32_t>(esp_unk, 0x78) = 4;
                field<uint32_t>(esp_unk, 0x80) = 4;
                field<uint32_t>(esp_unk, 0x38) = 0;
                field<uint32_t>(esp_unk, 0x3c) = 0;
                field<uint32_t>(esp_unk, 0x50) = 0;
                field<uint32_t>(esp_unk, 0x70) = 0;
                field<uint32_t>(esp_unk, 0x7c) = 0;
                t339 = (gmem<uint32_t>(esp_unk + t336 * 4 + 0x38) + gmem<uint32_t>(esp_unk + t336 * 4 + 0x38) * 2) * 4 + 0x98F3F8;
                field<uint32_t>(esp_unk, 0x10) = (gmem<uint32_t>(esp_unk + t336 * 4 + 0x38) + gmem<uint32_t>(esp_unk + t336 * 4 + 0x38) * 2) * 4 + 0x98F3F8;
                t340 = gmem<uint32_t>(t339);
                field<uint32_t>(esp_unk, 0xc) = self + 0x8C;
                field<uint32_t>(esp_unk, 0x2c) = t340;
                field<uint32_t>(self, 0x8c) = t340;
                goto L_007B2A94;
                L_007B2A73:;
                t341 = field<uint32_t>(esp_unk, 0x10);
                t342 = field<uint32_t>(esp_unk, 0xc);
                field<uint32_t>(esp_unk, 0x2c) = field<uint32_t>(esp_unk, 0x10);
                t342 = t341;
                goto L_007B2A94;
                do {
                    L_007B2A94:;
                    if ((int32_t)ebx_unk < (int32_t)ecx_unk) {
                    }
                    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
                    invoke(_ct, eax_unk);
                } while (ebx_unk + 1 < 6);
                field<uint32_t>(esp_unk, 0x10) += 4;
                field<uint32_t>(esp_unk, 0xc) += 4;
                if ((int32_t)edi_unk < 0xA9C860) goto L_007B2A73;
            }
            t344 = field<uint32_t>(esp_unk, 0x30);
            t345 = field<uint32_t>(edi_unk, 0x9c);
            field<uint32_t>(esp_unk, 0x1c) = _fp0;
            t346 = field<uint32_t>(edi_unk, 0x14);
            field<uint32_t>(esp_unk, 0x20) = _fp0;
            t347 = field<uint32_t>(t345, 0x40);
            t348 = field<uint32_t>(t346, 0x70);
            field<uint32_t>(esp_unk, 0x24) = _fp1;
            field<uint32_t>(esp_unk, 0x28) = _fp1;
            field<uint32_t>(esp_unk, 0x18) = t347 + (t344 + t344 * 4) * 4;
            if (t348 != 0) {
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _ct = gmem<uint32_t>(gmem<uint32_t>(ebx_unk) + 0x24);
                r349 = invoke(_ct, 0x9FB0BC);
                t350 = field<uint32_t>(ebx_unk, 0x1c) + (r349 + r349 * 4) * 4;
                t352 = gmem<uint32_t>(esp_after_call127 + 0x1C);
                gmem<uint32_t>(field<uint32_t>(ebx_unk, 0x1c) + (r349 + r349 * 4) * 4) = gmem<uint32_t>(esp_after_call127 + 0x18);
                t353 = gmem<uint32_t>(esp_after_call127 + 0x20);
                field<uint32_t>(t350, 0x4) = t352;
                t354 = gmem<uint32_t>(esp_after_call127 + 0x24);
                field<uint32_t>(t350, 0x8) = t353;
                t355 = gmem<uint32_t>(esp_after_call127 + 0x28);
                field<uint32_t>(t350, 0xc) = t354;
                field<uint32_t>(t350, 0x10) = t355;
            }
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            t356 = field<uint32_t>(edi_unk, 0x14);
            t357 = field<uint32_t>(edi_unk, 0xac);
            field<uint32_t>(esp_unk, 0x1c) = _fp1;
            t358 = field<uint32_t>(t356, 0x70);
            field<uint32_t>(esp_unk, 0x20) = _fp1;
            t359 = field<uint32_t>(t357, 0x40);
            field<uint32_t>(esp_unk, 0x24) = _fp0;
            field<uint32_t>(esp_unk, 0x18) = t359;
            field<uint32_t>(esp_unk, 0x28) = _fp0;
            if (t358 != 0) {
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _ct = gmem<uint32_t>(gmem<uint32_t>(ebx_unk) + 0x24);
                r360 = invoke(_ct, 0x9FAF74);
                t361 = field<uint32_t>(ebx_unk, 0x1c) + (r360 + r360 * 4) * 4;
                t363 = gmem<uint32_t>(esp_after_call128 + 0x1C);
                gmem<uint32_t>(field<uint32_t>(ebx_unk, 0x1c) + (r360 + r360 * 4) * 4) = gmem<uint32_t>(esp_after_call128 + 0x18);
                t364 = gmem<uint32_t>(esp_after_call128 + 0x20);
                field<uint32_t>(t361, 0x4) = t363;
                t365 = gmem<uint32_t>(esp_after_call128 + 0x24);
                field<uint32_t>(t361, 0x8) = t364;
                t366 = gmem<uint32_t>(esp_after_call128 + 0x28);
                field<uint32_t>(t361, 0xc) = t365;
                field<uint32_t>(t361, 0x10) = t366;
            }
            if (field<uint32_t>(esp_unk, 0x30) == 0x12) {
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                r367 = _time64(0);
                r368 = sub_007BF870(g_00EAEE5C, 4, r367, edx_clobber);
                if ((uint8_t)r368 == 0) goto L_007B2C8E;
                if ((uint8_t)ebx_unk > 2) goto L_007B2C8E;
                if (g_00EAD0D0 != 0) goto L_007B2C8E;
                r369 = sub_0071D870();
                if ((int32_t)r369 >= 2) {
                    if (field<uint32_t>(g_00EAEE5C, 0x108) == 0xFFFFFFFF) goto L_007B2C8E;
                    if ((int32_t)field<uint32_t>(g_00EAEE5C, 0x108) <= 0) goto L_007B2C8E;
                }
                _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
                invoke(_ct, 0xB917CA0E, 4);
                _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
                invoke(_ct, 0xD193CC6E, 4);
                _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
                invoke(_ct, 0xC6BBCA7D, 3);
                _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
                invoke(_ct, 0xCC457CBC, 1);
                _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
                invoke(_ct, 0x3C5489EC, 2 - (uint8_t)ebx_unk);
                _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
                invoke(_ct, 0x86CDF97E, 1);
                L_007B2C8E:;
            }
            field<uint32_t>(edi_unk, 0x64c) = 0xFFFFFFFF;
        }
        if (field<uint32_t>(edi_unk, 0x650) != 0xFFFFFFFF) {
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            t377 = field<uint32_t>(edi_unk, 0x14);
            field<uint32_t>(esp_unk, 0x1c) = _fp1;
            t379 = field<uint32_t>(t377, 0x70);
            field<uint32_t>(esp_unk, 0x20) = _fp1;
            field<uint32_t>(esp_unk, 0x24) = _fp0;
            field<uint32_t>(esp_unk, 0x28) = _fp0;
            if (t379 != 0) {
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _ct = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
                r381 = invoke(_ct, 0x9FB0BC);
                t382 = field<uint32_t>(esi_unk, 0x1c) + (r381 + r381 * 4) * 4;
                t383 = gmem<uint32_t>(esp_after_call138 + 0x20);
                t384 = gmem<uint32_t>(esp_after_call138 + 0x1C);
                gmem<uint32_t>(field<uint32_t>(esi_unk, 0x1c) + (r381 + r381 * 4) * 4) = ebx_unk;
                field<uint32_t>(t382, 0x4) = t384;
                t385 = gmem<uint32_t>(esp_after_call138 + 0x24);
                field<uint32_t>(t382, 0x8) = t383;
                t386 = gmem<uint32_t>(esp_after_call138 + 0x28);
                field<uint32_t>(t382, 0xc) = t385;
                field<uint32_t>(t382, 0x10) = t386;
            }
            field<uint32_t>(edi_unk, 0x650) = 0xFFFFFFFF;
        }
        if (field<uint32_t>(edi_unk, 0x654) != 0xFFFFFFFF) {
            t387 = gmem<uint32_t>(edi_unk + (field<uint32_t>(edi_unk, 0x654) * 8 - field<uint32_t>(edi_unk, 0x654)) * 4 + 0xBC);
            field<uint32_t>(esp_unk, 0x2c) = edi_unk + (field<uint32_t>(edi_unk, 0x654) * 8 - field<uint32_t>(edi_unk, 0x654)) * 4 + 0xBC;
            if ((int32_t)t387 <= 0) goto L_007B2E97;
            if (gmem<uint8_t>(edi_unk + ebx_unk * 1 + 0x62C) != 0) {
                field<uint32_t>(esp_unk, 0xc) = 0;
                if ((int32_t)eax_unk > 0) {
                    field<uint32_t>(esp_unk, 0x10) = 0;
                    do {
                        if (gmem<uint32_t>(edi_unk + (ecx_unk + ebx_unk * 4 + 0x117) * 4) != 0xFFFFFFFF) {
                            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                            t390 = field<uint32_t>(field<uint32_t>(esp_unk, 0x10), 0xa784f8);
                            field<uint32_t>(esp_unk, 0x1c) = _fp1;
                            t391 = field<uint32_t>(edi_unk, 0x14);
                            field<uint32_t>(esp_unk, 0x20) = _fp1;
                            t392 = field<uint32_t>(t391, 0x70);
                            field<uint32_t>(esp_unk, 0x34) = t390;
                            field<uint32_t>(esp_unk, 0x24) = _fp0;
                            t393 = field<uint32_t>(edi_unk, 0xac);
                            field<uint32_t>(esp_unk, 0x28) = _fp0;
                            field<uint32_t>(esp_unk, 0x18) = field<uint32_t>(t393, 0x40) + (eax_unk + eax_unk * 4) * 4;
                            if (t392 != 0) {
                                _ct = gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24);
                                r396 = invoke(_ct, field<uint32_t>(esp_unk, 0x34));
                                t397 = field<uint32_t>(esi_unk, 0x1c) + (r396 + r396 * 4) * 4;
                                t398 = gmem<uint32_t>(esp_after_call139 + 0x1C);
                                gmem<uint32_t>(field<uint32_t>(esi_unk, 0x1c) + (r396 + r396 * 4) * 4) = gmem<uint32_t>(esp_after_call139 + 0x18);
                                t400 = gmem<uint32_t>(esp_after_call139 + 0x20);
                                field<uint32_t>(t397, 0x4) = t398;
                                t401 = gmem<uint32_t>(esp_after_call139 + 0x24);
                                field<uint32_t>(t397, 0x8) = t400;
                                t402 = gmem<uint32_t>(esp_after_call139 + 0x28);
                                field<uint32_t>(t397, 0xc) = t401;
                                field<uint32_t>(t397, 0x10) = t402;
                            }
                            if (ecx_unk != 0) goto L_007B2E18;
                            L_007B2E18:;
                            t404 = field<uint32_t>(edi_unk, 0x64);
                            t405 = field<uint32_t>(esp_unk, 0x10);
                            field<uint32_t>(esp_unk, 0x34) = ebx_unk;
                            _ct = field<uint32_t>(t404, 0x14);
                            invoke(_ct, field<uint32_t>(t405, 0xa9c870), (uint8_t)eax_unk == 0 & 0xFF);
                            gmem<uint32_t>(esp_after_call140 + 0x10) = t405 + 4;
                        }
                        field<uint32_t>(esp_unk, 0xc) = ecx_unk + 1;
                    } while ((int32_t)(ecx_unk + 1) < (int32_t)gmem<uint32_t>(edx_unk));
                }
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x64), 0x14);
                invoke(_ct, 0xF875B49A, gmem<uint32_t>(edi_unk + ebx_unk * 4 + 0x3E8) - 1);
                _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x64), 0x18);
                r411 = invoke(_ct, 0xF5D460A4);
                if (r411 != 0) goto L_007B2EAE;
                goto L_007B2E9F;
            }
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            L_007B2E9F:;
            _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x64), 0x14);
            invoke(_ct, 0xF5D460A4);
            L_007B2EAE:;
            if (gmem<uint32_t>(ebx_unk * 4 + 0x98F5A0) == 1) {
                goto L_007B2ED2;
            }
            if (gmem<uint32_t>(ebx_unk * 4 + 0x98F5A0) == 2) {
                goto L_007B2ED2;
            }
            if (gmem<uint32_t>(ebx_unk * 4 + 0x98F5A0) != 3) {
                L_007B2ED2:;
                _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x64), 0x14);
                invoke(_ct, 0xBA968015, ecx_unk);
                _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x64), 0x18);
                r414 = invoke(_ct, 0xA478838D);
                if (r414 != 0) {
                    if (eax_unk != 2) goto L_007B2F23;
                }
            } else {
                _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x64), 0x18);
                r415 = invoke(_ct, 0xA478838D);
                if (r415 != 1) goto L_007B2F23;
            }
            _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x64), 0x14);
            invoke(_ct, 0xA478838D);
            L_007B2F23:;
            field<uint32_t>(edi_unk, 0x654) = 0xFFFFFFFF;
    return sub_008C68A1(gmem<uint32_t>(esp_after_call0 + 12 + 0x80) ^ esp_after_call0 + 12);
        }
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    }
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x8c) ^ esp_after_call0 + 12);
    L_007B2945:;
    L_007B299D:;
    L_007B29C5:;
    L_007B2E97:;
}
    }
}
