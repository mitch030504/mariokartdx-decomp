// ---------------------------------------------------------------------------
// anim.h - reconstructed glue sources, group "anim"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 6 functions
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
//   +0x08
//   +0x14
//   +0x38
//   +0x58
//   +0x64
//   +0x78
//   +0x7C
//   +0x80
//   +0x84
//   +0x88
//   +0x8A
//   +0x8B
//   +0x8C
//   +0xC0
//   +0xC4
//   +0xC8

// Reconstructed functions.
uint32_t anim_tick_to_frame_00786D80(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);
uint32_t anim_timer_reset_00786DF0(uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t anim_tick_advance_00786F30(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t a5, uint32_t a0, uint32_t a1);
uint32_t notify_state_begin(uint32_t in_eax);
uint32_t notify_state_end(uint32_t in_eax);
uint32_t table_dispatch_007E2600(uint32_t self, uint32_t in_esi, uint32_t in_edi);

} // namespace glue
} // namespace mkdx
