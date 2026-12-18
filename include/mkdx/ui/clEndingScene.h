// ---------------------------------------------------------------------------
// clEndingScene.h - reconstructed runtime sources, group "clEndingScene"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 8 functions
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
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00996E80; // 0x00996E80
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EAF4BC; // 0x00EAF4BC

// Reconstructed functions.
uint32_t clEndingScene__vslot6_00A0692C(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_007E1930(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0);
uint32_t clEndingScene__dtor_00A0692C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_007E1A80(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a5, uint32_t a2);
uint32_t clEndingScene__vslot7_00A0692C();
uint32_t clEndingScene__vslot11_00A0692C(uint32_t self, uint32_t in_esi);
uint32_t clEndingScene__vslot18_00A0692C(uint32_t self, uint32_t d0, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t clEndingScene__vslot19_00A0692C();

} // namespace ui
} // namespace mkdx
