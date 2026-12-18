// ---------------------------------------------------------------------------
// _Locimp.h - reconstructed glue sources, group "_Locimp"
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

// Owner type in the validated type corpus: std::locale::_Locimp

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x01
//   +0x04
//   +0x08  (field_008)
//   +0x0C  (field_00C)
//   +0x10  (field_010)
//   +0x14  (field_014)
//   +0x18  (field_018)
//   +0xFFFFFFF4
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_009B0DE4; // 0x009B0DE4
extern uint32_t g_009B0DE5; // 0x009B0DE5
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t sub_0074F700(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t sub_0074F800(uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t sub_00772AC0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_00772B00(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);

} // namespace glue
} // namespace mkdx
