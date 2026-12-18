// ---------------------------------------------------------------------------
// clKingTeresaStampScene.cpp - reconstructed runtime sources, group "clKingTeresaStampScene" (14 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clKingTeresaStampScene.h"
namespace mkdx {
    namespace ui {
// 0x007A2FD0 - clKingTeresaStampScene__helper_007A2FD0
// @lift 007A2FD0
// @this ecx
// @branches 0
// @indirect 0
uint32_t sub_007A2FD0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1)
{
    uint32_t _ct;
    (void)self;
    (void)a0;
    (void)a1;
    _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
    invoke(_ct, 0x173EAD, ((int32_t)field<uint32_t>(in_edi, 0x8c) < 1 & 0xFF) - 1 & 3, in_esi);
    _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
    invoke(_ct, 0x8E98394E, ((int32_t)field<uint32_t>(in_edi, 0x8c) < 2 & 0xFF) - 1 & 3);
    _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
    return invoke(_ct, 0x423239D0, ((int32_t)field<uint32_t>(in_edi, 0x8c) < 3 & 0xFF) - 1 & 3);
}
// 0x007A3040 - clKingTeresaStampScene__helper_007A3040
// @lift 007A3040
// @branches 3
// @indirect 0
uint32_t sub_007A3040(uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t phi1;
    if (field<uint32_t>(in_esi, 0x8c) != 0) {
        if (field<uint32_t>(in_esi, 0x8c) != 0) {
            if (field<uint32_t>(in_esi, 0x8c) != 0) goto L_007A3072;
            phi1 = 0x423239D0;
            goto L_007A3064;
        }
        phi1 = 0x8E98394E;
        goto L_007A3064;
    }
    phi1 = 0x173EAD;
    L_007A3064:;
    _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    invoke(_ct, phi1, 2);
    L_007A3072:;
    _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    return invoke(_ct, 0xAABF561A, 3);
}
// 0x007A33D0 - clKingTeresaStampScene__helper_007A33D0
// @lift 007A33D0
// @this ecx
// @branches 0
// @indirect 0
uint32_t sub_007A33D0(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x1C73015A, 3, in_esi);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x1D22938A, 4);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0xC9FF0926, 3);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    return invoke(_ct, 0xE024B86, 3);
}
// 0x007A3420 - clKingTeresaStampScene__helper_007A3420
// @lift 007A3420
// @this ecx
// @branches 0
// @indirect 0
uint32_t sub_007A3420(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x1C73015A, 2, in_esi);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0xC9FF0926, 1);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    return invoke(_ct, 0xE024B86, 1);
}
// 0x007A3460 - clKingTeresaStampScene__helper_007A3460
// @lift 007A3460
// @this ecx
// @branches 4
// @indirect 0
uint32_t sub_007A3460(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r7;
    uint32_t eax_unk = guest_undefined();
    uint32_t r8;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x20);
    r7 = invoke(_ct, 0x1C73015A, in_esi);
    if ((uint8_t)r7 != 2) {
        if ((uint8_t)eax_unk != 4) goto L_007A3499;
    }
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x20);
    r8 = invoke(_ct, 0x1D22938A);
    if ((uint8_t)r8 != 2) {
        if ((uint8_t)eax_unk != 4) goto L_007A3499;
    }
    return 0;
    L_007A3499:;
    return 1;
}
// 0x007E6170 - clKingTeresaStampScene__vslot6_00A0845C
// @lift 007E6170
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clKingTeresaStampScene__vslot6_00A0845C(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0xb4) == 0) {
        sub_00833670(self, 0xA083E0, in_esi);
    }
    if (field<uint32_t>(self, 0xb8) < 0x10) goto L_007E61A3;
    L_007E61A3:;
    return 0;
}
// 0x007E6AE0 - clKingTeresaStampScene__vtable_init_007E6AE0
// @lift 007E6AE0
// @this ecx
// @branches 7
// @indirect 0
// @calls 007E89D0, 00830CA0, 007A2F50, 0047B310, 007A3090, 007E61B0
uint32_t sub_007E6AE0(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r35;
    uint32_t eax_unk = guest_undefined();
    uint32_t r31 = guest_undefined();
    uint32_t phi2;
    uint32_t phi1;
    uint32_t ecx_clobber = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t r40;
    uint32_t r32 = guest_undefined();
    uint32_t phi3;
    uint32_t r42;
    uint32_t r33 = guest_undefined();
    uint32_t phi4;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m14;
    double _fp0 = guest_undefined();
    double _fp1 = guest_undefined();
    (void)d0;
    g_exceptionList = frame - 12;
    sub_007E89D0(self, a0, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx, self, g_exceptionList, 0x919395, 0xFFFFFFFF, a5);
    v_m8 = 0;
    a0 = 0xA0845C;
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
    field<uint32_t>(a0, 0xec) = 0;
    r35 = sub_00830CA0(0x90);
    v_m14 = r35;
    v_m8 = 3;
    if (r35 == 0) {
        sub_007A2F50(eax_unk);
        phi1 = r31;
        phi2 = frame - 4;
    } else {
        phi1 = 0;
        phi2 = frame;
    }
    field<uint8_t>(phi2, 0xfffffffc) = 2;
    field<uint32_t>(a0, 0xf0) = phi1;
    field<uint32_t>(a0, 0xf4) = 0;
    field<uint8_t>(a0, 0xcc) = (uint8_t)(ecx_clobber & 0xFFFFFF00 | g_00EB8F98 == 0x12 & 0xFF);
    field<uint32_t>(phi1, 0x8c) = field<uint8_t>(g_00EAEE5C, 0xb38);
    if (field<uint8_t>(a0, 0xcc) == 0) goto L_007E6C56;
    if (field<uint8_t>(g_00EAEE5C, 0xb38) >= 3) goto L_007E6C56;
    ++field<uint32_t>(g_00EAEE5C, 0xb38);
    field<uint8_t>(g_00EAEE5C, 0xb3c) = 0;
    field<uint32_t>(ebp_unk, 0xfffffff0) = 0x7B;
    sub_0047B310();
    if (field<uint8_t>(g_00EAEE5C, 0xb38) >= 3) {
        field<uint8_t>(a0, 0xcd) = 1;
        field<uint8_t>(g_00EAEE5C, 0x5cc) = 1;
        field<uint8_t>(g_00EAEE5C, 0x5cd) = 0;
        field<uint32_t>(ebp_unk, 0xfffffff0) = 0x12;
        sub_0047B310();
    }
    if (field<uint8_t>(a0, 0xcd) != 0) {
        r40 = sub_00830CA0(0x94);
        field<uint32_t>(ebp_unk, 0xfffffff0) = r40;
        field<uint8_t>(ebp_unk, 0xfffffffc) = 4;
        if (r40 == 0) {
            sub_007A3090(eax_unk);
            phi3 = r32;
        } else {
            phi3 = 0;
        }
        field<uint8_t>(ebp_unk, 0xfffffffc) = 2;
        field<uint32_t>(a0, 0xf4) = phi3;
        r42 = sub_00830CA0(0x100);
        field<uint32_t>(ebp_unk, 0xfffffff0) = r42;
        field<uint8_t>(ebp_unk, 0xfffffffc) = 5;
        if (r42 == 0) {
            sub_007E61B0(eax_unk);
            phi4 = r33;
        } else {
            phi4 = 0;
        }
        field<uint8_t>(ebp_unk, 0xfffffffc) = 2;
        field<uint32_t>(a0, 0xec) = phi4;
    }
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return a0;
    L_007E6C56:;
}
// 0x007E6CE0 - clKingTeresaStampScene__dtor_00A0845C
// @lift 007E6CE0
// @this ecx
// @branches 1
// @indirect 0
// @calls 007E6D10
uint32_t clKingTeresaStampScene__dtor_00A0845C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007E6D10(self, guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007E6D10 - clKingTeresaStampScene__vtable_init_007E6D10
// @lift 007E6D10
// @this ecx
// @branches 8
// @indirect 0
// @calls 007E8F40
uint32_t sub_007E6D10(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a5, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t _ct;
    uint32_t ebp_unk = guest_undefined();
    uint32_t t26;
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t t27;
    uint32_t r29;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)a1;
    (void)a5;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0xA0845C;
    v_m8 = 2;
    if (field<uint32_t>(a0, 0xec) != 0) {
        _ct = field<uint32_t>(a0, 0xec);
        invoke(_ct, 1);
        field<uint32_t>(a0, 0xec) = 0;
    }
    if (field<uint32_t>(a0, 0xf0) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(a0, 0xf0), 0x4);
        invoke(_ct, 1);
        field<uint32_t>(a0, 0xf0) = 0;
    }
    if (field<uint32_t>(a0, 0xf4) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(a0, 0xf4), 0x4);
        invoke(_ct, 1);
        field<uint32_t>(a0, 0xf4) = 0;
    }
    field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
    t26 = field<uint32_t>(a0, 0xdc);
    field<uint32_t>(a0, 0xd8) = 0x9B3700;
    if (t26 == 0) goto L_007E6DC9;
    if (g_00EAF507 == 0) goto L_007E6DC9;
    if (field<uint32_t>(a0, 0xe0) != g_00EAFA0C) goto L_007E6DC9;
    if (field<uint32_t>(eax_unk, 0x1c) > 0) {
        field<uint32_t>(eax_unk, 0x1c) = ecx_unk - 1;
    }
    field<uint32_t>(a0, 0xdc) = 0;
    field<uint8_t>(a0, 0xe8) = 0;
    field<uint8_t>(ebp_unk, 0xfffffffc) = 0;
    if (field<uint32_t>(a0, 0xb8) >= 0x10) {
        t27 = field<uint32_t>(a0, 0xa4);
        --g_00EAF02C;
        free(t27);
    }
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    r29 = sub_007E8F40(a0);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r29;
    L_007E6DC9:;
}
// 0x007E6E30 - clKingTeresaStampScene__vslot7_00A0845C
// @lift 007E6E30
// @this ecx
// @branches 1
// @indirect 0
// @calls 007A2FD0, 007A3280
uint32_t clKingTeresaStampScene__vslot7_00A0845C(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    sub_007A2FD0(self, guest_undefined(), guest_undefined(), in_edi, in_esi);
    if (field<uint32_t>(self, 0xf4) != 0) {
        sub_007A3280();
    }
    return 0;
}
// 0x007E6E60 - clKingTeresaStampScene__vslot11_00A0845C
// @lift 007E6E60
// @this ecx
// @branches 6
// @indirect 0
uint32_t clKingTeresaStampScene__vslot11_00A0845C(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r7;
    uint32_t r8;
    _ct = field<uint32_t>(field<uint32_t>(self, 0xf0), 0x8);
    r7 = invoke(_ct, in_esi);
    if ((uint8_t)r7 == 0) goto L_007E6EB0;
    if (field<uint32_t>(self, 0xf4) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0xf4), 0x8);
        r8 = invoke(_ct);
        if ((uint8_t)r8 == 0) goto L_007E6EB0;
    }
    if (field<uint32_t>(self, 0xec) == 0) goto L_007E6EA9;
    if (field<uint32_t>(field<uint32_t>(self, 0xec), 0x1c) != 0) {
        if ((uint8_t)(field<uint32_t>(field<uint32_t>(self, 0xec), 0x1c) & 0xFFFFFF00 | field<uint32_t>(field<uint32_t>(self, 0xec), 0x1c) == 5 & 0xFF) == 0) goto L_007E6EB0;
    }
    return 1;
    L_007E6EB0:;
    return 0;
    L_007E6EA9:;
}
// 0x007E6EC0 - clKingTeresaStampScene__vslot18_00A0845C
// @lift 007E6EC0
// @this ecx
// @branches 49
// @indirect 0
// @calls 00606B20, 004B75D0, 00800C70, 007B56C0, 007A3040, 007E69F0, 007A3420, 008F0B00, 007A33D0, 008F0E60, 007A3460, 007BDAA0
uint32_t clKingTeresaStampScene__vslot18_00A0845C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t _jt;
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t _ct;
    uint32_t r125;
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t fpu_sw = guest_undefined();
    uint32_t r130;
    uint32_t r131;
    uint32_t t132;
    uint32_t r134;
    uint32_t __pf__ = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t r140;
    uint32_t r141;
    uint32_t r145;
    uint32_t t148;
    uint32_t t152;
    uint32_t v_m8;
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    if (field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) == 3) {
        if (field<uint32_t>(self, 0xc0) <= 13) {
            _jt = gmem<uint32_t>(field<uint32_t>(self, 0xc0) * 4 + 0x7E7434);
            if (_jt != 0x7E6EFA) {
                if (_jt == 0x7E6F3D) goto L_007E6F3D;
                if (_jt == 0x7E6F94) goto L_007E6F94;
                if (_jt == 0x7E6FF2) goto L_007E6FF2;
                if (_jt == 0x7E7057) goto L_007E7057;
                if (_jt == 0x7E7092) goto L_007E7092;
                if (_jt == 0x7E70C6) goto L_007E70C6;
                if (_jt == 0x7E7120) goto L_007E7120;
                if (_jt == 0x7E7158) goto L_007E7158;
                if (_jt == 0x7E71C4) goto L_007E71C4;
                if (_jt == 0x7E723F) goto L_007E723F;
                if (_jt == 0x7E72DE) goto L_007E72DE;
                if (_jt == 0x7E730B) goto L_007E730B;
                if (_jt == 0x7E7328) goto L_007E7328;
    return invoke(_jt);
            }
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            if (field<uint8_t>(g_00EAF4BC, 0x18) != 0) {
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                gmem<uint32_t>(esp_unk - 8 + 0x4) = _fp0;
                gmem<uint32_t>(esp_unk - 0xFFFFFFF8) = _fp1;
                sub_00606B20(g_00EAF4BC);
                field<uint32_t>(self, 0xc0) = 1;
                goto L_007E7341;
            }
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            field<uint32_t>(self, 0xc0) = 1;
            goto L_007E7341;
            L_007E6F3D:;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            if (field<uint8_t>(g_00EAF4BC, 0x1a) == 0) goto L_007E7339;
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0xf0), 0x64), 0x14);
            invoke(_ct, 0xAABF561A, 1);
            field<uint32_t>(self, 0xc0) = 2;
            if (g_00EC2A34 == 0) goto L_007E7339;
            sub_004B75D0(0, g_00EC2A34, 3);
            goto L_007E7341;
            L_007E6F94:;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0xf0), 0x64), 0x20);
            r125 = invoke(_ct, 0xAABF561A);
            if ((uint8_t)r125 != 2) {
                if ((uint8_t)eax_unk != 4) goto L_007E7339;
            }
            if (field<uint8_t>(self, 0xcc) != 0) {
                field<uint32_t>(self, 0xc0) = 6;
                goto L_007E7341;
            }
            field<uint32_t>(self, 0xc4) = _fp0;
            field<uint32_t>(self, 0xc0) = 3;
            goto L_007E7341;
            L_007E6FF2:;
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            _fp2 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp0 = field<uint32_t>(self, 0xc4);
            field<uint32_t>(self, 0xc4) = _fp1;
            field<uint8_t>(g_00EC2A08, 0x165) = 1;
            if ((uint8_t)(ecx_unk & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6b) & 0xFF) != 0) {
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                if (((uint8_t)((field<uint32_t>(self, 0x3c) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) goto L_007E7339;
            } else {
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            }
            if ((uint8_t)(ecx_unk & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6b) & 0xFF) != 0) {
                sub_00800C70(ecx_unk & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6b) & 0xFF);
            }
            field<uint8_t>(g_00EC2A08, 0x165) = 0;
            field<uint32_t>(self, 0xc0) = (field<uint8_t>(self, 0xcd) != 0 & 0xFF) * 4 + 4;
            goto L_007E7341;
            L_007E7057:;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0xf0), 0x64), 0x14);
            invoke(_ct, 0xAABF561A, 5);
            sub_007B56C0();
            field<uint32_t>(self, 0xc0) = 5;
            goto L_007E7341;
            L_007E7092:;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0xf0), 0x64), 0x20);
            r130 = invoke(_ct, 0xAABF561A);
            if ((uint8_t)r130 != 2) {
                if ((uint8_t)eax_unk != 4) goto L_007E7339;
            }
            field<uint32_t>(self, 0xc0) = 13;
            goto L_007E7341;
            L_007E70C6:;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            r131 = sub_007A3040(guest_undefined());
            t132 = r131 & 0xFFFFFF00 | field<uint8_t>(self, 0xcd) & 0xFF;
            field<uint32_t>(self, 0xc0) = 7;
            if ((uint8_t)t132 != 0) {
            }
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            v_m8 = _fp0;
            field<uint32_t>(self, 0xc4) = _fp1;
            field<uint32_t>(self, 0xd0) = _fp2;
            if ((uint8_t)eax_unk == 0) goto L_007E7337;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            field<uint32_t>(self, 0xd4) = _fp0;
            goto L_007E7341;
            L_007E7120:;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0xf0), 0x64), 0x20);
            r134 = invoke(_ct, 0xAABF561A);
            if ((uint8_t)r134 != 2) {
                if ((uint8_t)eax_unk != 4) goto L_007E7339;
            }
            field<uint32_t>(self, 0xc0) = 3;
            goto L_007E7341;
            L_007E7158:;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0xf0), 0x64), 0x14);
            invoke(_ct, 0xAABF561A, 6);
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0xf4), 0x64), 0x14);
            invoke(_ct, 0x1D22938A, 2);
            sub_007B56C0();
            field<uint32_t>(self, 0xc4) = _fp0;
            field<uint32_t>(self, 0xc0) = 9;
            field<uint32_t>(self, 0xc8) = _fp1;
            goto L_007E7341;
            L_007E71C4:;
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            _fp3 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp0 = field<uint32_t>(self, 0xc8);
            v_m8 = _fp0;
            field<uint32_t>(self, 0xc8) = _fp2;
            if (!__pf__) {
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                sub_007E69F0();
            }
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            _fp2 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp0 = field<uint32_t>(self, 0xc4);
            field<uint32_t>(ebp_unk, 0xfffffffc) = _fp1;
            _fp3 = field<uint32_t>(ebp_unk, 0xfffffffc);
            field<uint32_t>(self, 0xc4) = _fp3;
            if (__pf__) goto L_007E7339;
            sub_007A3420(field<uint32_t>(self, 0xf4), guest_undefined());
            field<uint32_t>(self, 0xc0) = 10;
            field<uint32_t>(self, 0xc4) = _fp0;
            goto L_007E7341;
            L_007E723F:;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0xf4), 0x64), 0x20);
            r140 = invoke(_ct, 0x1C73015A);
            if ((uint8_t)r140 != 2) {
                if ((uint8_t)eax_unk != 4) goto L_007E7339;
            }
            _fp0 = field<uint32_t>(self, 0xc4);
            field<uint32_t>(self, 0xc4) = _fp0;
            if (__pf__) {
                r141 = sub_008F0B00();
                if ((uint8_t)r141 == 0) goto L_007E7298;
            }
            L_007E7298:;
            field<uint8_t>(g_00EC2A08, 0x165) = 1;
            if ((uint8_t)(field<uint32_t>(self, 0x3c) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6b) & 0xFF) == 0) {
                if ((uint8_t)eax_unk != 0) goto L_007E7339;
                if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) goto L_007E7339;
                if ((uint8_t)(field<uint32_t>(self, 0x3c) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6b) & 0xFF) == 0) goto L_007E72C9;
            }
            sub_00800C70(field<uint32_t>(self, 0x3c) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6b) & 0xFF);
            L_007E72C9:;
            field<uint8_t>(g_00EC2A08, 0x165) = 0;
            field<uint32_t>(self, 0xc0) = 11;
            goto L_007E7341;
            L_007E72DE:;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            sub_007A33D0(field<uint32_t>(self, 0xf4), guest_undefined());
            sub_008F0E60(0x3E8);
            field<uint32_t>(self, 0xc0) = 12;
            goto L_007E7341;
            L_007E730B:;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            r145 = sub_007A3460(field<uint32_t>(self, 0xf4), guest_undefined());
            if ((uint8_t)r145 != 0) goto L_007E7339;
            field<uint32_t>(self, 0xc0) = 13;
            goto L_007E7341;
            L_007E7328:;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            sub_007BDAA0();
            goto L_007E7341;
        }
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        L_007E7337:;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        L_007E7339:;
        goto L_007E7341;
    }
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
    L_007E7341:;
    t148 = field<uint32_t>(self, 0xf0);
    gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
    invoke(_ct, field<uint32_t>(self, 0xf0));
    if (field<uint32_t>(self, 0xf4) != 0) {
        t152 = field<uint32_t>(self, 0xf4);
        gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
        invoke(_ct, field<uint32_t>(self, 0xf4));
    }
    if (parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41)) goto L_007E73CA;
    _fp0 = field<uint32_t>(self, 0xd0);
    field<uint32_t>(ebp_unk, 0xfffffffc) = _fp0;
    _fp1 = field<uint32_t>(ebp_unk, 0xfffffffc);
    field<uint32_t>(self, 0xd0) = _fp1;
    if (((uint8_t)(((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) == 0) {
        if (g_00EC2A34 != 0) {
            sub_004B75D0(0, g_00EC2A34, 4);
        }
        field<uint32_t>(self, 0xd0) = _fp0;
        goto L_007E73D0;
    }
    L_007E73D0:;
    if (__pf__) goto L_007E742A;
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
    L_007E73CA:;
    L_007E742A:;
}
// 0x007E7470 - clKingTeresaStampScene__vslot19_00A0845C
// @lift 007E7470
// @branches 2
// @indirect 0
uint32_t clKingTeresaStampScene__vslot19_00A0845C()
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t _ct;
    if (field<uint32_t>(ecx_unk, 0xf0) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(ecx_unk, 0xf0), 0x10);
        invoke(_ct);
    }
    if (field<uint32_t>(ecx_unk, 0xf4) != 0) {
    return invoke(field<uint32_t>(field<uint32_t>(ecx_unk, 0xf4), 0x10));
    }
    return 0;
}
// 0x007F56F0 - table_dispatch_007F56F0
// @lift 007F56F0
// @this ecx
// @branches 0
// @indirect 0
// @calls 007B5690
uint32_t table_dispatch_007F56F0(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    sub_007B5690(self, in_esi);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x38), 0x580), 0x14);
    return invoke(_ct, 0x16EF4ED9, 3);
}
    }
}
