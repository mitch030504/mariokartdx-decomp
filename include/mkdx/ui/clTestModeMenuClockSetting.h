// ---------------------------------------------------------------------------
// clTestModeMenuClockSetting.h - reconstructed runtime sources, group "clTestModeMenuClockSetting"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 7 functions
//
// Every declaration carries the guest VA in its comment; the corresponding
// lifted body is kept under lift/<VA>.c of the batch directory. This is a
// source reconstruction, not a drop-in replacement.
// ---------------------------------------------------------------------------
#pragma once
#include "mkdx/ui/externals.h"
#include "mkdx/ui/model.h"
namespace mkdx {
    namespace ui {
// Guest globals referenced by this group (image addresses).
extern uint32_t g_009433A4; // 0x009433A4
extern uint32_t g_0094366C; // 0x0094366C
extern uint32_t g_00A17920; // 0x00A17920
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00A5CA8C; // 0x00A5CA8C
extern uint32_t g_00A5CAC0; // 0x00A5CAC0
extern uint32_t g_00A5CAC4; // 0x00A5CAC4
extern uint32_t g_00EAD0C8; // 0x00EAD0C8
extern uint32_t g_00EAEC58; // 0x00EAEC58
extern uint32_t g_00EAF4A4; // 0x00EAF4A4
extern uint32_t g_00EC29C0; // 0x00EC29C0
extern uint32_t g_00EC29F4; // 0x00EC29F4
extern uint32_t g_00EC373C; // 0x00EC373C
// Reconstructed functions.
uint32_t helper_clTestModeMenuClockSetting_0080BA90(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t helper_clTestModeMenuClockSetting_0080BB90(uint32_t in_eax, uint32_t self);
uint32_t clTestModeMenuClockSetting__dtor_delete_00A0FC30(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t clTestModeMenuClockSetting__vslot2_00A0FC30(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t helper_clTestModeMenuClockSetting_0080C950(uint32_t self, uint32_t in_esi, uint32_t a1);
uint32_t sub_0080C9B0(uint32_t self, uint32_t a1, uint32_t a0);
uint32_t sub_00829A0F(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t a3);
uint32_t sub_00829A0F(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t a3);
    }
}
