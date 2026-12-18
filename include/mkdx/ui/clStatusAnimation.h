// ---------------------------------------------------------------------------
// clStatusAnimation.h - reconstructed runtime sources, group "clStatusAnimation"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 4 functions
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
extern uint32_t g_009433AC; // 0x009433AC
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_0098E958; // 0x0098E958
extern uint32_t g_0098E95C; // 0x0098E95C
extern uint32_t g_0098F190; // 0x0098F190
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00A784E8; // 0x00A784E8
extern uint32_t g_00A784EC; // 0x00A784EC
extern uint32_t g_00A9C818; // 0x00A9C818
extern uint32_t g_00A9C860; // 0x00A9C860
extern uint32_t g_00EAD0D0; // 0x00EAD0D0
extern uint32_t g_00EAEE5C; // 0x00EAEE5C
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t clStatusAnimation__dtor_delete_009FB100(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_007B2220(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2);
uint32_t clStatusAnimation__vslot2_009FB100(uint32_t self, uint32_t in_esi);
uint32_t clStatusAnimation__dtor_009FB100(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);

} // namespace ui
} // namespace mkdx
