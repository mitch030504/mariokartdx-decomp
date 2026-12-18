// ---------------------------------------------------------------------------
// intrusive.h - reconstructed glue sources, group "intrusive"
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
//   +0x0C
//   +0x20

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00EAFB50; // 0x00EAFB50

// Reconstructed functions.
uint32_t intrusive_list_splice_008D6150(uint32_t in_eax, uint32_t self);

} // namespace glue
} // namespace mkdx
