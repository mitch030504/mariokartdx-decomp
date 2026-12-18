// ---------------------------------------------------------------------------
// clUniqueChipRudder.h - reconstructed glue sources, group "clUniqueChipRudder"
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

// Owner type in the validated type corpus: clSpeCarUniqueBase::clUniqueChipRudder

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x24
//   +0x7C
//   +0xA4
//   +0xCC
//   +0xD0
//   +0x8A4

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00A57ABC; // 0x00A57ABC

// Reconstructed functions.
uint32_t clUniqueChipRudder__dtor_delete_009BE358(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a1, uint32_t a2);

} // namespace glue
} // namespace mkdx
