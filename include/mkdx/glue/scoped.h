// ---------------------------------------------------------------------------
// scoped.h - reconstructed glue sources, group "scoped"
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
//   +0x0C
//   +0x10

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943180; // 0x00943180
extern uint32_t g_009431C0; // 0x009431C0
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t scoped_mutex_006F9D30(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t scoped_mutex_006FD870(uint32_t in_eax, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t scoped_mutex_006FD910(uint32_t in_eax, uint32_t d0, uint32_t in_esi, uint32_t in_edi);
uint32_t scoped_mutex_call_007721F0(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);

} // namespace glue
} // namespace mkdx
