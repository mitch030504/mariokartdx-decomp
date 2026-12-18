// ---------------------------------------------------------------------------
// clCSVObject.h - reconstructed glue sources, group "clCSVObject"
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

// Owner type in the validated type corpus: xelib::clCSVObject

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04  (m_pData)
//   +0x08
//   +0x0C
//   +0x10
//   +0x14
//   +0x18
//   +0x1C
//   +0x20
//   +0x24
//   +0x28
//   +0x34
//   +0x38
//   +0x3C
//   +0x40
//   +0x5C
//   +0x6C
//   +0x70
//   +0x88
//   +0xFFFFFFCC
//   +0xFFFFFFD0
//   +0xFFFFFFD4
//   +0xFFFFFFE0
//   +0xFFFFFFE4
//   +0xFFFFFFE8
//   +0xFFFFFFEC
//   +0xFFFFFFF0
//   +0xFFFFFFF4
//   +0xFFFFFFF8
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_0094316C; // 0x0094316C
extern uint32_t g_00943170; // 0x00943170
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_0094352C; // 0x0094352C
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t sub_008058F0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t clCSVObject__vslot3_00A10210(uint32_t a1, uint32_t a0);
uint32_t clCSVObject__dtor_00A10210(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t sub_00833870(uint32_t in_ebx, uint32_t in_esi, uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t sub_008338F0(uint32_t in_esi, uint32_t in_edi);
uint32_t clCSVObject__column_index(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t clCSVObject__get_int_cell(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);

} // namespace glue
} // namespace mkdx
