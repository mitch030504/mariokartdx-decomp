// ---------------------------------------------------------------------------
// helper.h - reconstructed glue sources, group "helper"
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
//   +0x01
//   +0x04
//   +0x0C
//   +0x48
//   +0x4C

// Reconstructed functions.
uint32_t helper_release_members_006F7750(uint32_t self, uint32_t in_esi);
uint32_t helper_release_members_006F7780(uint32_t self, uint32_t in_esi);
uint32_t helper_release_members_006F77B0(uint32_t self, uint32_t in_esi);
uint32_t helper_SpriteAnimeTextureProducer_0088D750(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);

} // namespace glue
} // namespace mkdx
