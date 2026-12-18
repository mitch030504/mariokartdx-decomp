// ---------------------------------------------------------------------------
// Null.h - reconstructed glue sources, group "Null"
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
//   +0x04
//   +0x08
//   +0x0C
//   +0x10
//   +0x14
//   +0x1C
//   +0x40
//   +0x8C
//   +0x90
//   +0x94
//   +0x98
//   +0xB0
//   +0xCC
//   +0xFFFFFFF4
//   +0xFFFFFFF8
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00EC2B28; // 0x00EC2B28
extern uint32_t g_00EC2B40; // 0x00EC2B40
extern uint32_t g_00EC2B50; // 0x00EC2B50

// Reconstructed functions.
uint32_t sub_0089E050(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a5);
uint32_t sub_0089FF60(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t sub_008A04F0(uint32_t in_esi, uint32_t in_edi);
uint32_t sub_008A1390(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a9);
uint32_t sub_008A2180(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t sub_008A25A0(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_008A2960(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);

} // namespace glue
} // namespace mkdx
