// ---------------------------------------------------------------------------
// clUniqueChipDrill.cpp - reconstructed glue sources, group "clUniqueChipDrill" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clUniqueChipDrill.h"
namespace mkdx {
    namespace glue {
// 0x0064AE20 - clUniqueChipDrill__dtor_delete_009BE37C
// symbol-map: class clUniqueChipDrill, confirmed, thiscall, 12 args
// vtable slot 1 of clUniqueChipDrill (RTTI vftable 0x9be37c)
// @lift 0064AE20
// @this ecx
// @branches 11
// @indirect 2
// @calls 008380C0, 005E3EB0, 006770B0, 008C68A1
uint32_t clUniqueChipDrill__dtor_delete_009BE37C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t fpu_top = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_after_call18 = guest_undefined();
    uint32_t t34;
    uint32_t t35;
    uint32_t fpu_sw;
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t t37;
    uint32_t eax_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t r39;
    uint32_t _jt;
    uint32_t edi_unk = guest_undefined();
    uint32_t r42;
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp4;
    double _fp5;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    _ft0 = fpu_top;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x8C + 0x88) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x8C;
    _fp0 = 0.0;
    gmem<uint32_t>(esp_after_call18 + -4 + 0x80) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -8 + 0x80) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x80) = f2u(_fp0);
    t34 = field<uint32_t>(a2, 0xcc);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x7C) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x74) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x70) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x6C) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x68) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x60) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x5C) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x58) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x54) = f2u(_fp0);
    _fp1 = 1.0;
    gmem<uint32_t>(esp_after_call18 + -12 + 0x8C) = f2u(_fp1);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x78) = f2u(_fp1);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x64) = f2u(_fp1);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x50) = f2u(_fp1);
    _fp2 = gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(t34) + 0x6C) + 0x4E0);
    _fp2 = _fp2 * gmem<uint32_t>(gmem<uint32_t>(t34) + 0x72C);
    t35 = gmem<uint32_t>(gmem<uint32_t>(t34) + 0x6C);
    gmem<uint32_t>(esp_after_call18 + -12 + 12) = f2u(_fp2);
    _fp3 = gmem<uint32_t>(esp_after_call18 + -12 + 12);
    _fp4 = g_00A17888;
    _fp3 = _fp3 / _fp4;
    _fp5 = 0.0;
    fpu_sw = fcompare(_fp5, _fp3);
    _fp3 = _fp5;
    if (((uint8_t)((t35 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
        _ft0 = _ft0 + 6 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    } else {
        _ft0 = _ft0 + 6 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp1 = _fp0;
        _fp2 = field<uint32_t>(field<uint32_t>(ecx_unk, 0x6c), 0x4e0);
        _fp2 = _fp2 * field<uint32_t>(ecx_unk, 0x72c);
        t37 = field<uint32_t>(ecx_unk, 0x6c);
        field<uint32_t>(esp_unk, 0xc) = f2u(_fp2);
        _fp3 = field<uint32_t>(esp_unk, 0xc);
        _fp3 = _fp3 / _fp1;
        _fp4 = 1.0;
        fpu_sw = fcompare(_fp4, _fp3);
        _fp3 = _fp4;
        if (!parity8((uint8_t)((t37 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) {
            _ft0 = _ft0 + 6 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = _fp0;
            goto L_0064AF12;
        }
        _ft0 = _ft0 + 6 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
        _fp1 = field<uint32_t>(field<uint32_t>(ecx_unk, 0x6c), 0x4e0);
        _fp1 = _fp1 * field<uint32_t>(ecx_unk, 0x72c);
        field<uint32_t>(esp_unk, 0xc) = f2u(_fp1);
        _fp2 = field<uint32_t>(esp_unk, 0xc) / _fp2;
    }
    _ft0 = _ft0 + 1 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp0 = _fp0 * g_00A17F70;
    _fp0 = _fp0 * a0;
    _fp0 = _fp0 + field<uint32_t>(self, 0x4);
    field<uint32_t>(esp_unk, 0xc) = f2u(_fp0);
    _fp1 = field<uint32_t>(esp_unk, 0xc);
    field<uint32_t>(self, 0x4) = f2u(_fp1);
    fpu_sw = fcompare(_fp1, g_00A17730);
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp0 = _fp0 - g_00A17890;
        field<uint32_t>(self, 0x4) = f2u(_fp0);
    } else {
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    }
    _fp0 = field<uint32_t>(self, 0x4);
    gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
    r39 = sub_008380C0(ecx_unk);
    sub_005E3EB0(r39);
    if (field<uint32_t>(field<uint32_t>(a2, 0xd0), 0x4) != 0) {
    }
    if (field<uint32_t>(eax_unk, 0x8a4) <= 3) {
        _jt = gmem<uint32_t>(field<uint32_t>(eax_unk, 0x8a4) * 4 + 0x64AFF4);
        if (_jt != 0x64AF87) {
            if (_jt == 0x64AFD8) goto L_0064AFD8;
            if (_jt == 0x64AFE0) goto L_0064AFE0;
            if (_jt == 0x64AFE8) goto L_0064AFE8;
    return invoke(_jt, a2, a1, a0);
        }
        L_0064AF8D:;
        if ((int32_t)edi_unk >= 0) {
            L_0064AF91:;
            r42 = sub_006770B0();
            if (gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(r42 + field<uint32_t>(r42, 0x8a4) * 4 + 0x894) + 0x108)) == 0) goto L_0064AFC1;
            invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x80), edi_unk, esp_unk + 0x50);
        }
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x94) ^ esp_after_call0 + 12);
        L_0064AFD8:;
        goto L_0064AF8D;
        L_0064AFE0:;
        goto L_0064AF8D;
        L_0064AFE8:;
        goto L_0064AF8D;
    }
    goto L_0064AF91;
    L_0064AF12:;
    L_0064AFC1:;
}
    }
}
