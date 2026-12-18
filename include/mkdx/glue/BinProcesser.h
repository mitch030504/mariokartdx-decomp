// ---------------------------------------------------------------------------
// BinProcesser.h - reconstructed glue sources, group "BinProcesser"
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

// Owner type in the validated type corpus: xelib::clFile::BinProcesser

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04  (owner)
//   +0x08  (released)
//   +0x0C
//   +0x10
//   +0x1C
//   +0x20
//   +0x24
//   +0x28

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00943780; // 0x00943780
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EC374C; // 0x00EC374C

// Reconstructed functions.
uint32_t BinProcesser__vslot2_00A11034(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t BinProcesser__dtor_00A11034(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t sub_00849560(uint32_t self, uint32_t in_esi, uint32_t a4, uint32_t a0, uint32_t a1);

} // namespace glue
} // namespace mkdx
