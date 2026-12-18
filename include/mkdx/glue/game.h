// ---------------------------------------------------------------------------
// game.h - reconstructed glue sources, group "game"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 3 functions
//
// Every declaration carries the guest VA in its comment; the corresponding
// lifted body is kept under lift/<VA>.c of the batch directory. This is a
// source reconstruction, not a drop-in replacement.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/glue/externals.h"
#include "mkdx/glue/model.h"

namespace mkdx {
namespace glue {

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04
//   +0x30
//   +0x38
//   +0x3C
//   +0x94
//   +0xB0
//   +0xB4
//   +0xB8
//   +0xC4
//   +0xD4
//   +0xD8
//   +0xE2
//   +0xE4
//   +0xE5
//   +0xE8
//   +0x4468
//   +0x447C
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAD0B0; // 0x00EAD0B0
extern uint32_t g_00EAEE58; // 0x00EAEE58
extern uint32_t g_00EC2A08; // 0x00EC2A08

// Reconstructed functions.
uint32_t game_demo_effect_create_00612B10(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t game_demo_task_helper_00613590(uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t game_demo_state_update_0078BD10(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);

} // namespace glue
} // namespace mkdx
