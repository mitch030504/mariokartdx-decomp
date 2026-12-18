// ---------------------------------------------------------------------------
// clSelectCharacter.cpp - reconstructed runtime sources, group "clSelectCharacter" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSelectCharacter.h"
namespace mkdx {
    namespace ui {
// 0x007CE980 - clSelectCharacter__vslot6_00A04AA4
// @lift 007CE980
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clSelectCharacter__vslot6_00A04AA4(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0x2c) == 0) {
        sub_00833670(self, 0xA04A08, in_esi);
    }
    if (field<uint32_t>(self, 0x30) < 0x10) goto L_007CE9A7;
    L_007CE9A7:;
    return 0;
}
// 0x007CF590 - clSelectCharacter__dtor_00A04AA4
// @lift 007CF590
// @this ecx
// @branches 1
// @indirect 0
// @calls 007CF6C0
uint32_t clSelectCharacter__dtor_00A04AA4(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007CF6C0(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007CF6C0 - clSelectCharacter__vtable_init_007CF6C0
// @lift 007CF6C0
// @this ecx
// @branches 16
// @indirect 0
// @calls 00620770, 006866F0, 005E5CB0, 007BCA40, 008C69E3
uint32_t sub_007CF6C0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t _ct;
    uint32_t t90;
    uint32_t t92;
    uint32_t ebp_unk = guest_undefined();
    uint32_t t95;
    uint32_t t97;
    uint32_t eax_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    (void)a1;
    (void)a7;
    g_exceptionList = frame - 12;
    a0 = 0xA04AA4;
    v_m8 = 3;
    if (g_00EAEEB0 == 0) goto L_007CF737;
    sub_00620770(1);
    if (field<uint32_t>(a0, 0x4c) > 0x20) goto L_007CF737;
    if (gmem<uint32_t>(g_00EAEEB0 + (field<uint32_t>(a0, 0x4c) + field<uint32_t>(a0, 0x4c) * 8) * 4 + 0x650) == 0) goto L_007CF737;
    if (gmem<uint32_t>(gmem<uint32_t>(g_00EAEEB0 + (field<uint32_t>(a0, 0x4c) + field<uint32_t>(a0, 0x4c) * 8) * 4 + 0x650) + 0x4) == 0) goto L_007CF737;
    if (gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(g_00EAEEB0 + (field<uint32_t>(a0, 0x4c) + field<uint32_t>(a0, 0x4c) * 8) * 4 + 0x650) + 0x4) + 0xC) != 0) {
        sub_006866F0(g_00EAEEB0, gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(g_00EAEEB0 + (field<uint32_t>(a0, 0x4c) + field<uint32_t>(a0, 0x4c) * 8) * 4 + 0x650) + 0x4) + 0xC));
    }
    if (field<uint32_t>(a0, 0x194) != 0) {
        sub_005E5CB0();
        field<uint32_t>(a0, 0x194) = 0;
    }
    if (field<uint32_t>(a0, 0x198) != 0) {
        sub_005E5CB0();
        field<uint32_t>(a0, 0x198) = 0;
    }
    if (field<uint32_t>(a0, 0x19c) != 0) {
        sub_005E5CB0();
        field<uint32_t>(a0, 0x19c) = 0;
    }
    if (field<uint32_t>(a0, 0x720) != 0) {
        _ct = field<uint32_t>(a0, 0x720);
        invoke(_ct, 1);
        field<uint32_t>(a0, 0x720) = 0;
    }
    if (field<uint32_t>(a0, 0x724) == 0) {
        sub_007BCA40(field<uint32_t>(a0, 0x724));
        t90 = field<uint32_t>(a0, 0x724);
        --g_00EAF02C;
        free(t90);
        field<uint32_t>(a0, 0x724) = 0;
    }
    if (field<uint32_t>(a0, 0x728) != 0) {
        t92 = field<uint32_t>(a0, 0x728);
        --g_00EAF02C;
        free(t92);
    }
    field<uint32_t>(a0, 0x728) = 0;
    field<uint32_t>(a0, 0x72c) = 0;
    field<uint32_t>(a0, 0x730) = 0;
    field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
    sub_008C69E3(a0 + 0x2C0, a0 + 0x2C0, 0x38, 0x14, 0x625D90);
    if (field<uint32_t>(a0, 0x30) >= 0x10) {
        t95 = field<uint32_t>(a0, 0x1c);
        --g_00EAF02C;
        free(t95);
    }
    field<uint32_t>(a0, 0x30) = 15;
    field<uint32_t>(a0, 0x2c) = 0;
    field<uint8_t>(a0, 0x1c) = 0;
    t97 = field<uint32_t>(a0, 0x4);
    a0 = 0xA101D0;
    if (gmem<uint32_t>(field<uint32_t>(g_00EC3740, 0x8) + (t97 + t97 * 2) * 4) == a0) {
        eax_unk = field<uint32_t>(a0, 0x10);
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
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return 0;
    L_007CF737:;
}
// 0x007CF910 - clSelectCharacter__vslot2_00A04AA4
// @lift 007CF910
// @this ecx
// @branches 7
// @indirect 0
// @calls 007BD0A0, 00620940, 007CFFB0, 00410140, 0040FA40, 00412300, 008314E0, 00831650, 0040F9C0, 00831F80, 00405160, 00410280, 0040F510, 008F1BDC, 00838050, 005E3EB0, 008379F0, 008C68A1
uint32_t clSelectCharacter__vslot2_00A04AA4(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t188;
    uint32_t eax_unk = guest_undefined();
    uint32_t r192;
    uint32_t phi1;
    uint32_t r194;
    uint32_t esp_after_call100 = guest_undefined();
    uint32_t t197;
    uint32_t t195;
    uint32_t t196;
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t esp_after_call101 = guest_undefined();
    uint32_t r200;
    uint32_t esp_after_call102 = guest_undefined();
    uint32_t t203;
    uint32_t t201;
    uint32_t t202;
    uint32_t r205;
    uint32_t esp_after_call104 = guest_undefined();
    uint32_t t208;
    uint32_t t206;
    uint32_t t207;
    uint32_t t198;
    uint32_t esp_after_call105 = guest_undefined();
    uint32_t esp_after_call107 = guest_undefined();
    uint32_t esp_after_call108 = guest_undefined();
    uint32_t r212;
    uint32_t esp_after_call109 = guest_undefined();
    uint32_t r213;
    uint32_t r214;
    uint32_t esp_after_call110 = guest_undefined();
    uint32_t t215;
    uint32_t t217;
    uint32_t t218;
    uint32_t esp_after_call111 = guest_undefined();
    uint32_t r219;
    uint32_t esp_after_call112 = guest_undefined();
    uint32_t r220;
    uint32_t r221;
    uint32_t esp_after_call113 = guest_undefined();
    uint32_t t222;
    uint32_t t224;
    uint32_t esp_after_call117 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t esp_after_call118 = guest_undefined();
    uint32_t esp_after_call119 = guest_undefined();
    uint32_t esp_after_call120 = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t r232;
    uint32_t esp_after_call122 = guest_undefined();
    uint32_t esp_after_call123 = guest_undefined();
    uint32_t r237;
    uint32_t esp_after_call125 = guest_undefined();
    uint32_t esp_after_call126 = guest_undefined();
    uint32_t t244;
    uint32_t _ct = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp4;
    double _fp5;
    double _fp7;
    double _fp8;
    double _fp6;
    double _fp9;
    double _fp11;
    double _fp12;
    double _fp10;
    double _fp0;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    (void)a0;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x294 + 0x290) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x294;
    if (field<uint32_t>(self, 0x724) != 0) {
        sub_007BD0A0(self);
    }
    t188 = field<uint32_t>(self, 0x3c);
    field<uint32_t>(self, 0x38) = 0;
    if (t188 != 0x16) {
        field<uint32_t>(self, 0x4c) = gmem<uint32_t>(self + (field<uint32_t>(self, 0x44) + eax_unk * 4 + 0x14) * 4);
    }
    if (field<uint8_t>(self, 0x190) == 0) goto L_007CF99A;
    if (field<uint32_t>(self, 0x4c) == 0xFFFFFFFF) goto L_007CF99A;
    r192 = sub_00620940(field<uint32_t>(self, 0x1a0), field<uint32_t>(self, 0x1a0));
    if ((uint8_t)r192 != 0) {
        if (field<uint32_t>(self, 0x4c) > 0x20) {
            phi1 = gmem<uint32_t>(field<uint32_t>(self, 0x1a0) + (field<uint32_t>(self, 0x4c) + field<uint32_t>(self, 0x4c) * 8) * 4 + 0x650);
        } else {
            phi1 = 0;
        }
        field<uint32_t>(self, 0x38) = phi1;
    }
    sub_007CFFB0();
    if (field<uint32_t>(self, 0x38) != 0) {
        r194 = sub_00410140(self + (field<uint32_t>(self, 0x3c) * 8 - field<uint32_t>(self, 0x3c)) * 8 + 0x2D0, self + (field<uint32_t>(self, 0x3c) * 8 - field<uint32_t>(self, 0x3c)) * 8 + 0x2DC);
        t195 = field<uint32_t>(r194, 0x8);
        t196 = gmem<uint32_t>(r194);
        t197 = field<uint32_t>(r194, 0x4);
        t198 = self + (field<uint32_t>(self, 0x3c) * 8 - field<uint32_t>(self, 0x3c)) * 8;
        gmem<uint32_t>(esp_after_call100 + 0x1C) = gmem<uint32_t>(r194);
        gmem<uint32_t>(esp_after_call100 + 0x20) = t197;
        gmem<uint32_t>(esp_after_call100 + 0x24) = t195;
        sub_0040FA40(t196);
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(esp_after_call101 + 0x10) = _fp1;
        gmem<uint32_t>(esp_after_call101 + 0x14) = _fp2;
        gmem<uint32_t>(esp_after_call101 + 0x18) = _fp1;
        r200 = sub_00412300(esp_after_call101 + 0x10);
        t201 = field<uint32_t>(r200, 0x8);
        t202 = gmem<uint32_t>(r200);
        t203 = field<uint32_t>(r200, 0x4);
        gmem<uint32_t>(esp_after_call102 + 0x28) = gmem<uint32_t>(r200);
        gmem<uint32_t>(esp_after_call102 + 0x2C) = t203;
        gmem<uint32_t>(esp_after_call102 + 0x30) = t201;
        sub_0040FA40(t202);
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        r205 = sub_00412300(esp_after_call102 + 0x28);
        t206 = field<uint32_t>(r205, 0x8);
        t207 = gmem<uint32_t>(r205);
        t208 = field<uint32_t>(r205, 0x4);
        gmem<uint32_t>(esp_after_call104 + 0x10) = gmem<uint32_t>(r205);
        gmem<uint32_t>(esp_after_call104 + 0x14) = t208;
        gmem<uint32_t>(esp_after_call104 + 0x18) = t206;
        sub_0040FA40(t207);
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp1 = field<uint32_t>(t198, 0x2ec);
        gmem<uint32_t>(esp_after_call105 + 0xC) = _fp1;
        _fp2 = gmem<uint32_t>(esp_after_call105 + 0xC);
        _fp3 = _fp3 * gmem<uint32_t>(esp_after_call105 + 0x10);
        gmem<uint32_t>(esp_after_call105 + 0x10) = _fp3;
        _fp4 = gmem<uint32_t>(esp_after_call105 + 0x14);
        gmem<uint32_t>(esp_after_call105 + 0x14) = _fp4;
        _fp2 = _fp2 * gmem<uint32_t>(esp_after_call105 + 0x18);
        gmem<uint32_t>(esp_after_call105 + 0x18) = _fp2;
        _fp5 = field<uint32_t>(t198, 0x2f0);
        gmem<uint32_t>(esp_after_call105 + 0xC) = _fp5;
        _fp6 = gmem<uint32_t>(esp_after_call105 + 0xC);
        _fp7 = _fp7 * gmem<uint32_t>(esp_after_call105 + 0x28);
        gmem<uint32_t>(esp_after_call105 + 0x28) = _fp7;
        _fp8 = gmem<uint32_t>(esp_after_call105 + 0x2C);
        gmem<uint32_t>(esp_after_call105 + 0x2C) = _fp8;
        _fp6 = _fp6 * gmem<uint32_t>(esp_after_call105 + 0x30);
        gmem<uint32_t>(esp_after_call105 + 0x30) = _fp6;
        _fp9 = field<uint32_t>(t198, 0x2f4);
        gmem<uint32_t>(esp_after_call105 + 0xC) = _fp9;
        _fp10 = gmem<uint32_t>(esp_after_call105 + 0xC);
        _fp11 = _fp11 * gmem<uint32_t>(esp_after_call105 + 0x1C);
        gmem<uint32_t>(esp_after_call105 + 0x1C) = _fp11;
        _fp12 = gmem<uint32_t>(esp_after_call105 + 0x20);
        gmem<uint32_t>(esp_after_call105 + 0x20) = _fp12;
        _fp10 = _fp10 * gmem<uint32_t>(esp_after_call105 + 0x24);
        gmem<uint32_t>(esp_after_call105 + 0x24) = _fp10;
        sub_008314E0(esp_after_call105 + 0xF0);
        sub_00831650();
        r212 = sub_0040F9C0(esp_after_call107 + -4 + 0x14, self + (field<uint32_t>(self, 0x3c) * 8 - field<uint32_t>(self, 0x3c)) * 8 + 0x2D0);
        r213 = sub_0040F9C0(esp_after_call108 + -4 + 0x2C, r212);
        r214 = sub_0040F9C0(esp_after_call109 + -4 + 0x20, r213);
        t215 = field<uint32_t>(r214, 0x8);
        t217 = field<uint32_t>(r214, 0x4);
        t218 = self + (field<uint32_t>(self, 0x3c) * 8 - field<uint32_t>(self, 0x3c)) * 8;
        gmem<uint32_t>(esp_after_call110 + 0xF0) = gmem<uint32_t>(r214);
        gmem<uint32_t>(esp_after_call110 + 0xF8) = t215;
        gmem<uint32_t>(esp_after_call110 + -4 + 0xF8) = t217;
        r219 = sub_0040F9C0(esp_after_call110 + -4 + 0x14, t218 + 0x2DC);
        r220 = sub_0040F9C0(esp_after_call111 + -4 + 0x2C, r219);
        r221 = sub_0040F9C0(esp_after_call112 + -4 + 0x20, r220);
        _fp0 = field<uint32_t>(t218, 0x2e8);
        t222 = field<uint32_t>(r221, 0x4);
        gmem<uint32_t>(esp_after_call113 + 0xFC) = gmem<uint32_t>(r221);
        t224 = field<uint32_t>(r221, 0x8);
        gmem<uint32_t>(esp_after_call113 + 0x114) = _fp0;
        gmem<uint32_t>(esp_after_call113 + 0x100) = t222;
        gmem<uint32_t>(esp_after_call113 + 0x104) = t224;
        sub_00831F80(esp_after_call113 + 0xF0);
        sub_00405160();
        sub_00410280(0);
        sub_00410280(1);
        gmem<uint32_t>(esp_after_call117 + -8) = _fp0;
        sub_0040F510(1, ecx_clobber, 1);
        sub_00410140(self + 0x1B4, esp_after_call118 + 0xF0);
        _fp0 = gmem<uint32_t>(esp_after_call119 + 0x10);
        _fp1 = gmem<uint32_t>(esp_after_call119 + 0x18);
        sub_008F1BDC();
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(esp_after_call120 + 0xC) = _fp0;
        _fp1 = gmem<uint32_t>(esp_after_call120 + 0xC);
        field<uint32_t>(self, 0x1c0) = _fp1;
        guest_rep_movs(esp_after_call120 + 0xB0, 0xA9F2A8, _n, 0, 4);
        gmem<uint32_t>(esp_after_call120 + -4) = _fp1;
        r232 = sub_00838050(0, 0);
        sub_005E3EB0(r232);
        sub_008379F0(self + 0x1B4, esp_after_call122 + 0xB0);
        guest_rep_movs(field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x38), 0x4), 0x8) + 0x44, esp_after_call123 + 0xB0, _n, 0, 4);
        _fp0 = field<uint32_t>(self, 0x1d0);
        guest_rep_movs(esp_after_call123 + 0xB0, 0xA9F2A8, _n, 0, 4);
        gmem<uint32_t>(esp_after_call123 + -4) = _fp0;
        r237 = sub_00838050(0, 0);
        sub_005E3EB0(r237);
        sub_008379F0(self + 0x1C4, esp_after_call125 + 0xB0);
        guest_rep_movs(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x38), 0x4), 0xc) + field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x38), 0x4), 0xc), 0x8a4) * 4 + 0x894) + 0x44, esp_after_call126 + 0xB0, _n, 0, 4);
        field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x38), 0x4), 0x10) |= 1;
        t244 = field<uint32_t>(self, 0x38);
        gmem<uint32_t>(esp_after_call126 + -4) = _fp0;
        invoke(_ct, 0);
    }
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x29c) ^ esp_after_call0 + 12);
    L_007CF99A:;
}
    }
}
