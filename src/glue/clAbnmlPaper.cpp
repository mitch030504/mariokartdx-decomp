// ---------------------------------------------------------------------------
// clAbnmlPaper.cpp - reconstructed glue sources, group "clAbnmlPaper" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clAbnmlPaper.h"
#include "mkdx/glue/clAbnmlCndRubs.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00647370 - clAbnmlPaper__dtor_009BE1BC
// symbol-map: class clAbnmlPaper, confirmed, thiscall, 4 args
// vtable slot 0 of clAbnmlPaper (RTTI vftable 0x9be1bc)
// @lift 00647370
// @this ecx
// @branches 1
// @indirect 1
// @calls 006416E0
uint32_t clAbnmlPaper__dtor_009BE1BC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    gmem<uint32_t>(self) = 0x9BE1BC;
    sub_006416E0(self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x006473B0 - clAbnmlPaper__vslot2_009BE1BC
// symbol-map: class clAbnmlPaper, confirmed, stdcall, 4 args
// vtable slot 2 of clAbnmlPaper (RTTI vftable 0x9be1bc)
// @lift 006473B0
// @branches 5
// @indirect 1
// @calls 00641850, 0065E8F0, 00690760, 006696F0
uint32_t clAbnmlPaper__vslot2_009BE1BC(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t t20;
    uint32_t edi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t r23;
    uint32_t ebx_unk = guest_undefined();
    sub_00641850(a0, in_edi, in_esi, in_ebx, a3);
    t20 = field<uint32_t>(a0, 0xd0);
    field<uint32_t>(a0, 0x844) |= 4;
    if (t20 == 0) {
        if (field<uint32_t>(a0, 0xc3c) != 5) goto L_00647416;
        sub_0065E8F0(a0);
        if (gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(edi_unk, 0x4), 0xc) + field<uint32_t>(field<uint32_t>(field<uint32_t>(edi_unk, 0x4), 0xc), 0x8a4) * 4 + 0x894) + 0x108)) != 0) {
            invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x70), eax_unk);
            goto L_00647418;
        }
    }
    if (g_00EAEE68 != 0) {
        r23 = sub_00690760();
        if ((uint8_t)r23 != 0) goto L_00647451;
        sub_006696F0(field<uint32_t>(a0, 0xf8) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(a0, 0xf8), 0x348) & 0xFF, field<uint32_t>(a0, 0xf8), a0 + 0x6D8, ebx_unk, 1);
    }
    return guest_undefined();
    L_00647416:;
    L_00647418:;
    L_00647451:;
}
// 0x006474E0 - clAbnmlPaper__vslot12_009BE1BC
// symbol-map: class clAbnmlPaper, confirmed, thiscall, 8 args
// vtable slot 12 of clAbnmlPaper (RTTI vftable 0x9be1bc)
// @lift 006474E0
// @this ecx
// @branches 14
// @indirect 0
// @calls 00641FD0, 008F1BFA, 008F1C0C, 008F1C00, 008380C0, 005E3EB0, 00837FE0, 004188E0, 008C68A1
uint32_t clAbnmlPaper__vslot12_009BE1BC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_after_call42 = guest_undefined();
    uint32_t fpu_top = guest_undefined();
    uint32_t esp_after_call43 = guest_undefined();
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t esp_after_call44 = guest_undefined();
    uint32_t r74;
    uint32_t fpu_sw;
    uint32_t eax_unk = guest_undefined();
    uint32_t __pf__ = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t esp_after_call45 = guest_undefined();
    uint32_t esp_after_call46 = guest_undefined();
    uint32_t r76;
    uint32_t esp_after_call47 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t r78;
    uint32_t esp_after_call49 = guest_undefined();
    uint32_t esp_after_call50 = guest_undefined();
    uint32_t esp_after_call51 = guest_undefined();
    uint32_t r82;
    uint32_t esp_after_call52 = guest_undefined();
    uint32_t r81;
    uint32_t r83;
    uint32_t esp_after_call54 = guest_undefined();
    uint32_t __df__ = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t r84;
    uint32_t _cb = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t r90;
    uint32_t esp_after_call55 = guest_undefined();
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp4;
    double _fp5;
    double _fp6;
    double _fp7;
    double _fp8;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x1AC + 0x1A8) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x1AC;
    _fp0 = a0;
    gmem<uint32_t>(esp_after_call42 + -20) = f2u(_fp0);
    sub_00641FD0(self, self, a1, in_edi, in_esi, in_ebx, a4);
    _ft0 = fpu_top;
    _fp0 = g_00A17D04;
    gmem<uint32_t>(esp_after_call43 + 0x24) = f2u(_fp0);
    _fp1 = field<uint32_t>(self, 0xc);
    _fp1 = _fp1 * g_00A17730;
    gmem<uint64_t>(esp_after_call43 + 0x10) = _fp1;
    _fp1 = _fp1 / g_00A17910;
    gmem<uint32_t>(esp_after_call43 + 12) = f2u(_fp1);
    _fp2 = gmem<uint32_t>(esp_after_call43 + 12);
    r74 = sub_008F1BFA();
    _ft0 = _ft0 + 7 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    gmem<uint32_t>(esp_after_call44 + 12) = f2u(_fp0);
    _fp1 = gmem<uint32_t>(esp_after_call44 + 12);
    _fp1 = _fp1 * g_00A17CD8;
    _fp1 = _fp1 + g_00A18310;
    gmem<uint32_t>(esp_after_call44 + 0x28) = f2u(_fp1);
    _fp2 = g_00A17D04;
    gmem<uint32_t>(esp_after_call44 + 0x2C) = f2u(_fp2);
    _fp3 = 0.0;
    gmem<uint32_t>(esp_after_call44 + 0x168) = f2u(_fp3);
    gmem<uint32_t>(esp_after_call44 + 0x164) = f2u(_fp3);
    gmem<uint32_t>(esp_after_call44 + 0x160) = f2u(_fp3);
    gmem<uint32_t>(esp_after_call44 + 0x15C) = f2u(_fp3);
    gmem<uint32_t>(esp_after_call44 + 0x154) = f2u(_fp3);
    gmem<uint32_t>(esp_after_call44 + 0x150) = f2u(_fp3);
    gmem<uint32_t>(esp_after_call44 + 0x14C) = f2u(_fp3);
    gmem<uint32_t>(esp_after_call44 + 0x148) = f2u(_fp3);
    gmem<uint32_t>(esp_after_call44 + 0x140) = f2u(_fp3);
    gmem<uint32_t>(esp_after_call44 + 0x13C) = f2u(_fp3);
    gmem<uint32_t>(esp_after_call44 + 0x138) = f2u(_fp3);
    gmem<uint32_t>(esp_after_call44 + 0x134) = f2u(_fp3);
    _fp4 = 1.0;
    gmem<uint32_t>(esp_after_call44 + 0x16C) = f2u(_fp4);
    gmem<uint32_t>(esp_after_call44 + 0x158) = f2u(_fp4);
    gmem<uint32_t>(esp_after_call44 + 0x144) = f2u(_fp4);
    gmem<uint32_t>(esp_after_call44 + 0x130) = f2u(_fp4);
    _fp5 = field<uint32_t>(self, 0x14);
    _fp6 = g_00A177E0;
    _fp5 = _fp5 - _fp6;
    gmem<uint64_t>(esp_after_call44 + 0x18) = _fp5;
    _fp7 = field<uint32_t>(self, 0xc);
    fpu_sw = fcompare(_fp7, _fp5);
    if (((uint8_t)((r74 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
        _fp0 = field<uint32_t>(self, 0xc) - _fp0;
        _fp1 = _fp0 / _fp1;
        _fp2 = 0.0;
        fpu_sw = fcompare(_fp2, _fp1);
        _fp3 = 1.0;
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            _fp1 = _fp0;
            _fp1 = _fp2;
        } else {
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 2 & 7) * 4);
            _fp1 = _fp0;
            fpu_sw = fcompare(_fp1, _fp2);
            if (!__pf__) {
                _ft0 = _ft0 + 1 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp1 = _fp0;
                goto L_00647619;
            }
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        }
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(esp_unk, 0x18) = f2u(_fp0);
        _fp1 = field<uint32_t>(esp_unk, 0x18);
        _fp1 = _fp1 * g_00A17730;
        field<uint32_t>(esp_unk, 0xc) = f2u(_fp1);
        _fp2 = field<uint32_t>(esp_unk, 0xc);
        sub_008F1BFA();
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(esp_after_call45 + 12) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call45 + 12);
        _fp1 = _fp1 * g_00A17AE8;
        _fp2 = gmem<uint32_t>(esp_after_call45 + 0x18);
        _fp3 = g_00A17D80;
        _fp3 = _fp3 * _fp2;
        _fp1 = _fp1 - _fp3;
        _fp1 = _fp1 + g_00A17A98;
        gmem<uint32_t>(esp_after_call45 + 0x10) = f2u(_fp1);
        _fp4 = gmem<uint32_t>(esp_after_call45 + 0x10);
        gmem<uint32_t>(esp_after_call45 + 0x24) = f2u(_fp4);
        _fp5 = g_00A176E0;
        r76 = sub_008F1C0C();
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(esp_after_call46 + 12) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call46 + 12);
        _fp1 = _fp1 + _fp1;
        _fp2 = 1.0;
        fpu_sw = fcompare(_fp2, _fp1);
        if (((uint8_t)((r76 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp0 = _fp0 - _fp1;
            _fp2 = _fp1;
            _fp0 = _fp2 - _fp0;
        }
        _ft0 = _ft0 + 7 & 7;
        _fp2 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp4 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
        _fp0 = field<uint32_t>(esp_unk, 0x28);
        _fp1 = _fp0;
        _fp2 = _fp2 - _fp1;
        _fp3 = field<uint32_t>(esp_unk, 0x18);
        _fp2 = _fp2 * _fp3;
        _fp4 = _fp4 * g_00A179A8;
        _fp2 = _fp2 + _fp4;
        _fp0 = _fp0 + _fp2;
        field<uint32_t>(esp_unk, 0x28) = f2u(_fp0);
        _fp5 = field<uint32_t>(esp_unk, 0x10);
        field<uint32_t>(esp_unk, 0x2c) = f2u(_fp5);
    } else {
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
        _fp2 = field<uint64_t>(esp_unk, 0x10);
        _fp2 = _fp2 / g_00A17888;
        field<uint32_t>(esp_unk, 0x10) = f2u(_fp2);
        _fp3 = field<uint32_t>(esp_unk, 0x10);
        sub_008F1C00();
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(esp_after_call47 + 12) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call47 + 12);
        _fp1 = _fp1 * g_00A18308;
        gmem<uint32_t>(esp_after_call47 + -4 + 0x10) = f2u(_fp1);
        _fp2 = field<uint32_t>(self, 0xc);
        _fp2 = _fp2 / gmem<uint64_t>(esp_after_call47 + -4 + 0x1C);
        _fp3 = 1.0;
        _fp2 = _fp3 - _fp2;
        gmem<uint32_t>(esp_after_call47 + -4 + 0x1C) = f2u(_fp2);
        _fp4 = 0.0;
        gmem<uint32_t>(esp_after_call47 + -4 + 0x6C) = f2u(_fp4);
        gmem<uint32_t>(esp_after_call47 + -4 + 0x64) = f2u(_fp4);
        gmem<uint32_t>(esp_after_call47 + -4 + 0x60) = f2u(_fp4);
        gmem<uint32_t>(esp_after_call47 + -4 + 0x58) = f2u(_fp4);
        gmem<uint32_t>(esp_after_call47 + -4 + 0x54) = f2u(_fp4);
        gmem<uint32_t>(esp_after_call47 + -4 + 0x50) = f2u(_fp4);
        gmem<uint32_t>(esp_after_call47 + -4 + 0x4C) = f2u(_fp4);
        gmem<uint32_t>(esp_after_call47 + -4 + 0x44) = f2u(_fp4);
        gmem<uint32_t>(esp_after_call47 + -4 + 0x40) = f2u(_fp4);
        gmem<uint32_t>(esp_after_call47 + -4 + 0x3C) = f2u(_fp4);
        gmem<uint32_t>(esp_after_call47 + -4 + 0x38) = f2u(_fp4);
        _fp5 = 1.0;
        gmem<uint32_t>(esp_after_call47 + -4 + 0x70) = f2u(_fp5);
        gmem<uint32_t>(esp_after_call47 + -4 + 0x5C) = f2u(_fp5);
        gmem<uint32_t>(esp_after_call47 + -4 + 0x48) = f2u(_fp5);
        gmem<uint32_t>(esp_after_call47 + -4 + 0x34) = f2u(_fp5);
        _fp6 = g_00A18304;
        gmem<uint32_t>(esp_after_call47 + -4 + 0x68) = f2u(_fp6);
        _fp7 = gmem<uint32_t>(esp_after_call47 + -4 + 0x1C);
        _fp7 = _fp7 * gmem<uint32_t>(esp_after_call47 + -4 + 0x10);
        gmem<uint32_t>(esp_after_call47 + -4 + 0x10) = f2u(_fp7);
        _fp8 = gmem<uint32_t>(esp_after_call47 + -4 + 0x10);
        gmem<uint32_t>(esp_after_call47 + -4) = f2u(_fp8);
        r78 = sub_008380C0(ecx_clobber);
        sub_005E3EB0(r78);
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(esp_after_call49 + 0x10);
        sub_008F1BFA();
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(esp_after_call50 + 0x10) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call50 + 0x10);
        _fp1 = _fp1 * g_00A18308;
        gmem<uint32_t>(esp_after_call50 + -4 + 0x14) = f2u(_fp1);
        _fp2 = gmem<uint32_t>(esp_after_call50 + -4 + 0x14);
        _fp2 = _fp2 * gmem<uint32_t>(esp_after_call50 + -4 + 0x1C);
        gmem<uint32_t>(esp_after_call50 + -4 + 0x14) = f2u(_fp2);
        _fp3 = gmem<uint32_t>(esp_after_call50 + -4 + 0x14);
        gmem<uint32_t>(esp_after_call50 + -4) = f2u(_fp3);
        r81 = sub_00837FE0(ecx_clobber);
        _fp0 = gmem<uint32_t>(esp_after_call51 + 0x10);
        gmem<uint32_t>(esp_after_call51) = f2u(_fp0);
        r82 = sub_008380C0();
        r83 = sub_004188E0(r82, esp_after_call52 + 4 + 0x30);
        r84 = sub_004188E0(r81, r83);
        _fp0 = gmem<uint32_t>(esp_after_call54 + 0x18);
        if (!__df__) {
            if (_n) {
                if (esp_after_call54 + 0x130 - r84 >= _cb && r84 - (esp_after_call54 + 0x130) >= _cb) {
                    guest_memcpy(esp_after_call54 + 0x130, r84, _cb);
                }
                __l_loop88:;
                if (_n) {
                    gmem<uint32_t>(esp_after_call54 + 0x130 + _cb) = gmem<uint32_t>(r84 + _cb);
                    goto __l_loop88;
                }
            }
        }
        __l_loop89:;
        if (0) {
            gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
            goto __l_loop89;
        }
        _fp0 = _fp0 * g_00A177E0;
        gmem<uint32_t>(esp_after_call54 + 12) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call54 + 12);
        _fp1 = _fp1 + g_00A17C80;
        _fp1 = _fp1 + gmem<uint32_t>(esp_after_call54 + 0x164);
        gmem<uint32_t>(esp_after_call54 + 0x164) = f2u(_fp1);
    }
    _fp0 = 0.0;
    field<uint32_t>(esp_unk, 0x68) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call0 + -4 + 0x68) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call0 + -4 + 0x64) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call0 + -4 + 0x60) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call0 + -4 + 0x58) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call0 + -4 + 0x54) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call0 + -4 + 0x50) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call0 + -4 + 0x4C) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call0 + -4 + 0x44) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call0 + -4 + 0x40) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call0 + -4 + 0x3C) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call0 + -4 + 0x38) = f2u(_fp0);
    _fp1 = 1.0;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x70) = f2u(_fp1);
    _fp2 = gmem<uint32_t>(esp_after_call0 + -4 + 0x28);
    gmem<uint32_t>(esp_after_call0 + -4 + 0x34) = f2u(_fp2);
    _fp3 = gmem<uint32_t>(esp_after_call0 + -4 + 0x2C);
    gmem<uint32_t>(esp_after_call0 + -4 + 0x48) = f2u(_fp3);
    _fp4 = gmem<uint32_t>(esp_after_call0 + -4 + 0x30);
    gmem<uint32_t>(esp_after_call0 + -4 + 0x5C) = f2u(_fp4);
    r90 = sub_004188E0(esp_after_call0 + -4 + 0x134, esp_unk + 0x30);
    if (!__df__) {
        if (_n) {
            if (a1 + 0x498 - r90 >= _cb && r90 - (a1 + 0x498) >= _cb) {
                guest_memcpy(a1 + 0x498, r90, _cb);
            }
            __l_loop94:;
            if (_n) {
                gmem<uint32_t>(a1 + 0x498 + _cb) = gmem<uint32_t>(r90 + _cb);
                goto __l_loop94;
            }
        }
    }
    __l_loop95:;
    if (0) {
        gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
        goto __l_loop95;
    }
    return sub_008C68A1(gmem<uint32_t>(esp_after_call55 + 0x1B4) ^ esp_after_call55 + 12);
    L_00647619:;
}
    }
}
