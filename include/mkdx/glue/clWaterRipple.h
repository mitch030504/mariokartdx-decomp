// ---------------------------------------------------------------------------
// clWaterRipple.h - reconstructed glue sources, group "clWaterRipple"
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

// Owner type in the validated type corpus: clWaterRipple

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04  (m_active)
//   +0x08  (m_matrix)
//   +0x0C
//   +0x10
//   +0x14
//   +0x18
//   +0x1C
//   +0x20
//   +0x24
//   +0x28
//   +0x2C
//   +0x30
//   +0x34
//   +0x38
//   +0x3C
//   +0x40
//   +0x44
//   +0x48  (m_pResource)
//   +0x4C  (m_progress)
//   +0x50  (m_progressStep)
//   +0x54  (m_progressMax)
//   +0x58  (m_time)
//   +0x134
//   +0xFFFFFFF8
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00000048; // 0x00000048
extern uint32_t g_00943374; // 0x00943374
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_009434CC; // 0x009434CC
extern uint32_t g_00943658; // 0x00943658
extern uint32_t g_0094365C; // 0x0094365C
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t sub_0076DFC0(uint32_t in_eax);
uint32_t sub_0076E040(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t clWaterRipple__vector_grow_0076E4F0(uint32_t in_ebx, uint32_t in_edi, uint32_t a1);
uint32_t clWaterRipple__vector_grow_tail_0076E547(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0);

} // namespace glue
} // namespace mkdx
