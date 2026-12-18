// ---------------------------------------------------------------------------
// qpc.h - reconstructed glue sources, group "qpc"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 5 functions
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
//   +0x01
//   +0x08
//   +0x10
//   +0x14
//   +0x18
//   +0x1C
//   +0x20
//   +0x24
//   +0x38
//   +0x3E8

// Guest globals referenced by this group (image addresses).
extern uint32_t g_0094318C; // 0x0094318C
extern uint32_t g_00943190; // 0x00943190
extern uint32_t g_00EC50D1; // 0x00EC50D1
extern uint32_t g_00EC50D8; // 0x00EC50D8
extern uint32_t g_00EC50DC; // 0x00EC50DC
extern uint32_t g_00EC50E0; // 0x00EC50E0
extern uint32_t g_00EC50E4; // 0x00EC50E4
extern uint32_t g_00EC50E8; // 0x00EC50E8
extern uint32_t g_00EC50EC; // 0x00EC50EC
extern uint32_t g_00EC50F0; // 0x00EC50F0
extern uint32_t g_00EC50F4; // 0x00EC50F4

// Reconstructed functions.
uint32_t qpc_elapsed_seconds_00658DE0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t qpc_elapsed_0084BDF0(uint32_t in_esi, uint32_t a1, uint32_t a0);
uint32_t qpc_frequency_0086FAE0(uint32_t a0);
uint32_t qpc_timestamp_0086FB50(uint32_t in_esi, uint32_t a1);
uint32_t qpc_elapsed_seconds_0086FB90(uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2);

} // namespace glue
} // namespace mkdx
