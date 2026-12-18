// ---------------------------------------------------------------------------
// clCCSelectScene.cpp - reconstructed runtime sources, group "clCCSelectScene" (21 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clCCSelectScene.h"
namespace mkdx {
    namespace ui {
// 0x00776E20 - clCCSelectScene__destroy
// @lift 00776E20
// @this ecx
// @branches 38
// @indirect 0
// @calls 007BE890, 007C0670, 007C0700
uint32_t clCCSelectScene__destroy(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t232;
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t r237;
    uint32_t esi_unk = guest_undefined();
    uint32_t r238;
    uint32_t _ct;
    uint32_t r244;
    uint32_t r246;
    uint32_t r248;
    uint32_t r250;
    uint32_t r252;
    uint32_t r254;
    uint32_t r256;
    uint32_t r258;
    uint32_t r276;
    uint32_t _p = guest_undefined();
    uint32_t phi9;
    uint32_t edi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m11;
    uint32_t v_m24;
    uint32_t v_m20;
    uint32_t v_m1C;
    uint32_t v_m8;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    (void)a0;
    (void)a1;
    (void)a7;
    g_exceptionList = frame - 12;
    field<uint8_t>(self, 0x95) = (uint8_t)(self & 0xFFFFFF00 | field<uint8_t>(g_00EAEE5C, 0xb90) & 0xFF);
    field<uint8_t>(self, 0x96) = (uint8_t)(g_00EAEE5C & 0xFFFFFF00 | field<uint8_t>(g_00EAEE5C, 0xb92) & 0xFF);
    field<uint8_t>(self, 0x97) = (uint8_t)(in_ebx & 0xFFFFFF00 | field<uint8_t>(g_00EAEE5C, 0xb94) & 0xFF);
    t232 = g_00EAEE5C & 0xFFFFFF00 | field<uint8_t>(g_00EAEE5C, 0xb9a) & 0xFF;
    v_m11 = (uint8_t)(g_00EAEE5C & 0xFFFFFF00 | field<uint8_t>(g_00EAEE5C, 0xb9a) & 0xFF);
    field<uint8_t>(self, 0x98) = (uint8_t)t232;
    field<uint8_t>(self, 0x99) = (uint8_t)(g_00EAEE5C & 0xFFFFFF00 | field<uint8_t>(g_00EAEE5C, 0xb91) & 0xFF);
    field<uint8_t>(self, 0x9a) = (uint8_t)(g_00EAEE5C & 0xFFFFFF00 | field<uint8_t>(g_00EAEE5C, 0xb93) & 0xFF);
    field<uint8_t>(self, 0x9b) = (uint8_t)(g_00EAEE5C & 0xFFFFFF00 | field<uint8_t>(g_00EAEE5C, 0xb95) & 0xFF);
    field<uint8_t>(self, 0x9c) = (uint8_t)(g_00EAEE5C & 0xFFFFFF00 | field<uint8_t>(g_00EAEE5C, 0xb9b) & 0xFF);
    do {
        if (eax_unk == 10) goto L_00776F0B;
        if (gmem<uint8_t>(g_00EAEE5C + eax_unk * 1 + 0x1F82) != 0) {
            field<uint8_t>(self, 0x9b) = 0;
        }
        if (gmem<uint8_t>(g_00EAEE5C + eax_unk * 1 + 0x1FBE) != 0) {
            field<uint8_t>(self, 0x9c) = 0;
        }
    } while (eax_unk + 1 < 0x14);
    if ((uint8_t)ecx_unk != 0) {
        ++field<uint32_t>(self, 0x90);
    }
    if ((uint8_t)edx_unk != 0) {
        ++field<uint32_t>(self, 0x90);
    }
    if ((uint8_t)ebx_unk != 0) {
        ++field<uint32_t>(self, 0x90);
    }
    if ((uint8_t)(g_00EAEE5C & 0xFFFFFF00 | field<uint8_t>(g_00EAEE5C, 0xb9a) & 0xFF) != 0) {
        ++field<uint32_t>(self, 0x90);
    }
    if (field<uint32_t>(g_00EAEE6C, 0xc0) != 0) {
        field<uint32_t>(g_00EAEE6C, 0x30) = 0;
        field<uint32_t>(g_00EAEE6C, 0x34) = 0;
        field<uint32_t>(g_00EAEE6C, 0x38) = 3;
    }
    r237 = sub_007BE890(field<uint32_t>(g_00EAEE6C, 0x30), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    if (r237 == 0) goto L_00776F9F;
    goto L_00776F80;
    L_00776F80:;
    if (esi_unk == 3) goto L_00776F95;
    if (esi_unk != 4) {
        r238 = sub_007BE890(esi_unk, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
        if (r238 == 0) goto L_00776F9D;
    }
    if (esi_unk + 1 < 6) goto L_00776F80;
    goto L_00776F9F;
    L_00776F9D:;
    L_00776F9F:;
    if (ebx_unk != 5) goto L_00776FA9;
    L_00776FA9:;
    if (gmem<uint8_t>(ebx_unk + self * 1 + 0x95) != 0) {
        field<uint32_t>(self, 0x8c) = ebx_unk;
    }
    if (field<uint32_t>(self, 0x90) == 1) {
        goto L_00776FE1;
    }
    if (field<uint32_t>(self, 0x90) == 2) {
        goto L_00776FE1;
    }
    if (field<uint32_t>(self, 0x90) == 3) {
        goto L_00776FE1;
    }
    if (field<uint32_t>(self, 0x90) != 4) goto L_00776FF2;
    L_00776FE1:;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0xA9DD7C9C);
    L_00776FF2:;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x48FCDA73, 0);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x1C8B985B, 1);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x2CAAE9A4, 2);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x5646D1BF, 3);
    r244 = sub_007BE890(0, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    if (r244 == 0) {
    }
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0xBE5C6736);
    r246 = sub_007BE890(1, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    if (r246 == 0) {
    }
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x842CB922);
    r248 = sub_007BE890(2, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    if (r248 == 0) {
    }
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x40F9D516);
    r250 = sub_007BE890(5, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    if (r250 == 0) {
    }
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0xEEA98B55);
    r252 = sub_007BE890(0, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x96E032E5, r252);
    r254 = sub_007BE890(1, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x8C009646, r254);
    r256 = sub_007BE890(2, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0xAD70B79F, r256);
    r258 = sub_007BE890(5, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x420BF7EB, r258);
    if (field<uint8_t>(self, 0x99) == 0) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, 0x5DE26EED, 1);
    } else {
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, 0x5DE26EED, 0);
    }
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0xABFBDEBC);
    if (field<uint8_t>(self, 0x9a) == 0) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, 0x6803B155, 1);
    } else {
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, 0x6803B155, 0);
    }
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x8948977D);
    if (field<uint8_t>(self, 0x9b) == 0) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, 0x45317FA9, 1);
    } else {
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, 0x45317FA9, 0);
    }
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x88CD2411);
    if (field<uint8_t>(self, 0x9c) == 0) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, 0xCF2E5A7D, 1);
    } else {
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, 0xCF2E5A7D, 0);
    }
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0xE074C1CE);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0xAE653AFC, 1);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0xB4859E5F, 1);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x95F5BF86, 1);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x7A8EFFF2, 1);
    if (field<uint32_t>(g_00EAEE5C, 0x108) == 0xFFFFFFFF) goto L_00777338;
    if ((int32_t)field<uint32_t>(g_00EAEE5C, 0x108) <= 0) goto L_00777338;
    r276 = sub_007C0670(g_00EAEE5C);
    if ((uint8_t)r276 == 0) goto L_00777338;
    v_m24 = 0;
    v_m20 = 0;
    v_m1C = 0;
    v_m8 = 0;
    sub_007C0700(frame - 0x20);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0xA9C04060, 0);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x1A70E5E2, 0);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x2A51941D, 0);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x3B0C74F0, 0);
    if (((int32_t)(_p >> 0x20) >> 1 >> 0x1F) + ((int32_t)(_p >> 0x20) >> 1) != 0) {
        do {
            if (gmem<uint32_t>(ebx_unk) == 0) {
                phi9 = 0xA9C04060;
                goto L_0077730F;
            }
            if (eax_unk == 1) {
                phi9 = 0x1A70E5E2;
                goto L_0077730F;
            }
            if (eax_unk == 2) {
                phi9 = 0x2A51941D;
                goto L_0077730F;
            }
            if (eax_unk != 5) goto L_0077731B;
            phi9 = 0x3B0C74F0;
            L_0077730F:;
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, phi9, 1);
            L_0077731B:;
        } while (edi_unk - 1 != 0);
    }
    if (0) {
        --g_00EAF02C;
        free(0);
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return 0;
    L_00776F0B:;
    L_00776F95:;
    L_00777338:;
}
// 0x007777E0 - clCCSelectScene__helper_007777E0
// @lift 007777E0
// @this ecx
// @branches 19
// @indirect 0
// @calls 004032B0
uint32_t sub_007777E0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _jt;
    uint32_t _ct;
    uint32_t r41;
    uint32_t eax_unk = guest_undefined();
    uint32_t r42;
    uint32_t r43;
    uint32_t r44;
    uint32_t r45;
    uint32_t r46;
    uint32_t r47;
    uint32_t r48;
    uint32_t r49;
    uint32_t r50;
    uint32_t r51;
    uint32_t r52;
    (void)self;
    (void)in_esi;
    if (field<uint32_t>(g_00EAEE6C, 0x10) - 2 > 3) goto L_0077792A;
    _jt = gmem<uint32_t>((field<uint32_t>(g_00EAEE6C, 0x10) - 2) * 4 + 0x777930);
    if (_jt != 0x7777FE) {
        if (_jt == 0x77785E) goto L_0077785E;
        if (_jt == 0x777862) goto L_00777862;
        if (_jt == 0x7778D7) goto L_007778D7;
    return invoke(_jt);
    }
    _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x20);
    r41 = invoke(_ct, 0x6DE5A9EE, in_edi);
    if ((uint8_t)r41 != 2) {
        if ((uint8_t)eax_unk != 4) goto L_00777859;
    }
    r42 = sub_004032B0(in_eax + 12, 0xAC213F6);
    if ((uint8_t)r42 != 0) goto L_00777859;
    r43 = sub_004032B0(in_eax + 12, 0x44DCFE2B);
    if ((uint8_t)r43 != 0) goto L_00777859;
    r44 = sub_004032B0(in_eax + 12, 0x4208373A);
    if ((uint8_t)r44 == 0) {
        field<uint8_t>(in_eax, 0x94) = (uint8_t)(eax_unk & 0xFFFFFF00 | 1);
        return eax_unk & 0xFFFFFF00 | 1;
    }
    return eax_unk & 0xFFFFFF00;
    L_0077785E:;
    return eax_unk & 0xFFFFFF00 | 1;
    L_00777862:;
    if (field<uint32_t>(in_eax, 0x8c) == 0) {
        r45 = sub_004032B0(in_eax + 12, 0xC58FCF91);
        return r45 & 0xFFFFFF00 | (uint8_t)r45 == 0 & 0xFF;
    }
    if (field<uint32_t>(in_eax, 0x8c) == 1) {
        r46 = sub_004032B0(in_eax + 12, 0xA2A87589);
        return r46 & 0xFFFFFF00 | (uint8_t)r46 == 0 & 0xFF;
    }
    if (field<uint32_t>(in_eax, 0x8c) == 2) {
        r47 = sub_004032B0(in_eax + 12, 0xECB69854);
        return r47 & 0xFFFFFF00 | (uint8_t)r47 == 0 & 0xFF;
    }
    if (field<uint32_t>(in_eax, 0x8c) != 3) goto L_0077792A;
    r48 = sub_004032B0(in_eax + 12, 0xEA625145);
    return r48 & 0xFFFFFF00 | (uint8_t)r48 == 0 & 0xFF;
    L_007778D7:;
    _ct = gmem<uint32_t>(gmem<uint32_t>(in_eax + 12 + 0x58) + 0x20);
    r49 = invoke(_ct, 0x6DE5A9EE);
    if ((uint8_t)r49 != 2) {
        if ((uint8_t)eax_unk != 4) goto L_0077792A;
    }
    r50 = sub_004032B0(in_eax + 12, 0xAC213F6);
    if ((uint8_t)r50 != 0) goto L_0077792A;
    r51 = sub_004032B0(in_eax + 12, 0x44DCFE2B);
    if ((uint8_t)r51 == 0) {
        r52 = sub_004032B0(in_eax + 12, 0x4208373A);
        if ((uint8_t)r52 == 0) goto L_0077785E;
    }
    return eax_unk & 0xFFFFFF00;
    L_00777859:;
    L_0077792A:;
}
// 0x007779F0 - clCCSelectScene__helper_007779F0
// @lift 007779F0
// @this ecx
// @branches 4
// @indirect 0
// @calls 008C68A1
uint32_t sub_007779F0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t _ct;
    uint32_t ebp_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t v_m8;
    uint32_t v_m28;
    uint32_t v_m24;
    uint32_t v_m20;
    uint32_t v_m1C;
    uint32_t v_m18;
    uint32_t v_m14;
    uint32_t v_m10;
    uint32_t v_mC;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    (void)a1;
    v_m8 = g_00A57ABC ^ frame;
    v_m28 = 0x6DE5A9EE;
    v_m24 = 0x8CB21F0A;
    v_m20 = 0xAC213F6;
    v_m1C = 0x251DBAE6;
    v_m18 = 0x44DCFE2B;
    v_m14 = 0xCF30D16F;
    v_m10 = 0x4208373A;
    v_mC = 0x7E518EBF;
    do {
        _ct = field<uint32_t>(field<uint32_t>(a0, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>(ebp_unk + ((field<uint32_t>(a0, 0x8c) == esi_unk & 0xFF) + esi_unk * 2) * 4 + 0xFFFFFFDC), 5);
    } while (esi_unk + 1 < 4);
    if (field<uint8_t>(a0, 0x96) == 0) {
        _ct = field<uint32_t>(field<uint32_t>(a0, 0x64), 0x14);
        invoke(_ct, 0x22AA0D56, 2);
    }
    if (field<uint8_t>(a0, 0x97) == 0) {
        _ct = field<uint32_t>(field<uint32_t>(a0, 0x64), 0x14);
        invoke(_ct, 0xB6241BB9, 2);
    }
    if (field<uint8_t>(a0, 0x98) == 0) {
        _ct = field<uint32_t>(field<uint32_t>(a0, 0x64), 0x14);
        invoke(_ct, 0x3046A832, 2);
    }
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
}
// 0x00777AD0 - clCCSelectScene__helper_00777AD0
// @lift 00777AD0
// @this ecx
// @branches 5
// @indirect 0
// @calls 00777350, 004B75D0
uint32_t sub_00777AD0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t __sf__ = guest_undefined();
    (void)self;
    (void)in_esi;
    (void)a0;
    if (field<uint32_t>(in_edi, 0x8c) != 0) {
        if ((int32_t)(field<uint32_t>(in_edi, 0x8c) - 1) < 0) goto L_00777B2C;
        L_00777AE2:;
        if (gmem<uint8_t>(in_edi + esi_unk * 1 + 0x95) == 0) {
            if (!__sf__) goto L_00777AE2;
            return field<uint32_t>(in_edi, 0x8c);
        }
        sub_00777350(in_edi);
        field<uint32_t>(in_edi, 0x8c) = esi_unk;
        sub_00777350(in_edi);
        if (g_00EC2A34 != 0) {
            sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x8c));
        }
    }
    return 0;
    L_00777B2C:;
}
// 0x00777B30 - clCCSelectScene__helper_00777B30
// @lift 00777B30
// @this ecx
// @branches 9
// @indirect 0
// @calls 004B75D0, 00777350
uint32_t sub_00777B30(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    (void)self;
    (void)in_edi;
    (void)a0;
    if (field<uint32_t>(in_esi, 0x8c) == field<uint32_t>(in_esi, 0x90) - 1) {
        if (field<uint8_t>(in_esi, 0x9d) != 0) goto L_00777BE0;
        if (field<uint8_t>(in_esi, 0x9d) == 0) {
            if (field<uint8_t>(in_esi, 0x9d) != 0) goto L_00777BE0;
        }
        if (g_00EC2A34 != 0) {
            sub_004B75D0(0, g_00EC2A34, ecx_unk);
        }
        field<uint8_t>(in_esi, 0x9d) = 1;
    return 0;
    }
    if ((int32_t)(field<uint32_t>(in_esi, 0x8c) + 1) > (int32_t)(field<uint32_t>(in_esi, 0x90) - 1)) goto L_00777BDF;
    L_00777B90:;
    if (gmem<uint8_t>(in_esi + edi_unk * 1 + 0x95) == 0) {
        if ((int32_t)(edi_unk + 1) <= (int32_t)(field<uint32_t>(in_esi, 0x90) - 1)) goto L_00777B90;
        return field<uint32_t>(in_esi, 0x90) - 1;
    }
    sub_00777350(in_esi);
    field<uint32_t>(in_esi, 0x8c) = edi_unk;
    sub_00777350(in_esi);
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x8c));
    }
    L_00777BE0:;
    return 0;
    L_00777BDF:;
}
// 0x007B3A00 - clCCSelectScene__update
// @lift 007B3A00
// @this ecx
// @branches 2
// @indirect 0
uint32_t clCCSelectScene__update(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0)
{
    uint32_t _ct;
    (void)self;
    (void)a0;
    if (field<uint8_t>(in_edi, 0x94) != 0) {
        if (field<uint32_t>(in_edi, 0x8c) != 0) goto L_007B3A6E;
        field<uint32_t>(in_edi, 0x8c) = 1;
    return 0;
    }
    _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
    invoke(_ct, 0x4EEA95AF, field<uint32_t>(in_edi, 0x90), in_esi);
    _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
    invoke(_ct, 0xFB1D20B3, 1);
    _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
    invoke(_ct, 0x1FC721B7, 0);
    field<uint8_t>(in_edi, 0x94) = 1;
    field<uint32_t>(in_edi, 0x8c) = 0;
    L_007B3A6E:;
    return 0;
}
// 0x007BE890 - clCCSelectScene__helper_007BE890
// @lift 007BE890
// @this ecx
// @branches 8
// @indirect 0
// @calls 008C68A1
uint32_t sub_007BE890(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t eax_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t v_m8;
    uint32_t v_m28;
    uint32_t v_m2C;
    uint32_t v_m24;
    uint32_t v_m20;
    uint32_t v_m1C;
    uint32_t v_m18;
    uint32_t v_m14;
    uint32_t v_m10;
    uint32_t v_mC;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    v_m8 = g_00A57ABC ^ frame;
    v_m28 = (self != 0 & 0xFF) * 4 + 3;
    v_m2C = (self != 0 & 0xFF) + (self != 0 & 0xFF) * 1 + 2;
    if ((self != 0 & 0xFF) * 4 + 3 <= 0) goto L_007BE94C;
    L_007BE8D0:;
    if (eax_unk != 0) {
        if ((self != 0 & 0xFF) + (self != 0 & 0xFF) * 1 + 2 <= 0) goto L_007BE946;
        L_007BE8E0:;
        if (eax_unk != 0) {
            v_m24 = 0;
            v_m20 = 1;
            v_m1C = 2;
            v_m18 = 10;
            v_m14 = 11;
            v_m10 = 3;
            v_mC = 4;
            if (self >= 6) {
            }
            if (eax_unk <= edx_unk) goto L_007BE941;
            L_007BE941:;
            if (esi_unk + 1 < (self != 0 & 0xFF) + (self != 0 & 0xFF) * 1 + 2) goto L_007BE8E0;
        }
        if ((int32_t)(edi_unk + 1) < (int32_t)((self != 0 & 0xFF) * 4 + 3)) goto L_007BE8D0;
    }
    return sub_008C68A1(g_00A57ABC);
    L_007BE946:;
    L_007BE94C:;
}
// 0x007D6A70 - clCCSelectScene__vslot6_00A057B4
// @lift 007D6A70
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clCCSelectScene__vslot6_00A057B4(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0xb4) == 0) {
        sub_00833670(self, 0xA05760, in_esi);
    }
    if (field<uint32_t>(self, 0xb8) < 0x10) goto L_007D6AA3;
    L_007D6AA3:;
    return 0;
}
// 0x007D6AB0 - clCCSelectScene__dtor_00A057B4
// @lift 007D6AB0
// @this ecx
// @branches 1
// @indirect 0
// @calls 007D6AE0
uint32_t clCCSelectScene__dtor_00A057B4(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007D6AE0(self, guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007D6AE0 - clCCSelectScene__vtable_init_007D6AE0
// @lift 007D6AE0
// @this ecx
// @branches 1
// @indirect 0
// @calls 0060D900, 00402CD0, 007E8F40
uint32_t sub_007D6AE0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a6)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t18;
    uint32_t v_m10 = guest_undefined();
    uint32_t r20;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m14;
    (void)a1;
    (void)a6;
    g_exceptionList = frame - 12;
    a0 = 0xA057B4;
    v_m8 = 0;
    v_m14 = a0 + 0xC0;
    field<uint32_t>(a0, 0xc0) = 0x9DAB14;
    v_m8 = 2;
    sub_0060D900(a0 + 0xC0 + 0x84, g_00A57ABC ^ frame, in_edi, in_esi, self, g_exceptionList, 0x916543, 0xFFFFFFFF, a2);
    v_m8 = 1;
    sub_00402CD0(a0 + 0xC0 + 12);
    if (field<uint32_t>(a0, 0xb8) >= 0x10) {
        t18 = field<uint32_t>(a0, 0xa4);
        --g_00EAF02C;
        free(t18);
    }
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    r20 = sub_007E8F40(a0);
    g_exceptionList = v_m10;
    return r20;
}
// 0x007D6BA0 - clCCSelectScene__vslot7_00A057B4
// @lift 007D6BA0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00776E20, 00690B20, 008C68A1
uint32_t clCCSelectScene__vslot7_00A057B4(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 8 + 0x4) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 8;
    sub_00776E20(self + 0xC0, in_edi, in_esi, a3);
    if (field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x64) != 0) {
        if (field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x60) != 0) {
            sub_00690B20();
        }
        field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x64) = 0;
    }
    return sub_008C68A1(field<uint32_t>(esp_unk, 0xc) ^ esp_after_call0 + 8);
}
// 0x007D6C00 - clCCSelectScene__vslot8_00A057B4
// @lift 007D6C00
// @this ecx
// @branches 0
// @indirect 0
// @calls 00777940, 007B3A00, 007FB330, 007B5690
uint32_t clCCSelectScene__vslot8_00A057B4(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    sub_00777940(self, in_edi, in_esi, in_ebx);
    field<uint32_t>(field<uint32_t>(self, 0x38), 0x514) = 6;
    sub_007B3A00();
    sub_007FB330(1);
    sub_007B5690();
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x38), 0x580), 0x14);
    invoke(_ct, 0x16EF4ED9, 1);
    field<uint32_t>(g_00EC2A08, 0x16c) = 1;
    field<uint32_t>(g_00EC2A08, 0x168) = 1;
    return g_00EC2A08;
}
// 0x007D6C80 - clCCSelectScene__vslot9_00A057B4
// @lift 007D6C80
// @this ecx
// @branches 0
// @indirect 0
// @calls 007779F0, 007B56C0
uint32_t clCCSelectScene__vslot9_00A057B4(uint32_t self, uint32_t in_esi)
{
    field<uint16_t>(g_00EC2A08, 0x164) = 0;
    field<uint32_t>(g_00EC2A08, 0x16c) = 0;
    field<uint32_t>(g_00EC2A08, 0x168) = 0;
    sub_007779F0(0, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self + 0xC0, in_esi);
    return sub_007B56C0();
}
// 0x007D6CC0 - clCCSelectScene__vslot12_00A057B4
// @lift 007D6CC0
// @this ecx
// @branches 0
// @indirect 0
// @calls 007777E0
uint32_t clCCSelectScene__vslot12_00A057B4(uint32_t self)
{
    return sub_007777E0(guest_undefined(), self, guest_undefined(), guest_undefined());
}
// 0x007D6CD0 - clCCSelectScene__vslot14_00A057B4
// @lift 007D6CD0
// @this ecx
// @branches 1
// @indirect 0
uint32_t clCCSelectScene__vslot14_00A057B4(uint32_t self)
{
    if (field<uint32_t>(self, 0x14c) != 3) goto L_007D6CE0;
    L_007D6CE0:;
    return 0;
}
// 0x007D6CF0 - clCCSelectScene__vslot15_00A057B4
// @lift 007D6CF0
// @this ecx
// @branches 0
// @indirect 0
// @calls 00777AD0
uint32_t clCCSelectScene__vslot15_00A057B4(uint32_t self, uint32_t in_edi)
{
    return sub_00777AD0(self, guest_undefined(), guest_undefined(), in_edi);
}
// 0x007D6D00 - clCCSelectScene__vslot16_00A057B4
// @lift 007D6D00
// @this ecx
// @branches 0
// @indirect 0
// @calls 00777B30
uint32_t clCCSelectScene__vslot16_00A057B4(uint32_t self, uint32_t in_esi)
{
    return sub_00777B30(self, guest_undefined(), guest_undefined(), in_esi);
}
// 0x007D6D10 - clCCSelectScene__vslot17_00A057B4
// @lift 007D6D10
// @this ecx
// @branches 5
// @indirect 0
// @calls 00777350, 004B75D0
uint32_t clCCSelectScene__vslot17_00A057B4(uint32_t self, uint32_t in_ebx, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r20;
    uint32_t eax_unk = guest_undefined();
    sub_00777350(self + 0xC0, in_esi, in_ebx);
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x90));
    }
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x38);
    r20 = invoke(_ct);
    if (g_00EB8FA8 != r20) {
        g_00EB8FBC = 0;
    }
    g_00EB8FA8 = eax_unk;
    if (field<uint8_t>(field<uint32_t>(field<uint32_t>(self, 0x3c), 0x14), 0xebd) == 0) {
        field<uint16_t>(field<uint32_t>(field<uint32_t>(self, 0x3c), 0x14), 0x480) = 0;
    } else {
        field<uint8_t>(field<uint32_t>(field<uint32_t>(self, 0x3c), 0x14), 0xebc) = 0;
    }
    if (g_00EB8FA8 >= 3) goto L_007D6DA6;
    if (g_00EB8F8C != 2) {
        g_00EB8F8C = 0;
        return 0;
    }
    g_00EB8F8C = 0;
    return 1;
    L_007D6DA6:;
}
// 0x007D6DC0 - clCCSelectScene__vslot18_00A057B4
// @lift 007D6DC0
// @this ecx
// @branches 8
// @indirect 0
// @calls 007E9040, 007BDAA0
uint32_t clCCSelectScene__vslot18_00A057B4(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t _ct;
    uint32_t r31;
    uint32_t r35;
    uint32_t esp_after_call0 = guest_undefined();
    double _fp0 = guest_undefined();
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    (void)a0;
    if (g_00EAF498 != 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x30);
        r31 = invoke(_ct);
        if ((uint8_t)r31 == 0) goto L_007D6E4A;
        if (field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) != 3) goto L_007D6E4A;
        field<uint8_t>(g_00EC2A08, 0x165) = 1;
        if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x69) != 0) {
            _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x3C);
            invoke(_ct);
            goto L_007D6E4A;
        }
        if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6a) != 0) {
            _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x40);
            invoke(_ct);
            goto L_007D6E4A;
        }
        if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6b) != 0) goto L_007D6E32;
        if (g_00EAEE6C != 0) {
            r35 = sub_007E9040();
            if ((uint8_t)r35 == 0) goto L_007D6E4A;
        }
        field<uint8_t>(g_00EC2A08, 0x165) = 0;
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x44);
        invoke(_ct);
        sub_007BDAA0(field<uint32_t>(self, 0x3c));
        L_007D6E4A:;
        gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
        invoke(_ct, self + 0xC0);
    }
    return 0;
    L_007D6E32:;
}
// 0x007DB650 - table_dispatch_007DB650
// @lift 007DB650
// @branches 0
// @indirect 0
uint32_t table_dispatch_007DB650()
{
    uint32_t ecx_unk = guest_undefined();
    return invoke(field<uint32_t>(field<uint32_t>(ecx_unk, 0xc0), 0x10));
}
// 0x007F1990 - table_dispatch_007F1990
// @lift 007F1990
// @branches 0
// @indirect 0
uint32_t table_dispatch_007F1990()
{
    uint32_t ecx_unk = guest_undefined();
    return invoke(field<uint32_t>(field<uint32_t>(ecx_unk, 0xc0), 0x8));
}
    }
}
