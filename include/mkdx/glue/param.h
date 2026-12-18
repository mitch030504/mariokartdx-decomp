// ---------------------------------------------------------------------------
// param.h - reconstructed glue sources, group "param"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 7 functions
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
//   +0x64
//   +0x84
//   +0x8C
//   +0x90
//   +0x94
//   +0x98
//   +0x9C
//   +0xA0
//   +0x9907C8
//   +0xA9CA80

// Guest globals referenced by this group (image addresses).
extern uint32_t g_009907C8; // 0x009907C8
extern uint32_t g_00A918EC; // 0x00A918EC
extern uint32_t g_00A9C714; // 0x00A9C714
extern uint32_t g_00A9C718; // 0x00A9C718
extern uint32_t g_00A9C734; // 0x00A9C734
extern uint32_t g_00A9C738; // 0x00A9C738
extern uint32_t g_00A9CA80; // 0x00A9CA80
extern uint32_t g_00A9CB48; // 0x00A9CB48
extern uint32_t g_00EAEEC4; // 0x00EAEEC4

// Reconstructed functions.
uint32_t param_block_reset_00776440(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);
uint32_t param_flags_export_007764F0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t param_state_export_007765E0(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t param_query_enable_007816B0(uint32_t in_eax, uint32_t in_esi);
uint32_t param_query_enable_multi_00782B90(uint32_t in_esi, uint32_t in_edi);
uint32_t param_state_all_set_007A6BE0(uint32_t in_eax, uint32_t in_esi);
uint32_t param_block_reset_007AC7A0(uint32_t in_eax, uint32_t in_esi);

} // namespace glue
} // namespace mkdx
