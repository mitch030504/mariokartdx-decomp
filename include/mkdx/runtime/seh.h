// ---------------------------------------------------------------------------
// seh.h - reconstructed runtime sources, group "seh"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 5 functions
//
// Every declaration carries the guest VA in its comment; the corresponding
// lifted body is kept under lift/<VA>.c of the batch directory. This is a
// source reconstruction, not a drop-in replacement.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/runtime/externals.h"
#include "mkdx/runtime/model.h"

namespace mkdx {
namespace runtime {

// Reconstructed functions.
uint32_t seh_unwind_00404672(uint32_t a0);
uint32_t seh_unwind(uint32_t a0);
uint32_t seh_unwind_b(uint32_t in_esi, uint32_t a1);
uint32_t seh_unwind_d(uint32_t self, uint32_t in_esi, uint32_t a1);
uint32_t seh_unwind_c(uint32_t in_esi, uint32_t a1);

} // namespace runtime
} // namespace mkdx
