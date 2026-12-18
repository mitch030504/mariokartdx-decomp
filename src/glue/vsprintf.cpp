// ---------------------------------------------------------------------------
// vsprintf.cpp - reconstructed glue sources, group "vsprintf" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/vsprintf.h"
namespace mkdx {
    namespace glue {
// 0x0077FAF0 - msg_p05_panel_d_d_sw_select_0077FAF0
// symbol-map: likely, cdecl
// uses literal 'P05_PANEL%d%d_SW_SELECT'
// @lift 0077FAF0
// @branches 37
// @indirect 0
// @calls 0075F540, 00404BA0, 004047D0, 0077FA70, 008C68A1
uint32_t msg_p05_panel_d_d_sw_select_0077FAF0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t esp_after_call116 = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t esp_after_call117 = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t esp_after_call118 = guest_undefined();
    uint32_t esp_after_call119 = guest_undefined();
    uint32_t esp_after_call120 = guest_undefined();
    uint32_t esp_after_call121 = guest_undefined();
    uint32_t esp_after_call122 = guest_undefined();
    uint32_t esp_after_call123 = guest_undefined();
    uint32_t esp_after_call124 = guest_undefined();
    uint32_t esp_after_call125 = guest_undefined();
    uint32_t esp_after_call126 = guest_undefined();
    uint32_t esp_after_call127 = guest_undefined();
    uint32_t esp_after_call128 = guest_undefined();
    uint32_t esp_after_call129 = guest_undefined();
    uint32_t esp_after_call130 = guest_undefined();
    uint32_t esp_after_call131 = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t esp_after_call137 = guest_undefined();
    uint32_t t268;
    uint32_t t271;
    uint32_t t270;
    uint32_t t272;
    uint32_t t273;
    uint32_t t274;
    uint32_t esp_after_call138 = guest_undefined();
    uint32_t esp_after_call139 = guest_undefined();
    uint32_t esp_after_call140 = guest_undefined();
    uint32_t t279;
    uint32_t t281;
    uint32_t t282;
    uint32_t t283;
    uint32_t t284;
    uint32_t t285;
    uint32_t t286;
    uint32_t t287;
    uint32_t t290;
    uint32_t t289;
    uint32_t t291;
    uint32_t t292;
    uint32_t t293;
    uint32_t esp_after_call141 = guest_undefined();
    uint32_t esp_after_call142 = guest_undefined();
    uint32_t esp_after_call143 = guest_undefined();
    uint32_t t298;
    uint32_t t300;
    uint32_t t301;
    uint32_t t302;
    uint32_t t303;
    uint32_t t304;
    uint32_t t305;
    uint32_t g_exceptionList;
    int64_t _p = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    gmem<uint32_t>(esp_after_call116 + -12 - 0xE8 + 0xE0) = g_00A57ABC ^ esp_after_call116 + -12 - 0xE8;
    g_exceptionList = esp_after_call116 + -16 + 0xF8;
    gmem<uint32_t>(esp_after_call116 + -16 + 0x18) = 0;
    gmem<uint32_t>(esp_after_call116 + -16 + 0x10) = 0;
    L_0077FB3A:;
    field<uint32_t>(esp_unk, 0x14) = esi_unk;
    if ((int32_t)field<uint32_t>(esp_unk, 0x10) < 10) {
        goto L_0077FB50;
        L_0077FB50:;
        if ((int32_t)ebx_unk < 7) {
            field<uint32_t>(esp_unk, 0x3c) = 0;
            field<uint32_t>(esp_unk, 0x40) = 0;
            field<uint32_t>(esp_unk, 0x44) = 0;
            field<uint32_t>(esp_unk, 0x48) = 0;
            field<uint32_t>(esp_unk, 0x4c) = 0;
            field<uint32_t>(esp_unk, 0x50) = 0;
            field<uint32_t>(esp_unk, 0x54) = 0;
            field<uint32_t>(esp_unk, 0x6c) = 15;
            field<uint32_t>(esp_unk, 0x68) = 0;
            field<uint8_t>(esp_unk, 0x58) = 0;
            field<uint32_t>(esp_unk, 0x88) = 15;
            field<uint32_t>(esp_unk, 0x84) = 0;
            field<uint8_t>(esp_unk, 0x74) = 0;
            field<uint32_t>(esp_unk, 0xa4) = 15;
            field<uint32_t>(esp_unk, 0xa0) = 0;
            field<uint8_t>(esp_unk, 0x90) = 0;
            gmem<uint32_t>(esp_after_call0 + -12 + 0x10C) = 0;
            sub_0075F540(15, 0x9F6C78, esi_unk, ebx_unk);
            if ((uint8_t)(ecx_clobber & 0xFFFFFF00 | gmem<uint8_t>(esp_after_call117 + 0xB8) & 0xFF) != 0) {
                do {
                } while ((uint8_t)(((uint8_t)ecx_unk ^ eax_unk) & 0xFF & 0xFFFFFF00 | field<uint8_t>(edi_unk, 0x1) & 0xFF) != 0);
            }
            gmem<uint32_t>(esp_after_call0 + -12 + 0x40) = ~eax_unk;
            sub_0075F540(0x9F6C90, esi_unk, ebx_unk);
            if ((uint8_t)(ecx_clobber & 0xFFFFFF00 | gmem<uint8_t>(esp_after_call118 + 0xB8) & 0xFF) != 0) {
                do {
                } while ((uint8_t)(ecx_unk & 0xFFFFFF00 | field<uint8_t>(edi_unk, 0x1) & 0xFF) != 0);
            }
            gmem<uint32_t>(esp_after_call0 + -12 + 0x28) = ~eax_unk;
            sub_0075F540(0x9F6CA8, esi_unk, ebx_unk);
            if ((uint8_t)(ecx_clobber & 0xFFFFFF00 | gmem<uint8_t>(esp_after_call119 + 0xB8) & 0xFF) != 0) {
                do {
                } while ((uint8_t)(((uint8_t)ecx_unk ^ eax_unk) & 0xFF & 0xFFFFFF00 | field<uint8_t>(edi_unk, 0x1) & 0xFF) != 0);
            }
            gmem<uint32_t>(esp_after_call0 + -12 + 0x44) = ~eax_unk;
            sub_0075F540(0x9F6CC4, esi_unk, ebx_unk);
            if ((uint8_t)(ecx_clobber & 0xFFFFFF00 | gmem<uint8_t>(esp_after_call120 + 0xB8) & 0xFF) != 0) {
                do {
                } while ((uint8_t)(ecx_unk & 0xFFFFFF00 | field<uint8_t>(edi_unk, 0x1) & 0xFF) != 0);
            }
            gmem<uint32_t>(esp_after_call0 + -12 + 0x2C) = ~eax_unk;
            sub_0075F540(0x9F6CE4, esi_unk, ebx_unk);
            if ((uint8_t)(ecx_clobber & 0xFFFFFF00 | gmem<uint8_t>(esp_after_call121 + 0xB8) & 0xFF) != 0) {
                do {
                } while ((uint8_t)(((uint8_t)ecx_unk ^ eax_unk) & 0xFF & 0xFFFFFF00 | field<uint8_t>(edi_unk, 0x1) & 0xFF) != 0);
            }
            gmem<uint32_t>(esp_after_call0 + -12 + 0x30) = ~eax_unk;
            sub_0075F540(0x9F6D04, esi_unk, ebx_unk);
            if ((uint8_t)(ecx_clobber & 0xFFFFFF00 | gmem<uint8_t>(esp_after_call122 + 0xB8) & 0xFF) != 0) {
                do {
                } while ((uint8_t)(ecx_unk & 0xFFFFFF00 | field<uint8_t>(edi_unk, 0x1) & 0xFF) != 0);
            }
            gmem<uint32_t>(esp_after_call0 + -12 + 0x34) = ~eax_unk;
            sub_0075F540(0x9F6D20, esi_unk, ebx_unk);
            if ((uint8_t)(ecx_clobber & 0xFFFFFF00 | gmem<uint8_t>(esp_after_call123 + 0xB8) & 0xFF) != 0) {
                do {
                } while ((uint8_t)(((uint8_t)ecx_unk ^ eax_unk) & 0xFF & 0xFFFFFF00 | field<uint8_t>(edi_unk, 0x1) & 0xFF) != 0);
            }
            gmem<uint32_t>(esp_after_call0 + -12 + 0x38) = ~eax_unk;
            sub_0075F540(0x9F6D40, esi_unk, ebx_unk);
            if ((uint8_t)(ecx_clobber & 0xFFFFFF00 | gmem<uint8_t>(esp_after_call124 + 0xB8) & 0xFF) != 0) {
                do {
                } while ((uint8_t)(ecx_unk & 0xFFFFFF00 | field<uint8_t>(edi_unk, 0x1) & 0xFF) != 0);
            }
            gmem<uint32_t>(esp_after_call0 + -12 + 0x3C) = ~eax_unk;
            sub_0075F540(0x9F6D5C, esi_unk, ebx_unk);
            if ((uint8_t)(ecx_clobber & 0xFFFFFF00 | gmem<uint8_t>(esp_after_call125 + 0xB8) & 0xFF) != 0) {
                do {
                } while ((uint8_t)(((uint8_t)ecx_unk ^ eax_unk) & 0xFF & 0xFFFFFF00 | field<uint8_t>(edi_unk, 0x1) & 0xFF) != 0);
            }
            gmem<uint32_t>(esp_after_call0 + -12 + 0x48) = ~eax_unk;
            sub_0075F540(0x9F6D7C, esi_unk, ebx_unk);
            if ((uint8_t)(ecx_clobber & 0xFFFFFF00 | gmem<uint8_t>(esp_after_call126 + 0xB8) & 0xFF) != 0) {
                do {
                } while ((uint8_t)(ecx_unk & 0xFFFFFF00 | field<uint8_t>(edi_unk, 0x1) & 0xFF) != 0);
            }
            gmem<uint32_t>(esp_after_call0 + -12 + 0x4C) = ~eax_unk;
            sub_0075F540(0x9F6D9C, esi_unk, ebx_unk);
            if ((uint8_t)(ecx_clobber & 0xFFFFFF00 | gmem<uint8_t>(esp_after_call127 + 0xB8) & 0xFF) != 0) {
                do {
                } while ((uint8_t)(((uint8_t)ecx_unk ^ eax_unk) & 0xFF & 0xFFFFFF00 | field<uint8_t>(edi_unk, 0x1) & 0xFF) != 0);
            }
            gmem<uint32_t>(esp_after_call0 + -12 + 0x50) = ~eax_unk;
            sub_0075F540(0x9F6DBC, esi_unk, ebx_unk);
            if ((uint8_t)(ecx_clobber & 0xFFFFFF00 | gmem<uint8_t>(esp_after_call128 + 0xB8) & 0xFF) != 0) {
                do {
                } while ((uint8_t)(ecx_unk & 0xFFFFFF00 | field<uint8_t>(edi_unk, 0x1) & 0xFF) != 0);
            }
            gmem<uint32_t>(esp_after_call0 + -12 + 0x54) = ~eax_unk;
            sub_0075F540(0x9F6DDC, esi_unk, ebx_unk);
            if ((uint8_t)(ecx_clobber & 0xFFFFFF00 | gmem<uint8_t>(esp_after_call129 + 0xB8) & 0xFF) != 0) {
                do {
                } while ((uint8_t)(((uint8_t)ecx_unk ^ eax_unk) & 0xFF & 0xFFFFFF00 | field<uint8_t>(edi_unk, 0x1) & 0xFF) != 0);
            }
            gmem<uint32_t>(esp_after_call0 + -12 + 0x58) = ~eax_unk;
            sub_0075F540(0x9F6DF8, esi_unk, ebx_unk);
            if ((uint8_t)(ecx_clobber & 0xFFFFFF00 | gmem<uint8_t>(esp_after_call130 + 0xB8) & 0xFF) != 0) {
                do {
                } while ((uint8_t)(ecx_unk & 0xFFFFFF00 | field<uint8_t>(edi_unk, 0x1) & 0xFF) != 0);
            }
            gmem<uint32_t>(esp_after_call0 + -12 + 0x5C) = ~eax_unk;
            sub_0075F540(0x9F6E14, esi_unk, ebx_unk);
            if ((uint8_t)(ecx_clobber & 0xFFFFFF00 | gmem<uint8_t>(esp_after_call131 + 0xB8) & 0xFF) != 0) {
                do {
                } while ((uint8_t)(((uint8_t)ecx_unk ^ eax_unk) & 0xFF & 0xFFFFFF00 | field<uint8_t>(edi_unk, 0x1) & 0xFF) != 0);
            }
            gmem<uint32_t>(esp_after_call0 + -12 + 0x60) = ~eax_unk;
            sub_0075F540(0x9F6E2C, esi_unk, ebx_unk);
            do {
            } while ((uint8_t)(ecx_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF) != 0);
            sub_00404BA0(esp_after_call0 + -8 + 0x60, esp_after_call0 + -4 + 0xB0, eax_unk - edx_unk);
            sub_0075F540(0x9F6E48, esi_unk, ebx_unk);
            do {
            } while ((uint8_t)(ecx_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF) != 0);
            sub_00404BA0(esp_after_call0 + -8 + 0x7C, esp_after_call0 + -4 + 0xB0, eax_unk - edi_unk);
            sub_0075F540(0x9F6E64, esi_unk, ebx_unk);
            goto L_00780100;
            do {
            } while ((uint8_t)(ecx_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF) != 0);
            sub_00404BA0(esp_after_call0 + -8 + 0x98, esp_after_call0 + -4 + 0xB0, eax_unk - edx_unk);
            if (gmem<uint32_t>(esp_after_call137 + 0x10) + ebx_unk < 10) {
                t268 = field<uint32_t>(esp_unk, 0x3c);
                t270 = field<uint32_t>(esp_unk, 0x44);
                gmem<uint32_t>(_p + 0xEBDE00 + 4) = field<uint32_t>(esp_unk, 0x40);
                t271 = field<uint32_t>(esp_unk, 0x4c);
                field<uint32_t>(_p, 0xebde00) = t268;
                t272 = field<uint32_t>(esp_unk, 0x48);
                gmem<uint32_t>(_p + 0xEBDE00 + 0x10) = t271;
                gmem<uint32_t>(_p + 0xEBDE00 + 8) = t270;
                t273 = gmem<uint32_t>(esp_after_call0 + -8 + 0x58);
                gmem<uint32_t>(_p + 0xEBDE00 + 12) = t272;
                t274 = gmem<uint32_t>(esp_after_call0 + -8 + 0x5C);
                gmem<uint32_t>(_p + 0xEBDE00 + 0x14) = t273;
                gmem<uint32_t>(_p + 0xEBDE00 + 0x18) = t274;
                sub_004047D0(_p + 0xEBDE00 + 0x1C, esp_after_call0 + -8 + 0x60, 0, 0xFFFFFFFF);
                sub_004047D0(_p + 0xEBDE00 + 0x38, esp_after_call138 + -8 + 0x7C, 0, 0xFFFFFFFF);
                sub_004047D0(_p + 0xEBDE00 + 0x54, esp_after_call139 + -8 + 0x98, 0, 0xFFFFFFFF);
                t279 = gmem<uint32_t>(esp_after_call140 + 0x24);
                gmem<uint32_t>((edi_unk + edi_unk * 4) * 4 + 0xEBE880) = gmem<uint32_t>(esp_after_call140 + 0x20);
                t281 = gmem<uint32_t>(esp_after_call140 + 0x28);
                gmem<uint32_t>((edi_unk + edi_unk * 4) * 4 + 0xEBE880 + 4) = t279;
                t282 = gmem<uint32_t>(esp_after_call140 + 0x2C);
                gmem<uint32_t>((edi_unk + edi_unk * 4) * 4 + 0xEBE880 + 8) = t281;
                t283 = gmem<uint32_t>(esp_after_call140 + 0x30);
                gmem<uint32_t>((edi_unk + edi_unk * 4) * 4 + 0xEBE880 + 12) = t282;
                t284 = gmem<uint32_t>(esp_after_call140 + 0x34);
                gmem<uint32_t>((edi_unk + edi_unk * 4) * 4 + 0xEBE880 + 0x10) = t283;
                t285 = gmem<uint32_t>(esp_after_call140 + 0x1C);
                t286 = gmem<uint32_t>(esp_after_call140 + 0x38);
                gmem<uint32_t>(edi_unk * 4 + 0xEBDCE0) = t284;
                gmem<uint32_t>(edi_unk * 4 + 0xEBDD40) = t285;
                gmem<uint32_t>(edi_unk * 4 + 0xEBDDA0) = t286;
            }
            if ((int32_t)(field<uint32_t>(esp_unk, 0x18) + ebx_unk) < 14) {
                t287 = field<uint32_t>(esp_unk, 0x3c);
                t289 = field<uint32_t>(esp_unk, 0x44);
                gmem<uint32_t>(_p + 0xEBE260 + 4) = field<uint32_t>(esp_unk, 0x40);
                t290 = field<uint32_t>(esp_unk, 0x4c);
                field<uint32_t>(_p, 0xebe260) = t287;
                t291 = field<uint32_t>(esp_unk, 0x48);
                gmem<uint32_t>(_p + 0xEBE260 + 0x10) = t290;
                gmem<uint32_t>(_p + 0xEBE260 + 8) = t289;
                t292 = gmem<uint32_t>(esp_after_call0 + -8 + 0x58);
                gmem<uint32_t>(_p + 0xEBE260 + 12) = t291;
                t293 = gmem<uint32_t>(esp_after_call0 + -8 + 0x5C);
                gmem<uint32_t>(_p + 0xEBE260 + 0x14) = t292;
                gmem<uint32_t>(_p + 0xEBE260 + 0x18) = t293;
                sub_004047D0(_p + 0xEBE260 + 0x1C, esp_after_call0 + -8 + 0x60, 0, 0xFFFFFFFF);
                sub_004047D0(_p + 0xEBE260 + 0x38, esp_after_call141 + -8 + 0x7C, 0, 0xFFFFFFFF);
                sub_004047D0(_p + 0xEBE260 + 0x54, esp_after_call142 + -8 + 0x98, 0, 0xFFFFFFFF);
                t298 = gmem<uint32_t>(esp_after_call143 + 0x24);
                gmem<uint32_t>((edi_unk + edi_unk * 4) * 4 + 0xEBE948) = gmem<uint32_t>(esp_after_call143 + 0x20);
                t300 = gmem<uint32_t>(esp_after_call143 + 0x28);
                gmem<uint32_t>((edi_unk + edi_unk * 4) * 4 + 0xEBE948 + 4) = t298;
                t301 = gmem<uint32_t>(esp_after_call143 + 0x2C);
                gmem<uint32_t>((edi_unk + edi_unk * 4) * 4 + 0xEBE948 + 8) = t300;
                t302 = gmem<uint32_t>(esp_after_call143 + 0x30);
                gmem<uint32_t>((edi_unk + edi_unk * 4) * 4 + 0xEBE948 + 12) = t301;
                t303 = gmem<uint32_t>(esp_after_call143 + 0x34);
                gmem<uint32_t>((edi_unk + edi_unk * 4) * 4 + 0xEBE948 + 0x10) = t302;
                t304 = gmem<uint32_t>(esp_after_call143 + 0x1C);
                t305 = gmem<uint32_t>(esp_after_call143 + 0x38);
                gmem<uint32_t>(edi_unk * 4 + 0xEBDD08) = t303;
                gmem<uint32_t>(edi_unk * 4 + 0xEBDD68) = t304;
                gmem<uint32_t>(edi_unk * 4 + 0xEBDDC8) = t305;
            }
            field<uint32_t>(esp_unk, 0x100) = 0xFFFFFFFF;
            sub_0077FA70(esp_unk + 0x3C);
            goto L_0077FB50;
        }
        field<uint32_t>(esp_unk, 0x10) += 5;
        field<uint32_t>(esp_unk, 0x18) += 7;
        goto L_0077FB3A;
    }
    g_exceptionList = field<uint32_t>(esp_unk, 0xf8);
    return sub_008C68A1(gmem<uint32_t>(esp_after_call0 + 16 + 0xE0) ^ esp_after_call0 + 16);
    L_00780100:;
}
    }
}
