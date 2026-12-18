// ---------------------------------------------------------------------------
// serial.h - reconstructed glue sources, group "serial"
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
//   +0x0C
//   +0x4B
//   +0x4F
//   +0x53
//   +0x57
//   +0x5A
//   +0x5E
//   +0x62
//   +0x66
//   +0x69
//   +0x6D
//   +0x71
//   +0x75
//   +0x78
//   +0x7C
//   +0x80
//   +0x84
//   +0x87
//   +0x8B
//   +0x8F
//   +0x93
//   +0x98
//   +0x9C
//   +0xA0
//   +0x100
//   +0x102
//   +0x104
//   +0x108

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943180; // 0x00943180
extern uint32_t g_009431C0; // 0x009431C0
extern uint32_t g_00EAFB10; // 0x00EAFB10
extern uint32_t g_00EC5C00; // 0x00EC5C00
extern uint32_t g_00EC6261; // 0x00EC6261

// Reconstructed functions.
uint32_t serial_queue_write_008AFE60(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a2);
uint32_t serial_queue_flush_008B0240(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t serial_ring_push_byte_008B0390(uint32_t in_ebx, uint32_t in_esi, uint32_t a3, uint32_t a0);
uint32_t serial_ring_pop_bytes_008B04D0(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);

} // namespace glue
} // namespace mkdx
