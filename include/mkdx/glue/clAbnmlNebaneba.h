// ---------------------------------------------------------------------------
// clAbnmlNebaneba.h - reconstructed glue sources, group "clAbnmlNebaneba"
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

// Owner type in the validated type corpus: clAbnmlNebaneba

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04
//   +0x08
//   +0x09
//   +0x0C
//   +0x10
//   +0x14
//   +0x18
//   +0x1C
//   +0x20
//   +0x24
//   +0x28
//   +0x2C
//   +0x30  (m_reserved_0x30)
//   +0x34  (m_reserved_0x34)
//   +0x38  (m_reserved_0x38)
//   +0x3C  (m_effect_obj_a)
//   +0x40  (m_effect_obj_b)
//   +0xD0
//   +0xF8
//   +0x108
//   +0x228
//   +0x4E0
//   +0x4E4
//   +0x4E8
//   +0x4EC
//   +0xC3C
//   +0xFFFFFFF8

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00EAEE68; // 0x00EAEE68
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t sub_00646CF0(uint32_t in_eax, uint32_t self, uint32_t d0);
uint32_t clAbnmlNebaneba__dtor_009BE0AC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t clAbnmlNebaneba__vslot2_009BE0AC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t clAbnmlNebaneba__vslot3_009BE0AC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);

} // namespace glue
} // namespace mkdx
