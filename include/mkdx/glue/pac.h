// ---------------------------------------------------------------------------
// pac.h - reconstructed glue sources, group "pac"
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
//   +0x0B
//   +0x0C
//   +0x10
//   +0x1C
//   +0x24
//   +0x28
//   +0x5C
//   +0x70
//   +0x7C
//   +0xFFFFFFC0
//   +0xFFFFFFC4
//   +0xFFFFFFC8
//   +0xFFFFFFCC
//   +0xFFFFFFD8
//   +0xFFFFFFDC
//   +0xFFFFFFE0
//   +0xFFFFFFE4
//   +0xFFFFFFE8
//   +0xFFFFFFEC
//   +0xFFFFFFF4
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t pac_node_descriptor_get_00884A60(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t arg_7, uint32_t a1, uint32_t a2);

} // namespace glue
} // namespace mkdx
