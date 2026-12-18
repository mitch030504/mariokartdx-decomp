// ---------------------------------------------------------------------------
// attract.h - reconstructed glue sources, group "attract"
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
//   +0x20
//   +0x2C

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00A9F294; // 0x00A9F294
extern uint32_t g_00A9F298; // 0x00A9F298
extern uint32_t g_00A9F29C; // 0x00A9F29C
extern uint32_t g_00A9F2A0; // 0x00A9F2A0
extern uint32_t g_00EAEEB4; // 0x00EAEEB4
extern uint32_t g_00EAF480; // 0x00EAF480

// Reconstructed functions.
uint32_t attract_play_demo_loader_helper_0061BE70(uint32_t in_esi, uint32_t in_edi, uint32_t a0);

} // namespace glue
} // namespace mkdx
