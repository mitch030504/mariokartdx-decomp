// ---------------------------------------------------------------------------
// ParameterAccessor.cpp - reconstructed glue sources, group "ParameterAccessor" (7 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/ParameterAccessor.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x008832D0 - ParameterAccessor__vtable_init_008832D0
// symbol-map: class ParameterAccessor, confirmed, cdecl
// installs the ParameterAccessor vtable 0xa1440c (constructor/destructor)
// @lift 008832D0
// @this ecx
// @branches 0
// @indirect 0
uint32_t sub_008832D0(uint32_t self)
{
    gmem<uint32_t>(self) = 0xA1440C;
    return guest_undefined();
}
// 0x008832E0 - table_dispatch_008832E0
// symbol-map: class ParameterAccessor, likely, thiscall, 4 args
// address appears in a run of function pointers (indirect dispatch table)
// @lift 008832E0
// @this ecx
// @branches 1
// @indirect 2
uint32_t table_dispatch_008832E0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    uint32_t r7;
    uint32_t eax_unk = guest_undefined();
    r7 = invoke(gmem<uint32_t>(gmem<uint32_t>(self) + 4), in_esi, a2);
    if (a0 != r7) {
    return invoke(gmem<uint32_t>(gmem<uint32_t>(self) + 12), a0);
    }
    return eax_unk & 0xFFFFFF00;
}
// 0x00883310 - ParameterAccessor__vtable_init_00883310
// symbol-map: class ParameterAccessor, confirmed, thiscall, 8 args
// installs the ParameterAccessor vtable 0xa1440c (constructor/destructor)
// @lift 00883310
// @branches 0
// @indirect 0
uint32_t sub_00883310(uint32_t in_eax, uint32_t d0, uint32_t a0, uint32_t a1)
{
    double _fp0;
    double _fp1;
    _fp0 = 0.0;
    field<uint32_t>(in_eax, 0x4) = 0xA1440C;
    field<uint32_t>(in_eax, 0x8) = 0;
    field<uint32_t>(in_eax, 0x10) = f2u(_fp0);
    _fp1 = 1.0;
    field<uint32_t>(in_eax, 0xc) = d0;
    field<uint32_t>(in_eax, 0x14) = f2u(_fp1);
    field<uint32_t>(in_eax, 0x18) = a1;
    gmem<uint32_t>(in_eax) = 0xA14424;
    field<uint32_t>(in_eax, 0x4) = 0xA14458;
    field<uint32_t>(in_eax, 0x1c) = 0;
    field<uint8_t>(in_eax, 0x20) = (uint8_t)(a1 & 0xFFFFFF00 | a0 & 0xFF);
    field<uint8_t>(in_eax, 0x21) = 0;
    return in_eax;
}
// 0x00883650 - ParameterAccessor__vtable_init_00883650
// symbol-map: class ParameterAccessor, confirmed, thiscall, 4 args
// installs the ParameterAccessor vtable 0xa1440c (constructor/destructor)
// @lift 00883650
// @this ecx
// @branches 1
// @indirect 1
uint32_t sub_00883650(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)a2;
    gmem<uint32_t>(self) = 0xA1440C;
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x0088B5E0 - ParameterAccessor__vtable_init_0088B5E0
// symbol-map: class ParameterAccessor, confirmed, thiscall, 16 args
// installs the ParameterAccessor vtable 0xa1440c (constructor/destructor)
// @lift 0088B5E0
// @this ecx
// @branches 13
// @indirect 11
// @calls 00830CA0, 008C6920, 008C69E3
uint32_t sub_0088B5E0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r70;
    uint32_t edi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t t73;
    uint32_t r76;
    uint32_t t80;
    uint32_t r83;
    uint32_t t88;
    uint32_t ecx_unk = guest_undefined();
    uint32_t t91;
    uint32_t t92;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint64_t _p;
    double _fp0;
    double _fp1;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a5;
    g_exceptionList = frame - 12;
    v_m8 = 0;
    field<uint32_t>(a0, 0x4) = 0xA1440C;
    field<uint32_t>(a0, 0x8) = 0;
    gmem<uint32_t>(a0) = 0xA14854;
    field<uint32_t>(a0, 0x4) = 0xA14888;
    field<uint32_t>(a0, 0xc) = 0;
    field<uint32_t>(a0, 0x14) = 0;
    field<uint8_t>(a0, 0x10) = (uint8_t)(self & 0xFFFFFF00 | a1 & 0xFF);
    field<uint8_t>(a0, 0x11) = 1;
    field<uint8_t>(a0, 0x18) = (uint8_t)(a2 & 0xFF & 0xFFFFFF00 | (uint8_t)(a2 & 0xFF) & 1 & 0xFF);
    if (((uint8_t)(a2 & 0xFF) & 1) != 0) {
        field<uint8_t>(a0, 0x10) = (uint8_t)((self & 0xFFFFFF00 | a1 & 0xFF) & 0xFFFFFF00 | (uint8_t)(self & 0xFFFFFF00 | a1 & 0xFF) + 1 & 0xFF);
    }
    _p = field<uint8_t>(a0, 0x10) * 8;
    r70 = sub_00830CA0(_p + 4, 0 - (((uint8_t)(a2 & 0xFF) & 1) < 0 & 0xFF) | _p + 4);
    a1 = r70;
    v_m8 = 3;
    if (r70 == 0) {
        gmem<uint32_t>(eax_unk) = edi_unk;
        sub_008C6920(eax_unk + 4, 8, edi_unk, 0x88B8F0, 0x606C50);
    }
    field<uint8_t>(ebp_unk, 0xfffffffc) = 2;
    t73 = field<uint32_t>(a0, 0xc);
    field<uint32_t>(a0, 0xc) = esi_unk;
    if (t73 != 0) {
        sub_008C69E3(field<uint32_t>(eax_unk, 0xfffffffc), eax_unk, 8, field<uint32_t>(eax_unk, 0xfffffffc), 0x606C50);
        --g_00EAF02C;
        free(eax_unk - 4);
    }
    field<uint32_t>(ebp_unk, 0xc) = 0;
    if (field<uint8_t>(a0, 0x10) > 0) {
        goto L_0088B6E2;
        do {
            L_0088B6E2:;
            ++g_00EAF02C;
            r76 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(malloc(0x24)));
            if (r76 != 0) {
                ChangeDisplaySettingsW(0, 0);
                sprintf(0xEAB8A0, 0xA10178, 0x24, g_00EAF02C);
                MessageBoxA(0, 0xEAB8A0, 0xA10168, 0x51000);
            } else {
                _fp0 = 0.0;
                t80 = field<uint32_t>(ebp_unk, 0x14);
                field<uint32_t>(eax_unk, 0x4) = 0xA1440C;
                field<uint32_t>(eax_unk, 0x8) = 0;
                field<uint32_t>(eax_unk, 0x10) = f2u(_fp0);
                _fp1 = 1.0;
                field<uint32_t>(eax_unk, 0x14) = f2u(_fp1);
                field<uint32_t>(eax_unk, 0x1c) = 0;
                gmem<uint32_t>(eax_unk) = 0xA14424;
                field<uint32_t>(eax_unk, 0x4) = 0xA14458;
                field<uint32_t>(eax_unk, 0xc) = t80 + t80 * 4 + (t80 + t80 * 4);
                field<uint32_t>(eax_unk, 0x18) = (uint8_t)t80;
                field<uint16_t>(eax_unk, 0x20) = 2;
            }
            if (esi_unk != 0) {
                ++g_00EAF02C;
                r83 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(malloc(8)));
                if (r83 != 0) goto L_0088B83A;
                ChangeDisplaySettingsW(eax_unk, eax_unk);
                sprintf(g_00EAF02C, 0xEAB8A0, 0xA10178, 8, g_00EAF02C);
                MessageBoxA(0, 0xEAB8A0, 0xA10168, 0x51000);
            }
            gmem<uint32_t>(edi_unk) = esi_unk;
            t88 = field<uint32_t>(edi_unk, 0x4);
            field<uint32_t>(edi_unk, 0x4) = eax_unk;
            if (t88 != 0) {
                --gmem<uint32_t>(esi_unk);
                if (gmem<uint32_t>(esi_unk) != 0) goto L_0088B811;
                if (ecx_unk != 0) {
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk)), 1);
                }
                if (gmem<uint32_t>(esi_unk) != 0) goto L_0088B811;
                if (field<uint32_t>(esi_unk, 0x4) != 0) goto L_0088B811;
                --g_00EAF02C;
                free(esi_unk);
            }
            t91 = field<uint32_t>(ebp_unk, 0xc) + 1;
            t92 = field<uint8_t>(a0, 0x10);
            ++field<uint32_t>(ebp_unk, 0xc);
        } while (t91 < t92);
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return a0;
    L_0088B83A:;
    gmem<uint32_t>(eax_unk) = 1;
    field<uint32_t>(eax_unk, 0x4) = 0;
    goto L_0088B7D5;
    L_0088B7D5:;
    L_0088B811:;
}
// 0x0088DDE0 - ParameterAccessor__vtable_init_0088DDE0
// symbol-map: class ParameterAccessor, confirmed, cdecl
// installs the ParameterAccessor vtable 0xa1440c (constructor/destructor)
// @lift 0088DDE0
// @this ecx
// @branches 0
// @indirect 0
// @calls 0088A0A0, 0088DE70
uint32_t sub_0088DDE0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)self;
    sub_0088A0A0(in_esi, in_eax);
    field<uint32_t>(in_esi, 0x44) = 0xA1440C;
    field<uint32_t>(in_esi, 0x48) = 0;
    gmem<uint32_t>(in_esi) = 0xA149EC;
    field<uint32_t>(in_esi, 0x14) = 0xA14A78;
    field<uint32_t>(in_esi, 0x44) = 0xA14A84;
    field<uint32_t>(in_esi, 0x4c) = 0;
    field<uint32_t>(in_esi, 0x50) = 0;
    sub_0088DE70(in_esi, in_edi);
    return in_esi;
}
// 0x0088E0E0 - ParameterAccessor__vtable_init_0088E0E0
// symbol-map: class ParameterAccessor, confirmed, stdcall, 4 args
// installs the ParameterAccessor vtable 0xa1440c (constructor/destructor)
// @lift 0088E0E0
// @branches 21
// @indirect 1
// @calls 00401F80, 00404BA0, 0047BCE0, 008C68A1, 0047B0C0
uint32_t sub_0088E0E0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t103;
    uint32_t t105;
    uint32_t t104;
    uint32_t ebp_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t t109;
    uint32_t r115;
    uint32_t c = guest_undefined();
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t t120;
    uint32_t r125;
    uint32_t r126;
    uint32_t r127;
    uint32_t r129;
    uint32_t r131;
    uint32_t r132;
    uint32_t r133;
    uint32_t r135;
    uint32_t v_m14;
    uint32_t g_exceptionList;
    uint32_t v_m4C;
    uint32_t v_m8;
    uint32_t v_m1C;
    uint32_t v_m44;
    uint32_t v_m48;
    uint32_t v_m20;
    double _fp0;
    double _fp1;
    int64_t _p;
    (void)a2;
    v_m14 = g_00A57ABC ^ frame;
    g_exceptionList = frame - 12;
    v_m4C = in_esi;
    v_m8 = 0;
    field<uint32_t>(in_esi, 0x4) = 0xA1440C;
    field<uint32_t>(in_esi, 0x8) = 0;
    _fp0 = 0.0;
    field<uint32_t>(in_esi, 0x10) = f2u(_fp0);
    _fp1 = 1.0;
    field<uint32_t>(in_esi, 0x14) = f2u(_fp1);
    gmem<uint32_t>(in_esi) = 0xA14AD4;
    field<uint32_t>(in_esi, 0x4) = 0xA14B08;
    field<uint32_t>(in_esi, 0xc) = a0;
    field<uint32_t>(in_esi, 0x18) = 0;
    gmem<uint32_t>(in_esi + 0x18 + 4) = 0;
    gmem<uint32_t>(in_esi + 0x18 + 8) = 0;
    v_m8 = 2;
    v_m1C = _fp0;
    field<uint32_t>(in_esi, 0x30) = a0 | 0xFFFFFFFF;
    field<uint32_t>(in_esi, 0x34) = a0 | 0xFFFFFFFF;
    t103 = field<uint32_t>(in_esi, 0xc);
    field<uint32_t>(in_esi, 0x28) = 0;
    field<uint32_t>(in_esi, 0x2c) = 0;
    field<uint16_t>(in_esi, 0x38) = 0;
    field<uint8_t>(in_esi, 0x3a) = 0;
    t104 = gmem<uint32_t>(t103);
    t105 = gmem<uint32_t>(gmem<uint32_t>(t103) + 0x24);
    v_m44 = 0;
    v_m48 = t105;
    v_m20 = 0;
    sub_00401F80(t104, g_00A57ABC ^ frame, in_edi, in_ebx);
    if (t105 != 0) {
        if (field<uint32_t>(field<uint32_t>(in_esi, 0xc), 0x24) <= 0) goto L_0088E1A7;
        if ((int32_t)field<uint32_t>(field<uint32_t>(in_esi, 0xc), 0x14) <= 0) goto L_0088E1A7;
    }
    _fp0 = 1.0;
    v_m1C = _fp0;
    v_m20 = 0;
    sub_00401F80();
    field<uint32_t>(in_esi, 0x30) = 1;
    L_0088E1A7:;
    if (field<uint32_t>(ebp_unk, 0xffffffbc) > 0) {
        do {
            if (field<uint32_t>(ebp_unk, 0xffffffc0) < field<uint32_t>(field<uint32_t>(in_esi, 0xc), 0x24)) {
            }
            field<uint32_t>(ebp_unk, 0xffffffdc) = 15;
            field<uint32_t>(ebp_unk, 0xffffffd8) = 0;
            field<uint8_t>(ebp_unk, 0xffffffc8) = 0;
            field<uint32_t>(ebp_unk, 0xffffffc4) = ecx_unk + 1;
            do {
            } while ((uint8_t)(edx_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF) != 0);
            sub_00404BA0(ebp_unk - 0x38, ecx_unk, eax_unk - field<uint32_t>(ebp_unk, 0xffffffc4));
            t109 = field<uint32_t>(ebp_unk, 0xffffffc0);
            field<uint8_t>(ebp_unk, 0xfffffffc) = 3;
            if (t109 >= field<uint32_t>(field<uint32_t>(in_esi, 0xc), 0x24)) {
                field<uint32_t>(ebp_unk, 0xffffffc4) = gmem<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0xc), 0x14) + ecx_unk * 8);
            } else {
                field<uint32_t>(ebp_unk, 0xffffffc4) = 0xFFFFFFFF;
            }
            _fp0 = field<uint32_t>(ebp_unk, 0xffffffc4);
            field<uint32_t>(ebp_unk, 0xffffffc4) = f2u(_fp0);
            r115 = sub_0047BCE0(ebp_unk - 0x38, 0xA14A98, 3);
            if (r115 != 0) goto L_0088E302;
            _p = 0x2AAAAAAB * (gmem<uint32_t>(in_esi + 0x18 + 4) - field<uint32_t>(in_esi, 0x18));
            field<uint32_t>(in_esi, 0x30) = (c >> ((int32_t)c >> (_p >> 0x20))) + ((int32_t)c >> (_p >> 0x20));
            L_0088E24F:;
            _fp0 = field<uint32_t>(ebp_unk, 0xffffffc4);
            _fp0 = _fp0 + g_00A176D0;
            L_0088E258:;
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            field<uint32_t>(ebp_unk, 0xffffffe8) = f2u(_fp0);
            field<uint32_t>(ebp_unk, 0xffffffe4) = 0;
            sub_00401F80();
            L_0088E266:;
            ++field<uint32_t>(ebp_unk, 0xffffffc0);
            field<uint8_t>(ebp_unk, 0xfffffffc) = 2;
            if (field<uint32_t>(ebp_unk, 0xffffffdc) >= 0x10) {
                --g_00EAF02C;
                free(field<uint32_t>(ebp_unk, 0xffffffc8));
            }
        } while (field<uint32_t>(ebp_unk, 0xffffffc0) < field<uint32_t>(ebp_unk, 0xffffffbc));
    }
    _p = 0x2AAAAAAB * (gmem<uint32_t>(in_esi + 0x18 + 4) - field<uint32_t>(in_esi, 0x18));
    field<uint32_t>(in_esi, 0x28) = ((int32_t)c >> (_p >> 0x20)) + (c >> ((int32_t)c >> (_p >> 0x20))) * 1 - 1;
    if ((int32_t)field<uint32_t>(in_esi, 0x30) >= 0) {
        if ((int32_t)field<uint32_t>(in_esi, 0x34) >= 0) goto L_0088E2BE;
        field<uint32_t>(in_esi, 0x34) = ((int32_t)c >> (_p >> 0x20)) + (c >> ((int32_t)c >> (_p >> 0x20))) * 1 - 1;
    }
    _fp0 = field<uint32_t>(in_esi, 0xc);
    t120 = field<uint32_t>(in_esi, 0xc);
    field<uint32_t>(ebp_unk, 0xffffffe4) = 5;
    if ((int32_t)t120 < 0) {
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp0 = _fp0 + g_00A17688;
    }
    _ft0 = _ft0 + 7 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    field<uint32_t>(ebp_unk, 0xffffffe8) = f2u(_fp0);
    sub_00401F80();
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffff0) ^ ebp_unk);
    L_0088E302:;
    r125 = sub_0047BCE0(ebp_unk - 0x38, ebp_unk - 0x38, 0xA14A9C, 4);
    if (r125 == 0) {
        _p = 0x2AAAAAAB * (gmem<uint32_t>(in_esi + 0x18 + 4) - field<uint32_t>(in_esi, 0x18));
        field<uint32_t>(in_esi, 0x34) = ((int32_t)c >> (_p >> 0x20)) + (c >> ((int32_t)c >> (_p >> 0x20))) * 1 - 1;
        goto L_0088E266;
    }
    r126 = sub_0047BCE0(ebp_unk - 0x38, 0xA14AA4, 3);
    if (r126 == 0) goto L_0088E24F;
    r127 = sub_0047BCE0(ebp_unk - 0x38, 0xA14AA8, 5);
    if (r127 == 0) {
        _fp0 = field<uint32_t>(ebp_unk, 0xffffffc4);
        field<uint32_t>(field<uint32_t>(in_esi, 0x1c), 0xfffffffc) = f2u(_fp0);
        goto L_0088E266;
    }
    r129 = sub_0047BCE0(ebp_unk - 0x38, ebp_unk - 0x38, 0xA14AB0, 5);
    if (r129 == 0) {
        field<uint32_t>(field<uint32_t>(in_esi, 0x1c), 0xfffffff4) = 1;
        goto L_0088E24F;
    }
    r131 = sub_0047BCE0(ebp_unk - 0x38, 0xA14AB8, 5);
    if (r131 == 0) goto L_0088E24F;
    r132 = sub_0047BCE0(ebp_unk - 0x38, 0xA14AC0, 5);
    if (r132 == 0) goto L_0088E24F;
    r133 = sub_0047BCE0(ebp_unk - 0x38, ebp_unk - 0x38, 0xA14AC8, 3);
    if (r133 == 0) {
        field<uint32_t>(field<uint32_t>(in_esi, 0x1c), 0xfffffff4) = 3;
        goto L_0088E24F;
    }
    r135 = sub_0047B0C0(ebp_unk - 0x38, 0);
    if (r135 != 0) goto L_0088E266;
    _fp0 = field<uint32_t>(ebp_unk, 0xffffffc4);
    _fp0 = _fp0 + g_00A176D0;
    field<uint32_t>(ebp_unk, 0xffffffe4) = 4;
    field<uint32_t>(ebp_unk, 0xffffffc4) = f2u(_fp0);
    _fp1 = field<uint32_t>(ebp_unk, 0xffffffc4);
    field<uint32_t>(ebp_unk, 0xffffffe8) = f2u(_fp1);
    sub_00401F80();
    _fp0 = field<uint32_t>(ebp_unk, 0xffffffc4);
    goto L_0088E258;
    L_0088E2BE:;
}
    }
}
