// ---------------------------------------------------------------------------
// StandardHash.h - reconstructed glue sources, group "StandardHash"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 13 functions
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

// Owner type in the validated type corpus: bm3::StandardHash

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x02
//   +0x04  (_reserved_0004)
//   +0x08  (tree1_head)
//   +0x0C  (tree1_size)
//   +0x10  (_reserved_0010)
//   +0x14  (tree2_head)
//   +0x15
//   +0x18  (tree2_size)
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t sub_008A6610(uint32_t self, uint32_t in_esi, uint32_t a1);
uint32_t StandardHash__dtor_00A16984(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_008A6710(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t StandardHash__dtor_delete_00A16984(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t StandardHash__vslot2_00A16984(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t StandardHash__vslot3_00A16984(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t StandardHash__vslot4_00A16984(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t StandardHash__vslot5_00A16984(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a1);
uint32_t sub_008A6940(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t helper_StandardHash_008A69D0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a10);
uint32_t sub_008A6B40(uint32_t self, uint32_t in_esi, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
uint32_t sub_008A6C70(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t sub_008A6CD0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a6, uint32_t a0, uint32_t a1, uint32_t a2);

} // namespace glue
} // namespace mkdx
