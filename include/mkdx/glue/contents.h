// ---------------------------------------------------------------------------
// contents.h - reconstructed glue sources, group "contents"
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
//   +0x90
//   +0x104
//   +0x108
//   +0x10C

// Reconstructed functions.
uint32_t contents_manager_cmd1_007B5DD0(uint32_t in_esi, uint32_t in_edi);
uint32_t contents_manager_cmd2_007B5E20(uint32_t in_esi, uint32_t in_edi);
uint32_t contents_manager_cmd3_007B5E70(uint32_t in_esi, uint32_t in_edi);

} // namespace glue
} // namespace mkdx
