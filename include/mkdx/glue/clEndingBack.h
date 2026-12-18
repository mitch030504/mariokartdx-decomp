// ---------------------------------------------------------------------------
// clEndingBack.h - reconstructed glue sources, group "clEndingBack"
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

// Owner type in the validated type corpus: clEndingBack

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x80
//   +0x8C  (m_finished)

// Reconstructed functions.
uint32_t clEndingBack__dtor_00A03C70(uint32_t self);
uint32_t clEndingBack__vslot2_00A03C70(uint32_t in_eax, uint32_t self);

} // namespace glue
} // namespace mkdx
