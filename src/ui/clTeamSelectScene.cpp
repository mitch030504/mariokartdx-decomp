// ---------------------------------------------------------------------------
// clTeamSelectScene.cpp - reconstructed runtime sources, group "clTeamSelectScene" (22 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTeamSelectScene.h"
namespace mkdx {
    namespace ui {
// 0x007B3280 - clTeamSelectScene__helper_007B3280
// @lift 007B3280
// @this ecx
// @branches 10
// @indirect 0
uint32_t sub_007B3280(uint32_t self, uint32_t in_esi, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t _jt;
    uint32_t _ct;
    uint32_t r11;
    uint32_t eax_unk = guest_undefined();
    uint32_t phi1;
    uint32_t r12;
    double _fp0 = guest_undefined();
    (void)self;
    (void)a0;
    (void)a1;
    (void)a2;
    if (field<uint32_t>(g_00EAEE6C, 0x10) - 2 <= 3) {
        _jt = gmem<uint32_t>((field<uint32_t>(g_00EAEE6C, 0x10) - 2) * 4 + 0x7B330C);
        if (_jt != 0x7B3297) {
            if (_jt == 0x7B32CA) goto L_007B32CA;
            if (_jt == 0x7B32D3) goto L_007B32D3;
            if (_jt == 0x7B32D6) goto L_007B32D6;
    return invoke(_jt);
        }
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x20);
        r11 = invoke(_ct, 0x2651258C);
        if ((uint8_t)r11 == 2) goto L_007B32B7;
        if ((uint8_t)eax_unk != 4) {
            phi1 = 1;
            goto L_007B32B9;
        }
        phi1 = 0;
        L_007B32B9:;
        if ((uint8_t)(phi1 & 0xFFFFFF00 | (uint8_t)phi1 == 0 & 0xFF) == 0) goto L_007B3308;
        field<uint8_t>(in_esi, 0xa4) = 1;
        return eax_unk & 0xFFFFFF00 | (uint8_t)eax_unk == 0 & 0xFF;
        L_007B32CA:;
        field<uint8_t>(in_esi, 0x8) = 1;
        field<uint32_t>(in_esi, 0x4) = _fp0;
        L_007B32D3:;
        return eax_unk & 0xFFFFFF00 | 1;
        L_007B32D6:;
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x20);
        r12 = invoke(_ct, 0x2651258C);
        if ((uint8_t)r12 == 2) goto L_007B32FC;
        if ((uint8_t)eax_unk != 4) {
            return 0;
        }
        return 1;
    }
    L_007B3308:;
    return 0;
    L_007B32B7:;
    L_007B32FC:;
}
// 0x007B37E0 - clTeamSelectScene__helper_007B37E0
// @lift 007B37E0
// @this ecx
// @branches 5
// @indirect 0
uint32_t sub_007B37E0(uint32_t self)
{
    uint32_t _jt;
    uint32_t ecx_unk = guest_undefined();
    uint32_t _ct;
    uint32_t r8;
    uint32_t eax_unk = guest_undefined();
    (void)self;
    if (field<uint32_t>(g_00EAEE6C, 0x10) - 2 <= 3) {
        _jt = gmem<uint32_t>((field<uint32_t>(g_00EAEE6C, 0x10) - 2) * 4 + 0x7B3830);
        if (_jt != 0x7B37F7) {
            if (_jt == 0x7B3827) goto L_007B3827;
    return invoke(_jt);
        }
        _ct = field<uint32_t>(field<uint32_t>(ecx_unk, 0x64), 0x20);
        r8 = invoke(_ct, 0xB2BAF740);
        if ((uint8_t)r8 == 2) goto L_007B381D;
        if ((uint8_t)eax_unk != 4) {
            return 0;
        }
        return 1;
        L_007B3827:;
        return eax_unk & 0xFFFFFF00 | 1;
    }
    return field<uint32_t>(g_00EAEE6C, 0x10) - 2 & 0xFFFFFF00;
    L_007B381D:;
}
// 0x007B3850 - helper_clTeamSelectScene_007B3850
// @lift 007B3850
// @branches 4
// @indirect 0
// @calls 004B75D0
uint32_t helper_clTeamSelectScene_007B3850(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t _ct;
    uint32_t r19;
    _ct = gmem<uint32_t>(gmem<uint32_t>(in_eax) + 0x8);
    r19 = invoke(_ct, in_esi, a3);
    if ((uint8_t)r19 == 0) goto L_007B38D1;
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, 0x1E);
    }
    if (a0 != 0) {
        if (a0 != 0) goto L_007B38D1;
        _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
        invoke(_ct, 0xA1319FDA, in_edi);
        _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    return invoke(_ct, 0xCB6AF2FE, in_edi);
    }
    _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    invoke(_ct, 0x28E6E548, in_edi);
    _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    invoke(_ct, 0x42BD886C, in_edi);
    L_007B38D1:;
    return 0;
}
// 0x007B38E0 - helper_clTeamSelectScene_007B38E0
// @lift 007B38E0
// @this ecx
// @branches 3
// @indirect 0
uint32_t helper_clTeamSelectScene_007B38E0(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r7;
    uint32_t eax_unk = guest_undefined();
    uint32_t r8;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x20);
    r7 = invoke(_ct, 0xB141D0DB, in_esi);
    if ((uint8_t)r7 != 2) {
        if ((uint8_t)eax_unk != 4) goto L_007B3919;
    }
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x18);
    r8 = invoke(_ct, 0xB141D0DB);
    if (r8 == 2) {
        return 1;
    }
    return 0;
    L_007B3919:;
}
// 0x007D6650 - clTeamSelectScene__member_007D6650
// @lift 007D6650
// @this ecx
// @branches 4
// @indirect 0
uint32_t clTeamSelectScene__member_007D6650(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t r7;
    uint32_t eax_unk = guest_undefined();
    uint32_t t8;
    uint32_t esi_unk = guest_undefined();
    double _fp0 = guest_undefined();
    (void)in_esi;
    (void)in_edi;
    if (field<uint8_t>(self, 0x217) != 0) goto L_007D66C7;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x1e0), 0x20);
    r7 = invoke(_ct, 0xAEE95844);
    if ((uint8_t)r7 != 2) {
        if ((uint8_t)eax_unk != 4) goto L_007D66C7;
    }
    t8 = field<uint32_t>(g_00EAEE6C, 0x14);
    field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xec2) = (uint8_t)(eax_unk & 0xFFFFFF00 | 1);
    field<uint8_t>(t8, 0xebd) = (uint8_t)(eax_unk & 0xFFFFFF00 | 1);
    if (field<uint8_t>(t8, 0x481) != 0) {
        field<uint8_t>(esi_unk, 0x481) = 0;
        field<uint32_t>(self, 0xc0) = 14;
    return 0;
    }
    field<uint8_t>(esi_unk, 0x480) = (uint8_t)eax_unk;
    field<uint32_t>(esi_unk, 0x47c) = _fp0;
    field<uint32_t>(self, 0xc0) = 14;
    L_007D66C7:;
    return 0;
}
// 0x007F6AF0 - clTeamSelectScene__vslot6_00A099DC
// @lift 007F6AF0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clTeamSelectScene__vslot6_00A099DC(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0xb4) == 0) {
        sub_00833670(self, 0xA098A8, in_esi);
    }
    if (field<uint32_t>(self, 0xb8) < 0x10) goto L_007F6B23;
    L_007F6B23:;
    return 0;
}
// 0x007F6B30 - clTeamSelectScene__vtable_init_007F6B30
// @lift 007F6B30
// @branches 4
// @indirect 0
// @calls 007E89D0, 007B2F60, 007B3750, 00402A20, 00402F90, 007FB330, 008C6F7E, 007D5310, 007D5490, 008C68A1
uint32_t sub_007F6B30(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t edx_clobber = guest_undefined();
    uint32_t t61;
    uint32_t esi_unk = guest_undefined();
    uint32_t v_mC8_unk = guest_undefined();
    uint32_t r66;
    uint32_t eax_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t r55 = guest_undefined();
    uint32_t phi1;
    uint32_t t71;
    uint32_t v_m14;
    uint32_t g_exceptionList;
    uint32_t v_mCC;
    uint32_t v_m8;
    uint32_t v_mC8;
    uint32_t v_mC4;
    uint32_t v_mA4;
    uint32_t v_mC0;
    uint32_t v_mB8;
    uint32_t v_m98;
    uint32_t v_m94;
    uint32_t v_m78;
    uint32_t v_m8C;
    uint32_t v_m6C;
    uint32_t v_m4C;
    uint32_t v_m68;
    uint32_t v_m40;
    uint32_t v_m60;
    uint32_t v_m20;
    uint32_t v_mA7;
    uint32_t v_m7B;
    uint32_t v_m4F;
    uint32_t v_m3C;
    uint32_t v_m34;
    uint32_t v_m23;
    double _fp0 = guest_undefined();
    (void)d0;
    (void)a5;
    v_m14 = g_00A57ABC ^ frame;
    g_exceptionList = frame - 12;
    v_mCC = a0;
    sub_007E89D0(a0, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx);
    v_m8 = 0;
    a0 = 0xA099DC;
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    v_m8 = 1;
    sub_007B2F60(a0 + 0xC0);
    v_m8 = 2;
    sub_007B3750(a0 + 0x17C, a0 + 0x17C);
    v_m8 = 3;
    gmem<uint32_t>(a0 + 0x214 + 0x4) = _fp0;
    v_mC8 = a0 + 0x214;
    field<uint32_t>(a0, 0x214) = 0x9DAB14;
    gmem<uint8_t>(a0 + 0x214 + 0x8) = 0;
    sub_00402A20(a0 + 0x214 + 12);
    gmem<uint32_t>(a0 + 0x214 + 0x84) = 0;
    gmem<uint32_t>(a0 + 0x214 + 0x88) = 0;
    v_m8 = 4;
    field<uint32_t>(a0, 0x214) = 0x9FB3C4;
    sub_00402F90(0x9FB3AC, a0 + 0x214 + 12);
    v_m8 = 5;
    field<uint8_t>(a0, 0x2a4) = (uint8_t)(edx_clobber & 0xFFFFFF00 | a1 & 0xFF);
    field<uint32_t>(a0, 0x2c4) = 0x1111;
    field<uint32_t>(a0, 0x2b8) = 0;
    field<uint32_t>(a0, 0x34) = 0xFFFFFFFF;
    gmem<uint32_t>(a0 + (g_00A7AF18 + g_00A7AF18 * 4) * 4 + 0x58) = 0x3210;
    gmem<uint32_t>(a0 + (g_00A7AF18 + g_00A7AF18 * 4 + 0x14) * 4) = 0x1B;
    gmem<uint8_t>(a0 + (g_00A7AF18 + g_00A7AF18 * 4) * 4 + 0x54) = 0;
    gmem<uint8_t>(a0 + (g_00A7AF18 + g_00A7AF18 * 4) * 4 + 0x48) = 0;
    t61 = field<uint32_t>(a0, 0x38);
    field<uint32_t>(field<uint32_t>(a0, 0x38), 0x47c) = _fp0;
    field<uint8_t>(t61, 0x483) = 0;
    field<uint32_t>(field<uint32_t>(a0, 0x38), 0x470) = 15;
    sub_007FB330(a0 + (g_00A7AF18 + g_00A7AF18 * 4) * 4, 1);
    v_mC8 = 3;
    goto L_007F6C90;
    L_007F6C90:;
    sub_008C6F7E(esi_unk - 8, 0, 0x2C);
    field<uint32_t>(esi_unk, 0xfffffffc) = 0;
    esi_unk = 0;
    field<uint32_t>(esi_unk, 0xc) = 0;
    field<uint32_t>(esi_unk, 0x10) = 0;
    field<uint16_t>(esi_unk, 0x14) = 0;
    field<uint32_t>(esi_unk, 0x18) = 0;
    v_mC8 = v_mC8_unk - 1;
    field<uint32_t>(esi_unk, 0xfffffff8) = 0;
    if (1) goto L_007F6C90;
    v_mC4 = g_00EB8FF4;
    v_mA4 = g_00EB9007;
    v_mC0 = g_00EB8FF8;
    v_mB8 = g_00EB9006;
    v_m98 = g_00EB9020;
    v_m94 = g_00EB9024;
    v_m78 = g_00EB9033;
    v_m8C = g_00EB9032;
    v_m6C = g_00EB904C;
    v_m4C = g_00EB905F;
    v_m68 = g_00EB9050;
    v_m40 = g_00EB9078;
    v_m60 = g_00EB905E;
    v_m20 = g_00EB908B;
    v_mA7 = 1;
    v_m7B = 1;
    v_m4F = 1;
    v_m3C = g_00EB907C;
    v_m34 = g_00EB908A;
    v_m23 = 1;
    v_mC8 = a0 + 0x2A8;
    do {
        ++g_00EAF02C;
        gmem<uint8_t>(a0 + esi_unk * 1 + 0x2BC) = 0;
        gmem<uint8_t>(a0 + esi_unk * 1 + 0x2C0) = 0;
        r66 = malloc(0x4B8);
        if (r66 == 0) {
            ChangeDisplaySettingsW(eax_unk, eax_unk);
            sprintf(0xEAB8A0, 0xA10178, 0x4B8, g_00EAF02C);
            MessageBoxA(edi_unk, 0xEAB8A0, 0xA10168, 0x51000);
        }
        field<uint32_t>(ebp_unk, 0xffffff34) = edi_unk;
        field<uint8_t>(ebp_unk, 0xfffffffc) = 6;
        if (edi_unk == 0) {
            sub_007D5310(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
            phi1 = r55;
        } else {
            phi1 = 0;
        }
        field<uint8_t>(ebp_unk, 0xfffffffc) = 5;
        t71 = field<uint32_t>(ebp_unk, 0xffffff3c);
        field<uint32_t>(ebp_unk, 0xffffff3c) = phi1;
        sub_007D5490(ebp_unk - 0xC0, phi1, ebp_unk - 0xC0, esi_unk);
        field<uint32_t>(ebp_unk, 0xffffff3c) = t71 + 4;
    } while ((int32_t)(esi_unk + 1) < 4);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffff0) ^ ebp_unk);
}
// 0x007F6E60 - clTeamSelectScene__dtor_00A099DC
// @lift 007F6E60
// @this ecx
// @branches 1
// @indirect 0
// @calls 007F6E90
uint32_t clTeamSelectScene__dtor_00A099DC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007F6E90(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007F6E90 - clTeamSelectScene__vtable_init_007F6E90
// @lift 007F6E90
// @this ecx
// @branches 28
// @indirect 0
// @calls 00402CD0, 007E8F40
uint32_t sub_007F6E90(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t _ct;
    uint32_t edi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t142;
    uint32_t eax_unk = guest_undefined();
    uint32_t t145;
    uint32_t t148;
    uint32_t t152;
    uint32_t t158;
    uint32_t t162;
    uint32_t t166;
    uint32_t t168;
    uint32_t t172;
    uint32_t r174;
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
    a0 = 0xA099DC;
    v_m8 = 4;
    do {
        if (gmem<uint32_t>(esi_unk) != 0) {
            _ct = gmem<uint32_t>(gmem<uint32_t>(ecx_unk));
            invoke(_ct, 1);
            esi_unk = 0;
        }
    } while (edi_unk != 1);
    t142 = field<uint32_t>(ebp_unk, 0x8) + 0x214;
    field<uint32_t>(ebp_unk, 0xfffffff0) = field<uint32_t>(ebp_unk, 0x8) + 0x214;
    t142 = 0x9DAB14;
    field<uint8_t>(ebp_unk, 0xfffffffc) = 5;
    if (field<uint32_t>(t142, 0x88) == 0) goto L_007F6F5D;
    eax_unk = gmem<uint32_t>(eax_unk) - 1;
    if (field<uint32_t>(esi_unk, 0x88) == 0) {
        if (field<uint32_t>(esi_unk, 0x84) != 0) {
            sub_00402CD0(edi_unk);
            --g_00EAF02C;
            free(edi_unk);
        }
        t145 = field<uint32_t>(esi_unk, 0x88);
        field<uint32_t>(esi_unk, 0x84) = 0;
        if (gmem<uint32_t>(t145) != 0) goto L_007F6F57;
        if (field<uint32_t>(eax_unk, 0x4) == 0) {
            --g_00EAF02C;
            free(eax_unk);
        }
        field<uint32_t>(esi_unk, 0x88) = 0;
    }
    field<uint8_t>(ebp_unk, 0xfffffffc) = 3;
    sub_00402CD0(esi_unk + 12);
    t148 = field<uint32_t>(ebp_unk, 0x8) + 0x17C;
    field<uint32_t>(ebp_unk, 0xfffffff0) = field<uint32_t>(ebp_unk, 0x8) + 0x17C;
    t148 = 0x9DAB14;
    field<uint8_t>(ebp_unk, 0xfffffffc) = 6;
    if (field<uint32_t>(t148, 0x88) == 0) goto L_007F6FE4;
    eax_unk = gmem<uint32_t>(eax_unk) - 1;
    if (field<uint32_t>(esi_unk, 0x88) == 0) {
        if (field<uint32_t>(esi_unk, 0x84) != 0) {
            sub_00402CD0(edi_unk);
            --g_00EAF02C;
            free(edi_unk);
        }
        t152 = field<uint32_t>(esi_unk, 0x88);
        field<uint32_t>(esi_unk, 0x84) = 0;
        if (gmem<uint32_t>(t152) != 0) goto L_007F6FDB;
        if (field<uint32_t>(eax_unk, 0x4) == 0) {
            --g_00EAF02C;
            free(eax_unk);
        }
        field<uint32_t>(esi_unk, 0x88) = 0;
    }
    field<uint8_t>(ebp_unk, 0xfffffffc) = 2;
    sub_00402CD0(esi_unk + 12);
    field<uint32_t>(ebp_unk, 0xfffffff0) = edi_unk + 0xC0;
    field<uint32_t>(edi_unk, 0xc0) = 0x9FB374;
    field<uint8_t>(ebp_unk, 0xfffffffc) = 8;
    if (gmem<uint32_t>(edi_unk + 0xC0 + 0xB8) == 0) goto L_007F7057;
    --gmem<uint32_t>(gmem<uint32_t>(edi_unk + 0xC0 + 0xB8));
    if (gmem<uint32_t>(gmem<uint32_t>(edi_unk + 0xC0 + 0xB8)) == 0) {
        if (gmem<uint32_t>(edi_unk + 0xC0 + 0xB4) != 0) {
            _ct = gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(edi_unk + 0xC0 + 0xB4)));
            invoke(_ct, 1);
        }
        t158 = gmem<uint32_t>(edi_unk + 0xC0 + 0xB8);
        gmem<uint32_t>(edi_unk + 0xC0 + 0xB4) = 0;
        if (gmem<uint32_t>(t158) != 0) goto L_007F7051;
        if (field<uint32_t>(eax_unk, 0x4) == 0) {
            --g_00EAF02C;
            free(eax_unk);
        }
        gmem<uint32_t>(edi_unk + 0xC0 + 0xB8) = 0;
    }
    field<uint8_t>(ebp_unk, 0xfffffffc) = 7;
    if (gmem<uint32_t>(edi_unk + 0xC0 + 0xB0) == 0) goto L_007F70AE;
    --gmem<uint32_t>(gmem<uint32_t>(edi_unk + 0xC0 + 0xB0));
    if (gmem<uint32_t>(gmem<uint32_t>(edi_unk + 0xC0 + 0xB0)) == 0) {
        if (gmem<uint32_t>(edi_unk + 0xC0 + 0xAC) != 0) {
            _ct = gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(edi_unk + 0xC0 + 0xAC)));
            invoke(_ct, 1);
        }
        t162 = gmem<uint32_t>(edi_unk + 0xC0 + 0xB0);
        gmem<uint32_t>(edi_unk + 0xC0 + 0xAC) = 0;
        if (gmem<uint32_t>(t162) != 0) goto L_007F70A8;
        if (field<uint32_t>(eax_unk, 0x4) == 0) {
            --g_00EAF02C;
            free(eax_unk);
        }
        gmem<uint32_t>(edi_unk + 0xC0 + 0xB0) = 0;
    }
    field<uint32_t>(edi_unk, 0xc0) = 0x9DAB14;
    field<uint8_t>(ebp_unk, 0xfffffffc) = 9;
    if (gmem<uint32_t>(edi_unk + 0xC0 + 0x88) == 0) goto L_007F711C;
    --gmem<uint32_t>(gmem<uint32_t>(edi_unk + 0xC0 + 0x88));
    if (gmem<uint32_t>(gmem<uint32_t>(edi_unk + 0xC0 + 0x88)) == 0) {
        if (gmem<uint32_t>(edi_unk + 0xC0 + 0x84) != 0) {
            sub_00402CD0(gmem<uint32_t>(edi_unk + 0xC0 + 0x84));
            t166 = gmem<uint32_t>(edi_unk + 0xC0 + 0x84);
            --g_00EAF02C;
            free(t166);
        }
        t168 = gmem<uint32_t>(edi_unk + 0xC0 + 0x88);
        gmem<uint32_t>(edi_unk + 0xC0 + 0x84) = 0;
        if (gmem<uint32_t>(t168) != 0) goto L_007F7113;
        if (field<uint32_t>(eax_unk, 0x4) == 0) {
            --g_00EAF02C;
            free(eax_unk);
        }
        gmem<uint32_t>(edi_unk + 0xC0 + 0x88) = 0;
    }
    field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
    sub_00402CD0(edi_unk + 0xC0 + 12);
    if (field<uint32_t>(edi_unk, 0xb8) >= 0x10) {
        t172 = field<uint32_t>(edi_unk, 0xa4);
        --g_00EAF02C;
        free(t172);
    }
    field<uint32_t>(edi_unk, 0xb8) = 15;
    field<uint32_t>(edi_unk, 0xb4) = 0;
    field<uint8_t>(edi_unk, 0xa4) = 0;
    r174 = sub_007E8F40(edi_unk);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r174;
    L_007F6F57:;
    L_007F6F5D:;
    L_007F6FDB:;
    L_007F6FE4:;
    L_007F7051:;
    L_007F7057:;
    L_007F70A8:;
    L_007F70AE:;
    L_007F7113:;
    L_007F711C:;
}
// 0x007F7180 - clTeamSelectScene__vslot8_00A099DC
// @lift 007F7180
// @this ecx
// @branches 4
// @indirect 0
// @calls 004B75D0, 007B3A00, 007FB330, 007B5690
uint32_t clTeamSelectScene__vslot8_00A099DC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t _ct;
    uint32_t r62;
    uint32_t t67;
    uint32_t r75;
    uint32_t v_m8;
    double _fp0 = guest_undefined();
    _ct = field<uint32_t>(field<uint32_t>(self, 0x124), 0x14);
    invoke(_ct, 0x2651258C, 1, in_edi, in_esi, in_ebx, self, a3);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x124), 0x14);
    invoke(_ct, 0x896D3822, 0);
    v_m8 = self + 0x17C;
    r62 = invoke(_ct);
    if ((uint8_t)r62 != 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(self + 0x17C + 0x64) + 0x14);
        invoke(_ct, 0xB2BAF740, 1);
    }
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, 0x741);
    }
    field<uint32_t>(self, 0x2a0) = 1;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x278), 0x14);
    invoke(_ct, 0xDBC6C13F, 1);
    if (field<uint8_t>(self, 0x2a4) == 0) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0x278), 0x14);
        invoke(_ct, 0xB141D0DB, 1);
        field<uint32_t>(self, 0x218) = _fp0;
        field<uint8_t>(self, 0x21c) = 1;
    }
    t67 = field<uint32_t>(self, 0x38);
    field<uint32_t>(field<uint32_t>(self, 0x38), 0x514) = 0x1C;
    sub_007B3A00(t67);
    sub_007FB330(1);
    field<uint8_t>(field<uint32_t>(self, 0x38), 0x481) = 1;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x38), 0x580), 0x14);
    invoke(_ct, 0x16EF4ED9, 1);
    sub_007B5690();
    field<uint32_t>(g_00EC2A08, 0x16c) = 1;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x17c), 0x8);
    r75 = invoke(_ct);
    if ((uint8_t)r75 != 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(self + 0x17C + 0x64) + 0x14);
        invoke(_ct, 0xB2BAF740, 1);
    }
    return 0;
}
// 0x007F72F0 - clTeamSelectScene__vslot9_00A099DC
// @lift 007F72F0
// @this ecx
// @branches 1
// @indirect 0
// @calls 007B56C0
uint32_t clTeamSelectScene__vslot9_00A099DC(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t r18;
    field<uint8_t>(g_00EC2A08, 0x165) = 0;
    field<uint32_t>(g_00EC2A08, 0x16c) = 0;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x124), 0x14);
    invoke(_ct, 0x2651258C, 2, in_edi, in_esi);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x124), 0x14);
    invoke(_ct, 0xA0C5271, 3);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x17c), 0x8);
    r18 = invoke(_ct);
    if ((uint8_t)r18 != 0) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0x1e0), 0x14);
        invoke(_ct, 0xB2BAF740, 2);
    }
    return sub_007B56C0();
}
// 0x007F7380 - clTeamSelectScene__vslot11_00A099DC
// @lift 007F7380
// @this ecx
// @branches 0
// @indirect 0
uint32_t clTeamSelectScene__vslot11_00A099DC(uint32_t self, uint32_t in_ebx, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r6;
    uint32_t r4;
    uint32_t r5;
    _ct = field<uint32_t>(field<uint32_t>(self, 0xc0), 0x8);
    r4 = invoke(_ct, in_esi, in_ebx);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x17c), 0x8);
    r5 = invoke(_ct);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x214), 0x8);
    r6 = invoke(_ct);
    return r6 & 0xFFFFFF00 | (uint8_t)r6 & (uint8_t)(((in_ebx & 0xFFFFFF00 | (uint8_t)r4 & 0xFF) & 0xFFFFFF00 | (uint8_t)(in_ebx & 0xFFFFFF00 | (uint8_t)r4 & 0xFF) & 1 & 0xFF) & 0xFFFFFF00 | (uint8_t)((in_ebx & 0xFFFFFF00 | (uint8_t)r4 & 0xFF) & 0xFFFFFF00 | (uint8_t)(in_ebx & 0xFFFFFF00 | (uint8_t)r4 & 0xFF) & 1 & 0xFF) & (uint8_t)r5 & 0xFF) & 0xFF;
}
// 0x007F73C0 - clTeamSelectScene__vslot12_00A099DC
// @lift 007F73C0
// @this ecx
// @branches 4
// @indirect 0
// @calls 007B3280, 007B37E0, 007B38E0
uint32_t clTeamSelectScene__vslot12_00A099DC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t r22;
    uint32_t _ct;
    uint32_t t24;
    sub_007B3280(self, guest_undefined(), in_edi, in_esi, in_ebx);
    sub_007B37E0(self + 0x17C);
    if (field<uint32_t>(g_00EAEE6C, 0x10) != 2) {
        if (field<uint32_t>(g_00EAEE6C, 0x10) - 2 == 2) {
            sub_007B38E0(self + 0x214);
        }
        return eax_unk & 0xFFFFFF00 | (uint8_t)ebx_unk & 0xFF;
    }
    r22 = sub_007B38E0(self + 0x214);
    if ((uint8_t)r22 == 0) {
    return 0;
    }
    if (field<uint8_t>(self, 0x2a4) == 0) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0x124), 0x14);
        invoke(_ct, 0x896D3822, 1);
        t24 = field<uint32_t>(self, 0x38);
        field<uint8_t>(field<uint32_t>(self, 0x38), 0xec2) = 1;
        field<uint16_t>(t24, 0x480) = 1;
    }
    return eax_unk & 0xFFFFFF00 | 1;
}
// 0x007F7460 - clTeamSelectScene__vslot14_00A099DC
// @lift 007F7460
// @this ecx
// @branches 1
// @indirect 0
uint32_t clTeamSelectScene__vslot14_00A099DC(uint32_t self)
{
    if (field<uint32_t>(self, 0x34) == 0) {
        return field<uint32_t>(self, 0x34);
    }
    return (field<uint32_t>(self, 0x34) == 2 & 0xFF) + (field<uint32_t>(self, 0x34) == 2 & 0xFF) * 1 - 1;
}
// 0x007F7480 - clTeamSelectScene__vslot15_00A099DC
// @lift 007F7480
// @this ecx
// @branches 4
// @indirect 0
// @calls 007FB820
uint32_t clTeamSelectScene__vslot15_00A099DC(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r7;
    (void)in_esi;
    (void)in_edi;
    if (field<uint8_t>(self, 0x40) != 0) goto L_007F74B3;
    if (g_00EAEE6C != 0) {
        if (field<uint32_t>(g_00EAEE6C, 0x14) == 0) goto L_007F74B2;
        r7 = sub_007FB820(self);
        if ((uint8_t)(r7 & 0xFFFFFF00 | r7 == 0 & 0xFF) == 0) {
            field<uint32_t>(self, 0x2b8) |= 0x1000;
        }
    }
    return 0;
    L_007F74B2:;
    L_007F74B3:;
}
// 0x007F74C0 - clTeamSelectScene__vslot16_00A099DC
// @lift 007F74C0
// @this ecx
// @branches 4
// @indirect 0
// @calls 007FB820
uint32_t clTeamSelectScene__vslot16_00A099DC(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r7;
    (void)in_esi;
    (void)in_edi;
    if (field<uint8_t>(self, 0x40) != 0) goto L_007F74F3;
    if (g_00EAEE6C != 0) {
        if (field<uint32_t>(g_00EAEE6C, 0x14) == 0) goto L_007F74F2;
        r7 = sub_007FB820(self);
        if ((uint8_t)(r7 & 0xFFFFFF00 | r7 == 0 & 0xFF) == 0) {
            field<uint32_t>(self, 0x2b8) |= 0x100;
        }
    }
    return 0;
    L_007F74F2:;
    L_007F74F3:;
}
// 0x007F7500 - clTeamSelectScene__vslot17_00A099DC
// @lift 007F7500
// @this ecx
// @branches 0
// @indirect 0
uint32_t clTeamSelectScene__vslot17_00A099DC(uint32_t self)
{
    field<uint32_t>(self, 0x2b8) |= 0x10;
    return 0;
}
// 0x007F7510 - clTeamSelectScene__vslot18_00A099DC
// @lift 007F7510
// @this ecx
// @branches 155
// @indirect 0
// @calls 007E9040, 0071D760, 007B3410, 007B3850, 00830E90, 007F88F0, 008F1A20, 007E94F0, 0071D870, 004B7890, 00607A30, 00849910, 008C68A1
uint32_t clTeamSelectScene__vslot18_00A099DC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t _ct;
    uint32_t r807;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t esp_after_call279 = guest_undefined();
    uint32_t esp_after_call280 = guest_undefined();
    uint32_t r820;
    uint32_t r822;
    uint32_t v_m1EC_unk = guest_undefined();
    uint32_t t825;
    uint32_t t824;
    uint32_t r827;
    uint32_t t826;
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t t832;
    uint32_t t831;
    uint32_t t834;
    uint32_t t833;
    uint32_t t836;
    uint32_t t835;
    uint32_t t839;
    uint32_t t838;
    uint32_t ebx_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t r840;
    uint32_t ecx_unk = guest_undefined();
    uint32_t r855;
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t t866;
    uint32_t t864;
    uint32_t t865;
    uint32_t t762 = guest_undefined();
    uint32_t t765 = guest_undefined();
    uint32_t r868;
    uint32_t t767 = guest_undefined();
    uint32_t phi6;
    uint32_t phi7;
    uint32_t r871;
    uint32_t t872;
    uint32_t t877;
    uint32_t t878;
    uint32_t _jt;
    uint32_t r882;
    uint32_t r884;
    uint32_t r886;
    uint32_t r888;
    uint32_t r900;
    uint32_t r904;
    uint32_t r905;
    uint32_t phi10;
    uint32_t t908;
    uint32_t t769 = guest_undefined();
    uint32_t t773 = guest_undefined();
    uint32_t t775 = guest_undefined();
    uint32_t t777 = guest_undefined();
    uint32_t t780 = guest_undefined();
    uint32_t phi12;
    uint32_t r929;
    uint32_t __zf__ = guest_undefined();
    uint32_t r932;
    uint32_t r933;
    uint32_t t934;
    uint32_t r938;
    uint32_t r945;
    uint32_t t947;
    uint32_t r948;
    uint32_t r950;
    uint32_t r951;
    uint32_t t952;
    uint32_t r960;
    uint32_t r961;
    uint32_t t962;
    uint32_t r966;
    uint32_t esp_after_call336 = guest_undefined();
    uint32_t esp_after_call337 = guest_undefined();
    uint32_t r980;
    uint32_t r981;
    uint32_t esp_after_call272 = guest_undefined();
    uint32_t esp_after_call273 = guest_undefined();
    uint32_t t985;
    uint32_t phi18;
    uint32_t t986;
    uint32_t t987;
    uint32_t t988;
    uint32_t v_m14;
    uint32_t g_exceptionList;
    uint32_t v_m1F0;
    uint32_t v_m1EC;
    uint32_t v_m12C;
    uint32_t v_m124;
    uint32_t v_m16C;
    uint32_t v_m168;
    uint32_t v_m164;
    uint32_t v_m160;
    uint32_t v_m154;
    uint32_t v_m150;
    uint32_t v_m1A8;
    uint32_t v_m1A4;
    uint32_t v_m128;
    uint32_t v_m1BC;
    uint32_t v_m1A0;
    uint32_t v_m15C;
    uint32_t v_m158;
    uint32_t v_m1B8;
    uint32_t v_m1B4;
    uint32_t v_m1B0;
    uint32_t v_m1AC;
    uint32_t v_m19C;
    uint32_t v_m198;
    uint32_t v_m194;
    uint32_t v_m190;
    uint32_t v_m18C;
    uint32_t v_m188;
    uint32_t v_m184;
    uint32_t v_m180;
    uint32_t v_m17C;
    uint32_t v_m178;
    uint32_t v_m174;
    uint32_t v_m170;
    uint32_t v_m120;
    uint32_t v_m11C;
    uint32_t v_m118;
    uint32_t v_m1CC;
    uint32_t v_m13C;
    uint32_t v_m14C;
    uint32_t v_m1C8;
    uint32_t v_m138;
    uint32_t v_m148;
    uint32_t v_m1C4;
    uint32_t v_m134;
    uint32_t v_m144;
    uint32_t v_m1C0;
    uint32_t v_m130;
    uint32_t v_m140;
    uint32_t v_m1D8;
    uint32_t v_m1E8;
    double _fp0;
    double _fp1;
    (void)a4;
    v_m14 = g_00A57ABC ^ frame;
    g_exceptionList = frame - 12;
    v_m1F0 = self;
    r807 = invoke(_ct, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx);
    if ((uint8_t)r807 != 0) {
        gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
        invoke(_ct, self + 0xC0);
        gmem<uint32_t>(esp_after_call279 + -4) = _fp0;
        invoke(_ct, self + 0x17C);
        gmem<uint32_t>(esp_after_call280 + -4) = _fp0;
        invoke(_ct, self + 0x214);
    } else {
        if ((int32_t)field<uint32_t>(self, 0x2c) >= 0) {
            v_m1EC = self + 0x48;
        } else {
            v_m1EC = self + (field<uint32_t>(self, 0x2c) + field<uint32_t>(self, 0x2c) * 4) * 4 + 0x48;
        }
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x30);
        r820 = invoke(_ct);
        if ((uint8_t)r820 == 0) goto L_007F7633;
        if (field<uint8_t>(self, 0x40) != 0) goto L_007F7633;
        if (field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) != 3) goto L_007F7633;
        if (field<uint8_t>(self, 0x2a4) != 0) goto L_007F7633;
        field<uint16_t>(g_00EC2A08, 0x164) = 0x100;
        if (g_00EAEE6C == 0) goto L_007F7633;
        r822 = sub_007E9040();
        if ((uint8_t)r822 != 0) goto L_007F7633;
        if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x69) != 0) {
            goto L_007F762F;
        }
        if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6a) != 0) {
            goto L_007F762F;
        }
        if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6b) == 0) goto L_007F7633;
        L_007F762F:;
        invoke(_ct);
        L_007F7633:;
        v_m12C = 2;
        v_m124 = 2;
        v_m16C = 1;
        v_m168 = 1;
        v_m164 = 1;
        v_m160 = 1;
        v_m154 = 2;
        v_m150 = 2;
        v_m1A8 = 1;
        t824 = v_m1EC_unk;
        v_m1A4 = 2;
        t825 = field<uint32_t>(self, 0x2b8);
        v_m128 = 4;
        v_m1BC = 4;
        field<uint32_t>(t824, 0x4) = t825;
        v_m1A0 = 3;
        t826 = field<uint32_t>(self, 0x2c);
        v_m15C = 0;
        v_m158 = 0;
        v_m1B8 = 5;
        v_m1B4 = 0xFFFFFFFF;
        v_m1B0 = 0xFFFFFFFF;
        v_m1AC = 0;
        v_m19C = 6;
        v_m198 = 7;
        v_m194 = 0xFFFFFFFF;
        v_m190 = 0xFFFFFFFF;
        field<uint32_t>(self, 0x2b8) = 0;
        v_m18C = 0xFFFFFFFF;
        v_m188 = 0xFFFFFFFF;
        v_m184 = 0xFFFFFFFF;
        v_m180 = 0xFFFFFFFF;
        v_m17C = 0xFFFFFFFF;
        v_m178 = 0xFFFFFFFF;
        v_m174 = 0xFFFFFFFF;
        v_m170 = 0xFFFFFFFF;
        v_m120 = 0;
        v_m11C = 0;
        v_m118 = 0;
        r827 = sub_0071D760(t825);
        if (r827 != t826) {
            if (field<uint32_t>(v_m1EC_unk, 0x10) == 0xFFFFFFFF) {
                field<uint32_t>(v_m1EC_unk, 0x10) = 0x3210;
            }
            t831 = field<uint32_t>(edx_unk, 0x10);
            gmem<uint32_t>(frame + eax_unk * 4 + 0xFFFFFE78) = 0;
            v_m1CC = eax_unk;
            t832 = gmem<uint32_t>(frame + eax_unk * 4 + 0xFFFFFE98);
            ++gmem<uint32_t>(frame + gmem<uint32_t>(frame + eax_unk * 4 + 0xFFFFFE98) * 4 + 0xFFFFFEE4);
            v_m13C = t832;
            v_m14C = (int32_t)t831 >> 0x10 & 15;
            if (t831 == 0xFFFFFFFF) {
                field<uint32_t>(edx_unk, 0x10) = 0x3210;
            }
            t833 = field<uint32_t>(edx_unk, 0x10);
            gmem<uint32_t>(frame + eax_unk * 4 + 0xFFFFFE78) = 1;
            v_m1C8 = eax_unk;
            t834 = gmem<uint32_t>(frame + eax_unk * 4 + 0xFFFFFE98);
            ++gmem<uint32_t>(frame + gmem<uint32_t>(frame + eax_unk * 4 + 0xFFFFFE98) * 4 + 0xFFFFFEE4);
            v_m138 = t834;
            v_m148 = (int32_t)t833 >> 0x14 & 15;
            if (t833 == 0xFFFFFFFF) {
                field<uint32_t>(edx_unk, 0x10) = 0x3210;
            }
            t835 = field<uint32_t>(edx_unk, 0x10);
            gmem<uint32_t>(frame + eax_unk * 4 + 0xFFFFFE78) = 2;
            v_m1C4 = eax_unk;
            t836 = gmem<uint32_t>(frame + eax_unk * 4 + 0xFFFFFE98);
            ++gmem<uint32_t>(frame + gmem<uint32_t>(frame + eax_unk * 4 + 0xFFFFFE98) * 4 + 0xFFFFFEE4);
            v_m134 = t836;
            v_m144 = (int32_t)t835 >> 0x18 & 15;
            if (t835 == 0xFFFFFFFF) {
                field<uint32_t>(edx_unk, 0x10) = 0x3210;
            }
            t838 = field<uint32_t>(v_m1EC_unk, 0x10);
            gmem<uint32_t>(frame + eax_unk * 4 + 0xFFFFFE78) = 3;
            v_m1C0 = eax_unk;
            t839 = gmem<uint32_t>(frame + eax_unk * 4 + 0xFFFFFE98);
            ++gmem<uint32_t>(frame + gmem<uint32_t>(frame + eax_unk * 4 + 0xFFFFFE98) * 4 + 0xFFFFFEE4);
            v_m130 = t839;
            v_m140 = (int32_t)t838 >> 0x1C & 15;
            v_m1D8 = self + 0x4C;
            v_m1E8 = 0x12174 - (frame - 0x148);
            do {
                if (g_00A7AF18 == ebx_unk) goto L_007F7A0C;
                if (ebx_unk > 3) goto L_007F7BAD;
                if (g_00EAEED4 == 0) goto L_007F7BAD;
                if (g_00EC3750 == 0) goto L_007F7BAD;
                if (ebx_unk >= 4) goto L_007F7BAD;
                _ct = gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(ebp_unk + (field<uint32_t>(ebp_unk, 0xfffffe1c) + ebx_unk * 4 + g_00EC373C) * 1 + 0xFFFFFEB8)) + 0x4);
                r840 = invoke(_ct);
                if ((uint8_t)r840 == 0) goto L_007F7BAD;
                if (g_00EAEED6 == 0) {
                    if (field<uint8_t>(ebx_unk, 0xeaeee0) != 0) goto L_007F7A0C;
                    WaitForSingleObject(field<uint32_t>(field<uint32_t>(g_00EC3750, 0x4), 0x10), field<uint32_t>(field<uint32_t>(g_00EC3750, 0x4), 0x10), 0xFFFFFFFF);
                    field<uint32_t>(ebp_unk, 0xfffffe28) = field<uint32_t>(field<uint32_t>(g_00EC3750, 0x4), 0x28);
                    ReleaseMutex(field<uint32_t>(field<uint32_t>(g_00EC3750, 0x4), 0x10));
                    if (field<uint32_t>(ebp_unk, 0xfffffe28) == 0xFFFFFFFF) {
                        if (field<uint32_t>(field<uint32_t>(g_00EC3750, 0x4), 0x150) == ebx_unk) goto L_007F7A0C;
                        goto L_007F7BAD;
                    }
                    WaitForSingleObject(field<uint32_t>(field<uint32_t>(g_00EC3750, 0x4), 0x10), 0xFFFFFFFF);
                    do {
                        if ((gmem<uint8_t>(ecx_unk) & 1) != 0) goto L_007F79E7;
                    } while (eax_unk + 1 < 4);
                } else {
                    WaitForSingleObject(field<uint32_t>(field<uint32_t>(g_00EC3750, 0x4), 0x10), field<uint32_t>(field<uint32_t>(g_00EC3750, 0x4), 0x10), 0xFFFFFFFF);
                    field<uint32_t>(ebp_unk, 0xfffffe28) = field<uint32_t>(field<uint32_t>(g_00EC3750, 0x4), 0x28);
                    ReleaseMutex(field<uint32_t>(field<uint32_t>(g_00EC3750, 0x4), 0x10));
                    if (field<uint32_t>(ebp_unk, 0xfffffe28) == 0xFFFFFFFF) {
                        if (field<uint32_t>(field<uint32_t>(g_00EC3750, 0x4), 0x150) == ebx_unk) goto L_007F7A0C;
                        goto L_007F7BAD;
                    }
                    WaitForSingleObject(field<uint32_t>(field<uint32_t>(g_00EC3750, 0x4), 0x10), 0xFFFFFFFF);
                    do {
                        if ((gmem<uint8_t>(ecx_unk) & 1) != 0) goto L_007F79E7;
                    } while (eax_unk + 1 < 4);
                }
                L_007F79E7:;
                field<uint8_t>(ebp_unk, 0xfffffe33) = eax_unk == field<uint32_t>(ebp_unk, 0xfffffe28);
                r855 = ReleaseMutex(field<uint32_t>(field<uint32_t>(g_00EC3750, 0x4), 0x10));
                if ((uint8_t)(r855 & 0xFFFFFF00 | field<uint8_t>(ebp_unk, 0xfffffe33) & 0xFF) == 0) goto L_007F7BAD;
                L_007F7A0C:;
                if (field<uint32_t>(ebp_unk, 0xfffffe2c) == 0xFFFFFFFF) goto L_007F7BAD;
                if (field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffe2c), 0x4) != 0x1B) goto L_007F7BAD;
                if ((field<uint32_t>(ebp_unk, 0xfffffe2c) & 0x1000) == 0) {
                    if (gmem<uint8_t>(field<uint32_t>(ebp_unk, 0xfffffe14) + ebx_unk * 1 + 0x2BC) != (uint8_t)(field<uint32_t>(ebp_unk, 0xfffffe2c) & 0xFFFFFF00)) goto L_007F7A43;
                    L_007F7A43:;
                    gmem<uint8_t>(field<uint32_t>(ebp_unk, 0xfffffe14) + ebx_unk * 1 + 0x2BC) = 1;
                } else {
                    gmem<uint8_t>(field<uint32_t>(ebp_unk, 0xfffffe14) + ebx_unk * 1 + 0x2BC) = 0;
                }
                field<uint8_t>(ebp_unk, 0xfffffe33) = 0;
                if ((field<uint32_t>(ebp_unk, 0xfffffe2c) & 0x100) == 0) {
                    if (gmem<uint8_t>(eax_unk + ebx_unk * 1 + 0x2C0) == 0) {
                        field<uint8_t>(ebp_unk, 0xfffffe33) = 1;
                    }
                    gmem<uint8_t>(eax_unk + ebx_unk * 1 + 0x2C0) = 1;
                } else {
                    gmem<uint8_t>(eax_unk + ebx_unk * 1 + 0x2C0) = 0;
                }
                field<uint8_t>(ebp_unk, 0xfffffe23) = (uint8_t)(gmem<uint32_t>(esi_unk) >> 4 & 0xFFFFFF00 | (uint8_t)(gmem<uint32_t>(esi_unk) >> 4) & 1 & 0xFF);
                if ((uint8_t)edx_unk == 0) goto L_007F7AE4;
                if (gmem<uint32_t>(ebp_unk + ebx_unk * 4 + 0xFFFFFEB8) != 0) goto L_007F7AE4;
                if (gmem<uint32_t>(ebp_unk + ebx_unk * 4 + 0xFFFFFEC8) <= 0) goto L_007F7AE4;
                if (gmem<uint32_t>(ebp_unk + eax_unk * 4 + 0xFFFFFEE0) < gmem<uint32_t>(ebp_unk + eax_unk * 4 + 0xFFFFFED4)) {
                    --gmem<uint32_t>(ebp_unk + eax_unk * 4 + 0xFFFFFEE4);
                    ++gmem<uint32_t>(ebp_unk + (eax_unk - 1) * 4 + 0xFFFFFEE4);
                    gmem<uint32_t>(ebp_unk + ebx_unk * 4 + 0xFFFFFEC8) = eax_unk - 1;
                }
                if (field<uint8_t>(ebp_unk, 0xfffffe33) == 0) goto L_007F7B32;
                if (gmem<uint32_t>(ebp_unk + ebx_unk * 4 + 0xFFFFFEB8) != 0) goto L_007F7B32;
                if (gmem<uint32_t>(ebp_unk + ebx_unk * 4 + 0xFFFFFEC8) >= 2) goto L_007F7B32;
                if (gmem<uint32_t>(ebp_unk + eax_unk * 4 + 0xFFFFFEE8) < gmem<uint32_t>(ebp_unk + eax_unk * 4 + 0xFFFFFEDC)) {
                    --gmem<uint32_t>(ebp_unk + eax_unk * 4 + 0xFFFFFEE4);
                    ++gmem<uint32_t>(ebp_unk + (eax_unk + 1) * 4 + 0xFFFFFEE4);
                    gmem<uint32_t>(ebp_unk + ebx_unk * 4 + 0xFFFFFEC8) = eax_unk + 1;
                }
                if (field<uint8_t>(ebp_unk, 0xfffffe23) == 0) goto L_007F7B5A;
                if (gmem<uint32_t>(ebp_unk + ebx_unk * 4 + 0xFFFFFEB8) != 0) goto L_007F7B5A;
                if (gmem<uint32_t>(ebp_unk + ebx_unk * 4 + 0xFFFFFEC8) != 1) {
                    gmem<uint32_t>(ebp_unk + ebx_unk * 4 + 0xFFFFFEB8) = 1;
                }
                if ((uint8_t)ecx_unk != 0) {
                    L_007F7B75:;
                    if (gmem<uint32_t>(eax_unk) == (edi_unk | 0xFFFFFFFF)) goto L_007F7B91;
                    if (gmem<uint32_t>(ebp_unk + ecx_unk * 4 + 0xFFFFFE78) != (edi_unk | 0xFFFFFFFF)) {
                        if (edx_unk + 1 < 4) goto L_007F7B75;
                        goto L_007F7B91;
                    }
                    L_007F7B91:;
                    gmem<uint32_t>(ebp_unk + gmem<uint32_t>(ebp_unk + ebx_unk * 4 + 0xFFFFFE38) * 4 + 0xFFFFFE78) = edi_unk | 0xFFFFFFFF;
                    gmem<uint32_t>(ebp_unk + esi_unk * 4 + 0xFFFFFE78) = ebx_unk;
                    gmem<uint32_t>(ebp_unk + ebx_unk * 4 + 0xFFFFFE38) = esi_unk;
                }
                field<uint32_t>(ebp_unk, 0xfffffe2c) += 0x14;
            } while ((int32_t)(ebx_unk + 1) < 4);
            t864 = (((field<uint32_t>(ebp_unk, 0xfffffec4) << 4 | field<uint32_t>(ebp_unk, 0xfffffec0)) << 4 | field<uint32_t>(ebp_unk, 0xfffffebc)) << 4 | field<uint32_t>(ebp_unk, 0xfffffeb8)) << 0x10;
            t865 = ((field<uint32_t>(ebp_unk, 0xfffffe44) << 4 | field<uint32_t>(ebp_unk, 0xfffffe40)) << 4 | field<uint32_t>(ebp_unk, 0xfffffe3c)) << 4 | field<uint32_t>(ebp_unk, 0xfffffe38);
            t866 = field<uint32_t>(ebp_unk, 0xfffffe18);
            field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffe18), 0x10) = 0;
            field<uint32_t>(t866, 0x10) |= t864;
            field<uint32_t>(t866, 0x10) |= t865;
            phi6 = t762;
            phi7 = t765;
        } else {
            r868 = sub_0071D760();
            field<uint32_t>(v_m1EC_unk, 0x10) = gmem<uint32_t>(self + (r868 + r868 * 4) * 4 + 0x58);
            phi6 = t767;
            phi7 = self;
        }
        r871 = sub_0071D760(phi6);
        t872 = gmem<uint32_t>(phi7 + (r871 + r871 * 4) * 4 + 0x58);
        field<uint32_t>(ebp_unk, 0xfffffe1c) = gmem<uint32_t>(phi7 + (r871 + r871 * 4) * 4 + 0x58);
        sub_0071D760();
        field<uint8_t>(ebp_unk, 0xfffffe33) = 0;
        if (t872 == 0xFFFFFFFF) goto L_007F7F90;
        if (eax_unk != 0x1B) goto L_007F7F90;
        field<uint32_t>(ebp_unk, 0xfffffe38) = eax_unk | 0xFFFFFFFF;
        field<uint32_t>(ebp_unk, 0xfffffe3c) = eax_unk | 0xFFFFFFFF;
        field<uint32_t>(ebp_unk, 0xfffffe40) = eax_unk | 0xFFFFFFFF;
        field<uint32_t>(ebp_unk, 0xfffffe44) = eax_unk | 0xFFFFFFFF;
        field<uint32_t>(ebp_unk, 0xfffffe2c) = 0;
        field<uint32_t>(ebp_unk, 0xfffffee0) = ebp_unk - 0x138 - 0x10;
        goto L_007F7CB0;
        L_007F7CB0:;
        t877 = field<uint32_t>(ebp_unk, 0xfffffe1c);
        gmem<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffee0) + ebx_unk * 1) = (int32_t)field<uint32_t>(ebp_unk, 0xfffffe1c) >> (uint8_t)(ebx_unk - 0x10) & 15;
        t878 = field<uint32_t>(ebp_unk, 0xfffffe2c);
        gmem<uint8_t>(ebp_unk + field<uint32_t>(ebp_unk, 0xfffffe2c) * 1 + 0xFFFFFE24) = (uint8_t)(ebx_unk & 0xFFFFFF00 | ((uint8_t)((int32_t)t877 >> (uint8_t)ebx_unk) & 15) != 0 & 0xFF);
        if (t878 == g_00A7AF18) {
            field<uint32_t>(ebp_unk, 0xfffffe28) = gmem<uint32_t>(ebp_unk + eax_unk * 4 + 0xFFFFFE98);
            field<uint8_t>(ebp_unk, 0xfffffe33) = (uint8_t)ecx_unk;
        }
        if (eax_unk >= 4) {
            gmem<uint32_t>(ebp_unk + eax_unk * 4 + 0xFFFFFE28) = edx_unk;
        }
        if ((uint8_t)ecx_unk == 0) goto L_007F7E40;
        if (eax_unk - 4 > 3) goto L_007F7E40;
        _jt = gmem<uint32_t>(eax_unk * 4 + 0x7F88D8);
        if (_jt != 0x7F7D2A) {
            if (_jt == 0x7F7D76) goto L_007F7D76;
            if (_jt == 0x7F7DC1) goto L_007F7DC1;
            if (_jt == 0x7F7E02) goto L_007F7E02;
    return invoke(_jt, a0);
        }
        _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x17c), 0x8);
        r882 = invoke(_ct);
        if ((uint8_t)r882 == 0) goto L_007F7E40;
        if (field<uint8_t>(edi_unk, 0x208) != 0) goto L_007F7E40;
        _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x1e0), 0x14);
        invoke(_ct, g_00A9C8E0, 1);
        field<uint8_t>(edi_unk, 0x208) = 1;
        goto L_007F7E40;
        L_007F7D76:;
        _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x17c), 0x8);
        r884 = invoke(_ct);
        if ((uint8_t)r884 == 0) goto L_007F7E40;
        if (field<uint8_t>(edi_unk, 0x209) != 0) goto L_007F7E40;
        _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x1e0), 0x14);
        invoke(_ct, g_00A9C8E4, 1);
        field<uint8_t>(edi_unk, 0x209) = 1;
        goto L_007F7E40;
        L_007F7DC1:;
        _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x17c), 0x8);
        r886 = invoke(_ct);
        if ((uint8_t)r886 == 0) goto L_007F7E40;
        if (field<uint8_t>(edi_unk, 0x20a) != 0) goto L_007F7E40;
        _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x1e0), 0x14);
        invoke(_ct, g_00A9C8E8, 1);
        field<uint8_t>(edi_unk, 0x20a) = 1;
        goto L_007F7E40;
        L_007F7E02:;
        _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x17c), 0x8);
        r888 = invoke(_ct);
        if ((uint8_t)r888 == 0) goto L_007F7E40;
        if (field<uint8_t>(edi_unk, 0x20b) == 0) {
            _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x1e0), 0x14);
            invoke(_ct, g_00A9C8EC, 1);
            field<uint8_t>(edi_unk, 0x20b) = 1;
        }
        ++field<uint32_t>(ebp_unk, 0xfffffe2c);
        if ((int32_t)(ebx_unk + 4) < 0x20) goto L_007F7CB0;
        sub_007B3410(ebp_unk - 0x138, edi_unk + 0xC0, ebp_unk - 0x138, ebp_unk - 0x1DC);
        field<uint32_t>(field<uint32_t>(edi_unk, 0x2a8), 0x404) = field<uint32_t>(ebp_unk, 0xfffffe38);
        field<uint32_t>(field<uint32_t>(edi_unk, 0x2ac), 0x404) = field<uint32_t>(ebp_unk, 0xfffffe3c);
        field<uint32_t>(field<uint32_t>(edi_unk, 0x2b0), 0x404) = field<uint32_t>(ebp_unk, 0xfffffe40);
        field<uint32_t>(field<uint32_t>(edi_unk, 0x2b4), 0x404) = field<uint32_t>(ebp_unk, 0xfffffe44);
        _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x17c), 0x8);
        r900 = invoke(_ct);
        if ((uint8_t)r900 == 0) goto L_007F7F08;
        if (ebx_unk != gmem<uint32_t>(edi_unk + 0x17C + 0x90)) {
            sub_007B3850(gmem<uint32_t>(edi_unk + 0x17C + 0x90));
            sub_007B3850(ebx_unk);
            gmem<uint32_t>(edi_unk + 0x17C + 0x90) = ebx_unk;
        }
        if (field<uint8_t>(ebp_unk, 0xfffffe33) == 0) {
            _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x17c), 0x8);
            r904 = invoke(_ct);
            if ((uint8_t)r904 == 0) goto L_007F7F70;
            if (gmem<uint8_t>(edi_unk + 0x17C + 0x94) == 0) {
                _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x17c), 0x8);
                r905 = invoke(_ct);
                if ((uint8_t)r905 == 0) goto L_007F7F69;
                if (gmem<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffe28) * 4 + 0xA098F4) == 0) {
                    if (gmem<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffe28) * 4 + 0xA098F4) != 0) goto L_007F7F69;
                    phi10 = 0xCB6AF2FE;
                } else {
                    phi10 = 0x42BD886C;
                }
                _ct = gmem<uint32_t>(gmem<uint32_t>(edi_unk + 0x17C + 0x64) + 0x14);
                invoke(_ct, phi10, 1);
                L_007F7F69:;
                gmem<uint8_t>(edi_unk + 0x17C + 0x94) = 1;
            }
            L_007F7F72:;
            t908 = field<uint32_t>(ebp_unk, 0xfffffe1c);
            field<uint8_t>(g_00EC2A08, 0x165) = (uint8_t)eax_unk;
            field<uint32_t>(edi_unk, 0x2c4) = t908;
            L_007F7F90:;
            if (field<uint8_t>(edi_unk, 0x2a4) != 0) {
                field<uint32_t>(field<uint32_t>(edi_unk, 0x2a8), 0x404) = 0;
                field<uint32_t>(field<uint32_t>(edi_unk, 0x2ac), 0x404) = 1;
                field<uint32_t>(field<uint32_t>(edi_unk, 0x2b0), 0x404) = 2;
                field<uint32_t>(field<uint32_t>(edi_unk, 0x2b4), 0x404) = 3;
            }
            if (field<uint8_t>(edi_unk, 0x40) != 0) goto L_007F8001;
            if (field<uint8_t>(ebp_unk, 0xfffffe33) != 0) {
                sub_00830E90(0xA09900);
                sub_007F88F0();
            }
            if (g_00EAEE6C == 0) goto L_007F811A;
            if (field<uint32_t>(g_00EAEE6C, 0x14) == 0) goto L_007F811A;
            if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xebd) == 0) goto L_007F8065;
            _fp0 = field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x47c);
            sub_008F1A20();
            if ((int32_t)field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xebd) >= 0) goto L_007F804A;
            L_007F804A:;
        } else {
            if (field<uint32_t>(ebp_unk, 0xfffffe28) == 1) goto L_007F7F70;
            goto L_007F7F72;
            L_007F8065:;
            if (field<uint32_t>(g_00EAEE6C, 0x14) == 0) {
                field<uint32_t>(ebp_unk, 0xfffffe2c) = 10;
                phi12 = t769;
                goto L_007F80E8;
            }
            if (g_00EAEE58 == 0) goto L_007F80B3;
            if (((uint8_t)(field<uint32_t>(g_00EAEE58, 0x3c) & 0xFFFFFF00 | field<uint32_t>(g_00EAEE58, 0x3c) == 0x39 & 0xFF) | (uint8_t)(((g_00EAEE58 & 0xFFFFFF00 | field<uint32_t>(g_00EAEE58, 0x3c) == 6 & 0xFF) & 0xFFFFFF00 | ((uint8_t)(g_00EAEE58 & 0xFFFFFF00 | field<uint32_t>(g_00EAEE58, 0x3c) == 6 & 0xFF) | (uint8_t)(edx_unk & 0xFFFFFF00 | field<uint32_t>(g_00EAEE58, 0x3c) == 5 & 0xFF)) & 0xFF) & 0xFFFFFF00 | ((uint8_t)((g_00EAEE58 & 0xFFFFFF00 | field<uint32_t>(g_00EAEE58, 0x3c) == 6 & 0xFF) & 0xFFFFFF00 | ((uint8_t)(g_00EAEE58 & 0xFFFFFF00 | field<uint32_t>(g_00EAEE58, 0x3c) == 6 & 0xFF) | (uint8_t)(edx_unk & 0xFFFFFF00 | field<uint32_t>(g_00EAEE58, 0x3c) == 5 & 0xFF)) & 0xFF) | (uint8_t)((edx_unk & 0xFFFFFF00 | field<uint32_t>(g_00EAEE58, 0x3c) == 5 & 0xFF) & 0xFFFFFF00 | field<uint32_t>(g_00EAEE58, 0x3c) == 4 & 0xFF)) & 0xFF)) != 0) {
                field<uint32_t>(ebp_unk, 0xfffffe2c) = 5;
                phi12 = t773;
                goto L_007F80E8;
            }
            if (field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x10a0) == 0xFFFFFFFF) {
                field<uint32_t>(ebp_unk, 0xfffffe2c) = 10;
                phi12 = t775;
                goto L_007F80E8;
            }
            if ((int32_t)field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x10a0) >= 0x26) {
                field<uint32_t>(ebp_unk, 0xfffffe2c) = 10;
                phi12 = t777;
                goto L_007F80E8;
            }
            field<uint32_t>(ebp_unk, 0xfffffe2c) = gmem<uint32_t>(field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x10a0) * 4 + 0x98F030);
            phi12 = t780;
            L_007F80E8:;
            _fp0 = field<uint32_t>(phi12, 0xeb8);
            field<uint32_t>(ebp_unk, 0xfffffe24) = _fp0;
            _fp1 = field<uint32_t>(ebp_unk, 0xfffffe2c);
            _fp1 = _fp1 - field<uint32_t>(ebp_unk, 0xfffffe24);
            r929 = sub_008F1A20();
            if ((int32_t)r929 >= 0) goto L_007F8113;
        }
        L_007F8113:;
        if ((uint8_t)(eax_unk & 0xFFFFFF00 | __zf__ & 0xFF) == 0) goto L_007F8139;
        L_007F811A:;
        if (field<uint8_t>(edi_unk, 0x40) == 0) {
            sub_00830E90(0xA09920);
            sub_007F88F0();
        }
        if (field<uint32_t>(edi_unk, 0x34) != 0xFFFFFFFF) goto L_007F82E5;
        if (field<uint8_t>(edi_unk, 0x40) == 0) goto L_007F82E5;
        r932 = sub_007E94F0(edi_unk);
        if ((uint8_t)r932 == 0) goto L_007F82E5;
        r933 = sub_0071D760();
        if (r933 == field<uint32_t>(edi_unk, 0x2c)) {
            if (field<uint32_t>(ebp_unk, 0xfffffee8) != 0) {
                t934 = field<uint32_t>(esi_unk, 0x10);
                field<uint32_t>(ebp_unk, 0xfffffe28) = 0;
                field<uint32_t>(ebp_unk, 0xfffffe24) = t934;
                field<uint32_t>(ebp_unk, 0xfffffe2c) = 0;
                do {
                    if (gmem<uint32_t>(ebp_unk + ((int32_t)field<uint32_t>(ebp_unk, 0xfffffe24) >> (uint8_t)ecx_unk & 15) * 4 + 0xFFFFFE98) == 1) {
                        if (field<uint32_t>(ebp_unk, 0xfffffee4) >= 2) {
                            ++field<uint32_t>(ebp_unk, 0xfffffee4);
                        }
                        field<uint32_t>(ebp_unk, 0xfffffe1c) = 0xFFFFFFFF;
                        L_007F81D6:;
                        if (gmem<uint32_t>(edx_unk) != 0xFFFFFFFF) {
                            if (gmem<uint32_t>(ebp_unk + esi_unk * 4 + 0xFFFFFE78) == 0xFFFFFFFF) goto L_007F81F6;
                            if ((int32_t)(ecx_unk + 1) < 4) goto L_007F81D6;
                        }
                        L_007F81F6:;
                        gmem<uint32_t>(ebp_unk + eax_unk * 4 + 0xFFFFFE78) = 0xFFFFFFFF;
                        gmem<uint32_t>(ebp_unk + esi_unk * 4 + 0xFFFFFE78) = field<uint32_t>(ebp_unk, 0xfffffe28);
                    }
                    ++field<uint32_t>(ebp_unk, 0xfffffe28);
                    field<uint32_t>(ebp_unk, 0xfffffe2c) = ecx_unk + 4;
                } while ((int32_t)(ecx_unk + 4) < 0x10);
                field<uint8_t>(esi_unk, 0xc) = 1;
                goto L_007F8266;
            }
            field<uint8_t>(esi_unk, 0xc) = 1;
            goto L_007F8266;
        }
        r938 = sub_0071D760();
        if (gmem<uint8_t>(edi_unk + (r938 + r938 * 4) * 4 + 0x54) == 0) goto L_007F82E5;
        sub_0071D760();
        L_007F8266:;
        if (ebx_unk != 0xFFFFFFFF) {
            field<uint32_t>(esi_unk, 0x10) = ebx_unk;
            field<uint32_t>(edi_unk, 0x34) = gmem<uint32_t>(ebp_unk + ((int32_t)ebx_unk >> (uint8_t)(g_00A7AF18 + g_00A7AF18 + (g_00A7AF18 + g_00A7AF18)) & 15) * 4 + 0xFFFFFE98);
            if (g_00EAEE74 == 0) goto L_007F82EA;
            if (g_00EAEE6C == 0) goto L_007F82EA;
            if (g_00EAEE58 != 0) {
            }
            if (gmem<uint8_t>(g_00EAEE74) == 0) goto L_007F82EA;
            gmem<uint8_t>(g_00EAEE74 + (field<uint32_t>(g_00EAEE74, 0x54) + field<uint32_t>(g_00EAEE74, 0x54) * 4) * 4 + 0x4) = 1;
            if (gmem<uint32_t>(g_00EAEE74 + (field<uint32_t>(g_00EAEE74, 0x54) + field<uint32_t>(g_00EAEE74, 0x54) * 4) * 4 + 0x8) == edx_unk) goto L_007F82EA;
            gmem<uint32_t>(g_00EAEE74 + (field<uint32_t>(g_00EAEE74, 0x54) + field<uint32_t>(g_00EAEE74, 0x54) * 4) * 4 + 0x8) = edx_unk;
            gmem<uint32_t>(g_00EAEE74 + (field<uint32_t>(g_00EAEE74, 0x54) + field<uint32_t>(g_00EAEE74, 0x54) * 4) * 4 + 0xC) = 0x4650;
            goto L_007F82EA;
        }
        L_007F82EA:;
        if (field<uint8_t>(edi_unk, 0x41) != 0) goto L_007F869E;
        if (field<uint32_t>(edi_unk, 0x34) == (ebx_unk | 0xFFFFFFFF)) goto L_007F869E;
        if (g_00EAEE74 == 0) goto L_007F833E;
        if (g_00EAEE6C == 0) goto L_007F833E;
        if (g_00EAEE58 == 0) goto L_007F831A;
        L_007F831A:;
        if (gmem<uint8_t>(g_00EAEE74) == 0) goto L_007F833E;
        r945 = sub_0071D870(g_00EAEE58);
        if (r945 > 1) {
            if (field<uint8_t>(g_00EAEE74, 0x58) == 0) goto L_007F869E;
            if (field<uint32_t>(g_00EAEE74, 0x5c) != ebx_unk) goto L_007F869E;
        }
        if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xe20) != 0) {
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xdf8), 0x14);
            invoke(_ct, gmem<uint32_t>(field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xe24) * 4 + 0xA9C6C8), 2);
            t947 = field<uint32_t>(g_00EAEE6C, 0x14);
            field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xe24) = 0xFFFFFFFF;
            field<uint8_t>(t947, 0xe20) = 0;
        }
        _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0xc0), 0x8);
        r948 = invoke(_ct);
        if ((uint8_t)r948 != 0) {
            field<uint32_t>(edi_unk, 0x150) = field<uint32_t>(edi_unk, 0x34);
        }
        if (g_00EC2A34 != 0) {
            field<uint32_t>(ebp_unk, 0xfffffe38) = 0;
            field<uint32_t>(ebp_unk, 0xfffffe34) = 0x9B3700;
            field<uint32_t>(ebp_unk, 0xfffffee0) = g_00EC2A34;
            field<uint32_t>(ebp_unk, 0xfffffe3c) = 0;
            field<uint32_t>(ebp_unk, 0xfffffe40) = 0x876500;
            field<uint8_t>(ebp_unk, 0xfffffe44) = 0;
            field<uint32_t>(ebp_unk, 0xfffffe34) = 0x9B3708;
            field<uint32_t>(ebp_unk, 0xfffffffc) = 0;
            if (field<uint32_t>(g_00EC2A34, 0x4c) != 0x876500) goto L_007F8474;
            if (g_00EAF507 == 0) goto L_007F8474;
            if (field<uint32_t>(g_00EC2A34, 0x48) != g_00EAFA0C) goto L_007F8474;
            if (field<uint8_t>(g_00EC2A34, 0x50) != 0) goto L_007F8474;
            if (field<uint32_t>(g_00EC2A34, 0x44) == 0) goto L_007F8474;
            _ct = field<uint32_t>(field<uint32_t>(g_00EC2A34, 0x44), 0x8);
            r950 = invoke(_ct);
            if ((uint8_t)r950 != 0) goto L_007F8474;
            _ct = field<uint32_t>(field<uint32_t>(g_00EC2A34, 0x44), 0x94);
            r951 = invoke(_ct, 0x741, ebp_unk - 0x1DC);
            if (r951 == 0) {
                if (g_00EAFA0C != 0) {
                    field<uint32_t>(ebp_unk, 0xfffffe38) = g_00EAFA0C;
                    field<uint8_t>(ebp_unk, 0xfffffe44) = (uint8_t)g_00EAFA0C;
                } else {
                    field<uint32_t>(ebp_unk, 0xfffffe3c) = g_00EAFA0C;
                }
                t952 = field<uint32_t>(ebp_unk, 0xfffffe24);
                field<uint32_t>(ebp_unk, 0xfffffe38) = field<uint32_t>(ebp_unk, 0xfffffe24);
                ++field<uint32_t>(t952, 0x1c);
                field<uint8_t>(ebp_unk, 0xfffffe44) = 0;
            }
            sub_004B7890(field<uint32_t>(ebp_unk, 0xfffffee0), field<uint32_t>(ebp_unk, 0xfffffee0), ebp_unk - 0x1CC);
            field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
            field<uint32_t>(ebp_unk, 0xfffffe34) = 0x9B3700;
            if (esi_unk == 0) goto L_007F84BE;
            if (g_00EAF507 == 0) goto L_007F84BE;
            if (field<uint32_t>(ebp_unk, 0xfffffe3c) != g_00EAFA0C) goto L_007F84BE;
            if (field<uint32_t>(esi_unk, 0x1c) != 0) {
                --field<uint32_t>(esi_unk, 0x1c);
            }
            field<uint32_t>(ebp_unk, 0xfffffe38) = 0;
            field<uint8_t>(ebp_unk, 0xfffffe44) = 0;
        }
        field<uint32_t>(edi_unk, 0x2a0) = 0;
        _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x278), 0x14);
        invoke(_ct, 0xDBC6C13F, 0);
        _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x278), 0x14);
        invoke(_ct, 0xB141D0DB, 1);
        field<uint32_t>(edi_unk, 0x218) = _fp0;
        field<uint8_t>(edi_unk, 0x21c) = 1;
        _ct = gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 0x44);
        invoke(_ct);
        field<uint32_t>(edi_unk, 0x14c) = 1;
        field<uint32_t>(ebp_unk, 0xfffffe24) = field<uint32_t>(g_00EAEE70, 0x90);
        if (g_00EC2A34 != 0) {
            field<uint32_t>(ebp_unk, 0xfffffe38) = 0;
            field<uint32_t>(ebp_unk, 0xfffffe34) = 0x9B3700;
            field<uint32_t>(ebp_unk, 0xfffffe1c) = g_00EC2A34;
            field<uint32_t>(ebp_unk, 0xfffffe3c) = 0;
            field<uint32_t>(ebp_unk, 0xfffffe40) = 0x876500;
            field<uint8_t>(ebp_unk, 0xfffffe44) = 0;
            field<uint32_t>(ebp_unk, 0xfffffe34) = 0x9B3708;
            field<uint32_t>(ebp_unk, 0xfffffffc) = 1;
            if (field<uint32_t>(g_00EC2A34, 0x4c) != 0x876500) goto L_007F8612;
            if (g_00EAF507 == 0) goto L_007F8612;
            if (field<uint32_t>(g_00EC2A34, 0x48) != g_00EAFA0C) goto L_007F8612;
            if (field<uint8_t>(g_00EC2A34, 0x50) != 0) goto L_007F8612;
            if (field<uint32_t>(g_00EC2A34, 0x44) == 0) goto L_007F8612;
            _ct = field<uint32_t>(field<uint32_t>(g_00EC2A34, 0x44), 0x8);
            r960 = invoke(_ct);
            if ((uint8_t)r960 != 0) goto L_007F8612;
            _ct = field<uint32_t>(field<uint32_t>(g_00EC2A34, 0x44), 0x94);
            r961 = invoke(_ct, field<uint32_t>(ebp_unk, 0xfffffe24), ebp_unk - 0x120);
            if (r961 == 0) {
                if (g_00EAFA0C != 0) {
                    field<uint32_t>(ebp_unk, 0xfffffe38) = g_00EAFA0C;
                    field<uint8_t>(ebp_unk, 0xfffffe44) = (uint8_t)g_00EAFA0C;
                } else {
                    field<uint32_t>(ebp_unk, 0xfffffe3c) = g_00EAFA0C;
                }
                t962 = field<uint32_t>(ebp_unk, 0xfffffee0);
                field<uint32_t>(ebp_unk, 0xfffffe38) = field<uint32_t>(ebp_unk, 0xfffffee0);
                ++field<uint32_t>(t962, 0x1c);
                field<uint8_t>(ebp_unk, 0xfffffe44) = 0;
            }
            sub_004B7890(field<uint32_t>(ebp_unk, 0xfffffe1c), field<uint32_t>(ebp_unk, 0xfffffe1c), ebp_unk - 0x1CC);
            field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
            field<uint32_t>(ebp_unk, 0xfffffe34) = 0x9B3700;
            if (esi_unk == 0) goto L_007F865C;
            if (g_00EAF507 == 0) goto L_007F865C;
            if (field<uint32_t>(ebp_unk, 0xfffffe3c) != g_00EAFA0C) goto L_007F865C;
            if (field<uint32_t>(esi_unk, 0x1c) != 0) {
                --field<uint32_t>(esi_unk, 0x1c);
            }
            field<uint32_t>(ebp_unk, 0xfffffe38) = 0;
            field<uint8_t>(ebp_unk, 0xfffffe44) = 0;
        }
        field<uint8_t>(edi_unk, 0x169) = 1;
        _ct = gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 0x38);
        r966 = invoke(_ct);
        g_00EB8FA0 = r966;
        if (field<uint32_t>(field<uint32_t>(edi_unk, 0x3c), 0x10) != 6) {
            field<uint32_t>(field<uint32_t>(edi_unk, 0x3c), 0x10) = 0xFFFFFFFF;
        } else {
            ++field<uint32_t>(field<uint32_t>(edi_unk, 0x3c), 0x10);
        }
        field<uint8_t>(edi_unk, 0x41) = 1;
        L_007F869E:;
        _fp0 = field<uint32_t>(ebp_unk, 0x8);
        gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
        invoke(_ct, edi_unk + 0xC0);
        _fp0 = field<uint32_t>(ebp_unk, 0x8);
        gmem<uint32_t>(esp_after_call336 + -4) = _fp0;
        invoke(_ct, edi_unk + 0x17C);
        _fp0 = field<uint32_t>(ebp_unk, 0x8);
        gmem<uint32_t>(esp_after_call337 + -4) = _fp0;
        invoke(_ct, edi_unk + 0x214);
        field<uint32_t>(ebp_unk, 0xfffffee4) = 0xA0993C;
        field<uint32_t>(ebp_unk, 0xfffffee8) = 0xA09944;
        field<uint32_t>(ebp_unk, 0xfffffeec) = 0xA0994C;
        field<uint32_t>(ebp_unk, 0xfffffedc) = 0xA09954;
        field<uint32_t>(ebp_unk, 0xfffffee0) = 0xA09960;
        field<uint32_t>(ebp_unk, 0xfffffe24) = g_00EAF4A4;
        r980 = sub_0071D760();
        if (gmem<uint32_t>(edi_unk + (r980 + r980 * 4) * 4 + 0x58) == 0xFFFFFFFF) {
            field<uint32_t>(ebp_unk, 0xfffffe38) = eax_unk & 15;
            field<uint32_t>(ebp_unk, 0xfffffe40) = (int32_t)eax_unk >> 8 & 15;
            field<uint32_t>(ebp_unk, 0xfffffed0) = (int32_t)eax_unk >> 0x18 & 15;
            field<uint32_t>(ebp_unk, 0xfffffe44) = (int32_t)eax_unk >> 12 & 15;
            field<uint32_t>(ebp_unk, 0xfffffed4) = (int32_t)eax_unk >> 0x1C & 15;
            r981 = sub_0071D760((int32_t)eax_unk >> 12 & 15);
            sub_00607A30(gmem<uint32_t>(ebp_unk + gmem<uint32_t>(ebp_unk + field<uint32_t>(ebp_unk, 0xfffffe38) * 4 + 0xFFFFFE98) * 4 + 0xFFFFFEE4), 0xA09968, field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffe14), 0x4c), gmem<uint32_t>(ebp_unk + gmem<uint32_t>(ebp_unk + field<uint32_t>(ebp_unk, 0xfffffe38) * 4 + 0xFFFFFE98) * 4 + 0xFFFFFEE4), gmem<uint32_t>(ebp_unk + ((int32_t)eax_unk >> 0x10 & 15) * 4 + 0xFFFFFEDC), field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffe14), 0x60), gmem<uint32_t>(ebp_unk + gmem<uint32_t>(ebp_unk + ((int32_t)eax_unk >> 4 & 15) * 4 + 0xFFFFFE98) * 4 + 0xFFFFFEE4), gmem<uint32_t>(ebp_unk + ((int32_t)eax_unk >> 0x14 & 15) * 4 + 0xFFFFFEDC), field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffe14), 0x74), gmem<uint32_t>(ebp_unk + gmem<uint32_t>(ebp_unk + field<uint32_t>(ebp_unk, 0xfffffe40) * 4 + 0xFFFFFE98) * 4 + 0xFFFFFEE4), gmem<uint32_t>(ebp_unk + field<uint32_t>(ebp_unk, 0xfffffed0) * 4 + 0xFFFFFEDC), field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffe14), 0x88), gmem<uint32_t>(ebp_unk + gmem<uint32_t>(ebp_unk + field<uint32_t>(ebp_unk, 0xfffffe44) * 4 + 0xFFFFFE98) * 4 + 0xFFFFFEE4), gmem<uint32_t>(ebp_unk + field<uint32_t>(ebp_unk, 0xfffffed4) * 4 + 0xFFFFFEDC), gmem<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffe14) + (r981 + r981 * 4) * 4 + 0x58));
            phi18 = esp_after_call272 + 0x38;
        } else {
            sub_00607A30(0xA099BC);
            phi18 = esp_after_call273 + 4;
        }
        field<uint32_t>(ebp_unk, 0xfffffe38) = _fp0;
        t985 = field<uint32_t>(ebp_unk, 0xfffffe38);
        field<uint32_t>(ebp_unk, 0xfffffe3c) = _fp0;
        t986 = field<uint32_t>(ebp_unk, 0xfffffe3c);
        field<uint32_t>(ebp_unk, 0xfffffe40) = _fp0;
        field<uint32_t>(ebp_unk, 0xfffffe44) = _fp0;
        gmem<uint32_t>(phi18 - 0xFFFFFFF0) = t985;
        t987 = field<uint32_t>(ebp_unk, 0xfffffe40);
        gmem<uint32_t>(phi18 - 0x10 + 0x4) = t986;
        t988 = field<uint32_t>(ebp_unk, 0xfffffe44);
        gmem<uint32_t>(phi18 - 0x10 + 0x8) = t987;
        gmem<uint32_t>(phi18 - 0x10 + 0xC) = t988;
        sub_00849910(0x64, ebp_unk - 0x110, 0);
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffff0) ^ ebp_unk);
    L_007F7AE4:;
    L_007F7B32:;
    L_007F7B5A:;
    L_007F7BAD:;
    L_007F7E40:;
    L_007F7F08:;
    L_007F7F70:;
    L_007F8001:;
    L_007F80B3:;
    L_007F8139:;
    L_007F82E5:;
    L_007F833E:;
    L_007F8474:;
    L_007F84BE:;
    L_007F8612:;
    L_007F865C:;
}
// 0x007F88F0 - helper_clTeamSelectScene_007F88F0
// @lift 007F88F0
// @branches 5
// @indirect 0
// @calls 004B75D0
uint32_t helper_clTeamSelectScene_007F88F0(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t edi_unk = guest_undefined();
    uint32_t t35;
    (void)in_esi;
    (void)in_edi;
    if (field<uint32_t>(in_eax, 0x2c) < 0) {
    }
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x90));
    }
    _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x124), 0x14);
    invoke(_ct, 0x896D3822, 0);
    if (field<uint8_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x3c), 0x14), 0xebd) == 0) {
        field<uint16_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x3c), 0x14), 0x480) = 0;
    } else {
        field<uint8_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x3c), 0x14), 0xebc) = 0;
    }
    field<uint8_t>(in_eax, 0x40) = 1;
    edi_unk = 1;
    if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xe14) == 0) goto L_007F89AE;
    if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xe20) == 0) {
        t35 = field<uint32_t>(g_00EAEE6C, 0x14);
        field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xe24) = 0;
        _ct = field<uint32_t>(field<uint32_t>(t35, 0xdf8), 0x14);
        invoke(_ct, g_00A9C6C8, 1);
        field<uint8_t>(t35, 0xe20) = 1;
    }
    return 0;
    L_007F89AE:;
}
// 0x007F89C0 - clTeamSelectScene__vslot19_00A099DC
// @lift 007F89C0
// @branches 1
// @indirect 0
uint32_t clTeamSelectScene__vslot19_00A099DC()
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t _ct;
    uint32_t esi_unk = guest_undefined();
    uint32_t r7;
    _ct = gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x2C);
    r7 = invoke(_ct, esi_unk);
    if ((uint8_t)r7 != 0) {
    return invoke(field<uint32_t>(field<uint32_t>(ecx_unk, 0x17c), 0x10));
    }
    return 0;
}
// 0x007F89F0 - clTeamSelectScene__vslot22_00A099DC
// @lift 007F89F0
// @branches 1
// @indirect 0
uint32_t clTeamSelectScene__vslot22_00A099DC()
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t _ct;
    uint32_t esi_unk = guest_undefined();
    uint32_t r10;
    uint32_t r11;
    _ct = gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x2C);
    r10 = invoke(_ct, esi_unk);
    if ((uint8_t)r10 != 0) {
        _ct = field<uint32_t>(field<uint32_t>(ecx_unk, 0xc0), 0x10);
        r11 = invoke(_ct);
    return invoke(field<uint32_t>(field<uint32_t>(ecx_unk, 0x214), 0x10));
    }
    return 0;
}
// 0x007FB8A0 - clTeamSelectScene__member_007FB8A0
// @lift 007FB8A0
// @this ecx
// @branches 1
// @indirect 0
uint32_t clTeamSelectScene__member_007FB8A0(uint32_t in_eax, uint32_t self, uint32_t d0, uint32_t a0)
{
    double _fp0;
    double _fp1 = guest_undefined();
    uint32_t fpu_sw = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    field<uint8_t>(self, 0x483) = (uint8_t)d0;
    a0 = _fp0;
    field<uint32_t>(self, 0x47c) = _fp1;
    if (((uint8_t)((in_eax & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(self, 0x47c) = _fp0;
        return in_eax & 0xFFFF0000 | fpu_sw & 0xFFFF;
    }
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    return in_eax & 0xFFFF0000 | fpu_sw & 0xFFFF;
}
    }
}
#include "mkdx/ui/clTeamSelectKart.h"
