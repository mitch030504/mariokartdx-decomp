// ---------------------------------------------------------------------------
// clItemSelectScene.cpp - reconstructed runtime sources, group "clItemSelectScene" (38 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clItemSelectScene.h"
namespace mkdx {
    namespace ui {
// 0x0079BA90 - clItemSelectScene__helper_0079BA90
// @lift 0079BA90
// @branches 5
// @indirect 0
// @calls 00885CC0, 007BC860
uint32_t sub_0079BA90(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t r33;
    uint32_t phi1;
    uint32_t r36;
    double _fp0 = guest_undefined();
    sub_00885CC0(1, in_esi);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x84), 0x58), 0x14);
    invoke(_ct, 0xF19A49E8, 1);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x84), 0x58), 0x14);
    invoke(_ct, 0x86049B18, 1);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x84), 0x58), 0x14);
    invoke(_ct, 0x1DA1D777, 1);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x84), 0x58), 0x14);
    invoke(_ct, 0x69393EF8, 1);
    if (g_00EB8F88 == 3) goto L_0079BB36;
    if (g_00EB8F88 != 8) {
        if (g_00EB8F88 == 4) goto L_0079BB32;
        if (g_00EB8F88 == 6) goto L_0079BB32;
        r33 = sub_007BC860();
        if (r33 != 0xFFFFFFFF) {
            phi1 = 1;
            goto L_0079BB3B;
        }
        phi1 = 0;
        goto L_0079BB3B;
    }
    phi1 = 3;
    L_0079BB3B:;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x84), 0x58), 0x14);
    invoke(_ct, 0x1FBE732, phi1);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x84), 0x58), 0x14);
    invoke(_ct, 0xC258A738, 1);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x84), 0x58), 0x14);
    r36 = invoke(_ct, 0xDC61AA82, 1);
    field<uint32_t>(in_edi, 0x4) = _fp0;
    field<uint8_t>(in_edi, 0x8) = 1;
    return r36;
    L_0079BB32:;
    L_0079BB36:;
}
// 0x0079C2A0 - helper_clItemSelectScene_0079C2A0
// @lift 0079C2A0
// @branches 7
// @indirect 0
// @calls 007B3A70
uint32_t helper_clItemSelectScene_0079C2A0(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t r65;
    uint32_t r67;
    (void)in_esi;
    if (field<uint32_t>(in_eax, 0x1a0) == 0) goto L_0079C471;
    if (field<uint32_t>(in_eax, 0x1a0) == 1) {
        if (field<uint8_t>(field<uint32_t>(in_eax, 0x1a0), 0x214) == 0) goto L_0079C471;
    }
    if (field<uint32_t>(in_eax, 0x1a0) == 5) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0x9057087, 2);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0x20CDC475, 2);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0x8EA555E4, 2);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0xD059EF15, 4);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0x83C3B491, 4);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0x4657FD2, 4);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0xC46B719C, 3);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0xEDA3C56E, 3);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0x43CB54FF, 3);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0x7AA8153D, 2);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x18);
        r65 = invoke(_ct, 0xAB5500A6);
        if (r65 == 1) {
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
            invoke(_ct, 0xAB5500A6, 3);
        }
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x18);
        r67 = invoke(_ct, 0xB863608D);
        if (r67 == 1) {
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
            invoke(_ct, 0xB863608D, 2);
        }
        field<uint8_t>(in_eax, 0x19e) = 1;
    return 0;
    }
    if (field<uint32_t>(in_eax, 0x1a0) != 12) goto L_0079C4A3;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    invoke(_ct, 0xC258A738, 2, in_edi);
    return sub_007B3A70(g_00EAEE6C);
    L_0079C471:;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    invoke(_ct, 0x4499226F, 2);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    invoke(_ct, 0x71613CEA, 2);
    L_0079C4A3:;
    return 0;
}
// 0x0079C520 - clItemSelectScene__get_field_0x8_0079C520
// @lift 0079C520
// @branches 1
// @indirect 0
uint32_t clItemSelectScene__get_field_0x8_0079C520(uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r4;
    _ct = gmem<uint32_t>(gmem<uint32_t>(in_esi) + 0x8);
    r4 = invoke(_ct);
    if ((uint8_t)r4 == 0) {
    return 0;
    }
    return field<uint32_t>(in_esi, 0x1a0) & 0xFFFFFF00 | gmem<uint8_t>(field<uint32_t>(in_esi, 0x1a0) + field<uint32_t>(in_esi, 0x11c) * 1 + 0x215) & 0xFF;
}
// 0x0079C550 - clItemSelectScene__helper_0079C550
// @lift 0079C550
// @this ecx
// @branches 7
// @indirect 0
// @calls 0079B660, 0079B400, 004B75D0
uint32_t sub_0079C550(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t r31;
    uint32_t eax_unk = guest_undefined();
    uint32_t r32;
    uint32_t phi1;
    uint32_t t35;
    (void)self;
    _ct = gmem<uint32_t>(gmem<uint32_t>(in_esi) + 0x8);
    r31 = invoke(_ct);
    if ((uint8_t)r31 == 0) goto L_0079C631;
    if ((uint8_t)(eax_unk & 0xFFFFFF00 | field<uint32_t>(in_esi, 0x11c) != 0 & 0xFF) == 0) goto L_0079C631;
    _ct = gmem<uint32_t>(gmem<uint32_t>(in_esi) + 0x8);
    r32 = invoke(_ct);
    if ((uint8_t)r32 == 0) goto L_0079C5BB;
    if (field<uint32_t>(in_esi, 0x11c) == 0) {
        phi1 = 0x814305C8;
        goto L_0079C5A7;
    }
    if (field<uint32_t>(in_esi, 0x11c) == 1) {
        phi1 = 0x18A163C9;
        goto L_0079C5A7;
    }
    if (field<uint32_t>(in_esi, 0x11c) != 2) goto L_0079C5BB;
    phi1 = 0xD92FBC09;
    L_0079C5A7:;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x58), 0x14);
    invoke(_ct, phi1, 0);
    L_0079C5BB:;
    sub_0079B660(in_edi);
    --field<uint32_t>(in_esi, 0x11c);
    t35 = field<uint32_t>(in_esi, 0x1a0);
    field<uint32_t>(field<uint32_t>(in_esi, 0x1a0), 0x208) = field<uint32_t>(in_esi, 0x11c);
    field<uint8_t>(t35, 0x211) = 1;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x58), 0x14);
    invoke(_ct, 0x8271F3F4, 0);
    sub_0079B400(0);
    sub_0079B660();
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x8c));
    }
    return 0;
    L_0079C631:;
}
// 0x0079C640 - clItemSelectScene__helper_0079C640
// @lift 0079C640
// @this ecx
// @branches 7
// @indirect 0
// @calls 0079B660, 0079B400, 004B75D0
uint32_t sub_0079C640(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t r31;
    uint32_t eax_unk = guest_undefined();
    uint32_t r32;
    uint32_t phi1;
    uint32_t t35;
    (void)self;
    _ct = gmem<uint32_t>(gmem<uint32_t>(in_esi) + 0x8);
    r31 = invoke(_ct);
    if ((uint8_t)r31 == 0) goto L_0079C721;
    if ((uint8_t)(eax_unk & 0xFFFFFF00 | field<uint32_t>(in_esi, 0x11c) != 2 & 0xFF) == 0) goto L_0079C721;
    _ct = gmem<uint32_t>(gmem<uint32_t>(in_esi) + 0x8);
    r32 = invoke(_ct);
    if ((uint8_t)r32 == 0) goto L_0079C6AB;
    if (field<uint32_t>(in_esi, 0x11c) == 0) {
        phi1 = 0x814305C8;
        goto L_0079C697;
    }
    if (field<uint32_t>(in_esi, 0x11c) == 1) {
        phi1 = 0x18A163C9;
        goto L_0079C697;
    }
    if (field<uint32_t>(in_esi, 0x11c) != 2) goto L_0079C6AB;
    phi1 = 0xD92FBC09;
    L_0079C697:;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x58), 0x14);
    invoke(_ct, phi1, 0);
    L_0079C6AB:;
    sub_0079B660(in_edi);
    ++field<uint32_t>(in_esi, 0x11c);
    t35 = field<uint32_t>(in_esi, 0x1a0);
    field<uint32_t>(field<uint32_t>(in_esi, 0x1a0), 0x208) = field<uint32_t>(in_esi, 0x11c);
    field<uint8_t>(t35, 0x211) = 1;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x58), 0x14);
    invoke(_ct, 0x8271F3F4, 0);
    sub_0079B400(0);
    sub_0079B660();
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x8c));
    }
    return 0;
    L_0079C721:;
}
// 0x0079CDF0 - clItemSelectScene__helper_0079CDF0
// @lift 0079CDF0
// @branches 1
// @indirect 0
uint32_t sub_0079CDF0(uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r7;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x58), 0x18);
    r7 = invoke(_ct, 0xF13DC96E);
    if (r7 == 1) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x84), 0x58), 0x14);
        invoke(_ct, 0xF13DC96E, 2);
    }
    return 0;
}
// 0x0079D1A0 - clItemSelectScene__helper_0079D1A0
// @lift 0079D1A0
// @this ecx
// @branches 16
// @indirect 0
uint32_t sub_0079D1A0(uint32_t in_eax, uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t eax_unk = guest_undefined();
    uint32_t r10;
    uint32_t _jt;
    uint32_t r12;
    (void)self;
    (void)in_esi;
    if (field<uint32_t>(g_00EAEE6C, 0xd0) == 1) goto L_0079D1D4;
    if (field<uint32_t>(g_00EAEE6C, 0xd0) - 1 != 1) goto L_0079D203;
    if (field<uint32_t>(in_eax, 0x8c) != 0) goto L_0079D1C8;
    L_0079D1C1:;
    goto L_0079D1E3;
    L_0079D1C8:;
    if (field<uint32_t>(in_eax, 0x8c) != 1) goto L_0079D203;
    L_0079D1CD:;
    goto L_0079D1E3;
    L_0079D1D4:;
    if (field<uint32_t>(in_eax, 0x8c) != 0) goto L_0079D1FE;
    do {
        L_0079D1E3:;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x20);
        r10 = invoke(_ct, eax_unk);
        return r10 & 0xFFFFFF00 | (uint8_t)r10 == 2 & 0xFF;
        L_0079D1FE:;
        if (field<uint32_t>(in_eax, 0x8c) == 1) goto L_0079D251;
        L_0079D203:;
        if (field<uint32_t>(g_00EAEE6C, 0x10) - 2 > 3) goto L_0079D26F;
        _jt = gmem<uint32_t>((field<uint32_t>(g_00EAEE6C, 0x10) - 2) * 4 + 0x79D274);
        if (_jt != 0x79D215) {
            if (_jt == 0x79D23E) goto L_0079D23E;
            if (_jt == 0x79D242) goto L_0079D242;
            if (_jt == 0x79D258) goto L_0079D258;
    return invoke(_jt);
        }
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x20);
        r12 = invoke(_ct, 0xD608A696);
        if ((uint8_t)(r12 & 0xFFFFFF00 | (uint8_t)r12 == 2 & 0xFF) == 0) goto L_0079D271;
        field<uint8_t>(in_eax, 0x90) = 1;
    return 0;
        L_0079D23E:;
        return eax_unk & 0xFFFFFF00 | 1;
        L_0079D242:;
    } while (field<uint32_t>(in_eax, 0x8c) == 0);
    if (field<uint32_t>(in_eax, 0x8c) != 1) goto L_0079D26F;
    L_0079D251:;
    goto L_0079D1E3;
    L_0079D258:;
    if (field<uint32_t>(in_eax, 0x8c) == 0) goto L_0079D1C1;
    if (field<uint32_t>(in_eax, 0x8c) == 1) goto L_0079D1CD;
    L_0079D26F:;
    L_0079D271:;
    return 0;
}
// 0x0079D290 - clItemSelectScene__member_0079D290
// @lift 0079D290
// @this ecx
// @branches 5
// @indirect 0
// @calls 007B3A70, 007B56C0
uint32_t clItemSelectScene__member_0079D290(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t t35;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    if (field<uint32_t>(in_eax, 0x8c) == 0) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0x42AF2D7A, 2);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0x2A1254A7, 3);
        if (g_00EB8F88 == 0) {
            sub_007B3A70(g_00EAEE6C, in_edi);
        }
        if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x482) != 0) {
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x450), 0x14);
            invoke(_ct, 0x7EAE8651, 2);
            t35 = field<uint32_t>(g_00EAEE6C, 0x14);
            field<uint16_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x480) = 0;
            field<uint8_t>(t35, 0x482) = 0;
        }
        if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x3f4) != 0) {
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x3cc), 0x14);
            invoke(_ct, 0x699ECEE9, 3);
            field<uint16_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x3f4) = 0;
        }
    return sub_007B56C0(g_00EAEE6C);
    }
    if (field<uint32_t>(in_eax, 0x8c) == 1) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0x769E3790, 2);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0x75D142CE, 3);
    }
    return 0;
}
// 0x0079D3C0 - helper_clItemSelectScene_0079D3C0
// @lift 0079D3C0
// @this ecx
// @branches 3
// @indirect 0
// @calls 0079D140, 004B75D0
uint32_t helper_clItemSelectScene_0079D3C0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0)
{
    uint32_t _ct;
    uint32_t esi_unk = guest_undefined();
    uint32_t t25;
    (void)self;
    (void)in_esi;
    (void)a0;
    if (field<uint32_t>(in_edi, 0x8c) == 0) goto L_0079D45A;
    if (field<uint32_t>(in_edi, 0x8c) == 1) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x84), 0x58), 0x14);
        invoke(_ct, 0x75D142CE, 0);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x84), 0x58), 0x14);
        invoke(_ct, 0x42AF2D7A, 1);
    }
    sub_0079D140(esi_unk);
    t25 = field<uint32_t>(in_edi, 0x84) + 0x58;
    field<uint32_t>(in_edi, 0x8c) = 0;
    _ct = gmem<uint32_t>(gmem<uint32_t>(t25) + 0x14);
    invoke(_ct, 0x2A1254A7, 1);
    sub_0079D140();
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x8c));
    }
    return 0;
    L_0079D45A:;
}
// 0x0079D460 - clItemSelectScene__helper_0079D460
// @lift 0079D460
// @this ecx
// @branches 4
// @indirect 0
// @calls 0079D140, 004B75D0
uint32_t sub_0079D460(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0)
{
    uint32_t _ct;
    uint32_t esi_unk = guest_undefined();
    uint32_t t25;
    (void)self;
    (void)in_esi;
    (void)a0;
    if (field<uint32_t>(in_edi, 0x8c) == 1) goto L_0079D517;
    if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0xd0), 0x213) == 0) goto L_0079D517;
    if (field<uint32_t>(in_edi, 0x8c) == 0) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x84), 0x58), 0x14);
        invoke(_ct, 0x2A1254A7, 0);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x84), 0x58), 0x14);
        invoke(_ct, 0x769E3790, 1);
    }
    sub_0079D140(esi_unk);
    t25 = field<uint32_t>(in_edi, 0x84) + 0x58;
    field<uint32_t>(in_edi, 0x8c) = 1;
    _ct = gmem<uint32_t>(gmem<uint32_t>(t25) + 0x14);
    invoke(_ct, 0x75D142CE, 1);
    sub_0079D140();
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x8c));
    }
    return 0;
    L_0079D517:;
}
// 0x0079D520 - helper_clItemSelectScene_0079D520
// @lift 0079D520
// @branches 3
// @indirect 0
// @calls 004B75D0
uint32_t helper_clItemSelectScene_0079D520(uint32_t in_eax, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t phi1;
    (void)in_esi;
    if (field<uint32_t>(in_eax, 0x8c) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0x2A1254A7, 2);
        phi1 = 0x40493983;
    } else {
        if (field<uint32_t>(in_eax, 0x8c) != 1) goto L_0079D584;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0x75D142CE, 2);
        phi1 = 0x1F8A2FEA;
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    invoke(_ct, phi1, 1);
    L_0079D584:;
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x90));
    }
    return 0;
}
// 0x0079E890 - clItemSelectScene__member_0079E890
// @lift 0079E890
// @branches 10
// @indirect 0
// @calls 0079F290
uint32_t clItemSelectScene__member_0079E890(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a8)
{
    uint32_t _p;
    uint32_t _ct;
    uint32_t eax_unk = guest_undefined();
    uint32_t t37;
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t v_m8_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t r40;
    uint32_t edi_unk = guest_undefined();
    uint32_t v_mC;
    uint32_t v_m8;
    (void)in_ebx;
    (void)in_esi;
    (void)a3;
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a8;
    _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
    v_mC = field<uint32_t>(in_eax, 0x8c) + _p;
    if (gmem<uint32_t>(in_eax + (field<uint32_t>(in_eax, 0x8c) + _p) * 4 + 0x94) == 0x86) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0xF869E86B, in_edi);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0x162F0A69, in_edi);
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    return invoke(_ct, 0x67538BE1, in_edi);
    }
    t37 = gmem<uint32_t>(in_eax + eax_unk * 4 + 0x268);
    v_m8 = 0;
    if ((int32_t)t37 <= 0) goto L_0079E9CB;
    goto L_0079E930;
    L_0079E930:;
    if (ecx_unk == field<uint32_t>(in_eax, 0x8c)) goto L_0079E951;
    if (gmem<uint8_t>(gmem<uint32_t>(edx_unk) + in_eax * 1 + 0x48A) == 0) goto L_0079E951;
    if (gmem<uint8_t>(eax_unk + in_eax * 1 + 0x598) == 0) {
        v_m8 = v_m8_unk + 1;
    }
    if (ecx_unk + 1 < ebx_unk) goto L_0079E930;
    if ((int32_t)v_m8_unk >= 1) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(in_eax + (field<uint32_t>(in_eax, 0x8c) + _p) * 4 + 0x274) * 8 - gmem<uint32_t>(in_eax + (field<uint32_t>(in_eax, 0x8c) + _p) * 4 + 0x274)) * 8 + 0xA9E1D8 + 0x20), in_edi);
        _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x274) * 8 - gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x274)) * 8 + 0xA9E1D8 + 0x24), in_edi);
    }
    r40 = sub_0079F290(in_eax, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    if (r40 == 0xFFFFFFFF) goto L_0079EA3B;
    if (field<uint32_t>(in_eax, 0x8c) >= gmem<uint32_t>(in_eax + (field<uint32_t>(in_eax, 0x46c) + field<uint32_t>(in_eax, 0x46c) * 2) * 4 + 0x448)) {
        if ((int32_t)field<uint32_t>(in_eax, 0x8c) >= (int32_t)(gmem<uint32_t>(in_eax + (field<uint32_t>(in_eax, 0x46c) + field<uint32_t>(in_eax, 0x46c) * 2) * 4 + 0x44C) + gmem<uint32_t>(in_eax + (field<uint32_t>(in_eax, 0x46c) + field<uint32_t>(in_eax, 0x46c) * 2) * 4 + 0x448))) goto L_0079EA3B;
    }
    _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x274) * 8 - gmem<uint32_t>(in_eax + (_p + field<uint32_t>(in_eax, 0x8c)) * 4 + 0x274)) * 8 + 0xA9E1D8 + 0x1C), edi_unk);
    L_0079EA3B:;
    return 0;
    L_0079E951:;
    L_0079E9CB:;
}
// 0x0079EC40 - clItemSelectScene__helper_0079EC40
// @lift 0079EC40
// @this ecx
// @branches 8
// @indirect 0
uint32_t sub_0079EC40(uint32_t in_eax, uint32_t self)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t _jt;
    uint32_t __zf__ = guest_undefined();
    uint32_t _ct;
    uint32_t _p;
    uint32_t r8;
    (void)self;
    if (field<uint8_t>(in_eax, 0x61f) == 0) goto L_0079EC4C;
    do {
        return eax_unk & 0xFFFFFF00;
        L_0079EC4C:;
        if (field<uint32_t>(g_00EAEE6C, 0xd0) == 4) goto L_0079EC96;
        if (field<uint32_t>(g_00EAEE6C, 0x10) - 2 > 3) goto L_0079EC49;
        _jt = gmem<uint32_t>((field<uint32_t>(g_00EAEE6C, 0x10) - 2) * 4 + 0x79ECF4);
        if (_jt == 0x79EC6F) goto L_0079EC6F;
        if (_jt == 0x79EC87) {
            if (_jt == 0x79EC93) goto L_0079EC93;
            if (_jt == 0x79ECAE) goto L_0079ECAE;
    return invoke(_jt);
            L_0079EC6F:;
        } else {
            return eax_unk & 0xFFFFFF00 | field<uint8_t>(eax_unk, 0x488) == 0 & 0xFF;
            L_0079EC93:;
            return eax_unk & 0xFFFFFF00 | 1;
            L_0079EC96:;
        }
    } while (!__zf__);
    L_0079ECAE:;
    _p = (field<uint32_t>(eax_unk, 0x46c) + 4) * 0x27;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(eax_unk, 0x84), 0x58), 0x20);
    r8 = invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(eax_unk + (_p + gmem<uint32_t>(eax_unk + (field<uint32_t>(eax_unk, 0x46c) + field<uint32_t>(eax_unk, 0x46c) * 2) * 4 + 0x448)) * 4) * 8 - gmem<uint32_t>(eax_unk + (_p + gmem<uint32_t>(eax_unk + (field<uint32_t>(eax_unk, 0x46c) + field<uint32_t>(eax_unk, 0x46c) * 2) * 4 + 0x448)) * 4)) * 8 + 0xA9E1D8));
    return r8 & 0xFFFFFF00 | (uint8_t)r8 == 2 & 0xFF;
    L_0079EC49:;
}
// 0x0079ED10 - clItemSelectScene__member_0079ED10
// @lift 0079ED10
// @this ecx
// @branches 4
// @indirect 0
uint32_t clItemSelectScene__member_0079ED10(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t _p;
    uint32_t edi_unk = guest_undefined();
    uint32_t t38;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    do {
        _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(in_eax + (_p + edi_unk) * 4 + 0x274) * 8 - gmem<uint32_t>(in_eax + (_p + edi_unk) * 4 + 0x274)) * 8 + 0xA9E1D8), 3);
        _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>(gmem<uint32_t>(in_eax + (_p + edi_unk) * 4 + 0x274) * 4 + 0xA9EA60), 0);
        _p = field<uint32_t>(in_eax, 0x46c) * 0x27;
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>((gmem<uint32_t>(in_eax + (_p + edi_unk) * 4 + 0x274) * 8 - gmem<uint32_t>(in_eax + (_p + edi_unk) * 4 + 0x274)) * 8 + 0xA9E1D8 + 0x30), 0);
    } while (edi_unk + 1 < 0x27);
    do {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, gmem<uint32_t>(edi_unk), 0);
    } while (edi_unk + 4 < 0xA9EB9C);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    invoke(_ct, 0xB2A4CC82, 2);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    invoke(_ct, 0xF324723E, 2);
    if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x482) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x450), 0x14);
        invoke(_ct, 0x7EAE8651, 2);
        t38 = field<uint32_t>(g_00EAEE6C, 0x14);
        field<uint16_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x480) = 0;
        field<uint8_t>(t38, 0x482) = 0;
    }
    if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x3f4) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x3cc), 0x14);
        invoke(_ct, 0x699ECEE9, 3);
        field<uint16_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x3f4) = 0;
    }
    return 0;
}
// 0x0079F1C0 - clItemSelectScene__helper_0079F1C0
// @lift 0079F1C0
// @branches 8
// @indirect 0
uint32_t sub_0079F1C0(uint32_t in_edi, uint32_t a0)
{
    uint32_t __sf__ = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t v_mC;
    uint32_t v_m8;
    uint32_t _p;
    (void)in_edi;
    v_mC = 0;
    if (!__sf__) {
        v_m8 = a0 - 1 + 1;
        if (a0 - 1 + 1 >= 2) {
            v_m8 = a0 - 1 + 1 >> 1;
            do {
            } while (ebx_unk != 1);
        }
        if (ecx_unk < 0) goto L_0079F227;
        L_0079F227:;
    }
    if (gmem<uint32_t>(edi_unk + (a0 + field<uint32_t>(edi_unk, 0x46c) * 2 + field<uint32_t>(edi_unk, 0x46c)) * 4 + 0x448) > 0) {
        _p = field<uint32_t>(edi_unk, 0x46c) * 0x27;
        do {
            if (gmem<uint8_t>(gmem<uint32_t>(eax_unk) + edi_unk * 1 + 0x48A) != 0) {
                if (gmem<uint8_t>(ecx_unk + edi_unk * 1 + 0x598) == 0) goto L_0079F27B;
            }
        } while ((int32_t)(edx_unk + 1) < (int32_t)gmem<uint32_t>(edi_unk + (a0 + field<uint32_t>(edi_unk, 0x46c) * 2 + field<uint32_t>(edi_unk, 0x46c)) * 4 + 0x448));
    }
    return eax_unk | 0xFFFFFFFF;
    L_0079F27B:;
    return edx_unk + ebx_unk * 1;
}
// 0x0079F290 - clItemSelectScene__helper_0079F290
// @lift 0079F290
// @this ecx
// @branches 11
// @indirect 0
// @calls 0079F1C0, 008C68A1
uint32_t sub_0079F290(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t _p;
    uint32_t t37;
    uint32_t edx_unk = guest_undefined();
    uint32_t t38;
    uint32_t t39;
    uint32_t t40;
    uint32_t t41;
    uint32_t t42;
    uint32_t esi_unk = guest_undefined();
    uint32_t v_m20_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t _d = guest_undefined();
    uint32_t r44;
    uint32_t v_m1C_unk = guest_undefined();
    uint32_t t45;
    uint32_t ebp_unk = guest_undefined();
    uint32_t v_m8;
    uint32_t v_m24;
    uint32_t v_m15;
    uint32_t v_m1C;
    uint32_t v_m14;
    uint32_t v_m10;
    uint32_t v_mC;
    uint32_t v_m20;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    (void)a0;
    v_m8 = g_00A57ABC ^ frame;
    _p = field<uint32_t>(self, 0x46c) * 0x27;
    t37 = field<uint32_t>(self, 0x8c);
    v_m24 = _p;
    v_m15 = 0;
    if (gmem<uint32_t>(self + (_p + t37) * 4 + 0x94) == 0x86) {
        v_m15 = 1;
    }
    t38 = gmem<uint32_t>(self + (edx_unk + edx_unk * 2 + 0x114) * 4);
    t39 = gmem<uint32_t>(self + (edx_unk + edx_unk * 2) * 4 + 0x448);
    t40 = gmem<uint32_t>(self + (edx_unk + edx_unk * 2) * 4 + 0x44C);
    v_m1C = gmem<uint32_t>(self + (edx_unk + edx_unk * 2) * 4 + 0x44C);
    t41 = t38 + gmem<uint32_t>(self + (edx_unk + edx_unk * 2) * 4 + 0x44C) + t39;
    v_m14 = t39;
    t42 = gmem<uint32_t>(self + (edx_unk + edx_unk * 2) * 4 + 0x448);
    v_m10 = t40 + t39;
    v_mC = t41;
    v_m1C = 0;
    v_m20 = t42;
    L_0079F320:;
    if ((int32_t)esi_unk < (int32_t)v_m20_unk) {
    }
    if ((uint8_t)ebx_unk != 0) goto L_0079F382;
    if (_n % _d != 0) goto L_0079F382;
    L_0079F382:;
    if (esi_unk < gmem<uint32_t>(frame + edx_unk * 4 + 0xFFFFFFF0)) goto L_0079F38F;
    L_0079F38F:;
    if (esi_unk != field<uint32_t>(self, 0x8c)) {
        if (gmem<uint32_t>(self + (_p + esi_unk) * 4 + 0x94) == 0x86) goto L_0079F3C6;
        if (gmem<uint8_t>(gmem<uint32_t>(self + (_p + esi_unk) * 4 + 0x94) + self * 1 + 0x48A) != 0) {
            if (gmem<uint8_t>(gmem<uint32_t>(self + (_p + esi_unk) * 4 + 0x94) + self * 1 + 0x598) == 0) goto L_0079F3F5;
        }
        r44 = sub_0079F1C0(guest_undefined(), edx_unk);
        if (r44 != 0xFFFFFFFF) goto L_0079F3E4;
        t45 = v_m1C_unk + 1;
        v_m1C = v_m1C_unk + 1;
        if ((int32_t)t45 < 2) goto L_0079F320;
    }
    L_0079F3E4:;
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
    L_0079F3F5:;
    return sub_008C68A1(g_00A57ABC);
    L_0079F3C6:;
}
// 0x007BC5E0 - clItemSelectScene__helper_007BC5E0
// @lift 007BC5E0
// @branches 6
// @indirect 0
// @calls 008C6F7E
uint32_t sub_007BC5E0(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t _jt;
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    (void)in_edi;
    field<uint8_t>(in_esi, 0x213) = 0;
    goto L_007BC600;
    L_007BC600:;
    if (eax_unk > 10) goto L_007BC613;
    _jt = gmem<uint32_t>(field<uint8_t>(eax_unk, 0x7bc670) * 4 + 0x7BC668);
    if (_jt != 0x7BC613) {
        if (_jt == 0x7BC61E) goto L_007BC61E;
    return invoke(_jt);
    }
    if (gmem<uint8_t>(ecx_unk) == 0) goto L_007BC61E;
    if ((int32_t)(edx_unk + 1) > 3) {
        L_007BC61E:;
        if ((int32_t)(eax_unk + 1 + 0x75) < 0x86) goto L_007BC600;
    } else {
        field<uint8_t>(in_esi, 0x213) = 1;
    }
    sub_008C6F7E(in_esi + 0x218, 0, 0x27);
    field<uint32_t>(in_esi, 0x24) = g_00EB8FE4;
    field<uint32_t>(in_esi, 0x28) = g_00EB8FE8;
    field<uint32_t>(in_esi, 0x2c) = g_00EB8FEC;
    return g_00EB8FE4;
    L_007BC613:;
}
// 0x007BC680 - clItemSelectScene__helper_007BC680
// @lift 007BC680
// @this ecx
// @branches 5
// @indirect 0
// @calls 008C68A1
uint32_t sub_007BC680(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t edi_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t v_mA8_unk = guest_undefined();
    uint32_t v_m8;
    uint32_t v_mA4;
    uint32_t v_mA0;
    uint32_t v_m9C;
    uint32_t v_m98;
    uint32_t v_m94;
    uint32_t v_m90;
    uint32_t v_m8C;
    uint32_t v_m88;
    uint32_t v_m84;
    uint32_t v_m80;
    uint32_t v_m7C;
    uint32_t v_m78;
    uint32_t v_m74;
    uint32_t v_m70;
    uint32_t v_m6C;
    uint32_t v_m68;
    uint32_t v_m64;
    uint32_t v_m60;
    uint32_t v_m5C;
    uint32_t v_m58;
    uint32_t v_m54;
    uint32_t v_m50;
    uint32_t v_m4C;
    uint32_t v_m48;
    uint32_t v_m44;
    uint32_t v_m40;
    uint32_t v_m3C;
    uint32_t v_m38;
    uint32_t v_m34;
    uint32_t v_m30;
    uint32_t v_m2C;
    uint32_t v_m28;
    uint32_t v_m24;
    uint32_t v_m20;
    uint32_t v_m1C;
    uint32_t v_m18;
    uint32_t v_m14;
    uint32_t v_m10;
    uint32_t v_mC;
    uint32_t v_mA8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    (void)a0;
    v_m8 = g_00A57ABC ^ frame;
    v_mA4 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_mA0 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m9C = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m98 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m94 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m90 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m8C = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m88 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m84 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m80 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m7C = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m78 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m74 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m70 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m6C = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m68 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m64 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m60 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m5C = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m58 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m54 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m50 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m4C = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m48 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m44 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m40 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m3C = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m38 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m34 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m30 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m2C = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m28 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m24 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m20 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m1C = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m18 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m14 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_m10 = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_mC = g_00A57ABC ^ frame | 0xFFFFFFFF;
    v_mA8 = 0x27;
    do {
        if (gmem<uint8_t>(g_00EAEE5C + gmem<uint32_t>(edi_unk) * 8 + 0x760) == 0) goto L_007BC775;
        L_007BC760:;
        if (gmem<uint32_t>(edx_unk) != esi_unk) {
            if (ecx_unk + 1 < 3) goto L_007BC760;
            gmem<uint32_t>(frame + ebx_unk * 4 + 0xFFFFFF60) = esi_unk;
        }
        v_mA8 = v_mA8_unk - 1;
    } while (v_mA8_unk - 1 != 0);
    if (ebx_unk != 0) {
        rand();
    }
    return sub_008C68A1(g_00A57ABC);
    L_007BC775:;
}
// 0x007BC7B0 - clItemSelectScene__helper_007BC7B0
// @lift 007BC7B0
// @branches 9
// @indirect 0
// @calls 007BC680
uint32_t sub_007BC7B0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t r21;
    uint32_t ebp_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t r23;
    uint32_t t25;
    uint32_t v_mC;
    uint32_t v_m8;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    a0 = a0 + 0x24;
    v_mC = 0xEB8FC0 - a0;
    v_m8 = 3;
    goto L_007BC7D8;
    L_007BC7D5:;
    L_007BC7D8:;
    if (gmem<uint32_t>(eax_unk) != 0xFFFFFFFF) goto L_007BC844;
    do {
        do {
            if (edi_unk == gmem<uint32_t>(ecx_unk)) goto L_007BC820;
        } while (eax_unk + 1 < 0x27);
    } while ((int32_t)(edx_unk + 1) < 3);
    L_007BC80C:;
    r21 = sub_007BC680(edi_unk, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), a0);
    if (r21 == 0xFFFFFFFF) goto L_007BC824;
    field<uint32_t>(ebp_unk, 0x8) = eax_unk;
    goto L_007BC844;
    L_007BC820:;
    goto L_007BC80C;
    L_007BC824:;
    do {
        if (esi_unk != edi_unk) {
            r23 = sub_007BC680(esi_unk, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), a0);
            if (r23 != 0xFFFFFFFF) goto L_007BC83F;
        }
    } while (esi_unk + 1 < 3);
    goto L_007BC844;
    L_007BC83F:;
    field<uint32_t>(ebp_unk, 0x8) = eax_unk;
    L_007BC844:;
    t25 = field<uint32_t>(ebp_unk, 0x8) + 4;
    --field<uint32_t>(ebp_unk, 0xfffffffc);
    field<uint32_t>(ebp_unk, 0x8) = t25;
    if (field<uint32_t>(ebp_unk, 0xfffffffc) - 1 != 0) goto L_007BC7D5;
    return 0;
}
// 0x007BC8B0 - helper_clItemSelectScene_007BC8B0
// @lift 007BC8B0
// @this ecx
// @branches 3
// @indirect 0
uint32_t helper_clItemSelectScene_007BC8B0(uint32_t self)
{
    uint32_t t5;
    if (gmem<uint32_t>(self) != 12) {
        if (gmem<uint32_t>(self) != 2) goto L_007BC8CC;
        if (field<uint8_t>(self, 0x214) == 0) {
            t5 = gmem<uint32_t>(self);
            self = 7;
            return t5;
        }
        self = gmem<uint32_t>(self) + 1;
    }
    return 0;
    L_007BC8CC:;
}
// 0x007BC8F0 - clItemSelectScene__helper_007BC8F0
// @lift 007BC8F0
// @branches 3
// @indirect 0
uint32_t sub_007BC8F0(uint32_t in_eax)
{
    if (field<uint32_t>(in_eax, 0x8) == 0) {
        field<uint8_t>(in_eax, 0x23f) = 0;
        field<uint32_t>(in_eax, 0x8) = 1;
        field<uint8_t>(in_eax, 0x210) = 1;
        return in_eax;
    }
    if (field<uint32_t>(in_eax, 0x8) == 1) {
        if (field<uint8_t>(in_eax, 0x23f) == 0) {
            ++field<uint32_t>(in_eax, 0x204);
        }
        field<uint32_t>(in_eax, 0x8) = 0;
    }
    field<uint8_t>(in_eax, 0x23f) = 0;
    field<uint8_t>(in_eax, 0x210) = 1;
    return in_eax;
}
// 0x007E2ED0 - clItemSelectScene__vslot6_00A06D94
// @lift 007E2ED0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clItemSelectScene__vslot6_00A06D94(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0xb4) == 0) {
        sub_00833670(self, 0xA06D40, in_esi);
    }
    if (field<uint32_t>(self, 0xb8) < 0x10) goto L_007E2F03;
    L_007E2F03:;
    return 0;
}
// 0x007E2F10 - clItemSelectScene__vtable_init_007E2F10
// @lift 007E2F10
// @this ecx
// @branches 12
// @indirect 0
// @calls 007E89D0, 00830CA0, 006C9F20, 006CA300, 007E42D0, 007BC070, 007BC5E0
uint32_t sub_007E2F10(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r60;
    uint32_t r55 = guest_undefined();
    uint32_t phi1;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t _jt;
    uint32_t eax_unk = guest_undefined();
    uint32_t v_m14_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t _p = guest_undefined();
    uint32_t r68;
    uint32_t esi_unk = guest_undefined();
    uint32_t r58 = guest_undefined();
    uint32_t phi3;
    uint32_t phi4;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m14;
    double _fp0 = guest_undefined();
    double _fp1 = guest_undefined();
    (void)d0;
    g_exceptionList = frame - 12;
    sub_007E89D0(self, a0, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx, self, g_exceptionList, 0x917B69, 0xFFFFFFFF, a5);
    v_m8 = 0;
    a0 = 0xA06D94;
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    field<uint32_t>(a0, 0xc0) = 0;
    field<uint32_t>(a0, 0xc4) = 0;
    field<uint32_t>(a0, 0xc8) = 0;
    field<uint32_t>(a0, 0xcc) = 0;
    field<uint32_t>(a0, 0xd0) = 0;
    field<uint32_t>(a0, 0xd4) = 0;
    field<uint32_t>(a0, 0xe8) = _fp0;
    field<uint32_t>(a0, 0xec) = _fp0;
    field<uint32_t>(a0, 0xe4) = 0x9DC0D0;
    r60 = sub_00830CA0(0x48);
    if (r60 == 0) {
        sub_006C9F20();
        phi1 = r55;
    } else {
        phi1 = 0;
    }
    field<uint32_t>(a0, 0xf4) = _fp0;
    field<uint32_t>(a0, 0xf8) = _fp0;
    field<uint32_t>(a0, 0xf0) = phi1;
    field<uint32_t>(a0, 0xfc) = _fp0;
    field<uint8_t>(a0, 0x100) = 0;
    gmem<uint32_t>(esp_after_call0 + -4) = _fp1;
    sub_006CA300(a0 + 0xE4, ecx_clobber);
    v_m8 = 5;
    field<uint32_t>(a0, 0x108) = 0;
    field<uint32_t>(a0, 0x10c) = 0;
    field<uint16_t>(a0, 0x110) = 0;
    field<uint8_t>(a0, 0x112) = 0;
    v_m14 = 0;
    do {
        if (ecx_unk > 10) goto L_007E3033;
        _jt = gmem<uint32_t>(field<uint8_t>(ecx_unk, 0x7e3160) * 4 + 0x7E3158);
        if (_jt != 0x7E3033) {
            if (_jt == 0x7E303B) goto L_007E303B;
    return invoke(_jt, a0);
        }
        if (gmem<uint8_t>(eax_unk) != 0) {
            v_m14 = v_m14_unk + 1;
        }
    } while (edx_unk != 1);
    field<uint8_t>(a0, 0x113) = (uint8_t)(ecx_unk + 1 & 0xFFFFFF00 | (int32_t)v_m14_unk > 3 & 0xFF);
    if (field<uint32_t>(g_00EAEE5C, 0x108) != 0xFFFFFFFF) {
        if ((int32_t)field<uint32_t>(g_00EAEE5C, 0x108) > 0) goto L_007E3080;
    }
    if ((uint8_t)ecx_unk == 0) {
        field<uint8_t>(a0, 0x112) = 1;
        field<uint8_t>(_p, 0xeb9300) = 0;
        goto L_007E30B1;
    }
    if (g_00EB90A8 != 0) {
        field<uint8_t>(a0, 0x112) = 1;
        field<uint8_t>(_p, 0xeb9300) = 0;
        goto L_007E30B1;
    }
    field<uint8_t>(_p, 0xeb9300) = 1;
    L_007E30B1:;
    sub_007E42D0(guest_undefined(), guest_undefined(), guest_undefined());
    ++g_00EAF02C;
    r68 = malloc(0x240);
    if (r68 == 0) {
        ChangeDisplaySettingsW(0, 0);
        sprintf(g_00EAF02C, 0xEAB8A0, 0xA10178, 0x240, g_00EAF02C);
        MessageBoxA(0, 0xEAB8A0, 0xA10168, 0x51000);
    }
    v_m14 = esi_unk;
    v_m8 = 6;
    if (esi_unk == 0) {
        sub_007BC070();
        phi3 = r58;
        phi4 = frame - 4;
    } else {
        phi3 = 0;
        phi4 = frame;
    }
    field<uint32_t>(field<uint32_t>(a0, 0x3c), 0xd0) = phi3;
    field<uint32_t>(a0, 0x104) = field<uint32_t>(field<uint32_t>(a0, 0x3c), 0xd0);
    sub_007BC5E0(guest_undefined(), guest_undefined());
    g_exceptionList = field<uint32_t>(phi4, 0xfffffff4);
    return a0;
    L_007E3033:;
    L_007E303B:;
    L_007E3080:;
}
// 0x007E3170 - clItemSelectScene__dtor_00A06D94
// @lift 007E3170
// @this ecx
// @branches 1
// @indirect 0
// @calls 007E31A0
uint32_t clItemSelectScene__dtor_00A06D94(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007E31A0(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007E31A0 - clItemSelectScene__vtable_init_007E31A0
// @lift 007E31A0
// @this ecx
// @branches 34
// @indirect 0
// @calls 007FC000, 007E8F40
uint32_t sub_007E31A0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t116;
    uint32_t t118;
    uint32_t t120;
    uint32_t t124;
    uint32_t eax_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t _ct;
    uint32_t t126;
    uint32_t ebp_unk = guest_undefined();
    uint32_t t129;
    uint32_t t132;
    uint32_t ebx_unk = guest_undefined();
    uint32_t t135;
    uint32_t t140;
    uint32_t t144;
    uint32_t t148;
    uint32_t t150;
    uint32_t r152;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m14;
    (void)a1;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0xA06D94;
    v_m8 = 5;
    t116 = field<uint32_t>(field<uint32_t>(a0, 0x104), 0x24);
    g_00EB8FE4 = field<uint32_t>(field<uint32_t>(a0, 0x104), 0x24);
    g_00EB8FF0 = (uint8_t)gmem<uint8_t>(g_00EAEE5C + t116 * 8 + 0x760);
    t118 = field<uint32_t>(field<uint32_t>(a0, 0x104), 0x28);
    g_00EB8FE8 = field<uint32_t>(field<uint32_t>(a0, 0x104), 0x28);
    g_00EB8FF1 = (uint8_t)gmem<uint8_t>(g_00EAEE5C + t118 * 8 + 0x760);
    t120 = field<uint32_t>(field<uint32_t>(a0, 0x104), 0x2c);
    g_00EB8FEC = field<uint32_t>(field<uint32_t>(a0, 0x104), 0x2c);
    g_00EB8FF2 = (uint8_t)gmem<uint8_t>(g_00EAEE5C + t120 * 8 + 0x760);
    sub_007FC000(g_00EAEE5C, 0, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx, self, g_exceptionList, 0x918894, 0xFFFFFFFF, a3);
    if (field<uint32_t>(field<uint32_t>(a0, 0x3c), 0xd0) != 0) {
        t124 = field<uint32_t>(field<uint32_t>(a0, 0x3c), 0xd0);
        v_m14 = field<uint32_t>(field<uint32_t>(a0, 0x3c), 0xd0);
        v_m8 = 7;
        if (field<uint32_t>(t124, 0x20) == 0) goto L_007E329D;
        eax_unk = gmem<uint32_t>(eax_unk) - 1;
        if (field<uint32_t>(edi_unk, 0x20) == 0) {
            if (field<uint32_t>(edi_unk, 0x1c) != 0) {
                _ct = gmem<uint32_t>(gmem<uint32_t>(ecx_unk));
                invoke(_ct, 1);
            }
            t126 = field<uint32_t>(edi_unk, 0x20);
            field<uint32_t>(edi_unk, 0x1c) = 0;
            if (gmem<uint32_t>(t126) != 0) goto L_007E3296;
            if (field<uint32_t>(eax_unk, 0x4) == 0) {
                --g_00EAF02C;
                free(eax_unk);
            }
            field<uint32_t>(edi_unk, 0x20) = 0;
        }
        field<uint8_t>(ebp_unk, 0xfffffffc) = 6;
        if (field<uint32_t>(edi_unk, 0x18) == 0) goto L_007E32ED;
        eax_unk = gmem<uint32_t>(eax_unk) - 1;
        if (field<uint32_t>(edi_unk, 0x18) == 0) {
            if (field<uint32_t>(edi_unk, 0x14) != 0) {
                _ct = gmem<uint32_t>(gmem<uint32_t>(ecx_unk));
                invoke(_ct, 1);
            }
            t129 = field<uint32_t>(edi_unk, 0x18);
            field<uint32_t>(edi_unk, 0x14) = 0;
            if (gmem<uint32_t>(t129) != 0) goto L_007E32E6;
            if (field<uint32_t>(eax_unk, 0x4) == 0) {
                --g_00EAF02C;
                free(eax_unk);
            }
            field<uint32_t>(edi_unk, 0x18) = 0;
        }
        field<uint8_t>(ebp_unk, 0xfffffffc) = 5;
        if (field<uint32_t>(edi_unk, 0x10) == 0) goto L_007E333D;
        eax_unk = gmem<uint32_t>(eax_unk) - 1;
        if (field<uint32_t>(edi_unk, 0x10) == 0) {
            if (field<uint32_t>(edi_unk, 0xc) != 0) {
                _ct = gmem<uint32_t>(gmem<uint32_t>(ecx_unk));
                invoke(_ct, 1);
            }
            t132 = field<uint32_t>(edi_unk, 0x10);
            field<uint32_t>(edi_unk, 0xc) = 0;
            if (gmem<uint32_t>(t132) != 0) goto L_007E3336;
            if (field<uint32_t>(eax_unk, 0x4) == 0) {
                --g_00EAF02C;
                free(eax_unk);
            }
            field<uint32_t>(edi_unk, 0x10) = 0;
        }
        --g_00EAF02C;
        free(edi_unk);
        field<uint32_t>(ebx_unk, 0xd0) = 0;
    }
    t135 = field<uint32_t>(a0, 0xf0);
    field<uint32_t>(a0, 0xe4) = 0x9DC0D0;
    if (t135 != 0) {
        if (field<uint32_t>(edi_unk, 0x44) != 0) {
            --g_00EAF02C;
            free(eax_unk);
            field<uint32_t>(edi_unk, 0x44) = 0;
        }
        --g_00EAF02C;
        free(edi_unk);
    }
    field<uint8_t>(ebp_unk, 0xfffffffc) = 3;
    if (field<uint32_t>(a0, 0xd4) == 0) goto L_007E33F6;
    --field<uint32_t>(a0, 0xd4);
    if (field<uint32_t>(a0, 0xd4) == 0) {
        if (field<uint32_t>(a0, 0xd0) != 0) {
            _ct = field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4);
            invoke(_ct, 1);
        }
        t140 = field<uint32_t>(a0, 0xd4);
        field<uint32_t>(a0, 0xd0) = 0;
        if (gmem<uint32_t>(t140) != 0) goto L_007E33EC;
        if (field<uint32_t>(eax_unk, 0x4) == 0) {
            --g_00EAF02C;
            free(eax_unk);
        }
        field<uint32_t>(a0, 0xd4) = 0;
    }
    field<uint8_t>(ebp_unk, 0xfffffffc) = 2;
    if (field<uint32_t>(a0, 0xcc) == 0) goto L_007E3455;
    --field<uint32_t>(a0, 0xcc);
    if (field<uint32_t>(a0, 0xcc) == 0) {
        if (field<uint32_t>(a0, 0xc8) != 0) {
            _ct = field<uint32_t>(field<uint32_t>(a0, 0xc8), 0x4);
            invoke(_ct, 1);
        }
        t144 = field<uint32_t>(a0, 0xcc);
        field<uint32_t>(a0, 0xc8) = 0;
        if (gmem<uint32_t>(t144) != 0) goto L_007E344B;
        if (field<uint32_t>(eax_unk, 0x4) == 0) {
            --g_00EAF02C;
            free(eax_unk);
        }
        field<uint32_t>(a0, 0xcc) = 0;
    }
    field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
    if (field<uint32_t>(a0, 0xc4) == 0) goto L_007E34B4;
    --field<uint32_t>(a0, 0xc4);
    if (field<uint32_t>(a0, 0xc4) == 0) {
        if (field<uint32_t>(a0, 0xc0) != 0) {
            _ct = field<uint32_t>(field<uint32_t>(a0, 0xc0), 0x4);
            invoke(_ct, 1);
        }
        t148 = field<uint32_t>(a0, 0xc4);
        field<uint32_t>(a0, 0xc0) = 0;
        if (gmem<uint32_t>(t148) != 0) goto L_007E34AA;
        if (field<uint32_t>(eax_unk, 0x4) == 0) {
            --g_00EAF02C;
            free(eax_unk);
        }
        field<uint32_t>(a0, 0xc4) = 0;
    }
    if (field<uint32_t>(a0, 0xb8) >= 0x10) {
        t150 = field<uint32_t>(a0, 0xa4);
        --g_00EAF02C;
        free(t150, t150);
    }
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    r152 = sub_007E8F40(a0);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r152;
    L_007E3296:;
    L_007E329D:;
    L_007E32E6:;
    L_007E32ED:;
    L_007E3336:;
    L_007E333D:;
    L_007E33EC:;
    L_007E33F6:;
    L_007E344B:;
    L_007E3455:;
    L_007E34AA:;
    L_007E34B4:;
}
// 0x007E3510 - clItemSelectScene__vslot7_00A06D94
// @lift 007E3510
// @this ecx
// @branches 3
// @indirect 0
// @calls 0079D060, 0079B190, 0079DB80
uint32_t clItemSelectScene__vslot7_00A06D94(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_esi;
    (void)in_edi;
    if (field<uint32_t>(self, 0xc0) != 0) {
        sub_0079D060(self);
    }
    if (field<uint32_t>(self, 0xc8) != 0) {
        sub_0079B190();
    }
    if (field<uint32_t>(self, 0xd0) != 0) {
        sub_0079DB80();
    }
    return 0;
}
// 0x007E3710 - clItemSelectScene__vslot9_00A06D94
// @lift 007E3710
// @this ecx
// @branches 4
// @indirect 0
// @calls 0079ED10, 0079C2A0, 0079D290
uint32_t clItemSelectScene__vslot9_00A06D94(uint32_t self, uint32_t in_esi)
{
    (void)in_esi;
    field<uint16_t>(g_00EC2A08, 0x164) = 0;
    field<uint32_t>(g_00EC2A08, 0x16c) = 0;
    field<uint32_t>(g_00EC2A08, 0x168) = 0;
    if (field<uint8_t>(self, 0x112) == 0) {
        if (field<uint32_t>(self, 0x104) == 0) goto L_007E3762;
        if (field<uint32_t>(self, 0x104) != 1) {
            if (field<uint32_t>(self, 0x104) != 5) goto L_007E376D;
            sub_0079ED10(0);
    return sub_0079C2A0();
        }
        sub_0079D290(0);
        L_007E376D:;
    return sub_0079C2A0();
    }
    return g_00EC2A08;
    L_007E3762:;
}
// 0x007E3780 - clItemSelectScene__vslot11_00A06D94
// @lift 007E3780
// @this ecx
// @branches 9
// @indirect 0
uint32_t clItemSelectScene__vslot11_00A06D94(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r19;
    uint32_t r20;
    uint32_t r21;
    uint32_t r22;
    uint32_t r23;
    uint32_t r24;
    (void)in_esi;
    if (field<uint32_t>(self, 0xc0) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0xc0), 0x8);
        r19 = invoke(_ct);
        if ((uint8_t)r19 == 0) goto L_007E37F9;
    }
    if (field<uint32_t>(self, 0xc8) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0xc8), 0x8);
        r20 = invoke(_ct);
        if ((uint8_t)r20 == 0) goto L_007E37F9;
    }
    if (field<uint32_t>(self, 0xd0) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0xd0), 0x8);
        r21 = invoke(_ct);
        if ((uint8_t)r21 == 0) goto L_007E37F9;
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x104), 0xc), 0x4);
    r22 = invoke(_ct);
    if ((uint8_t)r22 == 0) goto L_007E37F9;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x104), 0x14), 0x4);
    r23 = invoke(_ct);
    if ((uint8_t)r23 == 0) goto L_007E37F9;
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x104), 0x1c), 0x4);
    r24 = invoke(_ct);
    if ((uint8_t)r24 != 0) {
        return 1;
    }
    return 0;
    L_007E37F9:;
}
// 0x007E3800 - clItemSelectScene__vslot12_00A06D94
// @lift 007E3800
// @this ecx
// @branches 12
// @indirect 0
// @calls 0079EC40, 0079D1A0, 0079B920
uint32_t clItemSelectScene__vslot12_00A06D94(uint32_t self, uint32_t in_esi)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t r12;
    (void)in_esi;
    if (field<uint32_t>(self, 0x104) == 0) goto L_007E3842;
    if (field<uint32_t>(self, 0x104) == 1) goto L_007E3842;
    if (field<uint32_t>(self, 0x104) != 2) {
        if (field<uint32_t>(self, 0x104) == 5) goto L_007E382F;
        if (field<uint32_t>(self, 0x104) == 12) goto L_007E382F;
        if (field<uint32_t>(self, 0x104) != 3) {
            if (field<uint32_t>(self, 0x104) != 4) goto L_007E3853;
        }
        if (field<uint32_t>(self, 0xd0) == 0) goto L_007E3853;
        sub_0079EC40(guest_undefined(), field<uint32_t>(self, 0xd0));
        goto L_007E3853;
    }
    if (field<uint32_t>(self, 0xc0) != 0) {
        sub_0079D1A0(guest_undefined(), field<uint32_t>(self, 0xc0), guest_undefined());
    }
    if (field<uint32_t>(self, 0xc8) != 0) {
        if ((uint8_t)eax_unk == 0) goto L_007E3870;
        r12 = sub_0079B920(guest_undefined(), guest_undefined());
        if ((uint8_t)r12 != 0) {
            return eax_unk & 0xFFFFFF00 | 1;
        }
    }
    return 0;
    L_007E382F:;
    L_007E3842:;
    L_007E3853:;
    L_007E3870:;
}
// 0x007E3880 - clItemSelectScene__vslot14_00A06D94
// @lift 007E3880
// @this ecx
// @branches 4
// @indirect 0
uint32_t clItemSelectScene__vslot14_00A06D94(uint32_t self)
{
    uint32_t _p;
    if (field<uint32_t>(self, 0x104) == 0) {
        return field<uint32_t>(field<uint32_t>(self, 0xc0), 0x8c);
    }
    if (field<uint32_t>(self, 0x104) != 5) goto L_007E38D8;
    if (field<uint32_t>(field<uint32_t>(self, 0x104), 0x8) == 0) {
        return field<uint32_t>(field<uint32_t>(self, 0xc8), 0x11c);
    }
    if (field<uint32_t>(field<uint32_t>(self, 0x104), 0x8) == 1) {
        _p = field<uint32_t>(field<uint32_t>(self, 0xd0), 0x46c) * 0x27;
    }
    return 0;
    L_007E38D8:;
}
// 0x007E38E0 - clItemSelectScene__vslot15_00A06D94
// @lift 007E38E0
// @this ecx
// @branches 4
// @indirect 0
// @calls 0079D3C0, 0079C550, 0079EEA0
uint32_t clItemSelectScene__vslot15_00A06D94(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_esi;
    if (field<uint32_t>(self, 0x104) == 0) {
    return sub_0079D3C0(self, in_edi);
    }
    if (field<uint32_t>(self, 0x104) == 5) {
        if (field<uint32_t>(field<uint32_t>(self, 0x104), 0x8) == 0) {
    return sub_0079C550(self, guest_undefined(), guest_undefined());
        }
        if (field<uint32_t>(field<uint32_t>(self, 0x104), 0x8) == 1) {
            sub_0079EEA0(self);
        }
    }
    return 0;
}
// 0x007E3930 - clItemSelectScene__vslot16_00A06D94
// @lift 007E3930
// @this ecx
// @branches 4
// @indirect 0
// @calls 0079D460, 0079C640, 0079EF70
uint32_t clItemSelectScene__vslot16_00A06D94(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_esi;
    if (field<uint32_t>(self, 0x104) == 0) {
    return sub_0079D460(self, guest_undefined(), guest_undefined(), in_edi);
    }
    if (field<uint32_t>(self, 0x104) == 5) {
        if (field<uint32_t>(field<uint32_t>(self, 0x104), 0x8) == 0) {
    return sub_0079C640(self, guest_undefined(), guest_undefined());
        }
        if (field<uint32_t>(field<uint32_t>(self, 0x104), 0x8) == 1) {
            sub_0079EF70(self);
        }
    }
    return 0;
}
// 0x007E3980 - clItemSelectScene__vslot17_00A06D94
// @lift 007E3980
// @this ecx
// @branches 19
// @indirect 0
// @calls 007FB820, 0079D520, 007BC8B0, 0079D3C0, 0079C520, 0079C730, 0079F0C0, 0079E410, 0079E890, 007B56C0, 00830E90
uint32_t clItemSelectScene__vslot17_00A06D94(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t _ct;
    uint32_t r103;
    uint32_t r104;
    uint32_t r105;
    uint32_t r111;
    uint32_t t118;
    uint32_t t119;
    uint32_t r120;
    uint32_t r121;
    uint32_t ecx_clobber = guest_undefined();
    uint32_t t131;
    uint32_t esp_unk = guest_undefined();
    uint32_t esp_after_call64 = guest_undefined();
    double _fp0;
    double _fp1;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    field<uint8_t>(g_00EC2A08, 0x165) = 0;
    if (field<uint32_t>(self, 0x104) == 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x38);
        r103 = invoke(_ct);
        if (r103 == 0) goto L_007E3A0F;
        if (g_00EAEE6C == 0) goto L_007E3A0F;
        if (field<uint32_t>(g_00EAEE6C, 0x14) == 0) goto L_007E3A0F;
        r104 = sub_007FB820();
        if ((uint8_t)(r104 & 0xFFFFFF00 | r104 == 0 & 0xFF) == 0) {
            _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x38);
            r105 = invoke(_ct);
            if (r105 != 1) goto L_007E3B89;
            sub_0079D520();
            field<uint8_t>(field<uint32_t>(self, 0x104), 0x214) = 1;
    return sub_007BC8B0(field<uint32_t>(self, 0x104));
        }
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x38);
        r111 = invoke(_ct);
        if (r111 == 1) {
            sub_0079D3C0();
        }
        sub_0079D520();
        if (field<uint32_t>(self, 0x104) == 12) goto L_007E3A59;
        if (field<uint32_t>(self, 0x104) != 2) goto L_007E3A56;
        if (field<uint8_t>(field<uint32_t>(self, 0x104), 0x214) == 0) {
            field<uint32_t>(self, 0x104) = 7;
            goto L_007E3A59;
        }
        ++field<uint32_t>(self, 0x104);
        L_007E3A59:;
        if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xebd) != 0) {
            t118 = field<uint32_t>(g_00EAEE6C, 0x14);
            field<uint16_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x480) = 0;
            return t118;
        }
        t119 = field<uint32_t>(g_00EAEE6C, 0x14);
        field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xebc) = 0;
        return t119;
    }
    if (field<uint32_t>(self, 0x104) == 5) {
        if (g_00EAEE6C == 0) goto L_007E3B0B;
        if (field<uint32_t>(g_00EAEE6C, 0x14) == 0) goto L_007E3B0B;
        r120 = sub_007FB820(self);
        if ((uint8_t)(r120 & 0xFFFFFF00 | r120 == 0 & 0xFF) == 0) {
            if (field<uint32_t>(field<uint32_t>(self, 0x104), 0x8) == 0) {
                r121 = sub_0079C520();
                if ((uint8_t)r121 == 0) goto L_007E3B40;
                sub_0079C730();
                field<uint8_t>(self, 0x110) = 1;
                goto L_007E3B33;
            }
            if (field<uint32_t>(field<uint32_t>(self, 0x104), 0x8) != 1) goto L_007E3B40;
            sub_0079F0C0();
            field<uint8_t>(field<uint32_t>(self, 0x104), 0x23f) = (uint8_t)(ecx_clobber & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(self, 0xd0), 0x620) & 0xFF);
            field<uint8_t>(self, 0x110) = 1;
            goto L_007E3B33;
        }
        t131 = field<uint32_t>(self, 0x104);
        field<uint8_t>(self, 0x111) = 1;
        if (field<uint32_t>(t131, 0x8) == 1) {
            sub_0079E410(2);
            sub_0079E890();
        }
        sub_007B56C0();
        L_007E3B40:;
        _fp0 = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x3c), 0x14), 0x47c);
        gmem<uint32_t>(esp_unk - 8 + 0x44) = _fp0;
        _fp1 = gmem<uint32_t>(esp_unk - 8 + 0x44);
        gmem<uint64_t>(esp_unk - 0xFFFFFFF8) = _fp1;
        sub_00830E90(g_00A77C34, 0x9FCB78, g_00A77C34);
        _fp0 = gmem<uint32_t>(esp_after_call64 + 0x4C);
        field<uint32_t>(g_00EAEE5C, 0x3d8) = _fp0;
    }
    return 0;
    L_007E3A0F:;
    L_007E3A56:;
    L_007E3B0B:;
    L_007E3B33:;
    L_007E3B89:;
}
// 0x007E3B90 - clItemSelectScene__vslot18_00A06D94
// @lift 007E3B90
// @this ecx
// @branches 77
// @indirect 0
// @calls 007E9490, 007B3A70, 007B56C0, 0071D870, 007FB5B0, 007BC8B0, 007FB880, 0079CD60, 007FB330, 007BC7B0, 007BC8F0, 007B5690, 007FB6A0, 007E9440, 007A3590, 0079CDF0, 007BDAA0, 00421770, 0060AF30, 0079F290, 0079F030, 007E9040
uint32_t clItemSelectScene__vslot18_00A06D94(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    double _fp0 = guest_undefined();
    uint32_t t280;
    uint32_t _ct;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t284;
    uint32_t t288;
    uint32_t r291;
    uint32_t t292;
    uint32_t eax_unk = guest_undefined();
    uint32_t _jt;
    uint32_t ecx_unk = guest_undefined();
    uint32_t t297;
    uint32_t r300;
    uint32_t t301;
    uint32_t r304;
    uint32_t t307;
    uint32_t r312;
    uint32_t edx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t t319;
    uint32_t r321;
    uint32_t t323;
    uint32_t r328;
    uint32_t r337;
    uint32_t t340;
    uint32_t r343;
    uint32_t r345;
    uint32_t t348;
    uint32_t r350;
    uint32_t esp_after_call265 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t r359;
    uint32_t ebp_unk = guest_undefined();
    uint32_t r363;
    uint32_t t368;
    uint32_t r369;
    uint32_t v_m14;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    if (field<uint32_t>(self, 0xc0) != 0) {
        t280 = field<uint32_t>(self, 0xc0);
        v_m14 = _fp0;
        invoke(_ct, field<uint32_t>(self, 0xc0));
    }
    if (field<uint32_t>(self, 0xc8) != 0) {
        t284 = field<uint32_t>(self, 0xc8);
        gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
        invoke(_ct, field<uint32_t>(self, 0xc8));
    }
    if (field<uint32_t>(self, 0xd0) != 0) {
        t288 = field<uint32_t>(self, 0xd0);
        gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
        invoke(_ct, field<uint32_t>(self, 0xd0));
    }
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x2C);
    r291 = invoke(_ct);
    if ((uint8_t)r291 == 0) goto L_007E4244;
    t292 = field<uint32_t>(self, 0x104);
    a0 = g_00EC2A08;
    if (gmem<uint32_t>(t292) > 11) goto L_007E412B;
    _jt = gmem<uint32_t>(eax_unk * 4 + 0x7E424C);
    if (_jt != 0x7E3C11) {
        if (_jt == 0x7E3CE0) goto L_007E3CE0;
        if (_jt == 0x7E3D82) goto L_007E3D82;
        if (_jt == 0x7E3DBC) goto L_007E3DBC;
        if (_jt == 0x7E3DC6) goto L_007E3DC6;
        if (_jt == 0x7E3E05) goto L_007E3E05;
        if (_jt == 0x7E3E0B) goto L_007E3E0B;
        if (_jt == 0x7E3E44) goto L_007E3E44;
        if (_jt == 0x7E3E9A) goto L_007E3E9A;
        if (_jt == 0x7E3F90) goto L_007E3F90;
        if (_jt == 0x7E4000) goto L_007E4000;
        if (_jt == 0x7E4021) goto L_007E4021;
        if (_jt == 0x7E40B3) goto L_007E40B3;
        if (_jt == 0x7E40E0) goto L_007E40E0;
    return invoke(_jt, a0);
    }
    if (field<uint8_t>(self, 0x112) == 0) goto L_007E3CCD;
    ecx_unk = 9;
    if (g_00EAEE74 != 0) {
        sub_007E9490(1);
    }
    sub_007B3A70();
    if (field<uint8_t>(field<uint32_t>(self, 0x38), 0x482) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x38), 0x450), 0x14);
        invoke(_ct, 0x7EAE8651, 2);
        t297 = field<uint32_t>(self, 0x38);
        field<uint16_t>(field<uint32_t>(self, 0x38), 0x480) = 0;
        field<uint8_t>(t297, 0x482) = 0;
    }
    sub_007B56C0();
    r300 = sub_0071D870();
    if ((int32_t)r300 < 2) goto L_007E3CCD;
    if (field<uint8_t>(field<uint32_t>(self, 0x38), 0xe14) == 0) goto L_007E3CCD;
    if (field<uint8_t>(field<uint32_t>(self, 0x38), 0xe20) == 0) {
        t301 = field<uint32_t>(self, 0x38);
        field<uint32_t>(field<uint32_t>(self, 0x38), 0xe24) = 0;
        _ct = field<uint32_t>(field<uint32_t>(t301, 0xdf8), 0x14);
        invoke(_ct, g_00A9C6C8, 1);
        field<uint8_t>(t301, 0xe20) = 1;
    }
    printf(0x99CEA0);
    goto L_007E412B;
    L_007E3CE0:;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x30);
    r304 = invoke(_ct);
    if ((uint8_t)r304 == 0) goto L_007E412B;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x24);
    invoke(_ct);
    if (field<uint8_t>(field<uint32_t>(self, 0x104), 0x214) == 0) {
        if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x482) != 0) {
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x450), 0x14);
            invoke(_ct, 0x7EAE8651, 2);
            t307 = field<uint32_t>(g_00EAEE6C, 0x14);
            field<uint16_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x480) = 0;
            field<uint8_t>(t307, 0x482) = 0;
        }
        sub_007FB5B0(field<uint32_t>(g_00EAEE6C, 0x14));
        sub_007B56C0();
    }
    sub_007BC8B0(field<uint32_t>(self, 0x104));
    sub_007FB880();
    goto L_007E412B;
    L_007E3D82:;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x30);
    r312 = invoke(_ct);
    if ((uint8_t)r312 == 0) goto L_007E412B;
    if (field<uint8_t>(field<uint32_t>(self, 0x104), 0x214) == 0) {
        sub_0079CD60();
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x20);
        invoke(_ct);
    }
    L_007E3DBC:;
    sub_007BC8B0();
    goto L_007E412B;
    L_007E3DC6:;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x20);
    invoke(_ct);
    sub_007BC8B0(field<uint32_t>(self, 0x104));
    do {
        if (eax_unk > 10) goto L_007E3E05;
        _jt = gmem<uint32_t>(field<uint8_t>(eax_unk, 0x7e4284) * 4 + 0x7E427C);
        if (_jt != 0x7E3E05) {
            if (_jt == 0x7E3E0B) goto L_007E3E0B;
    return invoke(_jt, a0);
        }
        if (gmem<uint8_t>(ecx_unk) == 0) goto L_007E3E0B;
        L_007E3E0B:;
    } while (edx_unk != 1);
    if ((int32_t)edx_unk >= 0) goto L_007E3E19;
    L_007E3E19:;
    if ((int32_t)(esi_unk + esi_unk * 1 + 0x28) <= 0x3C) goto L_007E3E27;
    L_007E3E27:;
    t319 = field<uint32_t>(self, 0x38);
    field<uint32_t>(field<uint32_t>(self, 0x38), 0xeb4) = eax_unk;
    sub_007FB330(t319, 1);
    goto L_007E412B;
    L_007E3E44:;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x30);
    r321 = invoke(_ct);
    if ((uint8_t)r321 == 0) goto L_007E412B;
    sub_007BC8B0(field<uint32_t>(self, 0x104));
    t323 = field<uint32_t>(self, 0x38);
    field<uint8_t>(field<uint32_t>(self, 0x38), 0xec2) = 1;
    field<uint8_t>(t323, 0xebd) = 1;
    if (field<uint8_t>(t323, 0x481) != 0) {
        field<uint8_t>(eax_unk, 0x481) = 0;
        goto L_007E412B;
    }
    field<uint8_t>(eax_unk, 0x480) = 1;
    field<uint32_t>(eax_unk, 0x47c) = _fp0;
    goto L_007E412B;
    L_007E3E9A:;
    if (field<uint8_t>(self, 0x111) != 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x24);
        invoke(_ct);
        sub_007FB880(g_00EAEE6C);
        sub_007BC7B0(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), field<uint32_t>(self, 0x104));
        sub_007BC8B0(field<uint32_t>(self, 0x104));
        goto L_007E412B;
    }
    if (field<uint8_t>(self, 0x110) == 0) goto L_007E412B;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x30);
    r328 = invoke(_ct);
    if ((uint8_t)r328 == 0) goto L_007E412B;
    sub_007BC8F0(guest_undefined());
    if (field<uint32_t>(field<uint32_t>(self, 0x104), 0x8) == 0) {
        if ((int32_t)field<uint32_t>(field<uint32_t>(self, 0x104), 0x204) >= 3) {
            _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x24);
            invoke(_ct);
            sub_007FB880();
            sub_007BC8B0(field<uint32_t>(self, 0x104));
            field<uint8_t>(self, 0x110) = 0;
            goto L_007E412B;
        }
        sub_007B5690(field<uint32_t>(field<uint32_t>(self, 0x104), 0x8));
        sub_007FB6A0(field<uint32_t>(self, 0x38));
        field<uint8_t>(self, 0x110) = 0;
        goto L_007E412B;
    }
    if (field<uint32_t>(field<uint32_t>(self, 0x104), 0x8) == 1) {
        sub_007B5690(field<uint32_t>(field<uint32_t>(self, 0x104), 0x8));
        sub_007FB6A0(field<uint32_t>(self, 0x38));
    }
    field<uint8_t>(self, 0x110) = 0;
    goto L_007E412B;
    L_007E3F90:;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x30);
    r337 = invoke(_ct);
    if ((uint8_t)r337 == 0) goto L_007E412B;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x20);
    invoke(_ct);
    if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x482) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x450), 0x14);
        invoke(_ct, 0x7EAE8651, 2);
        t340 = field<uint32_t>(g_00EAEE6C, 0x14);
        field<uint16_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x480) = 0;
        field<uint8_t>(t340, 0x482) = 0;
    }
    sub_0079CD60();
    sub_007BC8B0(field<uint32_t>(self, 0x104));
    goto L_007E412B;
    L_007E4000:;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x30);
    r343 = invoke(_ct);
    if ((uint8_t)r343 == 0) goto L_007E412B;
    sub_007BC8B0(field<uint32_t>(self, 0x104));
    goto L_007E412B;
    L_007E4021:;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x30);
    r345 = invoke(_ct);
    if ((uint8_t)r345 == 0) goto L_007E412B;
    if (g_00EAEE74 != 0) {
        sub_007E9490(1);
    }
    sub_007BC8B0(field<uint32_t>(self, 0x104));
    if (g_00EB8F88 == 3) goto L_007E406A;
    if (g_00EB8F88 == 8) goto L_007E406A;
    if (g_00EB8F88 != 6) {
        if (g_00EB8F88 != 4) goto L_007E412B;
    }
    if (field<uint8_t>(field<uint32_t>(self, 0x38), 0xe14) == 0) goto L_007E412B;
    if (field<uint8_t>(field<uint32_t>(self, 0x38), 0xe20) != 0) goto L_007E412B;
    t348 = field<uint32_t>(self, 0x38);
    field<uint32_t>(field<uint32_t>(self, 0x38), 0xe24) = 0;
    _ct = field<uint32_t>(field<uint32_t>(t348, 0xdf8), 0x14);
    invoke(_ct, g_00A9C6C8, 1);
    field<uint8_t>(t348, 0xe20) = 1;
    goto L_007E412B;
    L_007E40B3:;
    if (g_00EAEE74 != 0) {
        r350 = sub_007E9440();
        if ((uint8_t)r350 == 0) goto L_007E412B;
    }
    sub_007A3590();
    sub_007BC8B0(field<uint32_t>(self, 0x104));
    goto L_007E412B;
    L_007E40E0:;
    if (field<uint32_t>(self, 0xc8) != 0) {
        sub_0079CDF0(guest_undefined());
    }
    sub_007BC8B0(field<uint32_t>(self, 0x104));
    sub_007BDAA0(field<uint32_t>(self, 0x3c));
    if (g_00EAF4BC != 0) {
        sub_00421770(0xFF000000);
        gmem<uint32_t>(esp_after_call265 + -4) = _fp0;
        sub_0060AF30(g_00EAF4BC, ecx_clobber);
    }
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x30);
    r359 = invoke(_ct);
    if ((uint8_t)r359 == 0) goto L_007E4244;
    if (field<uint8_t>(self, 0x112) != 0) goto L_007E4244;
    if (field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) != 3) goto L_007E4244;
    if (field<uint32_t>(self, 0x104) != 0) {
        if (field<uint32_t>(self, 0x104) != 5) goto L_007E4244;
    }
    if (field<uint32_t>(field<uint32_t>(self, 0x104), 0x4) != 0xFFFFFFFF) {
        if (field<uint32_t>(field<uint32_t>(self, 0x104), 0x4) != 1) goto L_007E4244;
    }
    field<uint8_t>(field<uint32_t>(ebp_unk, 0x8), 0x165) = 1;
    if (field<uint32_t>(self, 0x104) != 5) goto L_007E41B0;
    if (field<uint32_t>(field<uint32_t>(self, 0x104), 0x8) == 1) {
        r363 = sub_0079F290(field<uint32_t>(self, 0xd0), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
        field<uint8_t>(esi_unk, 0x164) = (uint8_t)(ecx_clobber & 0xFFFFFF00 | r363 != 0xFFFFFFFF & 0xFF);
        goto L_007E41B7;
    }
    field<uint8_t>(esi_unk, 0x164) = 0;
    L_007E41B7:;
    if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x69) != 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x3C);
    return invoke(_ct);
    }
    if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6a) != 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x40);
    return invoke(_ct);
    }
    if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6c) != 0) {
        if (field<uint32_t>(self, 0x104) == 5) {
            if (field<uint32_t>(field<uint32_t>(self, 0x104), 0x8) != 1) goto L_007E4244;
    return sub_0079F030();
        }
        t368 = field<uint32_t>(self, 0x104);
        field<uint8_t>(g_00EC2A08, 0x164) = 0;
        return t368;
    }
    if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6b) != 0) goto L_007E423B;
    if (g_00EAEE6C != 0) {
        r369 = sub_007E9040();
        if ((uint8_t)r369 == 0) goto L_007E4244;
    }
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x44);
    invoke(_ct);
    L_007E4244:;
    return 0;
    L_007E3CCD:;
    L_007E3E05:;
    L_007E406A:;
    L_007E412B:;
    L_007E41B0:;
    L_007E423B:;
}
// 0x007E4290 - clItemSelectScene__vslot19_00A06D94
// @lift 007E4290
// @branches 3
// @indirect 0
uint32_t clItemSelectScene__vslot19_00A06D94()
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t _ct;
    if (field<uint32_t>(ecx_unk, 0xc0) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(ecx_unk, 0xc0), 0x10);
        invoke(_ct);
    }
    if (field<uint32_t>(ecx_unk, 0xc8) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(ecx_unk, 0xc8), 0x10);
        invoke(_ct);
    }
    if (field<uint32_t>(ecx_unk, 0xd0) != 0) {
    return invoke(field<uint32_t>(field<uint32_t>(ecx_unk, 0xd0), 0x10));
    }
    return 0;
}
// 0x007E42D0 - clItemSelectScene__helper_007E42D0
// @lift 007E42D0
// @branches 4
// @indirect 0
// @calls 00830CA0, 0079CEC0, 007E4420, 0079A920, 0079D700
uint32_t sub_007E42D0(uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t esp_after_call30 = guest_undefined();
    uint32_t r31;
    uint32_t esp_after_call31 = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t r34;
    uint32_t esp_after_call34 = guest_undefined();
    uint32_t r37;
    uint32_t esp_after_call37 = guest_undefined();
    uint32_t g_exceptionList;
    (void)in_edi;
    (void)a2;
    g_exceptionList = esp_after_call30 + -8 + 0x10;
    if (field<uint8_t>(in_esi, 0x112) == 0) {
        r31 = sub_00830CA0(0x94);
        gmem<uint32_t>(esp_after_call31 + 4 + 0x8) = r31;
        gmem<uint32_t>(esp_after_call31 + 4 + 0x18) = 0;
        if (r31 == 0) {
            sub_0079CEC0(eax_unk);
        }
        field<uint32_t>(esp_unk, 0x18) = 0xFFFFFFFF;
        sub_007E4420();
        r34 = sub_00830CA0(0x1A4);
        gmem<uint32_t>(esp_after_call34 + 4 + 0x8) = r34;
        gmem<uint32_t>(esp_after_call34 + 4 + 0x18) = 1;
        if (r34 == 0) {
            sub_0079A920(eax_unk);
        }
        field<uint32_t>(esp_unk, 0x18) = 0xFFFFFFFF;
        sub_007E4420();
        r37 = sub_00830CA0(0x630);
        gmem<uint32_t>(esp_after_call37 + 4 + 0x8) = r37;
        gmem<uint32_t>(esp_after_call37 + 4 + 0x18) = 2;
        if (r37 == 0) {
            sub_0079D700();
        }
        field<uint32_t>(esp_unk, 0x18) = 0xFFFFFFFF;
        sub_007E4420();
    }
    g_exceptionList = field<uint32_t>(esp_unk, 0x10);
    return 0;
}
// 0x007E4420 - refcounted_ptr_assign_007E4420
// @lift 007E4420
// @branches 7
// @indirect 0
// @calls 00830CA0
uint32_t refcounted_ptr_assign_007E4420(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r16;
    uint32_t eax_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t t18;
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t _ct;
    (void)in_esi;
    (void)in_edi;
    if (in_eax == 0) goto L_007E4448;
    r16 = sub_00830CA0(8);
    if (r16 != 0) {
        eax_unk = 1;
        field<uint32_t>(eax_unk, 0x4) = 0;
        goto L_007E4448;
    }
    L_007E4448:;
    edi_unk = in_eax;
    t18 = field<uint32_t>(edi_unk, 0x4);
    field<uint32_t>(edi_unk, 0x4) = eax_unk;
    if (t18 == 0) goto L_007E4485;
    esi_unk = gmem<uint32_t>(esi_unk) - 1;
    if (gmem<uint32_t>(esi_unk) != 0) goto L_007E4485;
    if (ecx_unk != 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x4);
        invoke(_ct, 1);
    }
    if (gmem<uint32_t>(esi_unk) != 0) goto L_007E4485;
    if (field<uint32_t>(esi_unk, 0x4) == 0) {
        --g_00EAF02C;
        free(esi_unk);
    }
    return 0;
    L_007E4485:;
}
// 0x008001F0 - clItemSelectScene__member_008001F0
// @lift 008001F0
// @this ecx
// @branches 3
// @indirect 0
uint32_t clItemSelectScene__member_008001F0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t r7;
    uint32_t edi_unk = guest_undefined();
    uint32_t r8;
    uint32_t eax_unk = guest_undefined();
    if (field<uint8_t>(self, 0xe14) == 0) {
        return in_eax & 0xFFFFFF00;
    }
    _ct = field<uint32_t>(field<uint32_t>(self, 0xdf8), 0x30);
    r7 = invoke(_ct, g_00A9C6E0, in_edi, in_esi, in_ebx);
    if ((int32_t)r7 <= 0) goto L_00800235;
    _ct = field<uint32_t>(field<uint32_t>(self, 0xdf8), 0x38);
    r8 = invoke(_ct, g_00A9C6E0);
    if ((int32_t)edi_unk < (int32_t)(r8 - 1)) {
        return eax_unk & 0xFFFFFF00 | 1;
    }
    return eax_unk & 0xFFFFFF00;
    L_00800235:;
}
    }
}
#include "mkdx/ui/clItemSelectItemAnimation.h"
