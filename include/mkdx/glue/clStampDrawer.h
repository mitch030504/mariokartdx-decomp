// ---------------------------------------------------------------------------
// clStampDrawer.h - reconstructed glue sources, group "clStampDrawer"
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

// Owner type in the validated type corpus: clStampDrawer

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04
//   +0x08
//   +0x0C
//   +0x10
//   +0x14
//   +0x18
//   +0x1C  (stamp_data)
//   +0x20
//   +0x24
//   +0x1D4
//   +0x4DC  (stamp_obj)
//   +0x5B0  (task_5b0)
//   +0x5B4  (task_5b4)
//   +0x5B8  (task_5b8)
//   +0x5BC  (stamp_effect)
//   +0xEEC
//   +0xFFFFFFF4

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAD0B0; // 0x00EAD0B0
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EAF4B0; // 0x00EAF4B0
extern uint32_t g_00EAF4B8; // 0x00EAF4B8
extern uint32_t g_00EC3740; // 0x00EC3740

// Reconstructed functions.
uint32_t sub_007F4860(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a6, uint32_t a2);
uint32_t clStampDrawer__vslot2_00A0971C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t clStampDrawer__dtor_00A0971C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);

} // namespace glue
} // namespace mkdx
