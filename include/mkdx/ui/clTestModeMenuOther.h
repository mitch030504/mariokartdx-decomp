// ---------------------------------------------------------------------------
// clTestModeMenuOther.h - reconstructed runtime sources, group "clTestModeMenuOther"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 6 functions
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
extern uint32_t g_009431F0; // 0x009431F0
extern uint32_t g_00943374; // 0x00943374
extern uint32_t g_00943444; // 0x00943444
extern uint32_t g_00943464; // 0x00943464
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_009434CC; // 0x009434CC
extern uint32_t g_00943658; // 0x00943658
extern uint32_t g_0094365C; // 0x0094365C
extern uint32_t g_0094366C; // 0x0094366C
extern uint32_t g_009B5AD8; // 0x009B5AD8
extern uint32_t g_00A176A0; // 0x00A176A0
extern uint32_t g_00A17800; // 0x00A17800
extern uint32_t g_00A17920; // 0x00A17920
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00A5CAC0; // 0x00A5CAC0
extern uint32_t g_00A5CAC4; // 0x00A5CAC4
extern uint32_t g_00A7AF18; // 0x00A7AF18
extern uint32_t g_00EAD0C8; // 0x00EAD0C8
extern uint32_t g_00EAD0F4; // 0x00EAD0F4
extern uint32_t g_00EAEC58; // 0x00EAEC58
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EAF4A4; // 0x00EAF4A4
extern uint32_t g_00EAFA00; // 0x00EAFA00
extern uint32_t g_00EC29C0; // 0x00EC29C0
extern uint32_t g_00EC29F4; // 0x00EC29F4
extern uint32_t g_00EC2A04; // 0x00EC2A04
extern uint32_t g_00EC2A08; // 0x00EC2A08

// Reconstructed functions.
uint32_t helper_clTestModeMenuOther_008081F0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t sub_00808A20(uint32_t self, uint32_t a0, uint32_t a1);
uint32_t clTestModeMenuOther__dtor_delete_00A0FEB4(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clTestModeMenuOther__vslot2_00A0FEB4(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t clTestModeMenuOther__vslot3_00A0FEB4(uint32_t self, uint32_t a1);
uint32_t sub_0082DB10(uint32_t in_esi, uint32_t in_edi);

} // namespace ui
} // namespace mkdx
