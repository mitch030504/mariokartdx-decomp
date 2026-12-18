// ---------------------------------------------------------------------------
// clActor.h - reconstructed glue sources, group "clActor"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 4 functions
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

// Owner type in the validated type corpus: nsKameck::clActor

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04
//   +0x08
//   +0x10
//   +0xC0  (m_pHandle)
//   +0xC4  (m_nHandleState)
//   +0xC8  (m_handle0Vtable)
//   +0xCC  (m_handle0Target)
//   +0xD0  (m_handle0TargetType)
//   +0xD4  (m_handle0Magic)
//   +0xD8  (m_handle0Valid)
//   +0xDC  (m_handle1Vtable)
//   +0xE0  (m_handle1Target)
//   +0xE4  (m_handle1TargetType)
//   +0xE8  (m_handle1Magic)
//   +0xEC  (m_handle1Valid)
//   +0xF0  (m_bActive)
//   +0xF4  (m_nIndex)
//   +0xF8  (m_nState)
//   +0xFC  (m_floatBlock)
//   +0x100
//   +0x104
//   +0x108
//   +0x10C
//   +0x110
//   +0x114
//   +0x118
//   +0x11C
//   +0x120
//   +0x124
//   +0x128
//   +0x12C
//   +0x130
//   +0x134
//   +0x138
//   +0xFFFFFFF4
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t sub_00739B40(uint32_t self, uint32_t in_esi, uint32_t a0, uint32_t a1);
uint32_t clActor__dtor_009F05BC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_00739C70(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a5);
uint32_t table_dispatch_00739D20(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);

} // namespace glue
} // namespace mkdx
