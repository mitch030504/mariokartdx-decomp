// ---------------------------------------------------------------------------
// clTestModeMenuTask.cpp - reconstructed runtime sources, group "clTestModeMenuTask" (6 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTestModeMenuTask.h"
namespace mkdx {
    namespace ui {
// 0x00807100 - clTestModeMenuTask__destroy
// @lift 00807100
// @this ecx
// @branches 2
// @indirect 0
uint32_t clTestModeMenuTask__destroy(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a6, uint32_t a2, uint32_t a3)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    (void)a6;
    (void)a2;
    (void)a3;
    if (gmem<uint32_t>(a0) != 0) {
        do {
            free(eax_unk);
        } while (field<uint32_t>(eax_unk, 0x14) != 0);
        g_00EAF02C = edi_unk;
    }
    ecx_unk = 0;
    field<uint32_t>(ecx_unk, 0x4) = 0;
    field<uint32_t>(ecx_unk, 0x8) = 0;
    field<uint32_t>(ecx_unk, 0xc) = 0;
    field<uint32_t>(ecx_unk, 0x10) = 0;
    return 0;
}
// 0x008071F0 - clTestModeMenuTask__vtable_init_008071F0
// @lift 008071F0
// @branches 1
// @indirect 0
// @calls 00830CA0
uint32_t sub_008071F0(uint32_t in_esi, uint32_t a0)
{
    uint32_t r4;
    uint32_t eax_unk = guest_undefined();
    double _fp0 = guest_undefined();
    double _fp1 = guest_undefined();
    (void)a0;
    in_esi = 0xA0E14C;
    r4 = sub_00830CA0(0x24);
    if (r4 != 0) {
        field<uint32_t>(eax_unk, 0x18) = _fp0;
        field<uint32_t>(eax_unk, 0x1c) = _fp1;
        field<uint32_t>(eax_unk, 0x20) = _fp1;
        eax_unk = 0;
        field<uint32_t>(eax_unk, 0x4) = 0;
        field<uint32_t>(eax_unk, 0x8) = 0;
        field<uint32_t>(eax_unk, 0xc) = 0;
        field<uint32_t>(eax_unk, 0x10) = 0;
        field<uint8_t>(eax_unk, 0x14) = 1;
        field<uint32_t>(in_esi, 0x4) = eax_unk;
        field<uint32_t>(in_esi, 0x8) = 0;
        field<uint32_t>(in_esi, 0xc) = 0;
        return in_esi;
    }
    field<uint32_t>(in_esi, 0x4) = 0;
    field<uint32_t>(in_esi, 0x8) = 0;
    field<uint32_t>(in_esi, 0xc) = 0;
    return in_esi;
}
// 0x00807250 - clTestModeMenuTask__vtable_init_00807250
// @lift 00807250
// @this ecx
// @branches 1
// @indirect 0
// @calls 00807100
uint32_t sub_00807250(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t t8;
    (void)in_esi;
    (void)in_edi;
    self = 0xA0E14C;
    if (field<uint32_t>(self, 0x4) != 0) {
        sub_00807100(self, field<uint32_t>(self, 0x4));
        t8 = field<uint32_t>(self, 0x4);
        --g_00EAF02C;
        free(t8);
        field<uint32_t>(self, 0x4) = 0;
    }
    return 0;
}
// 0x008235B0 - clTestModeMenuTask__vtable_init_008235B0
// @lift 008235B0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00807100
uint32_t sub_008235B0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t t10;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    self = 0xA0E14C;
    if (field<uint32_t>(self, 0x4) != 0) {
        sub_00807100(self, field<uint32_t>(self, 0x4));
        t10 = field<uint32_t>(self, 0x4);
        --g_00EAF02C;
        free(t10);
        field<uint32_t>(self, 0x4) = 0;
    }
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x00823600 - clTestModeMenuTask__vtable_init_00823600
// @lift 00823600
// @branches 2
// @indirect 0
// @calls 004B9DF0, 00807100
uint32_t sub_00823600(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t t14;
    uint32_t t17;
    (void)in_ebx;
    (void)in_edi;
    if (field<uint32_t>(in_esi, 0xa4) != 0) {
        sub_004B9DF0();
        t14 = field<uint32_t>(in_esi, 0xa4);
        --g_00EAF02C;
        free(t14);
        field<uint32_t>(in_esi, 0xa4) = 0;
    }
    in_esi = 0xA0E14C;
    if (field<uint32_t>(in_esi, 0x4) != 0) {
        sub_00807100(field<uint32_t>(in_esi, 0x4));
        t17 = field<uint32_t>(in_esi, 0x4);
        --g_00EAF02C;
        free(t17);
        field<uint32_t>(in_esi, 0x4) = 0;
    }
    return 0;
}
// 0x00829938 - clTestModeMenuTask__vtable_init_00829938
// @lift 00829938
// @branches 5
// @indirect 0
// @calls 008C68A1, 00806B50
uint32_t sub_00829938(uint32_t in_ebx, uint32_t in_esi, uint32_t a1)
{
    uint32_t r34;
    uint32_t esp_after_call37 = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t r39;
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t _p = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    double _fp0 = guest_undefined();
    double _fp1;
    (void)in_esi;
    (void)a1;
    if (field<uint32_t>(in_ebx, 0x10) != 1) goto L_00829AAD;
    ++g_00EAF02C;
    r34 = malloc(0xA0);
    if (r34 == 0) {
        ChangeDisplaySettingsW(0, 0);
        sprintf(g_00EAF02C, 0xEAB8A0, 0xA10178, 0xA0, g_00EAF02C);
        MessageBoxA(0, 0xEAB8A0, 0xA10168, 0x51000);
    return sub_008C68A1(gmem<uint32_t>(esp_after_call37 + 12 + 0x1080) ^ esp_after_call37 + 12);
    }
    ++g_00EAF02C;
    esi_unk = 0xA0E14C;
    r39 = malloc(0x24);
    if (r39 != 0) {
        ChangeDisplaySettingsW(0, 0);
        sprintf(0xEAB8A0, 0xA10178, 0x24, g_00EAF02C);
        MessageBoxA(0, 0xEAB8A0, 0xA10168, 0x51000);
        L_00829A0F:;
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(esi_unk, 0x4) = eax_unk;
        field<uint32_t>(esi_unk, 0x8) = 0;
        field<uint32_t>(esi_unk, 0xc) = 0;
        esi_unk = 0xA0FC30;
        field<uint32_t>(esi_unk, 0x50) = _fp0;
        field<uint32_t>(esi_unk, 0x54) = _fp1;
        field<uint32_t>(esi_unk, 0x58) = _fp1;
        if (g_00EAEC58 == 0) goto L_00829A7A;
        g_00A5CAC0 = 15;
        g_00A5CAC4 = 0x1A;
        field<uint32_t>(esi_unk, 0x5c) = 0xFF;
        field<uint32_t>(esi_unk, 0x60) = 0x208;
    } else {
        field<uint32_t>(eax_unk, 0x18) = _fp0;
        field<uint32_t>(eax_unk, 0x1c) = _fp1;
        field<uint32_t>(eax_unk, 0x20) = _fp1;
        eax_unk = 0;
        field<uint32_t>(eax_unk, 0x4) = 0;
        field<uint32_t>(eax_unk, 0x8) = 0;
        field<uint32_t>(eax_unk, 0xc) = 0;
        field<uint32_t>(eax_unk, 0x10) = 0;
        field<uint8_t>(eax_unk, 0x14) = 1;
        goto L_00829A0F;
        L_00829A7A:;
        field<uint32_t>(esi_unk, 0x5c) = g_00A5CAC0 * 8 - g_00A5CAC0;
        field<uint32_t>(esi_unk, 0x60) = _p;
    }
    field<uint32_t>(esi_unk, 0x64) = 0xFF;
    if (g_00EAD0C8 != 0) {
        sub_00806B50(esi_unk);
    }
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x108c) ^ esp_after_call0 + 12);
    L_00829AAD:;
}
    }
}
