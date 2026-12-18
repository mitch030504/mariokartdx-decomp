// ---------------------------------------------------------------------------
// counter.h - reconstructed glue sources, group "counter"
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
//   +0x98
//   +0x9C

// Guest globals referenced by this group (image addresses).
extern uint32_t g_0099079C; // 0x0099079C
extern uint32_t g_00EAEEC4; // 0x00EAEEC4

// Reconstructed functions.
uint32_t counter_slot_assign_00776180(uint32_t self, uint32_t a0);

} // namespace glue
} // namespace mkdx
