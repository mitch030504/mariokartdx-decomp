// ---------------------------------------------------------------------------
// clTitleSelectScene.cpp - reconstructed runtime sources, group "clTitleSelectScene" (22 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTitleSelectScene.h"
namespace mkdx {
    namespace ui {
// 0x007B3F00 - clTitleSelectScene__helper_007B3F00
// @lift 007B3F00
// @this ecx
// @branches 4
// @indirect 0
// @calls 004B86A0, 00402CD0, 00606C50, 0060D900, 008C69E3
uint32_t sub_007B3F00(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t52;
    uint32_t eax_unk = guest_undefined();
    uint32_t t55;
    uint32_t edi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t58;
    uint32_t t61;
    uint32_t r68;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m14;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    (void)a1;
    (void)a7;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    g_exceptionList = frame - 12;
    v_m8 = 4;
    if (gmem<uint32_t>(a0) != 0) {
        t52 = gmem<uint32_t>(gmem<uint32_t>(a0));
        v_m14 = gmem<uint32_t>(gmem<uint32_t>(a0));
        if (t52 != 0) {
            sub_004B86A0(self, eax_unk);
            t55 = gmem<uint32_t>(gmem<uint32_t>(a0));
            --g_00EAF02C;
            free(t55);
            edi_unk = 0;
        }
        --g_00EAF02C;
        free(edi_unk);
        a0 = 0;
    }
    if (field<uint32_t>(a0, 0x4) != 0) {
        t58 = field<uint32_t>(a0, 0x4);
        field<uint32_t>(ebp_unk, 0xfffffff0) = field<uint32_t>(a0, 0x4);
        if (t58 != 0) {
            sub_004B86A0(eax_unk);
            t61 = field<uint32_t>(ebp_unk, 0xfffffff0);
            --g_00EAF02C;
            free(t61, t61);
            edi_unk = 0;
        }
        --g_00EAF02C;
        free(edi_unk);
        field<uint32_t>(a0, 0x4) = 0;
    }
    field<uint8_t>(ebp_unk, 0xfffffffc) = 3;
    sub_00402CD0(a0 + 0x94);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 2;
    sub_00606C50(a0 + 0x8C);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
    sub_00606C50(a0 + 0x84);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 0;
    sub_0060D900(a0 + 0x7C);
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    r68 = sub_008C69E3(a0 + 8, 4, 2, 0x4BA390);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r68;
}
// 0x007B48A0 - clTitleSelectScene__helper_007B48A0
// @lift 007B48A0
// @this ecx
// @branches 10
// @indirect 0
// @calls 004032B0
uint32_t sub_007B48A0(uint32_t self, uint32_t in_esi, uint32_t a0)
{
    uint32_t _jt;
    uint32_t ecx_unk = guest_undefined();
    uint32_t _ct;
    uint32_t r11;
    uint32_t eax_unk = guest_undefined();
    (void)self;
    (void)a0;
    if (field<uint32_t>(g_00EAEE6C, 0x10) - 2 <= 3) {
        _jt = gmem<uint32_t>((field<uint32_t>(g_00EAEE6C, 0x10) - 2) * 4 + 0x7B4928);
        if (_jt != 0x7B48BA) {
            if (_jt == 0x7B48EA) goto L_007B48EA;
            if (_jt == 0x7B4922) goto L_007B4922;
    return invoke(_jt);
        }
        _ct = field<uint32_t>(field<uint32_t>(ecx_unk, 0x58), 0x20);
        r11 = invoke(_ct, 0x2EBF051B);
        if ((uint8_t)r11 == 2) goto L_007B48E0;
        if ((uint8_t)eax_unk != 4) {
            return 0;
        }
        return 1;
        L_007B48EA:;
        if (field<uint32_t>(in_esi, 0x38) == 10) {
            sub_004032B0(0x77588537);
            if (field<uint8_t>(in_esi, 0x2e) == 0) goto L_007B4927;
            if ((uint8_t)eax_unk == 0) goto L_007B4927;
            if (field<uint8_t>(in_esi, 0x2d) != 0) goto L_007B4927;
            field<uint8_t>(in_esi, 0x2c) = 1;
            field<uint8_t>(in_esi, 0x2e) = 0;
    return 0;
        }
        return field<uint32_t>(in_esi, 0x38) & 0xFFFFFF00 | field<uint32_t>(in_esi, 0x38) == 15 & 0xFF;
        L_007B4922:;
        return eax_unk & 0xFFFFFF00 | 1;
    }
    L_007B4927:;
    return 0;
    L_007B48E0:;
}
// 0x007B4940 - clTitleSelectScene__helper_007B4940
// @lift 007B4940
// @this ecx
// @branches 8
// @indirect 0
// @calls 004B75D0
uint32_t sub_007B4940(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t phi1;
    uint32_t t25;
    uint32_t phi2;
    (void)self;
    (void)in_esi;
    if (field<uint32_t>(in_eax, 0x38) != 10) goto L_007B4A14;
    if (field<uint32_t>(in_eax, 0x20) == 0) goto L_007B4A14;
    if (field<uint32_t>(in_eax, 0x20) == 1) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x7c), 0x58), 0x14);
        invoke(_ct, 0xAC6D4604, 0, in_edi);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x7c), 0x58), 0x14);
        invoke(_ct, 0x39C7BAD0, 1);
    }
    if (field<uint32_t>(in_eax, 0x20) != 0) {
        phi1 = 0x23C5D035;
    } else {
        if (field<uint32_t>(in_eax, 0x20) != 1) goto L_007B49B0;
        phi1 = 0x7198E576;
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x7c), 0x58), 0x14);
    invoke(_ct, phi1, 0);
    L_007B49B0:;
    t25 = field<uint32_t>(in_eax, 0x7c) + 0x58;
    field<uint32_t>(in_eax, 0x20) = 0;
    _ct = gmem<uint32_t>(gmem<uint32_t>(t25) + 0x14);
    invoke(_ct, 0x404C424E, 1);
    if (field<uint32_t>(in_eax, 0x20) != 0) {
        phi2 = 0x23C5D035;
    } else {
        if (field<uint32_t>(in_eax, 0x20) != 1) goto L_007B49F4;
        phi2 = 0x7198E576;
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x7c), 0x58), 0x14);
    invoke(_ct, phi2, 1);
    L_007B49F4:;
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x8c));
    }
    return 0;
    L_007B4A14:;
}
// 0x007B4A20 - clTitleSelectScene__helper_007B4A20
// @lift 007B4A20
// @this ecx
// @branches 8
// @indirect 0
// @calls 004B75D0
uint32_t sub_007B4A20(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t phi1;
    uint32_t t25;
    uint32_t phi2;
    (void)self;
    (void)in_esi;
    if (field<uint32_t>(in_eax, 0x38) != 10) goto L_007B4AF4;
    if (field<uint32_t>(in_eax, 0x20) == 1) goto L_007B4AF4;
    if (field<uint32_t>(in_eax, 0x20) == 0) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x7c), 0x58), 0x14);
        invoke(_ct, 0x404C424E, 0, in_edi);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x7c), 0x58), 0x14);
        invoke(_ct, 0xAF22335A, 1);
    }
    if (field<uint32_t>(in_eax, 0x20) != 0) {
        phi1 = 0x23C5D035;
    } else {
        if (field<uint32_t>(in_eax, 0x20) != 1) goto L_007B4A90;
        phi1 = 0x7198E576;
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x7c), 0x58), 0x14);
    invoke(_ct, phi1, 0);
    L_007B4A90:;
    t25 = field<uint32_t>(in_eax, 0x7c) + 0x58;
    field<uint32_t>(in_eax, 0x20) = 1;
    _ct = gmem<uint32_t>(gmem<uint32_t>(t25) + 0x14);
    invoke(_ct, 0xAC6D4604, 1);
    if (field<uint32_t>(in_eax, 0x20) != 0) {
        phi2 = 0x23C5D035;
    } else {
        if (field<uint32_t>(in_eax, 0x20) != 1) goto L_007B4AD4;
        phi2 = 0x7198E576;
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x7c), 0x58), 0x14);
    invoke(_ct, phi2, 1);
    L_007B4AD4:;
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x8c));
    }
    return 0;
    L_007B4AF4:;
}
// 0x007B4B00 - clTitleSelectScene__helper_007B4B00
// @lift 007B4B00
// @this ecx
// @branches 17
// @indirect 0
// @calls 007FB820, 006F41D0, 004B75D0
uint32_t sub_007B4B00(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1)
{
    uint32_t r88;
    uint32_t _ct;
    uint32_t phi1;
    uint32_t phi3;
    uint32_t t93;
    uint32_t phi4;
    uint32_t phi6;
    uint32_t phi8;
    uint32_t t102;
    (void)self;
    (void)a0;
    (void)a1;
    if (field<uint32_t>(in_edi, 0x38) != 10) goto L_007B4D38;
    r88 = sub_007FB820(in_esi);
    if (r88 == 0) {
        if (field<uint32_t>(in_edi, 0x20) != 0) {
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x7c), 0x58), 0x14);
            invoke(_ct, 0x404C424E, 0);
            phi1 = 0xAF22335A;
        } else {
            if (field<uint32_t>(in_edi, 0x20) != 1) goto L_007B4B71;
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x7c), 0x58), 0x14);
            invoke(_ct, 0xAC6D4604, 0);
            phi1 = 0x39C7BAD0;
        }
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x7c), 0x58), 0x14);
        invoke(_ct, phi1, 1);
        L_007B4B71:;
        if (field<uint32_t>(in_edi, 0x20) != 0) {
            phi3 = 0x23C5D035;
        } else {
            if (field<uint32_t>(in_edi, 0x20) != 1) goto L_007B4B99;
            phi3 = 0x7198E576;
        }
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x7c), 0x58), 0x14);
        invoke(_ct, phi3, 0);
        L_007B4B99:;
        t93 = field<uint32_t>(in_edi, 0x7c) + 0x58;
        field<uint32_t>(in_edi, 0x20) = 0;
        _ct = gmem<uint32_t>(gmem<uint32_t>(t93) + 0x14);
        invoke(_ct, 0x404C424E, 1);
        if (field<uint32_t>(in_edi, 0x20) != 0) {
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x7c), 0x58), 0x14);
            invoke(_ct, 0x404C424E, 2);
            phi4 = 0x2A172F6A;
        } else {
            if (field<uint32_t>(in_edi, 0x20) != 1) goto L_007B4C05;
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x7c), 0x58), 0x14);
            invoke(_ct, 0xAC6D4604, 2);
            phi4 = 0xC6362B20;
        }
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x7c), 0x58), 0x14);
        invoke(_ct, phi4, 1);
        L_007B4C05:;
        field<uint32_t>(in_edi, 0x38) = 11;
        goto L_007B4CA4;
    }
    if (field<uint32_t>(in_edi, 0x20) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x7c), 0x58), 0x14);
        invoke(_ct, 0x404C424E, 2);
        phi6 = 0x2A172F6A;
    } else {
        if (field<uint32_t>(in_edi, 0x20) != 1) goto L_007B4C5C;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x7c), 0x58), 0x14);
        invoke(_ct, 0xAC6D4604, 2);
        phi6 = 0xC6362B20;
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x7c), 0x58), 0x14);
    invoke(_ct, phi6, 1);
    L_007B4C5C:;
    if (field<uint32_t>(in_edi, 0x20) != 0) {
        phi8 = 0x23C5D035;
    } else {
        if (field<uint32_t>(in_edi, 0x20) != 1) goto L_007B4C84;
        phi8 = 0x7198E576;
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x7c), 0x58), 0x14);
    invoke(_ct, phi8, 0);
    L_007B4C84:;
    ++field<uint32_t>(in_edi, 0x28);
    if (field<uint32_t>(in_edi, 0x28) == field<uint32_t>(in_edi, 0x24)) {
        t102 = field<uint32_t>(in_edi, 0x28) - 1;
        field<uint32_t>(in_edi, 0x38) = 11;
        field<uint32_t>(in_edi, 0x28) = t102;
        goto L_007B4CA4;
    }
    if ((int32_t)field<uint32_t>(in_edi, 0x28) < (int32_t)field<uint32_t>(in_edi, 0x24)) {
        field<uint8_t>(in_edi, 0x2d) = 1;
    }
    if (field<uint32_t>(in_edi, 0x20) == 1) {
        g_00EAEEB8 = field<uint32_t>(in_edi, 0x50);
        field<uint32_t>(g_00EAEEB8, 0x4) = field<uint32_t>(in_edi, 0x54);
        field<uint32_t>(g_00EAEEB8, 0x8) = field<uint32_t>(in_edi, 0x58);
        field<uint32_t>(g_00EAEEB8, 0xc) = field<uint32_t>(in_edi, 0x5c);
        field<uint32_t>(g_00EAEEB8, 0x10) = field<uint32_t>(in_edi, 0x60);
        field<uint32_t>(g_00EAEE5C, 0x94) = field<uint32_t>(in_edi, 0x54);
        field<uint32_t>(g_00EAEE5C, 0x98) = field<uint32_t>(in_edi, 0x50);
        goto L_007B4D18;
    }
    if (field<uint32_t>(in_edi, 0x20) == 0) {
        sub_006F41D0(g_00EAEEB8);
    }
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x90));
    }
    return 0;
    L_007B4CA4:;
    L_007B4D18:;
    L_007B4D38:;
}
// 0x007B4D50 - clTitleSelectScene__panel_build
// @lift 007B4D50
// @branches 69
// @indirect 0
// @calls 004B8C30, 00402DE0, 00884F90, 004B7AC0, 004B75D0, 004032B0, 007FB330, 007FB6A0, 007B5690, 007FB820, 007B56C0, 007B4730
uint32_t clTitleSelectScene__panel_build(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1)
{
    double _fp0;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t323;
    uint32_t ecx_clobber = guest_undefined();
    uint32_t _ct;
    uint32_t esi_unk = guest_undefined();
    uint32_t _jt;
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t r332;
    uint32_t __pf__ = guest_undefined();
    uint32_t t333;
    uint32_t edi_unk = guest_undefined();
    uint32_t r338;
    uint32_t t340;
    uint32_t t344;
    uint32_t t341;
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t fpu_sw = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t r348;
    uint32_t t354;
    uint32_t r356;
    uint32_t r357;
    uint32_t t362;
    uint32_t t358;
    uint32_t r370;
    uint32_t phi1;
    uint32_t r372;
    uint32_t r379;
    uint32_t t382;
    uint32_t t380;
    uint32_t t384;
    uint32_t t385;
    uint32_t t386;
    uint32_t r394;
    uint32_t r395;
    uint32_t t397;
    uint32_t r401;
    uint32_t t410;
    uint32_t r411;
    uint32_t r412;
    uint32_t r419;
    uint32_t t421;
    uint32_t phi2;
    uint32_t t424;
    uint32_t ebp_unk = guest_undefined();
    uint32_t v_m10;
    uint32_t v_mC;
    uint32_t v_m8;
    (void)in_edi;
    (void)a3;
    sub_004B8C30(in_esi, in_ebx);
    sub_004B8C30(field<uint32_t>(a0, 0x4));
    gmem<uint8_t>(a0 + 0x94 + 0x75) = 1;
    if (field<uint32_t>(a0, 0x9c) == 0) goto L_007B4DB8;
    if (gmem<uint8_t>(a0 + 0x94 + 0x74) == 0) {
        sub_00402DE0(a0 + 0x94);
    }
    if (field<uint32_t>(a0, 0x9c) != 0) {
        t323 = field<uint32_t>(a0, 0x9c);
        gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
        sub_00884F90(t323, ecx_clobber);
        _ct = field<uint32_t>(field<uint32_t>(a0, 0xec), 0x8);
        invoke(_ct);
    }
    if (field<uint8_t>(esi_unk, 0x74) == 0) goto L_007B55D7;
    if (field<uint32_t>(a0, 0x38) - 1 > 0x10) goto L_007B553A;
    _jt = gmem<uint32_t>((field<uint32_t>(a0, 0x38) - 1) * 4 + 0x7B55E0);
    if (_jt != 0x7B4DE2) {
        if (_jt == 0x7B4E50) goto L_007B4E50;
        if (_jt == 0x7B4F0A) goto L_007B4F0A;
        if (_jt == 0x7B4FDB) goto L_007B4FDB;
        if (_jt == 0x7B500B) goto L_007B500B;
        if (_jt == 0x7B5032) goto L_007B5032;
        if (_jt == 0x7B50A9) goto L_007B50A9;
        if (_jt == 0x7B5117) goto L_007B5117;
        if (_jt == 0x7B5185) goto L_007B5185;
        if (_jt == 0x7B51AC) goto L_007B51AC;
        if (_jt == 0x7B52EA) goto L_007B52EA;
        if (_jt == 0x7B539B) goto L_007B539B;
        if (_jt == 0x7B53C8) goto L_007B53C8;
        if (_jt == 0x7B5475) goto L_007B5475;
        if (_jt == 0x7B54B6) goto L_007B54B6;
        if (_jt == 0x7B54DC) goto L_007B54DC;
        if (_jt == 0x7B551E) goto L_007B551E;
    return invoke(_jt, a0, a1);
    }
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    field<uint32_t>(a0, 0x30) = _fp0;
    field<uint8_t>(a0, 0x34) = 1;
    _ct = field<uint32_t>(field<uint32_t>(esi_unk, 0x58), 0x14);
    invoke(_ct, 0x2EBF051B, 1);
    _ct = field<uint32_t>(field<uint32_t>(esi_unk, 0x58), 0x14);
    invoke(_ct, 0xCBEF2761, 0);
    field<uint32_t>(a0, 0x38) = 2;
    if (g_00EC2A34 == 0) goto L_007B553C;
    sub_004B7AC0(g_00EC2A34, 5, 0xFFFFFFFF);
    if (g_00EC2A34 == 0) goto L_007B553C;
    sub_004B75D0(0, g_00EC2A34, 0x6E0);
    goto L_007B553C;
    L_007B4E50:;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    r332 = sub_004032B0(esi_unk, 0x2EBF051B);
    if ((uint8_t)r332 != 0) goto L_007B553C;
    if (field<uint32_t>(a0, 0x78) == 1) {
        if (__pf__) goto L_007B553C;
        t333 = field<uint32_t>(g_00EAEE6C, 0x14);
        field<uint8_t>(g_00EC2A08, 0x165) = 1;
        field<uint32_t>(a0, 0x30) = _fp0;
        field<uint8_t>(a0, 0x34) = 1;
        sub_007FB330(g_00EC2A08, 1);
        field<uint8_t>(t333, 0xec2) = 1;
        field<uint8_t>(t333, 0xebd) = 1;
        if (field<uint8_t>(t333, 0x481) == 0) {
            field<uint8_t>(edi_unk, 0x481) = 0;
        } else {
            field<uint8_t>(edi_unk, 0x480) = 1;
            field<uint32_t>(edi_unk, 0x47c) = _fp0;
        }
        sub_007FB6A0(edi_unk);
        sub_007B5690();
        field<uint32_t>(a0, 0x38) = 3;
        goto L_007B553C;
    }
    field<uint8_t>(g_00EC2A08, 0x165) = 1;
    field<uint32_t>(a0, 0x38) = 3;
    goto L_007B553C;
    L_007B4F0A:;
    if (field<uint32_t>(a0, 0x78) == 1) {
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        r338 = sub_007FB820();
        if (r338 != 0) {
            if (field<uint8_t>(g_00EAEE6C, 0x6b) == 0) goto L_007B553C;
        }
        t340 = field<uint32_t>(g_00EAEE6C, 0x14);
        field<uint8_t>(g_00EC2A08, 0x165) = 0;
        field<uint8_t>(t340, 0x481) = 1;
        field<uint32_t>(a0, 0x30) = _fp0;
        field<uint8_t>(a0, 0x34) = 0;
        t341 = gmem<uint32_t>(g_00EAEEB8);
        v_m10 = field<uint32_t>(g_00EAEEB8, 0x8);
        t344 = field<uint32_t>(g_00EAEEB8, 0x10);
        v_mC = field<uint32_t>(g_00EAEEB8, 0xc);
        v_m8 = t344;
        if (t341 != field<uint32_t>(a0, 0x50)) goto L_007B5026;
        if (edx_unk != field<uint32_t>(a0, 0x54)) goto L_007B5026;
        _ct = field<uint32_t>(field<uint32_t>(a0, 0xec), 0x14);
        invoke(_ct, 0xE8040C70, 1);
        field<uint32_t>(a0, 0x38) = 4;
        goto L_007B553C;
    }
    _fp0 = field<uint32_t>(a0, 0x30);
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) {
        if (field<uint8_t>(ecx_unk, 0x6b) == 0) goto L_007B553A;
    }
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    field<uint8_t>(g_00EC2A08, 0x165) = 0;
    field<uint32_t>(a0, 0x30) = _fp0;
    field<uint8_t>(a0, 0x34) = 0;
    field<uint32_t>(a0, 0x38) = 6;
    goto L_007B553C;
    L_007B4FDB:;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    r348 = sub_004032B0(a0 + 0x94, 0xE8040C70);
    if ((uint8_t)r348 != 0) goto L_007B553C;
    field<uint8_t>(a0, 0x34) = 1;
    field<uint32_t>(a0, 0x30) = _fp0;
    field<uint32_t>(a0, 0x38) = 5;
    goto L_007B553C;
    L_007B500B:;
    if (parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41)) goto L_007B553A;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    field<uint32_t>(a0, 0x30) = _fp0;
    field<uint8_t>(a0, 0x34) = 0;
    L_007B5026:;
    field<uint32_t>(a0, 0x38) = 6;
    goto L_007B553C;
    L_007B5032:;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _ct = field<uint32_t>(field<uint32_t>(esi_unk, 0x58), 0x14);
    invoke(_ct, 0x2EBF051B, 2);
    _ct = field<uint32_t>(field<uint32_t>(a0, 0xec), 0x14);
    invoke(_ct, 0xE8040C70, 2);
    if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x482) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x450), 0x14);
        invoke(_ct, 0x7EAE8651, 2);
        t354 = field<uint32_t>(g_00EAEE6C, 0x14);
        field<uint16_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x480) = 0;
        field<uint8_t>(t354, 0x482) = 0;
    }
    sub_007B56C0();
    field<uint32_t>(a0, 0x38) = 7;
    goto L_007B553C;
    L_007B50A9:;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    r356 = sub_004032B0(esi_unk, 0x2EBF051B);
    if ((uint8_t)r356 != 0) goto L_007B553C;
    r357 = sub_004032B0(a0 + 0x94, 0xE8040C70);
    if ((uint8_t)r357 != 0) goto L_007B553C;
    t358 = gmem<uint32_t>(g_00EAEEB8);
    v_m10 = field<uint32_t>(g_00EAEEB8, 0x8);
    t362 = field<uint32_t>(g_00EAEEB8, 0x10);
    v_mC = field<uint32_t>(g_00EAEEB8, 0xc);
    v_m8 = t362;
    if (t358 != field<uint32_t>(a0, 0x50)) goto L_007B510B;
    if (edx_unk == field<uint32_t>(a0, 0x54)) {
        field<uint32_t>(a0, 0x38) = 0x12;
        goto L_007B553C;
    }
    field<uint32_t>(a0, 0x38) = 8;
    goto L_007B553C;
    L_007B5117:;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _ct = field<uint32_t>(field<uint32_t>(esi_unk, 0x58), 0x14);
    invoke(_ct, 0x64545C59, 1);
    _ct = field<uint32_t>(field<uint32_t>(esi_unk, 0x58), 0x14);
    invoke(_ct, 0x77588537, 1);
    sub_007FB330(g_00EAEE6C, 1);
    sub_007FB6A0(field<uint32_t>(g_00EAEE6C, 0x14));
    sub_007B5690();
    field<uint32_t>(a0, 0x38) = 9;
    goto L_007B553C;
    L_007B5185:;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    r370 = sub_004032B0(esi_unk, 0x64545C59);
    if ((uint8_t)r370 != 0) goto L_007B553C;
    field<uint32_t>(a0, 0x38) = 10;
    field<uint8_t>(a0, 0x2c) = 1;
    goto L_007B553C;
    L_007B51AC:;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    if (field<uint8_t>(a0, 0x2d) == 0) goto L_007B553C;
    if (field<uint32_t>(a0, 0x28) >= field<uint32_t>(a0, 0x24)) goto L_007B553C;
    if (field<uint8_t>(a0, 0x2e) == 0) {
        if (field<uint32_t>(a0, 0x20) != 1) {
            phi1 = 0x2A172F6A;
        } else {
            if (field<uint32_t>(a0, 0x20) != 0) goto L_007B553C;
            phi1 = 0xC6362B20;
        }
        r372 = sub_004032B0(esi_unk, phi1);
        if ((uint8_t)(r372 & 0xFFFFFF00 | (uint8_t)r372 == 0 & 0xFF) == 0) goto L_007B553C;
        _ct = field<uint32_t>(field<uint32_t>(esi_unk, 0x58), 0x14);
        invoke(_ct, 0x77588537, 2);
        _ct = field<uint32_t>(field<uint32_t>(esi_unk, 0x58), 0x14);
        invoke(_ct, 0x404C424E, 0);
        _ct = field<uint32_t>(field<uint32_t>(esi_unk, 0x58), 0x14);
        invoke(_ct, 0x2A172F6A, 0);
        _ct = field<uint32_t>(field<uint32_t>(esi_unk, 0x58), 0x14);
        invoke(_ct, 0xAC6D4604, 0);
        _ct = field<uint32_t>(field<uint32_t>(esi_unk, 0x58), 0x14);
        invoke(_ct, 0xC6362B20, 0);
        field<uint8_t>(a0, 0x2e) = 1;
        goto L_007B553C;
    }
    r379 = sub_004032B0(esi_unk, 0x77588537);
    if ((uint8_t)r379 != 0) goto L_007B553C;
    if (field<uint32_t>(a0, 0x20) == 1) {
        t380 = field<uint32_t>(a0, 0x58);
        t382 = field<uint32_t>(a0, 0x54);
        field<uint32_t>(a0, 0x3c) = field<uint32_t>(a0, 0x50);
        t384 = field<uint32_t>(a0, 0x5c);
        field<uint32_t>(a0, 0x40) = t382;
        t385 = field<uint32_t>(a0, 0x60);
        field<uint32_t>(a0, 0x44) = t380;
        field<uint32_t>(a0, 0x48) = t384;
        field<uint32_t>(a0, 0x4c) = t385;
    }
    if (field<uint32_t>(a0, 0x28) != 3) {
        t386 = a0 + (field<uint32_t>(a0, 0x28) + field<uint32_t>(a0, 0x28) * 4 + 0x19) * 4;
        field<uint32_t>(a0, 0x50) = gmem<uint32_t>(a0 + (field<uint32_t>(a0, 0x28) + field<uint32_t>(a0, 0x28) * 4 + 0x19) * 4);
        field<uint32_t>(a0, 0x54) = field<uint32_t>(t386, 0x4);
        field<uint32_t>(a0, 0x58) = field<uint32_t>(t386, 0x8);
        field<uint32_t>(a0, 0x5c) = field<uint32_t>(t386, 0xc);
        field<uint32_t>(a0, 0x60) = field<uint32_t>(t386, 0x10);
    }
    _ct = field<uint32_t>(field<uint32_t>(esi_unk, 0x58), 0x14);
    invoke(_ct, 0x77588537, 3);
    sub_007B4730();
    field<uint8_t>(a0, 0x2d) = 0;
    goto L_007B553C;
    L_007B52EA:;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    r394 = sub_004032B0(esi_unk, 0x2A172F6A);
    if ((uint8_t)r394 != 0) goto L_007B553C;
    r395 = sub_004032B0(esi_unk, 0xC6362B20);
    if ((uint8_t)r395 != 0) goto L_007B553C;
    if (field<uint32_t>(a0, 0x20) == 0) {
        if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x482) != (uint8_t)eax_unk) {
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x450), 0x14);
            invoke(_ct, 0x7EAE8651, 2);
            t397 = field<uint32_t>(g_00EAEE6C, 0x14);
            field<uint16_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x480) = 0;
            field<uint8_t>(t397, 0x482) = 0;
        }
        _ct = field<uint32_t>(field<uint32_t>(esi_unk, 0x58), 0x14);
        invoke(_ct, 0x64545C59, 2);
    }
    _ct = field<uint32_t>(field<uint32_t>(esi_unk, 0x58), 0x14);
    invoke(_ct, 0x77588537, 2);
    sub_007B56C0(g_00EAEE6C);
    field<uint32_t>(a0, 0x38) = 12;
    goto L_007B553C;
    L_007B539B:;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    r401 = sub_004032B0(esi_unk, 0x64545C59);
    if ((uint8_t)r401 != 0) goto L_007B553C;
    field<uint32_t>(a0, 0x38) = 13;
    goto L_007B553C;
    L_007B53C8:;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _ct = field<uint32_t>(field<uint32_t>(esi_unk, 0x58), 0x14);
    invoke(_ct, 0xADC043E2, 1);
    _ct = field<uint32_t>(field<uint32_t>(esi_unk, 0x58), 0x14);
    invoke(_ct, 0xCBEF2761, 1);
    _ct = field<uint32_t>(field<uint32_t>(esi_unk, 0x58), 0x14);
    invoke(_ct, 0x616A9DF0, 1);
    _ct = field<uint32_t>(field<uint32_t>(esi_unk, 0x58), 0x14);
    invoke(_ct, 0xBF59D5E5, 0);
    field<uint32_t>(a0, 0x38) = 14;
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, 0x6E1);
    }
    if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x482) == 0) goto L_007B553C;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x450), 0x14);
    invoke(_ct, 0x7EAE8651, 2);
    t410 = field<uint32_t>(g_00EAEE6C, 0x14);
    field<uint16_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x480) = 0;
    field<uint8_t>(t410, 0x482) = 0;
    goto L_007B553C;
    L_007B5475:;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    r411 = sub_004032B0(esi_unk, 0xADC043E2);
    if ((uint8_t)r411 != 0) goto L_007B553C;
    r412 = sub_004032B0(esi_unk, 0xCBEF2761);
    if ((uint8_t)r412 != 0) goto L_007B553C;
    field<uint8_t>(a0, 0x34) = 1;
    field<uint32_t>(a0, 0x30) = _fp0;
    field<uint32_t>(a0, 0x38) = 15;
    goto L_007B553C;
    L_007B54B6:;
    _fp0 = field<uint32_t>(a0, 0x30);
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) {
        if (field<uint8_t>(ecx_unk, 0x6b) == 0) goto L_007B553A;
    }
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    field<uint32_t>(a0, 0x30) = _fp0;
    field<uint8_t>(a0, 0x34) = 0;
    field<uint32_t>(a0, 0x38) = 0x10;
    goto L_007B553C;
    L_007B54DC:;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _ct = field<uint32_t>(field<uint32_t>(esi_unk, 0x58), 0x14);
    invoke(_ct, 0x64545C59, 2);
    _ct = field<uint32_t>(field<uint32_t>(esi_unk, 0x58), 0x14);
    invoke(_ct, 0xCBEF2761, 2);
    _ct = field<uint32_t>(field<uint32_t>(esi_unk, 0x58), 0x14);
    invoke(_ct, 0x616A9DF0, 2);
    field<uint32_t>(a0, 0x38) = 0x11;
    goto L_007B553C;
    L_007B551E:;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    r419 = sub_004032B0(esi_unk, 0x64545C59);
    if ((uint8_t)r419 != 0) goto L_007B553C;
    field<uint32_t>(a0, 0x38) = 0x12;
    goto L_007B553C;
    L_007B553A:;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    L_007B553C:;
    if (field<uint8_t>(a0, 0x2c) != 0) {
        t421 = field<uint32_t>(a0, 0x7c) + 0x58;
        field<uint32_t>(a0, 0x20) = 0;
        _ct = gmem<uint32_t>(gmem<uint32_t>(t421) + 0x14);
        invoke(_ct, 0x404C424E, 1);
        if (field<uint32_t>(a0, 0x20) != 0) {
            phi2 = 0x23C5D035;
        } else {
            if (field<uint32_t>(a0, 0x20) != 1) goto L_007B558C;
            phi2 = 0x7198E576;
        }
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x7c), 0x58), 0x14);
        invoke(_ct, phi2, 1);
        L_007B558C:;
        t424 = field<uint32_t>(g_00EAEE6C, 0x14);
        field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xec2) = 1;
        field<uint8_t>(t424, 0xebd) = 1;
        if (field<uint8_t>(t424, 0x481) == 0) {
            field<uint8_t>(eax_unk, 0x481) = 0;
        } else {
            field<uint8_t>(eax_unk, 0x480) = 1;
            field<uint32_t>(eax_unk, 0x47c) = _fp0;
        }
        field<uint8_t>(a0, 0x2c) = 0;
    }
    if (field<uint8_t>(a0, 0x34) != 0) {
        _fp0 = field<uint32_t>(a0, 0x30);
        _fp0 = _fp0 + field<uint32_t>(ebp_unk, 0xc);
        field<uint32_t>(a0, 0x30) = _fp0;
    }
    return 0;
    L_007B4DB8:;
    L_007B510B:;
    L_007B55D7:;
}
// 0x007B5630 - clTitleSelectScene__helper_007B5630
// @lift 007B5630
// @this ecx
// @branches 8
// @indirect 0
// @calls 00885AD0
uint32_t sub_007B5630(uint32_t self, uint32_t in_esi, uint32_t a0)
{
    uint32_t _ct;
    uint32_t r10;
    (void)self;
    (void)a0;
    if (gmem<uint8_t>(gmem<uint32_t>(gmem<uint32_t>(in_esi)) + 0x40) == 0) goto L_007B568F;
    if (field<uint8_t>(field<uint32_t>(in_esi, 0x4), 0x40) == 0) goto L_007B568F;
    if (field<uint8_t>(field<uint32_t>(in_esi, 0x8), 0x38) == 0) goto L_007B568F;
    if (field<uint8_t>(field<uint32_t>(in_esi, 0xc), 0x38) == 0) goto L_007B568F;
    _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x4);
    r10 = invoke(_ct);
    if ((uint8_t)r10 == 0) goto L_007B568F;
    if (field<uint8_t>(in_esi, 0x108) == 0) goto L_007B568F;
    if (field<uint32_t>(field<uint32_t>(in_esi, 0x7c), 0x8) != 0) {
        sub_00885AD0();
    }
    if (field<uint32_t>(in_esi, 0x9c) != 0) {
    return sub_00885AD0();
    }
    return 0;
    L_007B568F:;
}
// 0x007F8E40 - clTitleSelectScene__vslot6_00A09C04
// @lift 007F8E40
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clTitleSelectScene__vslot6_00A09C04(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0xb4) == 0) {
        sub_00833670(self, 0xA09BB0, in_esi);
    }
    if (field<uint32_t>(self, 0xb8) < 0x10) goto L_007F8E73;
    L_007F8E73:;
    return 0;
}
// 0x007F8E80 - clTitleSelectScene__vtable_init_007F8E80
// @lift 007F8E80
// @branches 0
// @indirect 0
// @calls 007E89D0, 007B3BE0
uint32_t sub_007F8E80(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t a3, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)d0;
    g_exceptionList = frame - 12;
    sub_007E89D0(a0, g_00A57ABC ^ frame, in_esi, in_ebx, g_exceptionList, 0x917D66, 0xFFFFFFFF, a3);
    v_m8 = 0;
    a0 = 0xA09C04;
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    v_m8 = 1;
    sub_007B3BE0(a0 + 0xC0);
    field<uint8_t>(a0, 0x1cc) = 0;
    g_exceptionList = v_m10;
    return a0;
}
// 0x007F8F00 - clTitleSelectScene__dtor_00A09C04
// @lift 007F8F00
// @this ecx
// @branches 1
// @indirect 0
// @calls 007F8F30
uint32_t clTitleSelectScene__dtor_00A09C04(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007F8F30(self, guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007F8F30 - clTitleSelectScene__vtable_init_007F8F30
// @lift 007F8F30
// @this ecx
// @branches 1
// @indirect 0
// @calls 007B3F00, 007E8F40
uint32_t sub_007F8F30(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t14;
    uint32_t v_m10 = guest_undefined();
    uint32_t r16;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)a4;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0xA09C04;
    v_m8 = 1;
    sub_007B3F00(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), a0 + 0xC0, g_00A57ABC ^ frame, in_esi, g_exceptionList, 0x9160C6, 0xFFFFFFFF, a1);
    if (field<uint32_t>(a0, 0xb8) >= 0x10) {
        t14 = field<uint32_t>(a0, 0xa4);
        --g_00EAF02C;
        free(t14, t14);
    }
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    r16 = sub_007E8F40(a0);
    g_exceptionList = v_m10;
    return r16;
}
// 0x007F8FC0 - clTitleSelectScene__vslot7_00A09C04
// @lift 007F8FC0
// @this ecx
// @branches 0
// @indirect 0
// @calls 007B4020
uint32_t clTitleSelectScene__vslot7_00A09C04(uint32_t self, uint32_t in_edi)
{
    return sub_007B4020(self, in_edi);
}
// 0x007F8FD0 - clTitleSelectScene__vslot8_00A09C04
// @lift 007F8FD0
// @branches 0
// @indirect 0
uint32_t clTitleSelectScene__vslot8_00A09C04()
{
    field<uint32_t>(g_00EC2A08, 0x16c) = 1;
    return g_00EC2A08;
}
// 0x007F8FE0 - clTitleSelectScene__vslot9_00A09C04
// @lift 007F8FE0
// @branches 0
// @indirect 0
uint32_t clTitleSelectScene__vslot9_00A09C04()
{
    field<uint32_t>(g_00EC2A08, 0x16c) = 0;
    return g_00EC2A08;
}
// 0x007F8FF0 - clTitleSelectScene__vslot11_00A09C04
// @lift 007F8FF0
// @this ecx
// @branches 6
// @indirect 0
uint32_t clTitleSelectScene__vslot11_00A09C04(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r4;
    uint32_t eax_unk = guest_undefined();
    (void)in_esi;
    if (field<uint8_t>(field<uint32_t>(self, 0xc0), 0x40) == 0) goto L_007F9045;
    if (field<uint8_t>(field<uint32_t>(self, 0xc4), 0x40) == 0) goto L_007F9045;
    if (field<uint8_t>(field<uint32_t>(self, 0xc8), 0x38) == 0) goto L_007F9045;
    if (field<uint8_t>(field<uint32_t>(self, 0xcc), 0x38) == 0) goto L_007F9045;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x144), 0x4);
    r4 = invoke(_ct);
    if ((uint8_t)r4 == 0) goto L_007F9045;
    if (field<uint8_t>(self, 0x1c8) != 0) {
        return eax_unk & 0xFFFFFF00 | 1;
    }
    return eax_unk & 0xFFFFFF00;
    L_007F9045:;
}
// 0x007F9050 - clTitleSelectScene__vslot12_00A09C04
// @lift 007F9050
// @this ecx
// @branches 0
// @indirect 0
// @calls 007B48A0
uint32_t clTitleSelectScene__vslot12_00A09C04(uint32_t self, uint32_t in_esi)
{
    return sub_007B48A0(self, guest_undefined(), in_esi);
}
// 0x007F9060 - clTitleSelectScene__vslot14_00A09C04
// @lift 007F9060
// @this ecx
// @branches 0
// @indirect 0
uint32_t clTitleSelectScene__vslot14_00A09C04(uint32_t self)
{
    return field<uint32_t>(self, 0xe0);
}
// 0x007F9070 - clTitleSelectScene__vslot15_00A09C04
// @lift 007F9070
// @this ecx
// @branches 0
// @indirect 0
// @calls 007B4940
uint32_t clTitleSelectScene__vslot15_00A09C04(uint32_t self)
{
    return sub_007B4940(guest_undefined(), self, guest_undefined(), guest_undefined());
}
// 0x007F9080 - clTitleSelectScene__vslot16_00A09C04
// @lift 007F9080
// @this ecx
// @branches 0
// @indirect 0
// @calls 007B4A20
uint32_t clTitleSelectScene__vslot16_00A09C04(uint32_t self)
{
    return sub_007B4A20(guest_undefined(), self, guest_undefined(), guest_undefined());
}
// 0x007F9090 - clTitleSelectScene__vslot17_00A09C04
// @lift 007F9090
// @this ecx
// @branches 1
// @indirect 0
// @calls 007B4B00
uint32_t clTitleSelectScene__vslot17_00A09C04(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t ecx_clobber = guest_undefined();
    uint32_t t11;
    uint32_t t12;
    sub_007B4B00(self, guest_undefined(), guest_undefined(), in_edi, in_esi);
    if (field<uint8_t>(field<uint32_t>(field<uint32_t>(self, 0x3c), 0x14), 0xebd) != (uint8_t)(ecx_clobber & 0xFFFFFF00)) {
        t11 = field<uint32_t>(field<uint32_t>(self, 0x3c), 0x14);
        field<uint8_t>(field<uint32_t>(field<uint32_t>(self, 0x3c), 0x14), 0x480) = (uint8_t)(ecx_clobber & 0xFFFFFF00);
        field<uint8_t>(t11, 0x481) = (uint8_t)(ecx_clobber & 0xFFFFFF00);
        return t11;
    }
    t12 = field<uint32_t>(field<uint32_t>(self, 0x3c), 0x14);
    field<uint8_t>(field<uint32_t>(field<uint32_t>(self, 0x3c), 0x14), 0xebc) = (uint8_t)(ecx_clobber & 0xFFFFFF00);
    return t12;
}
// 0x007F90D0 - clTitleSelectScene__vslot18_00A09C04
// @lift 007F90D0
// @this ecx
// @branches 10
// @indirect 0
// @calls 007FB820, 007B4D50
uint32_t clTitleSelectScene__vslot18_00A09C04(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t _ct;
    uint32_t r28;
    uint32_t r30;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    double _fp0 = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    (void)a0;
    if (field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) != 3) goto L_007F9176;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x30);
    r28 = invoke(_ct);
    if ((uint8_t)r28 != 0) {
        field<uint8_t>(g_00EC2A08, 0x165) = 1;
        if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x69) != 0) {
            if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6a) == 0) goto L_007F911C;
        }
        invoke(_ct);
        L_007F911C:;
        if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6b) != 0) goto L_007F9143;
        if (g_00EAEE6C == 0) goto L_007F9143;
        if (field<uint32_t>(g_00EAEE6C, 0x14) != 0) {
            r30 = sub_007FB820(field<uint32_t>(self, 0x3c));
            if ((uint8_t)(r30 & 0xFFFFFF00 | r30 == 0 & 0xFF) == 0) goto L_007F9176;
        }
        field<uint8_t>(g_00EC2A08, 0x165) = 0;
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x44);
        invoke(_ct);
        goto L_007F9176;
    }
    if (field<uint32_t>(self, 0xf8) != 0x12) goto L_007F9176;
    if (field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) == 6) {
        field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) = 0xFFFFFFFF;
        goto L_007F9176;
    }
    ++field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10);
    L_007F9176:;
    gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
    return sub_007B4D50(self + 0xC0, ecx_unk);
    L_007F9143:;
}
// 0x007F9190 - clTitleSelectScene__vslot19_00A09C04
// @lift 007F9190
// @this ecx
// @branches 0
// @indirect 0
// @calls 007B5630
uint32_t clTitleSelectScene__vslot19_00A09C04(uint32_t self, uint32_t in_esi)
{
    return sub_007B5630(self, guest_undefined(), in_esi);
}
    }
}
