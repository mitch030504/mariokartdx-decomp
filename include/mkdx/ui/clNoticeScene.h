// ---------------------------------------------------------------------------
// clNoticeScene.h - reconstructed runtime sources, group "clNoticeScene"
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
extern uint32_t g_009433D4; // 0x009433D4
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A17738; // 0x00A17738
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00A74208; // 0x00A74208
extern uint32_t g_00A8CFE4; // 0x00A8CFE4
extern uint32_t g_00EABAA8; // 0x00EABAA8
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EC29C4; // 0x00EC29C4
extern uint32_t g_00EC29C8; // 0x00EC29C8

// Reconstructed functions.
uint32_t sub_007AB960(uint32_t in_eax);
uint32_t clNoticeScene__vslot6_00A094F4(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_007F1B20(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t clNoticeScene__dtor_00A094F4(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_007F1C30(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7);
uint32_t clNoticeScene__vslot7_00A094F4(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t clNoticeScene__vslot11_00A094F4();
uint32_t clNoticeScene__vslot18_00A094F4(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t clNoticeScene__vslot19_00A094F4(uint32_t self, uint32_t in_esi, uint32_t in_edi);

} // namespace ui
} // namespace mkdx
