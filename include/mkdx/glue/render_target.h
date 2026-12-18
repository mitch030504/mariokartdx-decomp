// ---------------------------------------------------------------------------
// render_target.h - reconstructed glue sources, group "render_target"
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

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00EC2B28; // 0x00EC2B28
extern uint32_t g_00EC2B50; // 0x00EC2B50

// Reconstructed functions.
uint32_t render_target__init(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi);

} // namespace glue
} // namespace mkdx
