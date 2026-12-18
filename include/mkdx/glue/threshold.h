// ---------------------------------------------------------------------------
// threshold.h - reconstructed glue sources, group "threshold"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 4 functions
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
//   +0x08
//   +0x0C
//   +0x14
//   +0x18
//   +0xC0
//   +0xC4
//   +0xFFFFFFEC
//   +0xFFFFFFF0
//   +0xFFFFFFF4
//   +0xFFFFFFF8
//   +0xFFFFFFFC

// Reconstructed functions.
uint32_t threshold_slot_release_00739660(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t threshold_slot_claim_00739740(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t fpu_leaf_007399E0(uint32_t in_eax, uint32_t self);
uint32_t threshold_slot_select_00739A60(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);

} // namespace glue
} // namespace mkdx
