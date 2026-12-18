// ---------------------------------------------------------------------------
// clEndingTop.h - reconstructed glue sources, group "clEndingTop"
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

// Owner type in the validated type corpus: clEndingTop

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04
//   +0x08
//   +0x0C
//   +0x10
//   +0x14
//   +0x1C
//   +0x64
//   +0x80
//   +0xB4  (m_finished)
//   +0xB5  (m_roll_active)
//   +0xB8  (m_roll_step)

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t clEndingTop__dtor_delete_00A03D38(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_007C47B0(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2);
uint32_t clEndingTop__dtor_00A03D38(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t clEndingTop__vslot3_00A03D38(uint32_t self, uint32_t in_esi);
uint32_t clEndingTop__vslot2_00A03D38(uint32_t in_eax, uint32_t self);
uint32_t msg_loop_image01_tex_007C4A70(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t helper_clEndingTop_007C4BF0(uint32_t a0, uint32_t a1);

} // namespace glue
} // namespace mkdx
