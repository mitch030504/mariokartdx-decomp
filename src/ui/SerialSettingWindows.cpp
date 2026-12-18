// ---------------------------------------------------------------------------
// SerialSettingWindows.cpp - reconstructed runtime sources, group "SerialSettingWindows" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/SerialSettingWindows.h"
namespace mkdx {
    namespace ui {
// 0x00853B50 - SerialSettingWindows__vtable_init_00853B50
// @lift 00853B50
// @branches 0
// @indirect 0
uint32_t sub_00853B50(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r3;
    uint32_t r4;
    field<uint32_t>(in_esi, 0x4) = 0;
    field<uint32_t>(in_esi, 0x8) = 0;
    field<uint32_t>(in_esi, 0xc) = 1;
    field<uint32_t>(in_esi, 0x10) = 0;
    field<uint32_t>(in_esi, 0x14) = 0;
    field<uint32_t>(in_esi, 0x18) = 0;
    field<uint32_t>(in_esi, 0x1c) = 0;
    field<uint32_t>(in_esi, 0x20) = 0;
    field<uint32_t>(in_esi, 0x24) = 1;
    field<uint32_t>(in_esi, 0x28) = 1;
    field<uint32_t>(in_esi, 0x2c) = 0;
    in_esi = 0x9B4EAC;
    field<uint32_t>(in_esi, 0x38) = 0xFFFFFFFF;
    field<uint32_t>(in_esi, 0x3c) = 0;
    field<uint32_t>(in_esi, 0x30) = 0x2000;
    field<uint32_t>(in_esi, 0x34) = 0x2000;
    field<uint32_t>(in_esi, 0x44) = 0;
    field<uint32_t>(in_esi, 0x5c) = 0;
    field<uint32_t>(in_esi, 0x60) = 0;
    field<uint32_t>(in_esi, 0x64) = 0;
    field<uint32_t>(in_esi, 0x58) = 0;
    r3 = CreateEventW(0x2000, 0, 1, 0, 0, in_edi, in_ebx);
    field<uint32_t>(in_esi, 0x5c) = r3;
    field<uint32_t>(in_esi, 0x68) = 0;
    field<uint32_t>(in_esi, 0x80) = 0;
    field<uint32_t>(in_esi, 0x84) = 0;
    field<uint32_t>(in_esi, 0x88) = 0;
    field<uint32_t>(in_esi, 0x7c) = 0;
    r4 = CreateEventW(0, 1, 0, 0);
    field<uint32_t>(in_esi, 0x80) = r4;
    return in_esi;
}
// 0x00853CF0 - SerialSettingWindows__vtable_init_00853CF0
// @lift 00853CF0
// @branches 1
// @indirect 0
// @calls 008C6AED
uint32_t sub_00853CF0()
{
    if ((g_00EC5218 & 1) == 0) {
        g_00EC5218 |= 1;
        g_00EC51E4 = 0;
        g_00EC51E8 = 0;
        g_00EC51F0 = 0;
        g_00EC51F4 = 0;
        g_00EC51F8 = 0;
        g_00EC51FC = 0;
        g_00EC5200 = 0;
        g_00EC520C = 0;
        g_00EC51EC = 1;
        g_00EC5204 = 1;
        g_00EC5208 = 1;
        g_00EC5210 = 0x2000;
        g_00EC5214 = 0x2000;
        g_00EC51E0 = 0x9B4EAC;
        sub_008C6AED(1, 0x942D00);
    }
    return 0xEC51E0;
}
    }
}
