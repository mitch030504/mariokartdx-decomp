// ---------------------------------------------------------------------------
// clHitHeightField.h - reconstructed glue sources, group "clHitHeightField"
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

// Owner type in the validated type corpus: xelib::clHitHeightField

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04  (grid_desc)
//   +0x08  (edge_array)
//   +0x0C  (state_flags)
//   +0x10  (cell_ptr_array)
//   +0x40
//   +0x44  (bounds)
//   +0x48
//   +0x4C
//   +0x50
//   +0x54
//   +0x58
//   +0x5C  (cell_count)
//   +0x60  (cell_extents)
//   +0x64
//   +0x68
//   +0x6C
//   +0x70
//   +0x74
//   +0x78
//   +0x7C
//   +0x80  (cell_object_vector)
//   +0x84
//   +0x90  (transform)
//   +0x94
//   +0x98
//   +0x9C
//   +0xA0
//   +0xA4
//   +0xA8
//   +0xAC
//   +0xB0
//   +0xB4
//   +0xB8
//   +0xBC
//   +0xC0
//   +0xC4
//   +0xC8
//   +0xCC
//   +0xFFFFFFF4

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t sub_008572C0(uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6);
uint32_t clHitHeightField__reset_vec3_00857330(uint32_t self);
uint32_t sub_008592D0(uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t clHitHeightField__dtor_00A11944(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);

} // namespace glue
} // namespace mkdx
