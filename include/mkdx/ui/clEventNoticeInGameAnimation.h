// ---------------------------------------------------------------------------
// clEventNoticeInGameAnimation.h - reconstructed runtime sources, group "clEventNoticeInGameAnimation"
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
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t clEventNoticeInGameAnimation__dtor_delete_009FA26C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_00793810(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2);
uint32_t clEventNoticeInGameAnimation__vslot2_009FA26C(uint32_t self, uint32_t in_esi);
uint32_t clEventNoticeInGameAnimation__vslot3_009FA26C(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t clEventNoticeInGameAnimation__vslot4_009FA26C(uint32_t self, uint32_t in_esi);

} // namespace ui
} // namespace mkdx
