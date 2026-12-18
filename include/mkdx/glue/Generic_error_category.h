// ---------------------------------------------------------------------------
// _Generic_error_category.h - reconstructed glue sources, group "_Generic_error_category"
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

// Owner type in the validated type corpus: std::_Generic_error_category

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04

// Reconstructed functions.
uint32_t get_field_008B2E8E(uint32_t self);
uint32_t table_dispatch_008B2EC4(uint32_t self, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);

} // namespace glue
} // namespace mkdx
