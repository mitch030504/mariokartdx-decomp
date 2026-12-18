// ---------------------------------------------------------------------------
// clRentalKartSelectAnimation.cpp - reconstructed runtime sources, group "clRentalKartSelectAnimation" (17 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clRentalKartSelectAnimation.h"
namespace mkdx {
    namespace ui {
// 0x00779F70 - helper_clRentalKartSelectAnimation_00779F70
// @lift 00779F70
// @this ecx
// @branches 4
// @indirect 0
// @calls 008B2BC6, 007A27E0
uint32_t helper_clRentalKartSelectAnimation_00779F70(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    (void)in_esi;
    (void)in_edi;
    if ((int32_t)(field<uint32_t>(self, 0x4) - gmem<uint32_t>(self)) >> 3 > 0x1FFFFFFE) {
        sub_008B2BC6(self, 0x99C72C);
    }
    if (eax_unk + 1 > (int32_t)(field<uint32_t>(ecx_unk, 0x8) - gmem<uint32_t>(self)) >> 3) {
        if (0x1FFFFFFF - ((int32_t)(field<uint32_t>(ecx_unk, 0x8) - gmem<uint32_t>(self)) >> 3 >> 1) < (int32_t)(field<uint32_t>(ecx_unk, 0x8) - gmem<uint32_t>(self)) >> 3) {
        }
        if (edx_unk >= eax_unk + 1) goto L_00779FB6;
        L_00779FB6:;
        sub_007A27E0(edx_unk);
    }
    return 0;
}
// 0x007AC9D0 - clRentalKartSelectAnimation__helper_007AC9D0
// @lift 007AC9D0
// @this ecx
// @branches 1
// @indirect 0
// @calls 007AC880, 007ACA50, 0047B310
uint32_t sub_007AC9D0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a10, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t v_mE = guest_undefined();
    uint32_t v_mA = guest_undefined();
    uint32_t r39;
    (void)self;
    (void)a4;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a10;
    (void)a5;
    (void)a6;
    (void)a7;
    (void)a8;
    sub_007AC880(a0, in_edi, in_esi, in_ebx);
    if (gmem<uint32_t>(in_eax) != field<uint32_t>(in_eax, 0x4)) {
        memmove(field<uint32_t>(in_eax, 0x4), gmem<uint32_t>(in_eax), field<uint32_t>(in_eax, 0x4), 0);
        field<uint32_t>(in_eax, 0x4) = gmem<uint32_t>(in_eax);
    }
    sub_007ACA50(a0, a0, frame - 12);
    a0 = v_m10;
    sub_0047B310();
    a0 = v_mE;
    r39 = sub_0047B310();
    g_00A785F8 = v_mA;
    return r39;
}
// 0x007ACA50 - clRentalKartSelectAnimation__randomize_007ACA50
// @lift 007ACA50
// @this ecx
// @branches 8
// @indirect 0
uint32_t clRentalKartSelectAnimation__randomize_007ACA50(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    if (gmem<uint32_t>(a0) != field<uint32_t>(a0, 0x4)) {
        do {
        } while (eax_unk + 8 != field<uint32_t>(a0, 0x4));
    }
    field<uint16_t>(a1, 0x6) = (uint16_t)(d0 | 0xFFFFFFFF);
    if (edi_unk != 0) {
        rand();
        if (gmem<uint32_t>(a0) != esi_unk) {
            L_007ACA90:;
            if (edx_unk >= field<uint16_t>(eax_unk, 0x4)) {
                if (eax_unk + 8 != esi_unk) goto L_007ACA90;
                return a1;
            }
            a1 = gmem<uint32_t>(eax_unk);
            field<uint32_t>(a1, 0x4) = field<uint32_t>(eax_unk, 0x4);
            if (eax_unk + 8 != field<uint32_t>(a0, 0x4)) {
                do {
                    ecx_unk = gmem<uint32_t>(eax_unk);
                    field<uint32_t>(ecx_unk, 0x4) = field<uint32_t>(eax_unk, 0x4);
                } while (eax_unk + 8 != edx_unk);
            }
            field<uint32_t>(a0, 0x4) += 0xFFFFFFF8;
        }
    }
    return 0;
}
// 0x007ACC40 - clRentalKartSelectAnimation__dtor_delete_009FAD54
// @lift 007ACC40
// @this ecx
// @branches 1
// @indirect 0
// @calls 007ACC70
uint32_t clRentalKartSelectAnimation__dtor_delete_009FAD54(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007ACC70(self, guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007ACC70 - clRentalKartSelectAnimation__vtable_init_007ACC70
// @lift 007ACC70
// @this ecx
// @branches 2
// @indirect 0
// @calls 0060D900, 00402CD0
uint32_t sub_007ACC70(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a5, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t _ct;
    uint32_t ebp_unk = guest_undefined();
    uint32_t r24;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    (void)a5;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0x9FAD54;
    v_m8 = 0;
    if (field<uint32_t>(a0, 0xb0) != 0) {
        _ct = field<uint32_t>(a0, 0xb0);
        invoke(_ct, 1);
        field<uint32_t>(a0, 0xb0) = 0;
    }
    if (field<uint32_t>(g_00EAEE6C, 0x14) != 0) {
        field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xec3) = 1;
    }
    _ct = gmem<uint32_t>(gmem<uint32_t>(a0 + 12 + 0x58) + 0x14);
    invoke(_ct, gmem<uint32_t>((field<uint32_t>(a0, 0x8c) * 8 - field<uint32_t>(a0, 0x8c)) * 4 + 0xA9C7B0), 0);
    _ct = gmem<uint32_t>(gmem<uint32_t>(a0 + 12 + 0x58) + 0x14);
    invoke(_ct, gmem<uint32_t>((field<uint32_t>(a0, 0x8c) * 8 - field<uint32_t>(a0, 0x8c)) * 4 + 0xA9C7B4), 2);
    _ct = gmem<uint32_t>(gmem<uint32_t>(a0 + 12 + 0x58) + 0x14);
    invoke(_ct, gmem<uint32_t>((field<uint32_t>(a0, 0x8c) * 8 - field<uint32_t>(a0, 0x8c)) * 4 + 0xA9C7C0), 0);
    _ct = gmem<uint32_t>(gmem<uint32_t>(a0 + 12 + 0x58) + 0x14);
    invoke(_ct, gmem<uint32_t>((field<uint32_t>(a0, 0x8c) * 8 - field<uint32_t>(a0, 0x8c)) * 4 + 0xA9C7C4), 0);
    a0 = 0x9DAB14;
    field<uint32_t>(ebp_unk, 0xfffffffc) = 1;
    sub_0060D900(a0 + 0x84);
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    r24 = sub_00402CD0(a0 + 12);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r24;
}
// 0x007ACDA0 - clRentalKartSelectAnimation__vslot5_009FAD54
// @lift 007ACDA0
// @this ecx
// @branches 19
// @indirect 0
// @calls 007AC9D0, 008C6F7E, 00433F80, 007A2E00, 008494D0, 008C68A1
uint32_t clRentalKartSelectAnimation__vslot5_009FAD54(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t esp_after_call38 = guest_undefined();
    uint32_t esp_after_call39 = guest_undefined();
    uint32_t t105;
    uint32_t t106;
    uint32_t esp_after_call40 = guest_undefined();
    uint32_t esp_after_call41 = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t r112;
    uint32_t esp_after_call42 = guest_undefined();
    uint32_t edx_clobber = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t _ct;
    uint32_t ecx_clobber = guest_undefined();
    uint32_t esp_after_call43 = guest_undefined();
    uint32_t t116;
    uint32_t t117;
    uint32_t edi_unk = guest_undefined();
    uint32_t esp_after_call37 = guest_undefined();
    uint32_t phi2;
    uint32_t t121;
    uint32_t r124;
    uint32_t esp_after_call46 = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t t127;
    uint32_t t125;
    uint32_t t126;
    uint32_t t128;
    uint32_t t129;
    uint32_t esp_after_call47 = guest_undefined();
    uint32_t t132;
    uint32_t esp_after_call49 = guest_undefined();
    uint32_t g_exceptionList;
    double _fp0 = guest_undefined();
    double _fp1 = guest_undefined();
    gmem<uint32_t>(esp_after_call38 + -12 - 0xC8 + 0xC0) = g_00A57ABC ^ esp_after_call38 + -12 - 0xC8;
    g_exceptionList = esp_after_call38 + -16 + 0xD8;
    gmem<uint32_t>(esp_after_call38 + -16 + 0x18) = self;
    gmem<uint32_t>(esp_after_call38 + -16 + 0x1C) = 0;
    gmem<uint32_t>(esp_after_call38 + -16 + 0x20) = 0;
    gmem<uint32_t>(esp_after_call38 + -16 + 0x24) = 0;
    gmem<uint32_t>(esp_after_call38 + -16 + 0xE0) = 0;
    gmem<uint32_t>(esp_after_call38 + -16 + 0x2C) = 0;
    gmem<uint32_t>(esp_after_call38 + -16 + 0x30) = 0;
    gmem<uint32_t>(esp_after_call38 + -16 + 0x34) = 0;
    gmem<uint8_t>(esp_after_call38 + -20 + 0xE4) = 1;
    sub_007AC9D0(guest_undefined(), self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), esp_after_call38 + -16 + 0x2C, g_00A57ABC ^ esp_after_call38 + -12, in_edi, in_esi, in_ebx, g_exceptionList, 0x90D851, 0xFFFFFFFF, a2);
    t105 = gmem<uint32_t>(esp_after_call39 + 0x1C);
    t106 = gmem<uint32_t>(gmem<uint32_t>(esp_after_call39 + 0x1C));
    field<uint32_t>(self, 0x94) = gmem<uint32_t>(gmem<uint32_t>(esp_after_call39 + 0x1C));
    field<uint32_t>(self, 0x98) = 0;
    field<uint32_t>(self, 0x9c) = field<uint32_t>(t105, 0x4);
    gmem<uint32_t>(esp_after_call39 + -12 + 0x64) = 0;
    gmem<uint32_t>(esp_after_call39 + -12 + 0x68) = 0;
    gmem<uint32_t>(esp_after_call39 + -12 + 0x48) = 0;
    gmem<uint32_t>(esp_after_call39 + -12 + 0x4C) = 0;
    gmem<uint32_t>(esp_after_call39 + -12 + 0x50) = 0;
    gmem<uint8_t>(esp_after_call39 + -12 + 0x58) = 0;
    gmem<uint32_t>(esp_after_call39 + -12 + 0x5C) = 0;
    gmem<uint32_t>(esp_after_call39 + -12 + 0x60) = 0;
    gmem<uint32_t>(esp_after_call39 + -12 + 0x70) = 0;
    gmem<uint32_t>(esp_after_call39 + -12 + 0xA4) = 0;
    gmem<uint32_t>(esp_after_call39 + -12 + 0xA8) = 0;
    sub_008C6F7E(t106, esp_after_call39 + -4 + 0x6C, 0, 0x30);
    gmem<uint8_t>(esp_after_call40 + 12 + 0xE0) = 2;
    sub_00433F80(0x9A4664);
    if (gmem<uint32_t>(esp_after_call41 + 0x98) != 0) {
        field<uint32_t>(esp_unk, 0x10) = 0;
    } else {
        field<uint32_t>(esp_unk, 0x10) = eax_unk + 0x30;
    }
    field<uint32_t>(esp_unk, 0x14) = 3;
    do {
        L_007ACEBB:;
        if (gmem<uint32_t>(field<uint32_t>(esp_unk, 0x10) + ecx_unk * 4) == 0) goto L_007ACEC9;
        L_007ACEC9:;
        if (eax_unk == esi_unk) {
            if (ecx_unk + 1 < 0x1D) goto L_007ACEBB;
        } else {
            edx_unk = gmem<uint32_t>(field<uint32_t>(esp_unk, 0x10) + ecx_unk * 4);
        }
        --field<uint32_t>(esp_unk, 0x14);
    } while (field<uint32_t>(esp_unk, 0x14) != 1);
    field<uint32_t>(esp_unk, 0xa8) = 0;
    field<uint32_t>(esp_unk, 0xac) = 0;
    field<uint32_t>(esp_unk, 0xa4) = 0;
    field<uint32_t>(esp_unk, 0x10) = 0;
    field<uint32_t>(esp_unk, 0x14) = self + 0x94;
    do {
        if (gmem<uint32_t>(eax_unk) == 0) {
            r112 = sub_007A2E00(g_00EB8FE0, g_00EB8F98);
            gmem<uint32_t>(esp_after_call42 + edx_clobber * 4 + 0xA4) = r112;
            goto L_007ACFAD;
        }
        sprintf_s(esp_after_call0 + -8 + 0xB8, esp_after_call0 + -8 + 0xB8, 0x20, 0x9FAD3C, eax_unk - 1);
        if ((uint8_t)(ecx_clobber & 0xFFFFFF00 | gmem<uint8_t>(esp_after_call43 + 0xC0) & 0xFF) != 0) {
            do {
            } while ((uint8_t)(((uint8_t)ecx_unk ^ eax_unk) & 0xFF & 0xFFFFFF00 | field<uint8_t>(edx_unk, 0x1) & 0xFF) != 0);
        }
        if (field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0xb0), 0x2c), 0x4) <= 0) goto L_007ACFAD;
        L_007ACF94:;
        if (gmem<uint32_t>(esi_unk) != ~eax_unk) {
            if (ecx_unk + 1 < field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0xb0), 0x2c), 0x4)) goto L_007ACF94;
            goto L_007ACFAD;
        }
        gmem<uint32_t>(esp_unk + field<uint32_t>(esp_unk, 0x10) * 4 + 0xA4) = ecx_unk;
        L_007ACFAD:;
        t116 = field<uint32_t>(esp_unk, 0x14) + 4;
        t117 = field<uint32_t>(esp_unk, 0x10) + 1;
        ++field<uint32_t>(esp_unk, 0x10);
        field<uint32_t>(esp_unk, 0x14) = t116;
    } while (t117 < 3);
    L_007ACFD2:;
    if (gmem<uint32_t>(ecx_unk) != 0) {
        if (eax_unk + 1 < 3) goto L_007ACFD2;
        field<uint16_t>(self, 0xac) = 0;
        goto L_007AD006;
    }
    field<uint32_t>(self, 0x8c) = eax_unk;
    field<uint16_t>(self, 0xac) = 0;
    goto L_007AD006;
    do {
        L_007AD006:;
        if (esi_unk != 0) {
            _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x64), 0x14);
            invoke(_ct, g_00A9C7BC, 0);
            phi2 = esp_after_call37;
        } else {
            if (esi_unk == 2) {
            }
            invoke(_ct);
            phi2 = esp_after_call38;
        }
        field<uint32_t>(phi2, 0xb4) = _fp0;
        field<uint32_t>(phi2, 0xb8) = _fp0;
        t121 = field<uint32_t>(edi_unk, 0x14);
        field<uint32_t>(phi2, 0xbc) = _fp1;
        field<uint32_t>(phi2, 0xc0) = _fp1;
        if (field<uint32_t>(t121, 0x70) != 0) {
            _ct = gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 0x24);
            r124 = invoke(_ct, edx_unk);
            t125 = field<uint32_t>(edi_unk, 0x1c) + (r124 + r124 * 4) * 4;
            t126 = gmem<uint32_t>(esp_after_call46 + 0xB8);
            t127 = gmem<uint32_t>(esp_after_call46 + 0xB4);
            gmem<uint32_t>(field<uint32_t>(edi_unk, 0x1c) + (r124 + r124 * 4) * 4) = ebx_unk;
            field<uint32_t>(t125, 0x4) = t127;
            t128 = gmem<uint32_t>(esp_after_call46 + 0xBC);
            field<uint32_t>(t125, 0x8) = t126;
            t129 = gmem<uint32_t>(esp_after_call46 + 0xC0);
            field<uint32_t>(t125, 0xc) = t128;
            field<uint32_t>(t125, 0x10) = t129;
        }
    } while ((int32_t)(esi_unk + 1) < 3);
    sub_008494D0();
    if (gmem<uint32_t>(esp_after_call47 + 0x2C) != 0) {
        --g_00EAF02C;
        free(eax_unk);
    }
    t132 = field<uint32_t>(esp_unk, 0x1c);
    --g_00EAF02C;
    free(t132);
    g_exceptionList = gmem<uint32_t>(esp_after_call49 + 4 + 0xD8);
    return sub_008C68A1(gmem<uint32_t>(esp_after_call49 + 16 + 0xC0) ^ esp_after_call49 + 16);
}
// 0x007AD150 - clRentalKartSelectAnimation__vslot6_009FAD54
// @lift 007AD150
// @this ecx
// @branches 8
// @indirect 0
uint32_t clRentalKartSelectAnimation__vslot6_009FAD54(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t edi_unk = guest_undefined();
    uint32_t r13;
    uint32_t eax_unk = guest_undefined();
    uint32_t r14;
    uint32_t r15;
    uint32_t r16;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    do {
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x20);
        r13 = invoke(_ct, field<uint32_t>(edi_unk, 0xfffffffc));
        if ((uint8_t)r13 != 2) {
            if ((uint8_t)eax_unk != 4) goto L_007AD1C1;
        }
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x18);
        r14 = invoke(_ct, gmem<uint32_t>(edi_unk));
        if (r14 != 2) goto L_007AD19A;
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x20);
        r15 = invoke(_ct, gmem<uint32_t>(edi_unk));
        if ((uint8_t)r15 != 2) {
            if ((uint8_t)eax_unk != 4) goto L_007AD1C1;
        }
    } while ((int32_t)(edi_unk + 0x1C) < 0xA9C808);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x20);
    r16 = invoke(_ct, 0x807D37B);
    if ((uint8_t)r16 != 2) {
        if ((uint8_t)eax_unk != 4) goto L_007AD1C1;
    }
    return eax_unk & 0xFFFFFF00 | 1;
    L_007AD1C1:;
    return eax_unk & 0xFFFFFF00;
    L_007AD19A:;
}
// 0x007AD1D0 - clRentalKartSelectAnimation__vslot7_009FAD54
// @lift 007AD1D0
// @this ecx
// @branches 0
// @indirect 0
uint32_t clRentalKartSelectAnimation__vslot7_009FAD54(uint32_t self)
{
    return gmem<uint32_t>(self + field<uint32_t>(self, 0x8c) * 4 + 0x94);
}
// 0x007AD1E0 - clRentalKartSelectAnimation__vslot8_009FAD54
// @lift 007AD1E0
// @this ecx
// @branches 0
// @indirect 0
uint32_t clRentalKartSelectAnimation__vslot8_009FAD54(uint32_t self)
{
    return gmem<uint32_t>(self + field<uint32_t>(self, 0x8c) * 4 + 0xA0);
}
// 0x007AD1F0 - clRentalKartSelectAnimation__vslot9_009FAD54
// @lift 007AD1F0
// @this ecx
// @branches 15
// @indirect 0
// @calls 007B65C0, 007FB200, 007BDCF0, 007B6520, 00786DF0
uint32_t clRentalKartSelectAnimation__vslot9_009FAD54(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t esi_unk = guest_undefined();
    uint32_t edx_clobber = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t r34 = guest_undefined();
    uint32_t t40;
    uint32_t r35 = guest_undefined();
    uint32_t r42;
    uint32_t r43;
    uint32_t r36 = guest_undefined();
    uint32_t phi1;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    field<uint8_t>(self, 0xad) = 1;
    do {
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>(esi_unk), 1);
    } while ((int32_t)(esi_unk + 0x1C) < 0xA9C804);
    if (g_00EAEE58 != 0) {
    }
    if (field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x10a0) == (edx_clobber | 0xFFFFFFFF)) goto L_007AD24B;
    if (ecx_unk != 0x30) {
        sub_007B65C0();
        phi1 = r34;
        goto L_007AD2AB;
    }
    if (field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xeb4) != (edx_clobber | 0xFFFFFFFF)) {
        t40 = field<uint32_t>(g_00EAEE6C, 0x14);
        field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x470) = field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xeb4);
        field<uint32_t>(t40, 0xeb4) = edx_clobber | 0xFFFFFFFF;
        goto L_007AD2B1;
    }
    if (g_00EAEE58 == 0) goto L_007AD292;
    if (field<uint32_t>(g_00EAEE58, 0x3c) == 0x13) {
        sub_007FB200(field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xeb4));
        phi1 = r35;
        goto L_007AD2AB;
    }
    if (g_00EAEE58 == 0) goto L_007AD292;
    if (field<uint32_t>(g_00EAEE58, 0x3c) == 4) goto L_007AD2B1;
    if (g_00EAEE58 == 0) goto L_007AD292;
    if (field<uint32_t>(g_00EAEE58, 0x3c) == 6) goto L_007AD2B1;
    if (g_00EAEE58 != 0) {
        if (field<uint32_t>(g_00EAEE58, 0x3c) == 5) goto L_007AD2B1;
    }
    r42 = sub_007BDCF0(field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xeb4));
    if (r42 == 0x39) goto L_007AD2B1;
    r43 = sub_007BDCF0();
    if (r43 == 3) goto L_007AD2B1;
    sub_007B6520();
    phi1 = r36;
    L_007AD2AB:;
    field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x470) = phi1;
    L_007AD2B1:;
    sub_00786DF0(1);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    return invoke(_ct, 0x807D37B, 1);
    L_007AD24B:;
    L_007AD292:;
}
// 0x007AD2E0 - clRentalKartSelectAnimation__vslot10_009FAD54
// @lift 007AD2E0
// @this ecx
// @branches 2
// @indirect 0
uint32_t clRentalKartSelectAnimation__vslot10_009FAD54(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t ebx_unk = guest_undefined();
    uint32_t _ct;
    uint32_t eax_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t v_m8;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    v_m8 = self;
    goto L_007AD303;
    do {
        L_007AD303:;
        if (ebx_unk == field<uint32_t>(self, 0x8c)) {
        }
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, eax_unk);
    } while ((int32_t)(esi_unk + 0x1C) < 0xA9C804);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    return invoke(_ct, 0x807D37B, 2);
}
// 0x007AD350 - clRentalKartSelectAnimation__vslot12_009FAD54
// @lift 007AD350
// @this ecx
// @branches 2
// @indirect 0
// @calls 004B75D0
uint32_t clRentalKartSelectAnimation__vslot12_009FAD54(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t t42;
    (void)in_ebx;
    (void)in_edi;
    if (field<uint32_t>(self, 0x8c) == 0) goto L_007AD4BB;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((field<uint32_t>(self, 0x8c) * 8 - field<uint32_t>(self, 0x8c)) * 4 + 0xA9C7B0), 2, in_esi);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((field<uint32_t>(self, 0x8c) * 8 - field<uint32_t>(self, 0x8c)) * 4 + 0xA9C7B8), 1);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((field<uint32_t>(self, 0x8c) * 8 - field<uint32_t>(self, 0x8c)) * 4 + 0xA9C7B4), 0);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((field<uint32_t>(self, 0x8c) * 8 - field<uint32_t>(self, 0x8c)) * 4 + 0xA9C7C0), 0);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((field<uint32_t>(self, 0x8c) * 8 - field<uint32_t>(self, 0x8c)) * 4 + 0xA9C7C4), 0);
    t42 = (field<uint32_t>(self, 0x8c) - 1) * 8 - (field<uint32_t>(self, 0x8c) - 1);
    --field<uint32_t>(self, 0x8c);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>(t42 * 4 + 0xA9C7B0), 0);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((field<uint32_t>(self, 0x8c) * 8 - field<uint32_t>(self, 0x8c)) * 4 + 0xA9C7B4), 1);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((field<uint32_t>(self, 0x8c) * 8 - field<uint32_t>(self, 0x8c)) * 4 + 0xA9C7C0), 1);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((field<uint32_t>(self, 0x8c) * 8 - field<uint32_t>(self, 0x8c)) * 4 + 0xA9C7C4), 1);
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x8c));
    }
    return 0;
    L_007AD4BB:;
}
// 0x007AD4C0 - clRentalKartSelectAnimation__vslot13_009FAD54
// @lift 007AD4C0
// @this ecx
// @branches 2
// @indirect 0
// @calls 004B75D0
uint32_t clRentalKartSelectAnimation__vslot13_009FAD54(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t t42;
    (void)in_ebx;
    (void)in_edi;
    if (field<uint32_t>(self, 0x8c) == 2) goto L_007AD62C;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((field<uint32_t>(self, 0x8c) * 8 - field<uint32_t>(self, 0x8c)) * 4 + 0xA9C7B0), 2, in_esi);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((field<uint32_t>(self, 0x8c) * 8 - field<uint32_t>(self, 0x8c)) * 4 + 0xA9C7B8), 1);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((field<uint32_t>(self, 0x8c) * 8 - field<uint32_t>(self, 0x8c)) * 4 + 0xA9C7B4), 0);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((field<uint32_t>(self, 0x8c) * 8 - field<uint32_t>(self, 0x8c)) * 4 + 0xA9C7C0), 0);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((field<uint32_t>(self, 0x8c) * 8 - field<uint32_t>(self, 0x8c)) * 4 + 0xA9C7C4), 0);
    t42 = (field<uint32_t>(self, 0x8c) + 1) * 8 - (field<uint32_t>(self, 0x8c) + 1);
    ++field<uint32_t>(self, 0x8c);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>(t42 * 4 + 0xA9C7B0), 0);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((field<uint32_t>(self, 0x8c) * 8 - field<uint32_t>(self, 0x8c)) * 4 + 0xA9C7B4), 1);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((field<uint32_t>(self, 0x8c) * 8 - field<uint32_t>(self, 0x8c)) * 4 + 0xA9C7C0), 1);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((field<uint32_t>(self, 0x8c) * 8 - field<uint32_t>(self, 0x8c)) * 4 + 0xA9C7C4), 1);
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x8c));
    }
    return 0;
    L_007AD62C:;
}
// 0x007AD630 - clRentalKartSelectAnimation__vslot15_009FAD54
// @lift 007AD630
// @this ecx
// @branches 1
// @indirect 0
// @calls 004B75D0
uint32_t clRentalKartSelectAnimation__vslot15_009FAD54(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((field<uint32_t>(self, 0x8c) * 8 - field<uint32_t>(self, 0x8c)) * 4 + 0xA9C7B0), 0, in_edi, in_esi);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((field<uint32_t>(self, 0x8c) * 8 - field<uint32_t>(self, 0x8c)) * 4 + 0xA9C7B4), 2);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((field<uint32_t>(self, 0x8c) * 8 - field<uint32_t>(self, 0x8c)) * 4 + 0xA9C7C0), 0);
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, gmem<uint32_t>((field<uint32_t>(self, 0x8c) * 8 - field<uint32_t>(self, 0x8c)) * 4 + 0xA9C7C4), 0);
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x90));
    }
    return 0;
}
// 0x007AD6F0 - clRentalKartSelectAnimation__dtor_009FAD54
// @lift 007AD6F0
// @this ecx
// @branches 5
// @indirect 0
uint32_t clRentalKartSelectAnimation__dtor_009FAD54(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t r19;
    uint32_t t24;
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    double _fp0;
    (void)in_edi;
    if (field<uint8_t>(self, 0x80) == 0) goto L_007AD80E;
    if (field<uint8_t>(self, 0xac) != 0) goto L_007AD80E;
    if (field<uint8_t>(self, 0xad) == 0) goto L_007AD80E;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x18);
    r19 = invoke(_ct);
    if ((uint8_t)r19 != 0) {
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((field<uint32_t>(self, 0x8c) * 8 - field<uint32_t>(self, 0x8c)) * 4 + 0xA9C7B0), 0, in_esi, in_ebx);
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((field<uint32_t>(self, 0x8c) * 8 - field<uint32_t>(self, 0x8c)) * 4 + 0xA9C7B4), 1);
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((field<uint32_t>(self, 0x8c) * 8 - field<uint32_t>(self, 0x8c)) * 4 + 0xA9C7C0), 1);
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, gmem<uint32_t>((field<uint32_t>(self, 0x8c) * 8 - field<uint32_t>(self, 0x8c)) * 4 + 0xA9C7C4), 1);
        t24 = field<uint32_t>(g_00EAEE6C, 0x14);
        field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xec2) = 1;
        field<uint8_t>(t24, 0xebd) = 1;
        if (field<uint8_t>(t24, 0x481) != 0) {
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            field<uint8_t>(eax_unk, 0x481) = 0;
            field<uint32_t>(self, 0x4) = _fp0;
            field<uint8_t>(self, 0x8) = 1;
            field<uint8_t>(self, 0xac) = 1;
    return 0;
        }
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint8_t>(eax_unk, 0x480) = 1;
        field<uint32_t>(eax_unk, 0x47c) = _fp0;
        field<uint32_t>(self, 0x4) = _fp0;
        field<uint8_t>(self, 0x8) = 1;
        field<uint8_t>(self, 0xac) = 1;
    }
    return 0;
    L_007AD80E:;
}
// 0x007AD810 - clRentalKartSelectAnimation__vslot16_009FAD54
// @lift 007AD810
// @branches 1
// @indirect 0
uint32_t clRentalKartSelectAnimation__vslot16_009FAD54()
{
    if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xec3) == 0) {
    return invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x484), 0x10));
    }
    return 0;
}
// 0x007AD840 - clRentalKartSelectAnimation__vslot17_009FAD54
// @lift 007AD840
// @this ecx
// @branches 8
// @indirect 0
// @calls 007D8720, 00779F70
uint32_t clRentalKartSelectAnimation__vslot17_009FAD54(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a1)
{
    uint32_t esp_after_call15 = guest_undefined();
    uint32_t _ct;
    uint32_t r47;
    uint32_t esp_after_call16 = guest_undefined();
    uint32_t esp_after_call17 = guest_undefined();
    uint32_t r49;
    uint32_t esp_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t t50;
    uint32_t eax_unk = guest_undefined();
    uint32_t t53;
    uint32_t t52;
    uint32_t t58;
    uint32_t t57;
    gmem<uint32_t>(esp_after_call15 + -12 + 0x1C) = 0;
    r47 = invoke(_ct, in_edi, in_esi, in_ebx, a4);
    gmem<uint32_t>(esp_after_call16 + 0x18) = r47;
    sub_007D8720();
    gmem<uint32_t>(esp_after_call17 + 0x10) = self + 0x94;
    gmem<uint32_t>(esp_after_call17 + 0x14) = 3;
    do {
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x1C);
        r49 = invoke(_ct);
        if (r49 != field<uint32_t>(esp_unk, 0x10)) {
            t50 = field<uint32_t>(a1, 0x4);
            field<uint32_t>(esp_unk, 0x18) = esi_unk;
            if (esp_unk + 0x18 >= t50) goto L_007AD8D5;
            if (gmem<uint32_t>(a1) <= esp_unk + 0x18) {
                if (eax_unk == field<uint32_t>(a1, 0x8)) {
                    sub_00779F70(a1);
                }
                if (field<uint32_t>(a1, 0x4) == 0) goto L_007AD8F1;
                t52 = field<uint32_t>(a1, 0x4);
                t53 = gmem<uint32_t>(a1);
                field<uint32_t>(a1, 0x4) = gmem<uint32_t>(gmem<uint32_t>(a1) + esi_unk * 8);
                field<uint32_t>(t52, 0x4) = gmem<uint32_t>(t53 + esi_unk * 8 + 0x4);
                goto L_007AD8F1;
            }
            if (eax_unk == field<uint32_t>(a1, 0x8)) {
                sub_00779F70(a1);
            }
            if (field<uint32_t>(a1, 0x4) != 0) {
                t57 = field<uint32_t>(a1, 0x4);
                t58 = field<uint32_t>(esp_unk, 0x1c);
                field<uint32_t>(a1, 0x4) = esi_unk;
                field<uint32_t>(t57, 0x4) = t58;
            }
            field<uint32_t>(a1, 0x4) += 8;
        }
        field<uint32_t>(esp_unk, 0x10) += 4;
        --field<uint32_t>(esp_unk, 0x14);
    } while (field<uint32_t>(esp_unk, 0x14) - 1 != 0);
    return 0;
    L_007AD8D5:;
    L_007AD8F1:;
}
    }
}
