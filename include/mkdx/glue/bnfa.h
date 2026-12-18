// ---------------------------------------------------------------------------
// bnfa.h - reconstructed glue sources, group "bnfa"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 1 functions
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
//   +0x18
//   +0x1C
//   +0x20
//   +0x24

// Guest globals referenced by this group (image addresses).
extern uint32_t g_009430BC; // 0x009430BC
extern uint32_t g_009430C0; // 0x009430C0
extern uint32_t g_009431B8; // 0x009431B8
extern uint32_t g_009431BC; // 0x009431BC
extern uint32_t g_00943478; // 0x00943478
extern uint32_t g_00A58AC8; // 0x00A58AC8
extern uint32_t g_00EAFA6C; // 0x00EAFA6C
extern uint32_t g_00EAFB20; // 0x00EAFB20

// Reconstructed functions.
uint32_t bnfa_thread_init_008D9C30(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);

} // namespace glue
} // namespace mkdx
