// ---------------------------------------------------------------------------
// clCloneAvatarResultAnimation.h - reconstructed runtime sources, group "clCloneAvatarResultAnimation"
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
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAEE58; // 0x00EAEE58
extern uint32_t g_00EAEE60; // 0x00EAEE60
extern uint32_t g_00EAEE6C; // 0x00EAEE6C
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EC2A08; // 0x00EC2A08

// Reconstructed functions.
uint32_t clCloneAvatarResultAnimation__dtor_delete_009F6794(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_0077AE10(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7);
uint32_t clCloneAvatarResultAnimation__vslot2_009F6794(uint32_t self, uint32_t in_esi);
uint32_t clCloneAvatarResultAnimation__dtor_009F6794();

} // namespace ui
} // namespace mkdx
