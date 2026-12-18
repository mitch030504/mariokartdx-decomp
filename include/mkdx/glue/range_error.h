// ---------------------------------------------------------------------------
// range_error.h - reconstructed glue sources, group "range_error"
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

// Owner type in the validated type corpus: std::range_error

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04
//   +0x10
//   +0x14
//   +0x44
//   +0x48
//   +0x49
//   +0x4A
//   +0x4C
//   +0xFFFFFF90
//   +0xFFFFFF9C
//   +0xFFFFFFAC
//   +0xFFFFFFB0
//   +0xFFFFFFCC
//   +0xFFFFFFD4
//   +0xFFFFFFE4
//   +0xFFFFFFE8
//   +0xFFFFFFF0
//   +0xFFFFFFF4

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_009434AC; // 0x009434AC
extern uint32_t g_009434B8; // 0x009434B8
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EC5B6C; // 0x00EC5B6C

// Reconstructed functions.
uint32_t range_error__member_0074D358(uint32_t in_ebx, uint32_t in_edi, uint32_t a1);
uint32_t sub_0074D3C8(uint32_t in_edi, uint32_t a0);
uint32_t sub_0074D3F1(uint32_t in_edi, uint32_t a1);
uint32_t sub_0074D430(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t sub_0074D6F0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);

} // namespace glue
} // namespace mkdx
