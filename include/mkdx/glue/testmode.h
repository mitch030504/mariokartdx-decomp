// ---------------------------------------------------------------------------
// testmode.h - reconstructed glue sources, group "testmode"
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
//   +0x04
//   +0x08
//   +0x0C
//   +0x10
//   +0x14
//   +0x40
//   +0x44
//   +0x100
//   +0x108
//   +0x370
//   +0x3C0
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EC29F4; // 0x00EC29F4
extern uint32_t g_00EC29FC; // 0x00EC29FC

// Reconstructed functions.
uint32_t testmode_update_check_00803800(uint32_t a0);
uint32_t testmode_menu_repeat_prev_00807380(uint32_t d0);
uint32_t testmode_menu_repeat_next_008073B0(uint32_t d0);
uint32_t testmode_online_panel_alloc_008625C0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a1, uint32_t a2);

} // namespace glue
} // namespace mkdx
