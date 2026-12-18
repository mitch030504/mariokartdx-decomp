// ---------------------------------------------------------------------------
// slotkinopio.h - reconstructed glue sources, group "slotkinopio"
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
//   +0x04
//   +0x08
//   +0x0C
//   +0x48
//   +0x7C
//   +0x88
//   +0x90
//   +0x94
//   +0x98
//   +0xA0
//   +0xA4
//   +0xA8
//   +0xAC
//   +0xB4
//   +0xB8
//   +0xBC
//   +0xC0
//   +0xC8
//   +0xCC
//   +0xD0
//   +0xD4
//   +0xE0
//   +0xE4
//   +0xE8
//   +0xEC
//   +0xF0
//   +0xF4
//   +0x104
//   +0x108
//   +0x10C
//   +0x110
//   +0x114
//   +0x115
//   +0x116

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00A57ABC; // 0x00A57ABC

// Reconstructed functions.
uint32_t slotkinopio__007D4D00(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);

} // namespace glue
} // namespace mkdx
