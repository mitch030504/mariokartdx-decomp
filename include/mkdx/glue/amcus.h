// ---------------------------------------------------------------------------
// amcus.h - reconstructed glue sources, group "amcus"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 2 functions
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
//   +0x10
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EC29FC; // 0x00EC29FC

// Reconstructed functions.
uint32_t amcus_update_gate_00802B80(uint32_t self, uint32_t in_esi, uint32_t a1);
uint32_t amcus_update_apply_00802BE0(uint32_t a0);

} // namespace glue
} // namespace mkdx
