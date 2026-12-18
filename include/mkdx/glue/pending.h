// ---------------------------------------------------------------------------
// pending.h - reconstructed glue sources, group "pending"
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
//   +0x64
//   +0x8C
//   +0x90

// Reconstructed functions.
uint32_t pending_anim_flush_sub_0079A5F0(uint32_t in_eax, uint32_t in_esi);
uint32_t pending_anim_flush_007A3590(uint32_t in_esi);

} // namespace glue
} // namespace mkdx
