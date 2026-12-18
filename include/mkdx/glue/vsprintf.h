// ---------------------------------------------------------------------------
// vsprintf.h - reconstructed glue sources, group "vsprintf"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 1 functions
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
//   +0x01
//   +0x10
//   +0x14
//   +0x18
//   +0x3C
//   +0x40
//   +0x44
//   +0x48
//   +0x4C
//   +0x50
//   +0x54
//   +0x58
//   +0x68
//   +0x6C
//   +0x74
//   +0x84
//   +0x88
//   +0x90
//   +0xA0
//   +0xA4
//   +0xF8
//   +0x100
//   +0xEBDE00
//   +0xEBE260

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00A57ABC; // 0x00A57ABC

// Reconstructed functions.
uint32_t msg_p05_panel_d_d_sw_select_0077FAF0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);

} // namespace glue
} // namespace mkdx
