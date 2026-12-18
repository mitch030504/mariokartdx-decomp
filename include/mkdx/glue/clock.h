// ---------------------------------------------------------------------------
// clock.h - reconstructed glue sources, group "clock"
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
//   +0x08
//   +0x0C
//   +0x10
//   +0x14
//   +0x18
//   +0x1C
//   +0x20
//   +0x24
//   +0x28

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943000; // 0x00943000
extern uint32_t g_00943004; // 0x00943004
extern uint32_t g_00943008; // 0x00943008
extern uint32_t g_009430FC; // 0x009430FC
extern uint32_t g_009431A4; // 0x009431A4
extern uint32_t g_009431F8; // 0x009431F8
extern uint32_t g_00A57ABC; // 0x00A57ABC

// Reconstructed functions.
uint32_t clock_time_arithmetic_008544C0(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a7, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t clock_time_normalize(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t clock_set_local_time_00854890(uint32_t in_ebx, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t crt_alldiv_008F1AE0(uint32_t self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7);

} // namespace glue
} // namespace mkdx
