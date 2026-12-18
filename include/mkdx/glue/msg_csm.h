// ---------------------------------------------------------------------------
// msg_csm.h - reconstructed glue sources, group "msg_csm"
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
//   +0x01
//   +0x04
//   +0x08
//   +0x0C
//   +0x10
//   +0x14
//   +0x1C
//   +0x38
//   +0xB4
//   +0xB8
//   +0x414
//   +0x418
//   +0xFFFFFF9C
//   +0xFFFFFFA0
//   +0xFFFFFFA4
//   +0xFFFFFFA8
//   +0xFFFFFFAC
//   +0xFFFFFFB2
//   +0xFFFFFFB3
//   +0xFFFFFFB4
//   +0xFFFFFFC4
//   +0xFFFFFFC8
//   +0xFFFFFFD0
//   +0xFFFFFFE0
//   +0xFFFFFFE4
//   +0xFFFFFFEC
//   +0xFFFFFFF0
//   +0xFFFFFFF4
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943434; // 0x00943434
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00A95970; // 0x00A95970
extern uint32_t g_00A95974; // 0x00A95974
extern uint32_t g_00AA5BCC; // 0x00AA5BCC
extern uint32_t g_00EAD0C0; // 0x00EAD0C0
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t sub_00690390(uint32_t in_ebx, uint32_t in_edi);
uint32_t sub_00745AA0(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t sub_00745CD0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2);

} // namespace glue
} // namespace mkdx
