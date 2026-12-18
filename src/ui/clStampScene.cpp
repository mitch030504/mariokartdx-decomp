// ---------------------------------------------------------------------------
// clStampScene.cpp - reconstructed runtime sources, group "clStampScene" (20 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clStampScene.h"
namespace mkdx {
    namespace ui {
// 0x007B03C0 - clStampScene__helper_007B03C0
// @lift 007B03C0
// @this ecx
// @branches 0
// @indirect 0
uint32_t sub_007B03C0(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    (void)self;
    _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
    invoke(_ct, 0x173EAD, ((int32_t)field<uint32_t>(in_edi, 0x8c) < 1 & 0xFF) - 1 & 3, in_esi);
    _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
    invoke(_ct, 0x8E98394E, ((int32_t)field<uint32_t>(in_edi, 0x8c) < 2 & 0xFF) - 1 & 3);
    _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
    invoke(_ct, 0x423239D0, ((int32_t)field<uint32_t>(in_edi, 0x8c) < 3 & 0xFF) - 1 & 3);
    _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
    invoke(_ct, 0x48F730C9, ((int32_t)field<uint32_t>(in_edi, 0x8c) < 4 & 0xFF) - 1 & 3);
    _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
    invoke(_ct, 0x845D3057, ((int32_t)field<uint32_t>(in_edi, 0x8c) < 5 & 0xFF) - 1 & 3);
    _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
    return invoke(_ct, 0xAD237B4, ((int32_t)field<uint32_t>(in_edi, 0x8c) < 6 & 0xFF) - 1 & 3);
}
// 0x007B0490 - clStampScene__helper_007B0490
// @lift 007B0490
// @branches 0
// @indirect 0
uint32_t sub_007B0490(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
    invoke(_ct, 0xAA9CC983, 1, in_esi);
    _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
    invoke(_ct, 0x1D51EDD1, field<uint32_t>(in_edi, 0x90));
    _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
    return invoke(_ct, 0xAABF561A, 1);
}
// 0x007B04E0 - clStampScene__helper_007B04E0
// @lift 007B04E0
// @branches 7
// @indirect 0
uint32_t sub_007B04E0(uint32_t in_esi)
{
    uint32_t _jt;
    uint32_t _ct;
    uint32_t phi1;
    if (field<uint32_t>(in_esi, 0x8c) <= 5) {
        _jt = gmem<uint32_t>(field<uint32_t>(in_esi, 0x8c) * 4 + 0x7B053C);
        if (_jt != 0x7B04F2) {
            if (_jt == 0x7B04F9) goto L_007B04F9;
            if (_jt == 0x7B0500) goto L_007B0500;
            if (_jt == 0x7B0507) goto L_007B0507;
            if (_jt == 0x7B050E) goto L_007B050E;
            if (_jt == 0x7B0515) goto L_007B0515;
    return invoke(_jt);
        }
        phi1 = 0x173EAD;
        goto L_007B051A;
        L_007B04F9:;
        phi1 = 0x8E98394E;
        goto L_007B051A;
        L_007B0500:;
        phi1 = 0x423239D0;
        goto L_007B051A;
        L_007B0507:;
        phi1 = 0x48F730C9;
        goto L_007B051A;
        L_007B050E:;
        phi1 = 0x845D3057;
        goto L_007B051A;
        L_007B0515:;
        phi1 = 0xAD237B4;
        L_007B051A:;
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
        invoke(_ct, phi1, 2);
    }
    _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    return invoke(_ct, 0xAABF561A, 3);
}
// 0x007B0560 - helper_clStampScene_007B0560
// @lift 007B0560
// @this ecx
// @branches 2
// @indirect 0
uint32_t helper_clStampScene_007B0560(uint32_t self)
{
    uint32_t _ct;
    uint32_t r4;
    uint32_t eax_unk = guest_undefined();
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x20);
    r4 = invoke(_ct, 0xAABF561A);
    if ((uint8_t)r4 == 2) goto L_007B057F;
    if ((uint8_t)eax_unk != 4) {
        return 1;
    }
    return 0;
    L_007B057F:;
}
// 0x007B0FA0 - clStampScene__helper_007B0FA0
// @lift 007B0FA0
// @branches 18
// @indirect 0
// @calls 007B0CE0, 004B8C30, 00886270, 00886490, 008864B0
uint32_t sub_007B0FA0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t _ct;
    uint32_t r63;
    uint32_t eax_unk = guest_undefined();
    uint32_t r69;
    uint32_t r70;
    uint32_t r71;
    uint32_t r72;
    double _fp0;
    (void)in_ebx;
    (void)a3;
    (void)a0;
    if (field<uint32_t>(in_edi, 0x8) != 0) {
        if (field<uint32_t>(in_edi, 0x8) != 2) {
            if (field<uint32_t>(in_edi, 0x8) - 2 != 6) goto L_007B1174;
            if (field<uint8_t>(in_edi, 0xd) != 0) {
                _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x3c), 0x58), 0x14);
                invoke(_ct, 0x94B8F392, 2);
                field<uint8_t>(in_edi, 0xd) = 0;
                goto L_007B1174;
            }
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x3c), 0x58), 0x20);
            r63 = invoke(_ct, 0x94B8F392);
            if ((uint8_t)r63 != 2) {
                if ((uint8_t)eax_unk != 4) goto L_007B1174;
            }
            field<uint32_t>(in_edi, 0x8) = 9;
            field<uint8_t>(in_edi, 0xc) = 0;
            goto L_007B1174;
        }
        sub_007B0CE0(field<uint32_t>(in_edi, 0x8) - 2, in_edi, field<uint32_t>(in_edi, 0x1c));
        field<uint32_t>(in_edi, 0x8) = 4;
        field<uint16_t>(in_edi, 0xc) = 0x100;
        goto L_007B1174;
    }
    if (field<uint8_t>(field<uint32_t>(in_edi, 0x3c), 0x74) == 0) goto L_007B1174;
    if (field<uint8_t>(field<uint32_t>(in_edi, 0x24), 0x38) == 0) goto L_007B1174;
    if (field<uint8_t>(field<uint32_t>(in_edi, 0x28), 0x38) != 0) {
        sub_004B8C30(field<uint32_t>(in_edi, 0x28), in_esi);
        sub_004B8C30();
        if (field<uint8_t>(field<uint32_t>(in_edi, 0x2c), 0x40) == 0) goto L_007B1173;
        if (field<uint8_t>(field<uint32_t>(in_edi, 0x30), 0x40) == 0) goto L_007B1173;
        _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x44), 0x4);
        r69 = invoke(_ct);
        if ((uint8_t)r69 == 0) goto L_007B1173;
        _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x4c), 0x4);
        r70 = invoke(_ct);
        if ((uint8_t)r70 == 0) goto L_007B1173;
        _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x54), 0x4);
        r71 = invoke(_ct);
        if ((uint8_t)r71 == 0) goto L_007B1173;
        _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x5c), 0x4);
        r72 = invoke(_ct);
        if ((uint8_t)r72 == 0) goto L_007B1173;
        if (field<uint32_t>(in_edi, 0xa8) == 0) goto L_007B1173;
        if (field<uint32_t>(in_edi, 0xa8) + 0x18 != 0) {
            sub_00886270(field<uint32_t>(field<uint32_t>(in_edi, 0x3c), 0x8), 0x12);
            sub_00886490(field<uint32_t>(field<uint32_t>(in_edi, 0x24), 0x2c), field<uint32_t>(field<uint32_t>(in_edi, 0x24), 0x2c), in_edi + 0x38);
            sub_008864B0(field<uint32_t>(in_edi, 0x38), 0xE0636731, field<uint32_t>(field<uint32_t>(in_edi, 0x2c), 0x2c));
            sub_008864B0(field<uint32_t>(in_edi, 0x38), 0x976457A7, field<uint32_t>(field<uint32_t>(in_edi, 0x30), 0x2c));
            sub_00886490(field<uint32_t>(field<uint32_t>(in_edi, 0x28), 0x2c), field<uint32_t>(field<uint32_t>(in_edi, 0x28), 0x2c), in_edi + 0x38);
            sub_008864B0(field<uint32_t>(in_edi, 0x38), 0xE0636731, field<uint32_t>(field<uint32_t>(in_edi, 0x2c), 0x2c));
            sub_008864B0(field<uint32_t>(in_edi, 0x38), 0x976457A7, field<uint32_t>(field<uint32_t>(in_edi, 0x30), 0x2c));
            field<uint32_t>(in_edi, 0x8) = 1;
        }
    }
    if (field<uint8_t>(in_edi, 0x4) != 0) {
        _fp0 = gmem<uint32_t>(in_edi);
        in_edi = _fp0;
    }
    return 0;
    L_007B1173:;
    L_007B1174:;
}
// 0x007B1690 - clStampScene__helper_007B1690
// @lift 007B1690
// @branches 4
// @indirect 0
// @calls 00886270, 008905C0, 00891070, 00885CC0
uint32_t sub_007B1690(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t34;
    uint32_t t35;
    uint32_t r36;
    uint32_t t38;
    uint32_t _ct;
    uint32_t esi_unk = guest_undefined();
    uint32_t v_mC;
    (void)in_ebx;
    (void)in_esi;
    (void)a3;
    sub_00886270(field<uint32_t>(in_edi, 0x14), 0x16);
    if (field<uint32_t>(field<uint32_t>(in_edi, 0x14), 0xd4) != 0) {
        sub_008905C0(field<uint32_t>(field<uint32_t>(in_edi, 0x14), 0xd4), field<uint32_t>(field<uint32_t>(in_edi, 0xb4), 0x2c), frame - 4, in_edi + 0xB8);
    }
    if (field<uint32_t>(field<uint32_t>(in_edi, 0x14), 0xd4) != 0) {
        t34 = field<uint32_t>(field<uint32_t>(in_edi, 0x14), 0xd4);
        t35 = field<uint32_t>(field<uint32_t>(in_edi, 0xb0), 0x2c);
        v_mC = 0x976457A7;
        r36 = sub_00891070(t34);
        r36 = t35;
    }
    sub_00885CC0(2);
    t38 = field<uint32_t>(in_edi, 0x44);
    v_mC = field<uint32_t>(in_edi, 0x44);
    if (t38 != 0) {
        do {
            _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x10);
            invoke(_ct, gmem<uint32_t>(field<uint32_t>(in_edi, 0x50) + esi_unk * 4), gmem<uint32_t>(field<uint32_t>(in_edi, 0x4c) + esi_unk * 4));
        } while (esi_unk + 1 < field<uint32_t>(in_edi, 0x44));
    }
    return 0;
}
// 0x007B19D0 - clStampScene__helper_007B19D0
// @lift 007B19D0
// @this ecx
// @branches 0
// @indirect 0
uint32_t sub_007B19D0(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0xC9FF0926, 3, in_esi);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    return invoke(_ct, 0xE024B86, 3);
}
// 0x007B1A00 - clStampScene__helper_007B1A00
// @lift 007B1A00
// @branches 2
// @indirect 0
// @calls 00885CC0
uint32_t sub_007B1A00(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t t26;
    uint32_t _ct;
    uint32_t edi_unk = guest_undefined();
    sub_00885CC0(1, in_edi, in_esi, in_ebx, a2);
    t26 = field<uint32_t>(a0, 0x44);
    a0 = field<uint32_t>(a0, 0x44);
    if (t26 != 0) {
        do {
            _ct = field<uint32_t>(field<uint32_t>(a0, 0x64), 0x10);
            invoke(_ct, gmem<uint32_t>(field<uint32_t>(a0, 0x50) + edi_unk * 4), gmem<uint32_t>(field<uint32_t>(a0, 0x4c) + edi_unk * 4));
        } while (edi_unk + 1 < field<uint32_t>(a0, 0x44));
    }
    _ct = field<uint32_t>(field<uint32_t>(a0, 0x64), 0x14);
    invoke(_ct, 0x4CB62CA, 1);
    _ct = field<uint32_t>(field<uint32_t>(a0, 0x64), 0x14);
    invoke(_ct, 0xE78CC3DB, 1);
    _ct = field<uint32_t>(field<uint32_t>(a0, 0x64), 0x14);
    invoke(_ct, 0x2F197A18, 2);
    _ct = field<uint32_t>(field<uint32_t>(a0, 0x64), 0x14);
    return invoke(_ct, 0x1FD8552, 2);
}
// 0x007B1AA0 - clStampScene__helper_007B1AA0
// @lift 007B1AA0
// @this ecx
// @branches 0
// @indirect 0
uint32_t sub_007B1AA0(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x2F197A18, 3, in_esi);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    return invoke(_ct, 0x1FD8552, 3);
}
// 0x007B1AD0 - helper_clStampScene_007B1AD0
// @lift 007B1AD0
// @this ecx
// @branches 2
// @indirect 0
uint32_t helper_clStampScene_007B1AD0(uint32_t self)
{
    uint32_t _ct;
    uint32_t r4;
    uint32_t eax_unk = guest_undefined();
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x20);
    r4 = invoke(_ct, 0x2F197A18);
    if ((uint8_t)r4 == 2) goto L_007B1AEF;
    if ((uint8_t)eax_unk != 4) {
        return 1;
    }
    return 0;
    L_007B1AEF:;
}
// 0x007B1C90 - helper_clStampScene_007B1C90
// @lift 007B1C90
// @this ecx
// @branches 2
// @indirect 0
uint32_t helper_clStampScene_007B1C90(uint32_t self)
{
    uint32_t _ct;
    uint32_t r4;
    uint32_t eax_unk = guest_undefined();
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x20);
    r4 = invoke(_ct, 0xC9FF0926);
    if ((uint8_t)r4 == 2) goto L_007B1CAF;
    if ((uint8_t)eax_unk != 4) {
        return 1;
    }
    return 0;
    L_007B1CAF:;
}
// 0x007F4170 - clStampScene__vslot6_00A096BC
// @lift 007F4170
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clStampScene__vslot6_00A096BC(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0xb4) == 0) {
        sub_00833670(self, 0xA09670, in_esi);
    }
    if (field<uint32_t>(self, 0xb8) < 0x10) goto L_007F41A3;
    L_007F41A3:;
    return 0;
}
// 0x007F50A0 - clStampScene__vtable_init_007F50A0
// @lift 007F50A0
// @branches 19
// @indirect 0
// @calls 007E89D0, 00830CA0, 007B8840, 007B88A0, 007F5E40, 007B0330, 0047B310, 007B1190, 007F41B0, 007B0590
uint32_t sub_007F50A0(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r110;
    uint32_t r98 = guest_undefined();
    uint32_t phi2;
    uint32_t phi1;
    uint32_t r114;
    uint32_t ebp_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t r99 = guest_undefined();
    uint32_t phi3;
    uint32_t t116;
    uint32_t t118;
    uint32_t t120;
    uint32_t ecx_unk = guest_undefined();
    uint32_t t121;
    uint32_t t122;
    uint32_t t124;
    uint32_t t126;
    uint32_t r128;
    uint32_t r100 = guest_undefined();
    uint32_t phi4;
    uint32_t r130;
    uint32_t esp_unk = guest_undefined();
    uint32_t t131;
    uint32_t r108 = guest_undefined();
    uint32_t phi5;
    uint32_t r139;
    uint32_t r140;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    double _fp0 = guest_undefined();
    double _fp1 = guest_undefined();
    (void)d0;
    g_exceptionList = frame - 12;
    sub_007E89D0(a0, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx, g_exceptionList, 0x919329, 0xFFFFFFFF, a5);
    v_m8 = 0;
    a0 = 0xA096BC;
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    v_m8 = 1;
    field<uint32_t>(a0, 0xc4) = _fp0;
    field<uint32_t>(a0, 0xc0) = 0;
    field<uint16_t>(a0, 0xcc) = 0;
    field<uint32_t>(a0, 0xd0) = _fp1;
    field<uint32_t>(a0, 0xd4) = _fp1;
    field<uint32_t>(a0, 0xdc) = 0;
    field<uint32_t>(a0, 0xe0) = 0;
    field<uint32_t>(a0, 0xe4) = 0x876500;
    field<uint8_t>(a0, 0xe8) = 0;
    field<uint32_t>(a0, 0xd8) = 0x9B3708;
    v_m8 = 2;
    field<uint8_t>(a0, 0xec) = 0;
    field<uint32_t>(a0, 0xf4) = 0;
    field<uint32_t>(a0, 0xf8) = 0;
    field<uint32_t>(a0, 0xfc) = 0;
    field<uint32_t>(a0, 0x100) = 0;
    field<uint32_t>(a0, 0x108) = 0;
    field<uint32_t>(a0, 0x10c) = 0;
    field<uint32_t>(a0, 0x110) = 0;
    v_m8 = 3;
    field<uint32_t>(a0, 0xf0) = a1;
    if (g_00EAEE78 == 0) {
        r110 = sub_00830CA0(0x110);
        a1 = r110;
        v_m8 = 4;
        if (r110 == 0) {
            sub_007B8840();
            phi1 = r98;
            phi2 = frame - 4;
        } else {
            phi1 = 0;
            phi2 = frame;
        }
        field<uint8_t>(phi2, 0xfffffffc) = 3;
        g_00EAEE78 = phi1;
        sub_007B88A0();
    }
    sub_007F5E40(guest_undefined(), guest_undefined(), guest_undefined(), a0);
    if (field<uint32_t>(a0, 0x104) == 12) goto L_007F5452;
    if (field<uint32_t>(g_00EAEE5C, 0x108) == 0xFFFFFFFF) goto L_007F5452;
    if ((int32_t)field<uint32_t>(g_00EAEE5C, 0x108) > 0) {
        r114 = sub_00830CA0(g_00EAEE5C, 0x94);
        field<uint32_t>(ebp_unk, 0xc) = r114;
        field<uint8_t>(ebp_unk, 0xfffffffc) = 5;
        if (r114 == 0) {
            sub_007B0330(eax_unk);
            phi3 = r99;
        } else {
            phi3 = 0;
        }
        field<uint8_t>(ebp_unk, 0xfffffffc) = 3;
        t116 = field<uint32_t>(a0, 0xf0);
        field<uint32_t>(a0, 0xf8) = phi3;
        field<uint32_t>(phi3, 0x8c) = gmem<uint8_t>(g_00EAEE5C + t116 * 8 + 0x760);
        if (gmem<uint8_t>(g_00EAEE5C + field<uint32_t>(a0, 0xf0) * 8 + 0x760) >= 6) goto L_007F5357;
        t118 = field<uint32_t>(a0, 0xf0);
        ++gmem<uint32_t>(g_00EAEE5C + field<uint32_t>(a0, 0xf0) * 8 + 0x760);
        gmem<uint8_t>(g_00EAEE5C + t118 * 8 + 0x764) = 1;
        field<uint32_t>(ebp_unk, 0xc) = t118;
        sub_0047B310(g_00EAEE5C);
        t120 = field<uint32_t>(a0, 0xf0);
        field<uint8_t>(a0, 0xcc) = 1;
        if (gmem<uint8_t>(t120 * 8 + 0x760 + g_00EAEE5C * 1) != 3) {
            if (ecx_unk != 6) goto L_007F5357;
        }
        field<uint8_t>(a0, 0xcd) = 1;
        if (field<uint32_t>(a0, 0x120) < 0) goto L_007F5309;
        if (field<uint32_t>(a0, 0x120) <= 2) {
            t121 = field<uint32_t>(a0, 0x124) & 0xFFFFFF00 | gmem<uint8_t>(g_00EAEE5C + field<uint32_t>(a0, 0x124) * 8 + 0x760) != 0 & 0xFF;
            field<uint8_t>(a0, 0xec) = (uint8_t)(field<uint32_t>(a0, 0x124) & 0xFFFFFF00 | gmem<uint8_t>(g_00EAEE5C + field<uint32_t>(a0, 0x124) * 8 + 0x760) != 0 & 0xFF);
            if ((uint8_t)t121 != 0) goto L_007F5357;
            t122 = field<uint32_t>(a0, 0x124);
            ++gmem<uint32_t>(g_00EAEE5C + field<uint32_t>(a0, 0x124) * 8 + 0x760);
            gmem<uint8_t>(g_00EAEE5C + t122 * 8 + 0x764) = 1;
            field<uint32_t>(ebp_unk, 0xc) = t122;
            sub_0047B310(g_00EAEE5C);
            goto L_007F5357;
        }
        if (field<uint32_t>(a0, 0x120) != 3) goto L_007F5357;
        t124 = field<uint32_t>(a0, 0x120) & 0xFFFFFF00 | gmem<uint8_t>(g_00EAEE5C + field<uint32_t>(a0, 0x124) * 2 + 0x670) != 0 & 0xFF;
        field<uint8_t>(a0, 0xec) = (uint8_t)(field<uint32_t>(a0, 0x120) & 0xFFFFFF00 | gmem<uint8_t>(g_00EAEE5C + field<uint32_t>(a0, 0x124) * 2 + 0x670) != 0 & 0xFF);
        if ((uint8_t)t124 == 0) {
            t126 = field<uint32_t>(a0, 0x124);
            field<uint32_t>(ebp_unk, 0xc) = field<uint32_t>(a0, 0x124);
            gmem<uint8_t>(g_00EAEE5C + t126 * 2 + 0x670) = 1;
            gmem<uint8_t>(g_00EAEE5C + t126 * 2 + 0x671) = 1;
            sub_0047B310(g_00EAEE5C);
        }
        if (field<uint8_t>(a0, 0xcd) == 0) goto L_007F545C;
        if (field<uint32_t>(a0, 0x11c) == 12) goto L_007F545C;
        r128 = sub_00830CA0(0xC4);
        field<uint32_t>(ebp_unk, 0xc) = r128;
        field<uint8_t>(ebp_unk, 0xfffffffc) = 6;
        if (r128 == 0) {
            sub_007B1190(eax_unk);
            phi4 = r100;
        } else {
            phi4 = 0;
        }
        field<uint8_t>(ebp_unk, 0xfffffffc) = 3;
        field<uint32_t>(a0, 0xfc) = phi4;
        r130 = sub_00830CA0(0x5C0);
        field<uint32_t>(ebp_unk, 0xc) = r130;
        field<uint8_t>(ebp_unk, 0xfffffffc) = 7;
        if (r130 == 0) {
            t131 = g_00EAEE5C & 0xFFFFFF00 | gmem<uint8_t>(g_00EAEE5C + field<uint32_t>(a0, 0xf0) * 8 + 0x760) & 0xFF;
            gmem<uint32_t>(esp_unk - 0xFFFFFFE8) = field<uint32_t>(a0, 0x118);
            gmem<uint32_t>(esp_unk - 0x18 + 0x4) = field<uint32_t>(a0, 0x11c);
            gmem<uint32_t>(esp_unk - 0x18 + 0x8) = field<uint32_t>(a0, 0x120);
            gmem<uint32_t>(esp_unk - 0x18 + 0xC) = field<uint32_t>(a0, 0x124);
            gmem<uint32_t>(esp_unk - 0x18 + 0x10) = field<uint32_t>(a0, 0x128);
            gmem<uint32_t>(esp_unk - 0x18 + 0x14) = field<uint32_t>(a0, 0x12c);
            sub_007F41B0((uint8_t)t131, eax_unk, (uint8_t)t131);
            phi5 = r108;
        } else {
            phi5 = 0;
        }
        field<uint8_t>(ebp_unk, 0xfffffffc) = 3;
        field<uint32_t>(a0, 0xf4) = phi5;
        r139 = sub_00830CA0(0xB4);
        field<uint32_t>(ebp_unk, 0xc) = r139;
        field<uint8_t>(ebp_unk, 0xfffffffc) = 8;
        if (r139 != 0) {
            r140 = sub_007B0590(eax_unk);
            field<uint8_t>(ebp_unk, 0xfffffffc) = 3;
            field<uint32_t>(a0, 0x100) = r140;
            goto L_007F545C;
        }
        field<uint8_t>(ebp_unk, 0xfffffffc) = 3;
        field<uint32_t>(a0, 0x100) = 0;
        goto L_007F545C;
    }
    field<uint32_t>(a0, 0xc0) = 13;
    L_007F545C:;
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return a0;
    L_007F5309:;
    L_007F5357:;
    L_007F5452:;
}
// 0x007F5480 - clStampScene__dtor_00A096BC
// @lift 007F5480
// @this ecx
// @branches 1
// @indirect 0
// @calls 007F54B0
uint32_t clStampScene__dtor_00A096BC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007F54B0(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007F54B0 - clStampScene__vtable_init_007F54B0
// @lift 007F54B0
// @this ecx
// @branches 10
// @indirect 0
// @calls 007B0AD0, 007E8F40
uint32_t sub_007F54B0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a6, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t _ct;
    uint32_t t42;
    uint32_t ebp_unk = guest_undefined();
    uint32_t t47;
    uint32_t t49;
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t t50;
    uint32_t r52;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    (void)a6;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0xA096BC;
    v_m8 = 3;
    if (field<uint32_t>(a0, 0x100) == 0) {
        sub_007B0AD0(field<uint32_t>(a0, 0x100));
        t42 = field<uint32_t>(a0, 0x100);
        --g_00EAF02C;
        free(t42);
        field<uint32_t>(a0, 0x100) = 0;
    }
    if (field<uint32_t>(a0, 0xf4) != 0) {
        _ct = field<uint32_t>(a0, 0xf4);
        invoke(_ct, 1);
        field<uint32_t>(a0, 0xf4) = 0;
    }
    if (field<uint32_t>(a0, 0xf8) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(a0, 0xf8), 0x4);
        invoke(_ct, 1);
        field<uint32_t>(a0, 0xf8) = 0;
    }
    if (field<uint32_t>(a0, 0xfc) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(a0, 0xfc), 0x4);
        invoke(_ct, 1);
        field<uint32_t>(a0, 0xfc) = 0;
    }
    field<uint8_t>(ebp_unk, 0xfffffffc) = 2;
    if (field<uint32_t>(a0, 0x108) != 0) {
        t47 = field<uint32_t>(a0, 0x108);
        --g_00EAF02C;
        free(t47);
    }
    field<uint32_t>(a0, 0x108) = 0;
    field<uint32_t>(a0, 0x10c) = 0;
    field<uint32_t>(a0, 0x110) = 0;
    field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
    t49 = field<uint32_t>(a0, 0xdc);
    field<uint32_t>(a0, 0xd8) = 0x9B3700;
    if (t49 == 0) goto L_007F55C6;
    if (g_00EAF507 == 0) goto L_007F55C6;
    if (field<uint32_t>(a0, 0xe0) != g_00EAFA0C) goto L_007F55C6;
    if (field<uint32_t>(eax_unk, 0x1c) > 0) {
        field<uint32_t>(eax_unk, 0x1c) = ecx_unk - 1;
    }
    field<uint32_t>(a0, 0xdc) = 0;
    field<uint8_t>(a0, 0xe8) = 0;
    field<uint8_t>(ebp_unk, 0xfffffffc) = 0;
    if (field<uint32_t>(a0, 0xb8) >= 0x10) {
        t50 = field<uint32_t>(a0, 0xa4);
        --g_00EAF02C;
        free(t50);
    }
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    r52 = sub_007E8F40(a0);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r52;
    L_007F55C6:;
}
// 0x007F5630 - clStampScene__vslot7_00A096BC
// @lift 007F5630
// @this ecx
// @branches 6
// @indirect 0
// @calls 007B03C0, 007B1690, 007B1750
uint32_t clStampScene__vslot7_00A096BC(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t phi1;
    uint32_t esp_unk = guest_undefined();
    uint32_t t32;
    (void)in_esi;
    (void)in_edi;
    if (field<uint32_t>(self, 0xf8) != 0) {
        sub_007B03C0(self, guest_undefined(), guest_undefined());
    }
    if (field<uint32_t>(self, 0xfc) != 0) {
        sub_007B1690(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    }
    if (field<uint32_t>(self, 0x100) != 0) {
        field<uint32_t>(field<uint32_t>(self, 0x100), 0x8) = 0;
    }
    if (field<uint32_t>(self, 0xf8) != 0) {
        if (field<uint32_t>(self, 0x11c) != 12) {
            phi1 = 0;
        } else {
            phi1 = field<uint32_t>(self, 0x11c) - 6;
        }
        field<uint32_t>(field<uint32_t>(self, 0xf8), 0x90) = phi1;
    }
    if (field<uint32_t>(self, 0xfc) != 0) {
        t32 = field<uint32_t>(self, 0xfc);
        gmem<uint32_t>(esp_unk - 0xFFFFFFE8) = field<uint32_t>(self, 0x118);
        gmem<uint32_t>(esp_unk - 0x18 + 0x4) = field<uint32_t>(self, 0x11c);
        gmem<uint32_t>(esp_unk - 0x18 + 0x8) = field<uint32_t>(self, 0x120);
        gmem<uint32_t>(esp_unk - 0x18 + 0xC) = field<uint32_t>(self, 0x124);
        gmem<uint32_t>(esp_unk - 0x18 + 0x10) = field<uint32_t>(self, 0x128);
        gmem<uint32_t>(esp_unk - 0x18 + 0x14) = field<uint32_t>(self, 0x12c);
        sub_007B1750(t32, gmem<uint8_t>(g_00EAEE5C + field<uint32_t>(self, 0xf0) * 8 + 0x760));
    }
    return 0;
}
// 0x007F5720 - clStampScene__vslot11_00A096BC
// @lift 007F5720
// @this ecx
// @branches 9
// @indirect 0
uint32_t clStampScene__vslot11_00A096BC(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r7;
    uint32_t r8;
    uint32_t eax_unk = guest_undefined();
    (void)in_esi;
    if (field<uint32_t>(self, 0xf8) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0xf8), 0x8);
        r7 = invoke(_ct);
        if ((uint8_t)r7 == 0) goto L_007F5791;
    }
    if (field<uint32_t>(self, 0xfc) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0xfc), 0x8);
        r8 = invoke(_ct);
        if ((uint8_t)r8 == 0) goto L_007F5791;
    }
    if (field<uint32_t>(self, 0xf4) == 0) goto L_007F5775;
    if (field<uint32_t>(field<uint32_t>(self, 0xf4), 0x4dc) != 0) {
        if ((uint8_t)(field<uint32_t>(field<uint32_t>(self, 0xf4), 0x4dc) & 0xFFFFFF00 | field<uint32_t>(field<uint32_t>(self, 0xf4), 0x4dc) == 5 & 0xFF) == 0) goto L_007F5791;
    }
    if (field<uint32_t>(self, 0x100) != 0) {
        if ((uint8_t)(eax_unk & 0xFFFFFF00 | field<uint32_t>(field<uint32_t>(self, 0x100), 0x8) != 0 & 0xFF) == 0) goto L_007F5791;
    }
    return 1;
    L_007F5791:;
    return 0;
    L_007F5775:;
}
// 0x007F57A0 - clStampScene__vslot18_00A096BC
// @lift 007F57A0
// @this ecx
// @branches 65
// @indirect 0
// @calls 00606B20, 007B0490, 004B75D0, 007B0560, 00800C70, 007B56C0, 007B04E0, 007B0CA0, 007B1B00, 007F4B30, 007B1A00, 007B1AD0, 007B1C90, 008F0B00, 007B1AA0, 007B19D0, 008F0E60, 007BDAA0, 007B0FA0
uint32_t clStampScene__vslot18_00A096BC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t _jt;
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t r159;
    uint32_t eax_unk = guest_undefined();
    uint32_t fpu_sw = guest_undefined();
    uint32_t _ct;
    uint32_t r164;
    uint32_t r165;
    uint32_t t166;
    uint32_t r168;
    uint32_t ecx_clobber = guest_undefined();
    uint32_t __pf__ = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t175;
    uint32_t r177;
    uint32_t r178;
    uint32_t r179;
    uint32_t t181;
    uint32_t r142 = guest_undefined();
    uint32_t r143 = guest_undefined();
    uint32_t phi2;
    uint32_t t190;
    uint32_t ecx_unk = guest_undefined();
    uint32_t t196;
    uint32_t v_m8;
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3 = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    if (field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) == 3) {
        if (field<uint32_t>(self, 0xc0) <= 13) {
            _jt = gmem<uint32_t>(field<uint32_t>(self, 0xc0) * 4 + 0x7F5DC0);
            if (_jt != 0x7F57DA) {
                if (_jt == 0x7F581B) goto L_007F581B;
                if (_jt == 0x7F5863) goto L_007F5863;
                if (_jt == 0x7F58AE) goto L_007F58AE;
                if (_jt == 0x7F5912) goto L_007F5912;
                if (_jt == 0x7F594C) goto L_007F594C;
                if (_jt == 0x7F596F) goto L_007F596F;
                if (_jt == 0x7F59C8) goto L_007F59C8;
                if (_jt == 0x7F59EF) goto L_007F59EF;
                if (_jt == 0x7F5A8C) goto L_007F5A8C;
                if (_jt == 0x7F5B4E) goto L_007F5B4E;
                if (_jt == 0x7F5C24) goto L_007F5C24;
                if (_jt == 0x7F5C68) goto L_007F5C68;
                if (_jt == 0x7F5CA8) goto L_007F5CA8;
    return invoke(_jt);
            }
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            if (field<uint8_t>(g_00EAF4BC, 0x18) != 0) {
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                gmem<uint32_t>(esp_unk - 8 + 0x4) = _fp0;
                gmem<uint32_t>(esp_unk - 0xFFFFFFF8) = _fp1;
                sub_00606B20(g_00EAF4BC);
                field<uint32_t>(self, 0xc0) = 1;
                goto L_007F5CBF;
            }
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            field<uint32_t>(self, 0xc0) = 1;
            goto L_007F5CBF;
            L_007F581B:;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            if (field<uint8_t>(g_00EAF4BC, 0x1a) == 0) goto L_007F5CB8;
            sub_007B0490(guest_undefined(), guest_undefined());
            field<uint32_t>(self, 0xc0) = 2;
            if (g_00EC2A34 == 0) goto L_007F5CB8;
            sub_004B75D0(0, g_00EC2A34, 3);
            goto L_007F5CBF;
            L_007F5863:;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            r159 = sub_007B0560(field<uint32_t>(self, 0xf8));
            if ((uint8_t)r159 != 0) goto L_007F5CB8;
            if (field<uint8_t>(self, 0xcc) != (uint8_t)eax_unk) {
                field<uint32_t>(self, 0xc0) = 6;
                goto L_007F5CBF;
            }
            field<uint32_t>(self, 0xc0) = 3;
            field<uint32_t>(self, 0xc4) = _fp0;
            goto L_007F5CBF;
            L_007F58AE:;
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            _fp2 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp0 = field<uint32_t>(self, 0xc4);
            field<uint32_t>(self, 0xc4) = _fp1;
            field<uint8_t>(g_00EC2A08, 0x165) = 1;
            if ((uint8_t)(field<uint32_t>(self, 0x3c) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6b) & 0xFF) != 0) {
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) goto L_007F5CB8;
            } else {
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            }
            if ((uint8_t)(field<uint32_t>(self, 0x3c) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6b) & 0xFF) != 0) {
                sub_00800C70(field<uint32_t>(self, 0x3c) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6b) & 0xFF);
            }
            field<uint8_t>(g_00EC2A08, 0x165) = 0;
            field<uint32_t>(self, 0xc0) = (field<uint8_t>(self, 0xcd) != 0 & 0xFF) * 4 + 4;
            goto L_007F5CBF;
            L_007F5912:;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0xf8), 0x64), 0x14);
            invoke(_ct, 0xAABF561A, 5);
            sub_007B56C0();
            field<uint32_t>(self, 0xc0) = 5;
            goto L_007F5CBF;
            L_007F594C:;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            r164 = sub_007B0560(field<uint32_t>(self, 0xf8));
            if ((uint8_t)r164 != 0) goto L_007F5CB8;
            field<uint32_t>(self, 0xc0) = 13;
            goto L_007F5CBF;
            L_007F596F:;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            r165 = sub_007B04E0(guest_undefined());
            t166 = r165 & 0xFFFFFF00 | field<uint8_t>(self, 0xcd) & 0xFF;
            field<uint32_t>(self, 0xc0) = 7;
            if ((uint8_t)t166 != 0) {
            }
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            v_m8 = _fp0;
            field<uint32_t>(self, 0xc4) = _fp1;
            field<uint32_t>(self, 0xd0) = _fp2;
            if ((uint8_t)eax_unk == 0) goto L_007F5CB6;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            field<uint32_t>(self, 0xd4) = _fp0;
            goto L_007F5CBF;
            L_007F59C8:;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            r168 = sub_007B0560(field<uint32_t>(self, 0xf8));
            if ((uint8_t)r168 != 0) goto L_007F5CB8;
            field<uint32_t>(self, 0xc0) = 3;
            goto L_007F5CBF;
            L_007F59EF:;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0xf8), 0x64), 0x14);
            invoke(_ct, 0xAABF561A, 6);
            if (field<uint32_t>(self, 0x120) < 0) goto L_007F5A48;
            if ((int32_t)field<uint32_t>(self, 0x120) <= 2) {
                sub_007B0CA0(ecx_clobber & 0xFFFFFF00 | 3, field<uint32_t>(self, 0x124));
            }
            if (field<uint32_t>(self, 0xfc) != 0) {
                sub_007B1B00(field<uint32_t>(self, 0xfc));
            }
            sub_007B56C0();
            field<uint32_t>(self, 0xc4) = _fp0;
            field<uint32_t>(self, 0xc0) = 9;
            field<uint32_t>(self, 0xc8) = _fp1;
            goto L_007F5CBF;
            L_007F5A8C:;
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            _fp2 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp0 = field<uint32_t>(self, 0xc8);
            v_m8 = _fp1;
            field<uint32_t>(self, 0xc8) = _fp3;
            if (!__pf__) {
                sub_007F4B30();
            }
            _fp0 = field<uint32_t>(self, 0xc4);
            field<uint32_t>(ebp_unk, 0xfffffffc) = _fp0;
            _fp1 = field<uint32_t>(ebp_unk, 0xfffffffc);
            field<uint32_t>(self, 0xc4) = _fp1;
            if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) goto L_007F5CB8;
            if (field<uint32_t>(self, 0x11c) == 12) {
                field<uint32_t>(self, 0xc0) = 13;
                goto L_007F5CBF;
            }
            if (field<uint8_t>(self, 0xec) != 0) {
                if (field<uint32_t>(self, 0xfc) != 0) {
                    sub_007B1A00(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), field<uint32_t>(self, 0xfc));
                }
                t175 = field<uint32_t>(self, 0x100);
                field<uint32_t>(field<uint32_t>(self, 0x100), 0x8) = 8;
                field<uint8_t>(t175, 0xc) = 0;
                gmem<uint32_t>(field<uint32_t>(self, 0xf0) * 4 + 0xEAED7C) = 0x32;
            }
            field<uint32_t>(self, 0xc0) = 10;
            field<uint32_t>(self, 0xc4) = _fp0;
            goto L_007F5CBF;
            L_007F5B4E:;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            if (field<uint8_t>(self, 0xec) != 0) {
                if (field<uint32_t>(self, 0xfc) == 0) goto L_007F5B95;
                r177 = sub_007B1AD0(field<uint32_t>(self, 0xfc));
                if ((uint8_t)r177 != 0) goto L_007F5CB8;
                goto L_007F5B95;
            }
            if (field<uint32_t>(self, 0xfc) != 0) {
                r178 = sub_007B1C90(field<uint32_t>(self, 0xfc));
                if ((uint8_t)r178 != 0) goto L_007F5CB8;
            }
            if (field<uint32_t>(field<uint32_t>(self, 0x100), 0x8) == 8) goto L_007F5CB8;
            L_007F5B95:;
            _fp0 = field<uint32_t>(self, 0xc4);
            field<uint32_t>(self, 0xc4) = _fp0;
            if (__pf__) {
                r179 = sub_008F0B00();
                if ((uint8_t)r179 == 0) goto L_007F5BC7;
            }
            L_007F5BC7:;
            field<uint8_t>(g_00EC2A08, 0x165) = 1;
            if ((uint8_t)(field<uint32_t>(self, 0x3c) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6b) & 0xFF) == 0) {
                if ((uint8_t)eax_unk != 0) goto L_007F5CB8;
                if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) goto L_007F5CB8;
                if ((uint8_t)(field<uint32_t>(self, 0x3c) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6b) & 0xFF) == 0) goto L_007F5BFC;
            }
            sub_00800C70(field<uint32_t>(self, 0x3c) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6b) & 0xFF);
            L_007F5BFC:;
            field<uint8_t>(g_00EC2A08, 0x165) = 0;
            t181 = field<uint32_t>(self, 0x100);
            field<uint32_t>(field<uint32_t>(self, 0x100), 0x8) = 8;
            field<uint8_t>(t181, 0xc) = 0;
            field<uint32_t>(self, 0xc0) = 11;
            goto L_007F5CBF;
            L_007F5C24:;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            if (field<uint8_t>(self, 0xec) != 0) {
                if (field<uint32_t>(self, 0xfc) == 0) goto L_007F5C4B;
                sub_007B1AA0(field<uint32_t>(self, 0xfc), guest_undefined());
                goto L_007F5C4B;
            }
            if (field<uint32_t>(self, 0xfc) != 0) {
                sub_007B19D0(field<uint32_t>(self, 0xfc), guest_undefined());
            }
            sub_008F0E60(0x3E8);
            field<uint32_t>(self, 0xc0) = 12;
            goto L_007F5CBF;
            L_007F5C68:;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            if (field<uint8_t>(self, 0xec) == 0) {
                if (field<uint32_t>(self, 0xfc) == 0) goto L_007F5C93;
                sub_007B1AD0(field<uint32_t>(self, 0xfc));
                phi2 = r142;
            } else {
                if (field<uint32_t>(self, 0xfc) == 0) goto L_007F5C93;
                sub_007B1C90(field<uint32_t>(self, 0xfc));
                phi2 = r143;
            }
            if ((uint8_t)phi2 != 0) goto L_007F5CB8;
            L_007F5C93:;
            if (field<uint32_t>(field<uint32_t>(self, 0x100), 0x8) == 8) goto L_007F5CB8;
            field<uint32_t>(self, 0xc0) = 13;
            goto L_007F5CBF;
            L_007F5CA8:;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            sub_007BDAA0();
            goto L_007F5CBF;
        }
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        L_007F5CB6:;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        L_007F5CB8:;
        goto L_007F5CBF;
    }
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    L_007F5CBF:;
    if (field<uint32_t>(self, 0xf8) != 0) {
        t190 = field<uint32_t>(self, 0xf8);
        gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
        invoke(_ct, field<uint32_t>(self, 0xf8));
    }
    if (field<uint32_t>(self, 0x100) != 0) {
        gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
        sub_007B0FA0(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), ecx_unk);
    }
    if (field<uint32_t>(self, 0xfc) != 0) {
        t196 = field<uint32_t>(self, 0xfc);
        gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
        invoke(_ct, field<uint32_t>(self, 0xfc));
    }
    if (parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41)) goto L_007F5D58;
    _fp0 = field<uint32_t>(self, 0xd0);
    field<uint32_t>(ebp_unk, 0xfffffffc) = _fp0;
    _fp1 = field<uint32_t>(ebp_unk, 0xfffffffc);
    field<uint32_t>(self, 0xd0) = _fp1;
    if (((uint8_t)(((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) == 0) {
        if (g_00EC2A34 != 0) {
            sub_004B75D0(0, g_00EC2A34, 4);
        }
        field<uint32_t>(self, 0xd0) = _fp0;
    }
    if (__pf__) goto L_007F5DB7;
    _fp0 = field<uint32_t>(self, 0xd4);
    field<uint32_t>(ebp_unk, 0xfffffffc) = _fp0;
    _fp1 = field<uint32_t>(ebp_unk, 0xfffffffc);
    field<uint32_t>(self, 0xd4) = _fp1;
    if (((uint8_t)(((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) == 0) {
        if (g_00EC2A34 != 0) {
            sub_004B75D0(self + 0xD8, g_00EC2A34, 0x618);
        }
        field<uint32_t>(self, 0xd4) = _fp0;
    }
    return 0;
    L_007F5A48:;
    L_007F5C4B:;
    L_007F5D58:;
    L_007F5DB7:;
}
// 0x007F5E00 - clStampScene__vslot19_00A096BC
// @lift 007F5E00
// @branches 2
// @indirect 0
uint32_t clStampScene__vslot19_00A096BC()
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t _ct;
    if (field<uint32_t>(ecx_unk, 0xf8) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(ecx_unk, 0xf8), 0x10);
        invoke(_ct);
    }
    if (field<uint32_t>(ecx_unk, 0xfc) != 0) {
    return invoke(field<uint32_t>(field<uint32_t>(ecx_unk, 0xfc), 0x10));
    }
    return 0;
}
// 0x007F5E40 - clStampScene__helper_007F5E40
// @lift 007F5E40
// @branches 3
// @indirect 0
// @calls 008C68A1
uint32_t sub_007F5E40(uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t edi_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t t27;
    uint32_t t30;
    uint32_t v_m8;
    uint32_t v_m2C;
    uint32_t v_mC;
    uint32_t v_m48;
    uint32_t v_m40;
    uint32_t v_m34;
    uint32_t v_m30;
    uint32_t v_m28;
    uint32_t v_m50;
    uint32_t v_m4C;
    uint32_t v_m44;
    uint32_t v_m3C;
    uint32_t v_m38;
    uint32_t v_m24;
    uint32_t v_m20;
    uint32_t v_m1C;
    uint32_t v_m18;
    uint32_t v_m14;
    uint32_t v_m10;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    v_m8 = g_00A57ABC ^ frame;
    v_m2C = 15;
    v_mC = 15;
    field<uint32_t>(a0, 0x104) = 12;
    field<uint32_t>(a0, 0x11c) = 12;
    v_m48 = 0;
    v_m40 = 0;
    v_m34 = 7;
    v_m30 = 2;
    v_m28 = 2;
    field<uint32_t>(a0, 0x120) = 7;
    field<uint32_t>(a0, 0x124) = 0xFFFFFFFF;
    field<uint32_t>(a0, 0x128) = 7;
    field<uint32_t>(a0, 0x12c) = 0xFFFFFFFF;
    v_m50 = 0x80;
    v_m4C = 6;
    v_m44 = 0x13;
    v_m3C = 0x15;
    v_m38 = 0x81;
    v_m24 = 0x43;
    v_m20 = 0x82;
    v_m1C = 8;
    v_m18 = 3;
    v_m14 = 0x10;
    v_m10 = 3;
    field<uint32_t>(a0, 0x118) = 0x86;
    L_007F5F10:;
    if (edi_unk != gmem<uint32_t>(esi_unk)) goto L_007F5F18;
    if ((uint8_t)(0xFFFFFF00 | g_00EAD0D0 & 0xFF) == 0) {
        L_007F5F18:;
        if ((int32_t)(ecx_unk + 1) < 3) goto L_007F5F10;
    } else {
        field<uint32_t>(a0, 0x118) = gmem<uint32_t>(frame + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2) + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2)) + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2) + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2)))) * 1 + 0xFFFFFFB4);
        t27 = gmem<uint32_t>(frame + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2) + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2)) + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2) + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2)))) * 1 + 0xFFFFFFB8);
        field<uint32_t>(a0, 0x104) = gmem<uint32_t>(frame + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2) + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2)) + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2) + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2)))) * 1 + 0xFFFFFFB8);
        field<uint32_t>(a0, 0x11c) = t27;
        field<uint32_t>(a0, 0x120) = gmem<uint32_t>(frame + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2) + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2)) + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2) + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2)))) * 1 + 0xFFFFFFBC);
        field<uint32_t>(a0, 0x124) = gmem<uint32_t>(frame + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2) + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2)) + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2) + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2)))) * 1 + 0xFFFFFFC0);
        t30 = gmem<uint32_t>(frame + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2) + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2)) + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2) + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2)))) * 1 + 0xFFFFFFC8);
        field<uint32_t>(a0, 0x128) = gmem<uint32_t>(frame + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2) + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2)) + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2) + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2)))) * 1 + 0xFFFFFFC4);
        field<uint32_t>(a0, 0x12c) = t30;
    }
    g_00EAEF7C = 0;
    g_00EAEF80 = 0;
    g_00EAEF84 = 0;
    return sub_008C68A1(g_00A57ABC);
}
    }
}
