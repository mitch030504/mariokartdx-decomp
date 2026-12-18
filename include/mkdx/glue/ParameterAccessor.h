// ---------------------------------------------------------------------------
// ParameterAccessor.h - reconstructed glue sources, group "ParameterAccessor"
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

// Owner type in the validated type corpus: ParameterAccessor

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04
//   +0x08
//   +0x0C
//   +0x10
//   +0x11
//   +0x14
//   +0x18
//   +0x1C
//   +0x20
//   +0x21
//   +0x28
//   +0x2C
//   +0x30
//   +0x34
//   +0x38
//   +0x3A
//   +0x44
//   +0x48
//   +0x4C
//   +0x50
//   +0xFFFFFFBC
//   +0xFFFFFFC0
//   +0xFFFFFFC4
//   +0xFFFFFFC8
//   +0xFFFFFFD8
//   +0xFFFFFFDC
//   +0xFFFFFFE4
//   +0xFFFFFFE8
//   +0xFFFFFFF0
//   +0xFFFFFFF4
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943374; // 0x00943374
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_009434CC; // 0x009434CC
extern uint32_t g_00943658; // 0x00943658
extern uint32_t g_0094365C; // 0x0094365C
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t sub_008832D0(uint32_t self);
uint32_t table_dispatch_008832E0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_00883310(uint32_t in_eax, uint32_t d0, uint32_t a0, uint32_t a1);
uint32_t sub_00883650(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_0088B5E0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t sub_0088DDE0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_0088E0E0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);

} // namespace glue
} // namespace mkdx
