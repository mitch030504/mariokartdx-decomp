// ---------------------------------------------------------------------------
// clUniqueChipScrew.cpp - reconstructed glue sources, group "clUniqueChipScrew" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clUniqueChipScrew.h"
namespace mkdx {
    namespace glue {
// 0x0064A9B0 - clUniqueChipScrew__dtor_delete_009BE364
// symbol-map: class clUniqueChipScrew, confirmed, thiscall, 12 args
// vtable slot 1 of clUniqueChipScrew (RTTI vftable 0x9be364)
// @lift 0064A9B0
// @this ecx
// @branches 14
// @indirect 2
// @calls 008380C0, 005E3EB0, 006770B0, 008C68A1
uint32_t clUniqueChipScrew__dtor_delete_009BE364(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_after_call18 = guest_undefined();
    uint32_t c = guest_undefined();
    uint32_t t34;
    uint32_t fpu_top = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t t35;
    uint32_t fpu_sw;
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t t37;
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t r39;
    uint32_t _jt;
    uint32_t r42;
    uint32_t edx_clobber = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp4;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a5;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x9C + 0x98) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x9C;
    _fp0 = 0.0;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x9C + 0x8C) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -4 + 0x8C) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -8 + 0x8C) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x8C) = f2u(_fp0);
    t34 = field<uint32_t>(a2, 0x810);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x84) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x80) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x7C) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x14) = a1;
    gmem<uint32_t>(esp_after_call18 + -12 + 0x78) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x18) = 13;
    gmem<uint32_t>(esp_after_call18 + -12 + 0x70) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x1C) = 14;
    gmem<uint32_t>(esp_after_call18 + -12 + 0x6C) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x68) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x64) = f2u(_fp0);
    _fp1 = 1.0;
    gmem<uint32_t>(esp_after_call18 + -12 + 0x9C) = f2u(_fp1);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x88) = f2u(_fp1);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x74) = f2u(_fp1);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x60) = f2u(_fp1);
    if (((uint8_t)(c >> t34) & 1) != 0) {
        _ft0 = fpu_top;
        _fp0 = field<uint32_t>(field<uint32_t>(field<uint32_t>(a2, 0xcc), 0x6c), 0x4e0);
        _fp0 = _fp0 * field<uint32_t>(field<uint32_t>(a2, 0xcc), 0x72c);
        t35 = field<uint32_t>(field<uint32_t>(a2, 0xcc), 0x6c);
        field<uint32_t>(esp_unk, 0x10) = f2u(_fp0);
        _fp1 = field<uint32_t>(esp_unk, 0x10);
        _fp2 = g_00A17888;
        _fp1 = _fp1 / _fp2;
        _fp3 = 0.0;
        fpu_sw = fcompare(_fp3, _fp1);
        _fp1 = _fp3;
        if (((uint8_t)((t35 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
            _ft0 = _ft0 + 6 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        } else {
            _ft0 = _ft0 + 6 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = _fp0;
            _fp2 = field<uint32_t>(field<uint32_t>(edx_unk, 0x6c), 0x4e0);
            _fp2 = _fp2 * field<uint32_t>(edx_unk, 0x72c);
            t37 = field<uint32_t>(edx_unk, 0x6c);
            field<uint32_t>(esp_unk, 0x10) = f2u(_fp2);
            _fp3 = field<uint32_t>(esp_unk, 0x10);
            _fp3 = _fp3 / _fp1;
            _fp4 = 1.0;
            fpu_sw = fcompare(_fp4, _fp3);
            _fp3 = _fp4;
            if (!parity8((uint8_t)((t37 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) {
                _ft0 = _ft0 + 6 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp1 = _fp0;
                goto L_0064AAD1;
            }
            _ft0 = _ft0 + 6 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            _fp1 = field<uint32_t>(field<uint32_t>(edx_unk, 0x6c), 0x4e0);
            _fp1 = _fp1 * field<uint32_t>(edx_unk, 0x72c);
            field<uint32_t>(esp_unk, 0x10) = f2u(_fp1);
            _fp2 = field<uint32_t>(esp_unk, 0x10) / _fp2;
        }
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp0 = _fp0 * g_00A17F70;
        _fp0 = _fp0 * a0;
        field<uint32_t>(esp_unk, 0x10) = f2u(_fp0);
        _fp1 = field<uint32_t>(self, 0x4);
        if (field<uint8_t>(self, 0x8) == 0) {
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp0 = _fp0 - field<uint32_t>(esp_unk, 0x10);
        } else {
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp0 = _fp0 + field<uint32_t>(esp_unk, 0x10);
        }
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(self, 0x4) = f2u(_fp0);
        _fp1 = field<uint32_t>(self, 0x4);
        fpu_sw = fcompare(_fp1, g_00A17730);
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_0064AB10;
        _fp0 = field<uint32_t>(self, 0x4);
        _fp0 = _fp0 - g_00A17890;
        field<uint32_t>(self, 0x4) = f2u(_fp0);
    }
    _fp0 = field<uint32_t>(ecx_unk, 0x4);
    _fp0 = -_fp0;
    gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
    r39 = sub_008380C0(ecx_unk);
    sub_005E3EB0(r39);
    L_0064AB32:;
    if (field<uint32_t>(field<uint32_t>(a2, 0xd0), 0x4) != 0) {
    }
    if (field<uint32_t>(ecx_unk, 0x8a4) <= 3) {
        _jt = gmem<uint32_t>(field<uint32_t>(ecx_unk, 0x8a4) * 4 + 0x64ABD8);
        if (_jt != 0x64AB5C) {
            if (_jt == 0x64ABB6) goto L_0064ABB6;
            if (_jt == 0x64ABBF) goto L_0064ABBF;
            if (_jt == 0x64ABC8) goto L_0064ABC8;
    return invoke(_jt, a1, a2, a0);
        }
        L_0064AB63:;
        if ((int32_t)edx_unk >= 0) {
            L_0064AB67:;
            r42 = sub_006770B0();
            if (gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(r42 + field<uint32_t>(r42, 0x8a4) * 4 + 0x894) + 0x108)) == 0) goto L_0064AB99;
            invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x80), edx_clobber, esp_unk + 0x60);
        }
        if (esi_unk + 1 < 2) goto L_0064AB32;
    return sub_008C68A1(field<uint32_t>(esp_unk, 0xa4) ^ esp_after_call0 + 12);
        L_0064ABB6:;
        goto L_0064AB63;
        L_0064ABBF:;
        goto L_0064AB63;
        L_0064ABC8:;
        goto L_0064AB63;
    }
    goto L_0064AB67;
    L_0064AAD1:;
    L_0064AB10:;
    L_0064AB99:;
}
    }
}
