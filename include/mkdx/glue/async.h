// ---------------------------------------------------------------------------
// async.h - reconstructed glue sources, group "async"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 3 functions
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
//   +0x30

// Guest globals referenced by this group (image addresses).
extern uint32_t g_009430B8; // 0x009430B8
extern uint32_t g_00943180; // 0x00943180
extern uint32_t g_009431A4; // 0x009431A4
extern uint32_t g_009431C0; // 0x009431C0
extern uint32_t g_009431E0; // 0x009431E0
extern uint32_t g_009431E4; // 0x009431E4
extern uint32_t g_009431E8; // 0x009431E8
extern uint32_t g_00EAFB14; // 0x00EAFB14
extern uint32_t g_00EAFB1C; // 0x00EAFB1C
extern uint32_t g_00EAFB20; // 0x00EAFB20

// Reconstructed functions.
uint32_t async_file_worker_thread_008D9980(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t async_file_slot_alloc_008D9E30(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t async_file_open_008D9F10(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1);

} // namespace glue
} // namespace mkdx
