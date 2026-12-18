// ---------------------------------------------------------------------------
// clAbnmlKakukaku.h - reconstructed glue sources, group "clAbnmlKakukaku"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 6 functions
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

// Owner type in the validated type corpus: clAbnmlKakukaku

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04
//   +0x08
//   +0x0C
//   +0x10
//   +0x14
//   +0x18
//   +0x1C
//   +0x20
//   +0x24
//   +0x28
//   +0x2C
//   +0x30  (m_effect_obj)
//   +0x34  (m_attach_obj)
//   +0x38  (m_attach_key)
//   +0x3C  (m_delta_value)
//   +0xD0
//   +0x108
//   +0x228
//   +0x498
//   +0x49C
//   +0x4A0
//   +0x4A4
//   +0x4A8
//   +0x4AC
//   +0x4B0
//   +0x4B4
//   +0x4B8
//   +0x4BC
//   +0x4C0
//   +0x4C4
//   +0x4C8
//   +0x4CC
//   +0x4D0
//   +0x4D4
//   +0x4E0
//   +0x4E4
//   +0x4E8
//   +0x4EC
//   +0x8A4
//   +0xFFFFFFD0
//   +0xFFFFFFE4
//   +0xFFFFFFF0
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t sub_00643B20(uint32_t in_eax, uint32_t self);
uint32_t clAbnmlKakukaku__dtor_009BDFD4(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t clAbnmlKakukaku__vslot2_009BDFD4(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t table_dispatch_00643E50(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t clAbnmlKakukaku__vslot12_009BDFD4(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t clAbnmlKakukaku__member_0068A260(uint32_t in_eax, uint32_t in_esi, uint32_t a3, uint32_t a0, uint32_t a1);

} // namespace glue
} // namespace mkdx
