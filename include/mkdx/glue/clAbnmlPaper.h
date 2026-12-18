// ---------------------------------------------------------------------------
// clAbnmlPaper.h - reconstructed glue sources, group "clAbnmlPaper"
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

// Owner type in the validated type corpus: clAbnmlPaper

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04
//   +0x0C
//   +0x10
//   +0x14
//   +0x18
//   +0x28
//   +0x2C
//   +0x68
//   +0xD0
//   +0xF8
//   +0x844
//   +0xC3C

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAEE68; // 0x00EAEE68
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t clAbnmlPaper__dtor_009BE1BC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t clAbnmlPaper__vslot2_009BE1BC(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t clAbnmlPaper__vslot12_009BE1BC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);

} // namespace glue
} // namespace mkdx
