// ---------------------------------------------------------------------------
// clTestModeMenuBookkeeping.h - reconstructed runtime sources, group "clTestModeMenuBookkeeping"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 5 functions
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
extern uint32_t g_00943374; // 0x00943374
extern uint32_t g_009434CC; // 0x009434CC
extern uint32_t g_00943658; // 0x00943658
extern uint32_t g_0094365C; // 0x0094365C
extern uint32_t g_0094366C; // 0x0094366C
extern uint32_t g_00A176A0; // 0x00A176A0
extern uint32_t g_00A176D0; // 0x00A176D0
extern uint32_t g_00A17800; // 0x00A17800
extern uint32_t g_00A178D0; // 0x00A178D0
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00A5CAB4; // 0x00A5CAB4
extern uint32_t g_00A5CAC0; // 0x00A5CAC0
extern uint32_t g_00A5CAC4; // 0x00A5CAC4
extern uint32_t g_00EAD0C8; // 0x00EAD0C8
extern uint32_t g_00EAEC58; // 0x00EAEC58
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EC29C0; // 0x00EC29C0
extern uint32_t g_00EC29F4; // 0x00EC29F4
extern uint32_t g_00EC2A08; // 0x00EC2A08

// Reconstructed functions.
uint32_t clTestModeMenuBookkeeping__draw(uint32_t self, uint32_t d0, uint32_t in_esi);
uint32_t clTestModeMenuBookkeeping__dtor_delete_00A0FE9C(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clTestModeMenuBookkeeping__vslot2_00A0FE9C(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t clTestModeMenuBookkeeping__vslot3_00A0FE9C();
uint32_t sub_0082DAC0(uint32_t in_esi, uint32_t in_edi);

} // namespace ui
} // namespace mkdx
