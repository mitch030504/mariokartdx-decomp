// ---------------------------------------------------------------------------
// mat4.h - reconstructed glue sources, group "mat4"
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

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04
//   +0x08
//   +0x0C
//   +0x10
//   +0x14
//   +0x18
//   +0x1C
//   +0x20
//   +0x24
//   +0x28
//   +0x2C
//   +0x30
//   +0x34
//   +0x38
//   +0x3C

// Reconstructed functions.
uint32_t mat4_sub(uint32_t in_eax, uint32_t self, uint32_t a0);
uint32_t mat4_vec4_transform_batch(uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t mat4_build_and_mul_vec4(uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);

} // namespace glue
} // namespace mkdx
