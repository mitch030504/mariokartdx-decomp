// ---------------------------------------------------------------------------
// continue.h - reconstructed glue sources, group "continue"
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
//   +0xD4
//   +0xD8
//   +0xDC
//   +0xE0
//   +0x108
//   +0x190
//   +0x1A8

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00EAEE5C; // 0x00EAEE5C
extern uint32_t g_00EAEE6C; // 0x00EAEE6C
extern uint32_t g_00EB8F88; // 0x00EB8F88
extern uint32_t g_00EC2A08; // 0x00EC2A08

// Reconstructed functions.
uint32_t continue_scene_enable_007BE960(uint32_t self, uint32_t in_ebx, uint32_t in_esi);
uint32_t continue_available_007BEAB0();

} // namespace glue
} // namespace mkdx
