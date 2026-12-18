// ---------------------------------------------------------------------------
// loudness.h - reconstructed glue sources, group "loudness"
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

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00EC38C8; // 0x00EC38C8
extern uint32_t g_00EC38CC; // 0x00EC38CC
extern uint32_t g_00EC38D0; // 0x00EC38D0
extern uint32_t g_00EC38D4; // 0x00EC38D4

// Reconstructed functions.
uint32_t loudness_meter_init_008F0090(uint32_t in_esi);

} // namespace glue
} // namespace mkdx
