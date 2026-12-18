// ---------------------------------------------------------------------------
// clTestModeMenuEventMode.cpp - reconstructed runtime sources, group "clTestModeMenuEventMode" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTestModeMenuEventMode.h"
namespace mkdx {
    namespace ui {
// 0x00814860 - clTestModeMenuEventMode__dtor_delete_00A0FF14
// @lift 00814860
// @this ecx
// @branches 0
// @indirect 0
// @calls 00807100, 00807290
uint32_t clTestModeMenuEventMode__dtor_delete_00A0FF14(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _p;
    uint32_t r10;
    sub_00807100(field<uint32_t>(self, 0x4), field<uint32_t>(self, 0x4), in_edi, in_esi);
    _p = 0x4EC4EC4F * field<uint32_t>(g_00EC29C0, 0x4);
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x4) = (int32_t)(((int32_t)(_p >> 0x20) >> 3 >> 0x1F) + ((int32_t)(_p >> 0x20) >> 3) - (((int32_t)(_p >> 0x20) >> 3 >> 0x1F) + ((int32_t)(_p >> 0x20) >> 3) & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1;
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x8) = 2;
    r10 = sub_00807290(0x22E);
    field<uint32_t>(self, 0x10) = 1;
    field<uint32_t>(self, 0x20) = 0;
    field<uint32_t>(self, 0x24) = 3;
    return r10;
}
// 0x008148C0 - clTestModeMenuEventMode__vslot2_00A0FF14
// @lift 008148C0
// @this ecx
// @branches 40
// @indirect 0
// @calls 004B9240, 004B91C0, 00808340, 00807380, 008073B0, 00806BD0, 008C68A1, 00600F20
uint32_t clTestModeMenuEventMode__vslot2_00A0FF14(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_after_call45 = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t t106;
    uint32_t t105;
    uint32_t eax_unk = guest_undefined();
    uint32_t _p = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t t112;
    uint32_t esi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t t115;
    uint32_t t118;
    uint32_t t121;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t125;
    uint32_t ecx_unk = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t __sf__ = guest_undefined();
    uint32_t r128;
    uint32_t esp_after_call55 = guest_undefined();
    uint32_t edx_clobber = guest_undefined();
    uint32_t r133;
    double _fp0 = guest_undefined();
    double _fp1;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x6C + 0x68) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x6C;
    gmem<uint32_t>(esp_after_call45 + -12 + 0x14) = self;
    if (g_00EAEC58 == 0) {
        g_00A5C8F4 = 15;
    }
    field<uint32_t>(esp_unk, 0x10) = 0x1A;
    if (g_00EAEC58 != 0) {
        field<uint32_t>(esp_unk, 0x10) = 15;
    }
    if (g_00EAD0C8 == 0) goto L_00814E22;
    if (field<uint32_t>(g_00EAD0C8, 0x70) == 0) goto L_00814E22;
    if (field<uint8_t>(field<uint32_t>(field<uint32_t>(g_00EAD0C8, 0x70), 0xa0), 0x40) == 0) goto L_00814E22;
    if (field<uint32_t>(field<uint32_t>(g_00EAD0C8, 0x70), 0x94) == 0) goto L_00814E22;
    if (field<uint32_t>(g_00EAD0C8, 0x74) == 0) goto L_00814E22;
    if (field<uint8_t>(field<uint32_t>(field<uint32_t>(g_00EAD0C8, 0x74), 0xa0), 0x40) == 0) goto L_00814E22;
    if (field<uint32_t>(field<uint32_t>(g_00EAD0C8, 0x74), 0x94) == 0) goto L_00814E22;
    t105 = field<uint32_t>(g_00EAD0C8, 0x74) & 0xFFFFFF00 | 1;
    t106 = field<uint32_t>(field<uint32_t>(g_00EAD0C8, 0x74), 0xa0) | 0xFFFFFFFF;
    field<uint32_t>(esp_unk, 0x1c) = field<uint32_t>(field<uint32_t>(g_00EAD0C8, 0x74), 0xa0) | 0xFFFFFFFF;
    field<uint32_t>(esp_unk, 0x20) = t106;
    field<uint32_t>(esp_unk, 0x24) = 8;
    field<uint32_t>(esp_unk, 0x2c) = t106;
    field<uint32_t>(esp_unk, 0x30) = t106;
    field<uint32_t>(esp_unk, 0x34) = 8;
    field<uint8_t>(esp_unk, 0x18) = (uint8_t)t105;
    field<uint8_t>(esp_unk, 0x28) = (uint8_t)t105;
    if (g_00EAD0D0 != (uint8_t)t105) goto L_008149B4;
    L_008149B4:;
    if (field<uint32_t>(self, 0x24) == 3) {
        if (!parity8((uint8_t)(eax_unk >> 8) & 5)) {
            gmem<uint32_t>(esp_unk + (field<uint32_t>(self, 0x10) + field<uint32_t>(self, 0x10)) * 8 + 0x1C) = 0xFFFF0000;
            goto L_008149F4;
        }
        gmem<uint32_t>(esp_unk + (field<uint32_t>(self, 0x10) + field<uint32_t>(self, 0x10)) * 8 + 0x1C) = gmem<uint32_t>(esp_unk + (field<uint32_t>(self, 0x10) + field<uint32_t>(self, 0x10)) * 8 + 0x1C);
        goto L_008149F4;
    }
    if (parity8((uint8_t)(eax_unk >> 8) & 5)) goto L_008149F4;
    L_008149F4:;
    field<uint32_t>(esp_unk, 0x48) = field<uint32_t>(esp_unk, 0x1c);
    field<uint32_t>(esp_unk, 0x54) = _p;
    t112 = field<uint32_t>(esp_unk, 0x2c);
    field<uint32_t>(esp_unk, 0x4c) = 0;
    field<uint32_t>(esp_unk, 0x50) = edi_unk;
    field<uint32_t>(esp_unk, 0x60) = 0;
    field<uint32_t>(esp_unk, 0x38) = 0;
    field<uint32_t>(esp_unk, 0x3c) = 0x22F;
    field<uint32_t>(esp_unk, 0x40) = _p;
    field<uint32_t>(esp_unk, 0x44) = 0x82;
    field<uint32_t>(esp_unk, 0x58) = 0x82;
    field<uint32_t>(esp_unk, 0x5c) = edx_unk;
    field<uint32_t>(esp_unk, 0x64) = 0x232;
    field<uint32_t>(esp_unk, 0x68) = _p;
    field<uint32_t>(esp_unk, 0x6c) = 0x1BA;
    field<uint32_t>(esp_unk, 0x70) = t112;
    do {
        if (field<uint32_t>(edi_unk, 0xfffffff0) != 0) {
            sub_004B9240(field<uint32_t>(edi_unk, 0xfffffff8), esi_unk, eax_unk, field<uint32_t>(edi_unk, 0xfffffff8), field<uint32_t>(edi_unk, 0xfffffffc), 0, 0, gmem<uint32_t>(edi_unk), field<uint32_t>(esp_unk, 0x10), 0);
            goto L_00814AA2;
        }
        if ((int32_t)field<uint32_t>(edi_unk, 0xfffffff4) >= 0) {
            sub_004B91C0(field<uint32_t>(edi_unk, 0xfffffff8), field<uint32_t>(edi_unk, 0xfffffffc), gmem<uint32_t>(edi_unk), 0xFFFFFFFF);
        }
    } while (ebx_unk - 1 != 0);
    if (g_00EAEC58 == 0) goto L_00814C21;
    if (g_00EAEC58 == 3) {
        if (field<uint8_t>(field<uint32_t>(esi_unk, 0xa0), 0x40) != (uint8_t)ebx_unk) {
            t115 = field<uint32_t>(esi_unk, 0x94);
            field<uint32_t>(esi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t115) + 0x530), esi_unk, gmem<uint32_t>(gmem<uint32_t>(t115) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t115) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t115) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t115) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t115), 0x190 - (edi_unk + edi_unk * 2), 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t115) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t115) + 0x510), 0xFFFFFFFF, ebx_unk, ebx_unk);
        }
        if (field<uint8_t>(field<uint32_t>(esi_unk, 0xa0), 0x40) == 0) goto L_00814CD9;
        field<uint32_t>(esi_unk, 0x4) = 0x21;
        L_00814B58:;
    } else {
        if (field<uint8_t>(field<uint32_t>(esi_unk, 0xa0), 0x40) != 0) {
            t118 = field<uint32_t>(esi_unk, 0x94);
            field<uint32_t>(esi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t118) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t118) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t118) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t118) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t118), esi_unk, gmem<uint32_t>(gmem<uint32_t>(t118) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t118) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t118) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t118) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t118), 0x50 - edi_unk + (0x50 - edi_unk) * 4, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t118) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t118) + 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(esi_unk, 0xa0), 0x40) == 0) goto L_00814CD9;
        field<uint32_t>(esi_unk, 0x4) = 0x21;
        goto L_00814B58;
        L_00814C21:;
        if (field<uint8_t>(field<uint32_t>(esi_unk, 0xa0), 0x40) != 0) {
            t121 = field<uint32_t>(esi_unk, 0x94);
            field<uint32_t>(esi_unk, 0x4) = 0x20;
            sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t121) + 0x530), esi_unk, gmem<uint32_t>(gmem<uint32_t>(t121) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t121) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t121) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t121) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t121), 0x190, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t121) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t121) + 0x510), 0xFFFFFFFF, 0, 0);
        }
        if (field<uint8_t>(field<uint32_t>(esi_unk, 0xa0), 0x40) == 0) goto L_00814CD9;
        field<uint32_t>(esi_unk, 0x4) = 0x21;
    }
    sub_004B9240(esi_unk);
    L_00814CD9:;
    t125 = field<uint32_t>(esp_unk, 0x14);
    gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
    sub_00808340(t125 + 0x14, ecx_unk);
    sub_00807380();
    if (field<uint32_t>(t125, 0x24) == 3) {
        if ((uint8_t)eax_unk != 0) {
            do {
                field<uint32_t>(esi_unk, 0x10) += ecx_clobber | 0xFFFFFFFF;
                if (__sf__) {
                    field<uint32_t>(esi_unk, 0x10) = 1;
                }
                if (gmem<uint8_t>(esp_unk + (field<uint32_t>(esi_unk, 0x10) + field<uint32_t>(esi_unk, 0x10)) * 8 + 0x18) == 1) goto L_00814D58;
            } while ((int32_t)(eax_unk + 1) < 2);
            goto L_00814D63;
        }
        r128 = sub_008073B0();
        if ((uint8_t)r128 == 0) goto L_00814D63;
        L_00814D34:;
        ++field<uint32_t>(esi_unk, 0x10);
        if (field<uint32_t>(esi_unk, 0x10) > 1) {
            field<uint32_t>(esi_unk, 0x10) = 0;
        }
        if (gmem<uint8_t>(esp_unk + (field<uint32_t>(esi_unk, 0x10) + field<uint32_t>(esi_unk, 0x10)) * 8 + 0x18) != 1) {
            if ((int32_t)(eax_unk + 1) < 2) goto L_00814D34;
            goto L_00814D63;
        }
        field<uint32_t>(esi_unk, 0x14) = _fp0;
        _fp1 = field<uint32_t>(esi_unk, 0x18);
        field<uint32_t>(esi_unk, 0x1c) = _fp1;
        L_00814D63:;
        if ((field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0x10) == 0) goto L_00814E22;
        if ((field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0x10) != 0) {
            if ((field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0x10) != 0) goto L_00814E22;
            if (g_00EAD0C8 == 0) goto L_00814E22;
            sub_00806BD0(esi_unk);
    return sub_008C68A1(gmem<uint32_t>(esp_after_call55 + 12 + 0x68) ^ esp_after_call55 + 12);
        }
        field<uint32_t>(esi_unk, 0x24) = 0;
    return sub_008C68A1(gmem<uint32_t>(esp_after_call0 + 12 + 0x68) ^ esp_after_call0 + 12);
    }
    if ((uint8_t)eax_unk != 0) {
        g_00EAD0D0 = (uint8_t)(edx_clobber & 0xFFFFFF00 | g_00EAD0D0 == 0 & 0xFF);
        goto L_00814DF6;
    }
    r133 = sub_008073B0();
    if ((uint8_t)r133 != 0) {
        g_00EAD0D0 = (uint8_t)(eax_unk & 0xFFFFFF00 | g_00EAD0D0 == 0 & 0xFF);
    }
    if ((field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0x10) != 0) {
        field<uint32_t>(esi_unk, 0x24) = 3;
        sub_00600F20(field<uint32_t>(g_00EC2A08, 0x190) + 0x30);
    }
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x74) ^ esp_after_call0 + 12);
    L_00814AA2:;
    L_00814D58:;
    L_00814DF6:;
    L_00814E22:;
}
// 0x0082D8E0 - clTestModeMenuEventMode__vtable_init_0082D8E0
// @lift 0082D8E0
// @branches 2
// @indirect 0
// @calls 00830CA0, 008071F0, 00806B50
uint32_t sub_0082D8E0(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r10;
    uint32_t esi_unk = guest_undefined();
    double _fp0 = guest_undefined();
    double _fp1 = guest_undefined();
    r10 = sub_00830CA0(0x28, in_esi);
    if (r10 != 0) {
        sub_008071F0(guest_undefined(), in_edi);
        esi_unk = 0xA0FF14;
        field<uint32_t>(esi_unk, 0x14) = _fp0;
        field<uint32_t>(esi_unk, 0x18) = _fp1;
        field<uint32_t>(esi_unk, 0x1c) = _fp1;
        if (g_00EAD0C8 != 0) {
            sub_00806B50(esi_unk);
        }
    }
    return 0;
}
    }
}
#include "mkdx/ui/clTestModeMenuTask.h"
