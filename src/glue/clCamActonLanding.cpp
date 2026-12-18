// ---------------------------------------------------------------------------
// clCamActonLanding.cpp - reconstructed glue sources, group "clCamActonLanding" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clCamActonLanding.h"
#include "mkdx/glue/alias_of.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x0061C9A0 - clCamActonLanding__dtor_delete_009BC58C
// symbol-map: class clCamActonLanding, confirmed, thiscall, 8 args
// vtable slot 1 of clCamActonLanding (RTTI vftable 0x9bc58c)
// @lift 0061C9A0
// @this ecx
// @branches 2
// @indirect 0
// @calls 0040FA40
uint32_t clCamActonLanding__dtor_delete_009BC58C(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1)
{
    uint32_t fpu_top = guest_undefined();
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t fpu_sw;
    uint32_t t17;
    uint32_t t18;
    uint32_t r19;
    uint32_t v_m5_unk = guest_undefined();
    uint32_t t20;
    uint32_t v_m5;
    uint32_t v_m14;
    uint32_t v_m10;
    uint32_t v_mC;
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp4;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    _ft0 = fpu_top;
    _fp0 = a1;
    _fp0 = _fp0 + field<uint32_t>(self, 0x4);
    v_m5 = 0;
    a1 = _fp0;
    _fp1 = _fp0;
    field<uint32_t>(self, 0x4) = f2u(_fp1);
    if (field<uint32_t>(self, 0x8) == 0) {
        _fp0 = g_00A178B0;
        field<uint32_t>(self, 0x8) = 1;
        field<uint32_t>(self, 0x10) = f2u(_fp0);
    }
    _ft0 = _ft0 + 7 & 7;
    _fp4 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp0 = field<uint32_t>(self, 0xc);
    _fp0 = _fp0 * g_00A18010;
    a1 = _fp0;
    _fp1 = _fp0;
    _fp1 = _fp1 + field<uint32_t>(self, 0x10);
    a1 = _fp1;
    _fp2 = _fp1;
    field<uint32_t>(self, 0x10) = f2u(_fp2);
    _fp2 = _fp2 + field<uint32_t>(self, 0xc);
    field<uint32_t>(self, 0xc) = f2u(_fp2);
    _fp3 = field<uint32_t>(self, 0x10);
    _fp3 = _fp3 * g_00A18008;
    field<uint32_t>(self, 0x10) = f2u(_fp3);
    fpu_sw = fcompare(_fp4, g_00A17840);
    if (((uint8_t)((in_eax & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
        v_m5 = 1;
    }
    t17 = field<uint32_t>(a0, 0x14);
    t18 = field<uint32_t>(a0, 0x18);
    v_m14 = field<uint32_t>(a0, 0x10);
    v_m10 = t17;
    v_mC = t18;
    r19 = sub_0040FA40(t17);
    _ft0 = _ft0 + 1 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp1 = field<uint32_t>(self, 0xc);
    _fp1 = _fp1 * field<uint32_t>(a0, 0x10);
    _fp1 = _fp1 + field<uint32_t>(a0, 0x30);
    t20 = r19 & 0xFFFFFF00 | v_m5_unk & 0xFF;
    field<uint32_t>(a0, 0x30) = f2u(_fp1);
    _fp2 = field<uint32_t>(self, 0xc);
    _fp2 = _fp2 * t17;
    _fp2 = _fp2 + field<uint32_t>(a0, 0x34);
    field<uint32_t>(a0, 0x34) = f2u(_fp2);
    _fp3 = field<uint32_t>(self, 0xc);
    _fp3 = _fp3 * t18;
    _fp3 = _fp3 + field<uint32_t>(a0, 0x38);
    field<uint32_t>(a0, 0x38) = f2u(_fp3);
    return t20;
}
// 0x0061E9C0 - clCamActonLanding__vtable_init_0061E9C0
// symbol-map: class clCamActonLanding, confirmed, stdcall, 4 args
// installs the clCamActonLanding vtable 0x9bc58c (constructor/destructor)
// @lift 0061E9C0
// @branches 6
// @indirect 1
// @calls 00830CA0
uint32_t sub_0061E9C0(uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    uint32_t r11;
    uint32_t eax_unk = guest_undefined();
    uint32_t r12;
    double _fp0;
    (void)a2;
    (void)a0;
    if (field<uint32_t>(in_esi, 0x1ec) != 0) {
        invoke(field<uint32_t>(in_esi, 0x1ec), 1);
        field<uint32_t>(in_esi, 0x1ec) = 0;
    }
    if (field<uint8_t>(in_esi, 0x2c5) == 0) {
        if (field<uint8_t>(in_esi, 0x2c5) != 0) {
            if (field<uint8_t>(in_esi, 0x2c5) != 0) goto L_0061EA56;
            r11 = sub_00830CA0(0x14);
            if (r11 == 0) goto L_0061EA4E;
            _fp0 = 0.0;
            gmem<uint32_t>(eax_unk) = 0x9BC58C;
            field<uint32_t>(eax_unk, 0x4) = f2u(_fp0);
            field<uint32_t>(eax_unk, 0x8) = 0;
            field<uint32_t>(eax_unk, 0xc) = f2u(_fp0);
            field<uint32_t>(eax_unk, 0x10) = f2u(_fp0);
            field<uint32_t>(in_esi, 0x1ec) = eax_unk;
    return guest_undefined();
        }
        r12 = sub_00830CA0(0x10);
        if (r12 != 0) {
            _fp0 = 0.0;
            gmem<uint32_t>(eax_unk) = 0x9BC580;
            field<uint32_t>(eax_unk, 0x4) = f2u(_fp0);
            field<uint32_t>(eax_unk, 0x8) = 0;
            field<uint32_t>(eax_unk, 0xc) = f2u(_fp0);
            field<uint32_t>(in_esi, 0x1ec) = eax_unk;
    return guest_undefined();
        }
        field<uint32_t>(in_esi, 0x1ec) = 0;
    }
    return guest_undefined();
    L_0061EA4E:;
    L_0061EA56:;
}
// 0x0065E110 - clCamActonLanding__vtable_init_0065E110
// symbol-map: class clCamActonLanding, confirmed, thiscall, 4 args
// installs the clCamActonLanding vtable 0x9bc58c (constructor/destructor)
// @lift 0065E110
// @this ecx
// @branches 13
// @indirect 4
// @calls 00657A70, 00668DA0, 0040FA40, 00874130, 0076AA20, 008F1A20, 00830CA0, 008C68A1
uint32_t sub_0065E110(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_after_call36 = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t t63;
    uint32_t t61;
    uint32_t t62;
    uint32_t fpu_top = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0;
    uint32_t esp_after_call40 = guest_undefined();
    uint32_t __pf__ = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t esp_after_call41 = guest_undefined();
    uint32_t fpu_sw;
    uint32_t esp_after_call44 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t r72;
    uint32_t t73;
    uint32_t t70;
    uint32_t esp_after_call45 = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t r76;
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp4;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x42C + 0x428) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x42C;
    gmem<uint32_t>(esp_after_call36 + -12 + 0x1C) = self;
    if (g_00EAEF1F != 0) {
        if (field<uint8_t>(self, 0x348) == 0) goto L_0065E30F;
    }
    sub_00657A70(self, self);
    if (a0 == 0) {
        if (eax_unk != 3) {
            if (eax_unk - 1 != 0) {
                if (eax_unk != 3) {
                    goto L_0065E18B;
                }
                goto L_0065E18B;
            }
            goto L_0065E189;
        }
    } else {
        if (eax_unk != 3) {
            goto L_0065E189;
        }
    }
    L_0065E18B:;
    sub_00668DA0();
    if (field<uint8_t>(self, 0x348) != 0) {
        t61 = field<uint32_t>(field<uint32_t>(self, 0xcc), 0x748);
        t62 = field<uint32_t>(field<uint32_t>(self, 0xcc), 0x740);
        t63 = field<uint32_t>(field<uint32_t>(self, 0xcc), 0x744);
        field<uint32_t>(esp_unk, 0x10) = field<uint32_t>(field<uint32_t>(self, 0xcc), 0x740);
        field<uint32_t>(esp_unk, 0x14) = t63;
        field<uint32_t>(esp_unk, 0x18) = t61;
        sub_0040FA40(t62);
        _ft0 = fpu_top;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        sub_00874130();
        _fp0 = gmem<uint32_t>(esp_after_call40 + 0x14);
        _fp0 = _fp0 * gmem<uint32_t>(esp_after_call40 + 0x28);
        _fp1 = gmem<uint32_t>(esp_after_call40 + 0x24);
        _fp1 = _fp1 * gmem<uint32_t>(esp_after_call40 + 0x10);
        _fp0 = _fp0 + _fp1;
        _fp2 = gmem<uint32_t>(esp_after_call40 + 0x18);
        _fp2 = _fp2 * gmem<uint32_t>(esp_after_call40 + 0x2C);
        _fp0 = _fp0 + _fp2;
        gmem<uint32_t>(esp_after_call40 + 12) = f2u(_fp0);
        _fp3 = gmem<uint32_t>(esp_after_call40 + 12);
        _fp4 = _fp3;
        fpu_sw = fcompare(_fp4, _fp3);
        if (__pf__) {
            sprintf(esp_after_call0 + -8 + 0x38, esp_after_call0 + -8 + 0x38, 0xA102E0, 0x9BE4A0, 0x237C);
            MessageBoxA(0, esp_after_call41 + -8 + 0x38, 0xA10334, 0x41000);
        }
        _fp0 = field<uint32_t>(esp_unk, 0xc);
        fpu_sw = fcompare(_fp0, g_00A176A0);
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
            _ft0 = _ft0 + 1 & 7;
            _fp0 = 1.0;
        } else {
            _ft0 = _ft0 + 1 & 7;
            _fp0 = g_00992668;
        }
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(esp_unk, 0xc) = f2u(_fp0);
        t70 = field<uint8_t>(g_00EAEF50, 0x2f8);
        gmem<uint32_t>(esp_after_call0 + -4 + 0x24) = field<uint8_t>(g_00EAEF50, 0x2f9);
        sub_0076AA20(g_00EAEF50, field<uint8_t>(g_00EAEF50, 0x2f8));
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp0 = _fp0 * g_00A17738;
        r72 = sub_008F1A20();
        _fp0 = gmem<uint32_t>(esp_after_call44 + 12);
        t73 = ecx_clobber & 0xFFFFFF00 | gmem<uint8_t>(esp_after_call44 + 0x20) & 0xFF;
        field<uint32_t>(g_00EAEEA8, 0xa0) = f2u(_fp0);
        field<uint32_t>(g_00EAEEA8, 0xac) = r72;
        field<uint8_t>(g_00EAEEA8, 0x51) = (uint8_t)t73;
        field<uint8_t>(g_00EAEEA8, 0x50) = (uint8_t)t70;
        invoke(gmem<uint32_t>(t70 * 4 + 0xA79B28), g_00EAEEA8 + 0x50);
        if (gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(esp_after_call45 + 0x1C) + 0xD4)) + 0x1EC) != 0) {
            invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk)), 1);
            field<uint32_t>(esi_unk, 0x1ec) = 0;
        }
        if (field<uint8_t>(esi_unk, 0x2c5) != 0) goto L_0065E30F;
        r76 = sub_00830CA0(0x14);
        if (r76 == 0) {
            _fp0 = 0.0;
            gmem<uint32_t>(eax_unk) = 0x9BC58C;
            field<uint32_t>(eax_unk, 0x4) = f2u(_fp0);
            field<uint32_t>(eax_unk, 0x8) = 0;
            field<uint32_t>(eax_unk, 0xc) = f2u(_fp0);
            field<uint32_t>(eax_unk, 0x10) = f2u(_fp0);
        }
        field<uint32_t>(esi_unk, 0x1ec) = eax_unk;
    }
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x434) ^ esp_after_call0 + 12);
    L_0065E189:;
    L_0065E30F:;
}
// 0x00668DA0 - clCamActonLanding__get_field_0x348_00668DA0
// symbol-map: class clCamActonLanding, likely, stdcall, 8 args
// field getter: returns the dword at [edx+0x348]
// @lift 00668DA0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00690760, 006696F0
uint32_t clCamActonLanding__get_field_0x348_00668DA0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t a4, uint32_t a0, uint32_t a1)
{
    uint32_t r7;
    uint32_t ecx_clobber = guest_undefined();
    (void)in_esi;
    (void)a4;
    (void)a0;
    if (g_00EAEE68 != 0) {
        r7 = sub_00690760(self);
        if ((uint8_t)r7 != 0) goto L_00668DE5;
    return sub_006696F0(ecx_clobber & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(in_eax, 0xf8), 0x348) & 0xFF, field<uint32_t>(in_eax, 0xf8), field<uint32_t>(in_eax, 0xf8) + 0x6D8, 0, a1);
    }
    return 0;
    L_00668DE5:;
}
// 0x00846320 - clCamActonLanding__member_00846320
// symbol-map: class clCamActonLanding, likely, cdecl
// member of clCamActonLanding inferred from its field signature (no role recovered)
// @lift 00846320
// @branches 6
// @indirect 6
// @calls 0083AFA0
uint32_t clCamActonLanding__member_00846320(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t esi_unk = guest_undefined();
    sub_0083AFA0(in_edi, in_esi);
    if (g_00A5C33F != 0) {
        EnterCriticalSection(0xEABAAC);
    }
    field<uint8_t>(esi_unk, 0x2f7) = 0;
    if (g_00A5C33F != 0) {
        LeaveCriticalSection(0xEABAAC);
    }
    sub_0083AFA0();
    if (g_00A5C33F != 0) {
        EnterCriticalSection(0xEABAAC);
    }
    field<uint8_t>(esi_unk, 0x2f8) = 0;
    if (g_00A5C33F != 0) {
        LeaveCriticalSection(0xEABAAC);
    }
    sub_0083AFA0();
    if (g_00A5C33F != 0) {
        EnterCriticalSection(0xEABAAC);
    }
    field<uint8_t>(esi_unk, 0x2f9) = 0;
    if (g_00A5C33F != 0) {
        LeaveCriticalSection(0xEABAAC);
    }
    return guest_undefined();
}
    }
}
