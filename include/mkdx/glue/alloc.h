// ---------------------------------------------------------------------------
// alloc.h - reconstructed glue sources, group "alloc"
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
//   +0xA8
//   +0xAC
//   +0x100
//   +0x135
//   +0x13C
//   +0x140
//   +0x18C
//   +0x56C
//   +0x570
//   +0xFFFFFFA8
//   +0xFFFFFFAC
//   +0xFFFFFFB0
//   +0xFFFFFFB4
//   +0xFFFFFFCC
//   +0xFFFFFFD0
//   +0xFFFFFFD4
//   +0xFFFFFFD8
//   +0xFFFFFFDC
//   +0xFFFFFFE0
//   +0xFFFFFFE4
//   +0xFFFFFFE8
//   +0xFFFFFFEC
//   +0xFFFFFFF0
//   +0xFFFFFFF4
//   +0xFFFFFFF8

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943374; // 0x00943374
extern uint32_t g_009434CC; // 0x009434CC
extern uint32_t g_00943658; // 0x00943658
extern uint32_t g_0094365C; // 0x0094365C
extern uint32_t g_00948D70; // 0x00948D70
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EABAA8; // 0x00EABAA8
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EAF4C0; // 0x00EAF4C0
extern uint32_t g_00EC2B28; // 0x00EC2B28
extern uint32_t g_00EC2B50; // 0x00EC2B50

// Reconstructed functions.
uint32_t alloc_checked_00869460(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t alloc_checked_008734F0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t alloc_children_0xA8(uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);

} // namespace glue
} // namespace mkdx
