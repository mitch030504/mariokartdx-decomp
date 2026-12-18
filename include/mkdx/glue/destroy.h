// ---------------------------------------------------------------------------
// destroy.h - reconstructed glue sources, group "destroy"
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
//   +0x08
//   +0x10

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00EC29EC; // 0x00EC29EC

// Reconstructed functions.
uint32_t destroy_game_window_008676D0(uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a1, uint32_t a3);

} // namespace glue
} // namespace mkdx
