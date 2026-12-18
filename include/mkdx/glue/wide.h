// ---------------------------------------------------------------------------
// wide.h - reconstructed glue sources, group "wide"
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

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04
//   +0x20

// Guest globals referenced by this group (image addresses).
extern uint32_t g_0094316C; // 0x0094316C
extern uint32_t g_00943170; // 0x00943170
extern uint32_t g_009431D4; // 0x009431D4
extern uint32_t g_009432FC; // 0x009432FC
extern uint32_t g_00943438; // 0x00943438

// Reconstructed functions.
uint32_t wide_string_find_00870000(uint32_t in_eax, uint32_t in_esi);
uint32_t wide_string_compare_locked_00871DF0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);

} // namespace glue
} // namespace mkdx
