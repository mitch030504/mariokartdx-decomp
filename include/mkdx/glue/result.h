// ---------------------------------------------------------------------------
// result.h - reconstructed glue sources, group "result"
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

#include "mkdx/glue/externals.h"
#include "mkdx/glue/model.h"

namespace mkdx {
namespace glue {

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x09
//   +0x28
//   +0x2C
//   +0x30
//   +0x58
//   +0x5C
//   +0x6C
//   +0x84
//   +0x8C
//   +0x10C
//   +0x39C
//   +0x3AC
//   +0x3B0
//   +0x3B8
//   +0x3C8
//   +0x3CC
//   +0xFFFFFFEC
//   +0xFFFFFFF0
//   +0xFFFFFFF4
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t result_animation_helper_006BF870(uint32_t self);
uint32_t result_animation_helper_006BF8A0(uint32_t in_eax);
uint32_t result_anim_node_free(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t result_reward_buffer_release(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);

} // namespace glue
} // namespace mkdx
