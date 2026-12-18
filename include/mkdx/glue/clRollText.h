// ---------------------------------------------------------------------------
// clRollText.h - reconstructed glue sources, group "clRollText"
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

// Owner type in the validated type corpus: clRollText

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04
//   +0x08
//   +0x10  (m_font)
//   +0x24
//   +0x74
//   +0x2AC
//   +0x2B0
//   +0x2B4  (m_pTextTable)
//   +0x2B8  (m_textIndex)
//   +0x2BC  (m_bVisible)
//   +0xFFFFFFF4

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t clRollText__dtor_00A03CAC(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t clRollText__dtor_delete_00A03CAC(uint32_t self, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t clRollText__vslot2_00A03CAC();
uint32_t sub_007C3A80(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4);
uint32_t clRollText__vslot3_00A03CAC(uint32_t self);
uint32_t clRollText__vslot4_00A03CAC(uint32_t in_eax, uint32_t self);
uint32_t table_dispatch_007C3B60(uint32_t self, uint32_t a1);

} // namespace glue
} // namespace mkdx
