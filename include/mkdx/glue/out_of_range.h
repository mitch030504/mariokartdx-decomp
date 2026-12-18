// ---------------------------------------------------------------------------
// out_of_range.h - reconstructed glue sources, group "out_of_range"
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

// Owner type in the validated type corpus: std::out_of_range

// Reconstructed functions.
uint32_t sub_008B2C13(uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t sub_008B2C43(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t sub_008B3B4B(uint32_t in_edi, uint32_t a1);

} // namespace glue
} // namespace mkdx
