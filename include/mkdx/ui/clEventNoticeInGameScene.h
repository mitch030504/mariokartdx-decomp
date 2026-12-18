// ---------------------------------------------------------------------------
// clEventNoticeInGameScene.h - reconstructed runtime sources, group "clEventNoticeInGameScene"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 9 functions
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
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_009434BC; // 0x009434BC
extern uint32_t g_009434CC; // 0x009434CC
extern uint32_t g_00943658; // 0x00943658
extern uint32_t g_0094365C; // 0x0094365C
extern uint32_t g_0098C6BC; // 0x0098C6BC
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAD0D0; // 0x00EAD0D0
extern uint32_t g_00EAEE5C; // 0x00EAEE5C
extern uint32_t g_00EAEE6C; // 0x00EAEE6C
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t clEventNoticeInGameScene__vslot6_00A06AEC(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_007E21C0(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t clEventNoticeInGameScene__dtor_00A06AEC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_007E2460(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7);
uint32_t clEventNoticeInGameScene__vslot11_00A06AEC(uint32_t self, uint32_t in_esi);
uint32_t clEventNoticeInGameScene__vslot12_00A06AEC(uint32_t self);
uint32_t clEventNoticeInGameScene__vslot18_00A06AEC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t clEventNoticeInGameScene__vslot19_00A06AEC();
uint32_t sub_007E28E0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);

} // namespace ui
} // namespace mkdx
