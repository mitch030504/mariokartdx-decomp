// ---------------------------------------------------------------------------
// tree.h - reconstructed glue sources, group "tree"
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
//   +0x15
//   +0x1C
//   +0x20
//   +0x40
//   +0x44
//   +0x4C
//   +0x50
//   +0x54
//   +0x58
//   +0x5C
//   +0x108
//   +0x3D0
//   +0x500
//   +0x504
//   +0xFFFFFFFC

// Reconstructed functions.
uint32_t tree_child_find_00860B70(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t tree_child_find_recursive_00862210(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t tree_find_by_id_and_bits_00863270(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t tree_lower_bound_00891530(uint32_t in_eax, uint32_t a1);

} // namespace glue
} // namespace mkdx
