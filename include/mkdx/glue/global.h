// ---------------------------------------------------------------------------
// global.h - reconstructed glue sources, group "global"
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
//   +0x38
//   +0x3C
//   +0x44
//   +0x18C

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00948D70; // 0x00948D70
extern uint32_t g_00AAA5A0; // 0x00AAA5A0
extern uint32_t g_00EAEE80; // 0x00EAEE80
extern uint32_t g_00EAEEC0; // 0x00EAEEC0
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t global_task_state_is_9_00749600();
uint32_t global_object_release_00772240(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t global_pool_clear_008736B0(uint32_t in_ebx, uint32_t in_esi);
uint32_t global_get_AAA5A0_008B307F();

} // namespace glue
} // namespace mkdx
