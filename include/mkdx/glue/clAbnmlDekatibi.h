// ---------------------------------------------------------------------------
// clAbnmlDekatibi.h - reconstructed glue sources, group "clAbnmlDekatibi"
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

// Owner type in the validated type corpus: clAbnmlDekatibi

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
//   +0x30  (m_unk_30)
//   +0x34  (m_unk_34)
//   +0x38  (m_unk_38)
//   +0x3C  (m_scale_rate)
//   +0x40  (m_scale_offset)
//   +0x44  (m_slot_index)
//   +0x48  (m_prev_value)
//   +0xD0
//   +0x108
//   +0x228
//   +0x348
//   +0x4D8
//   +0x4DC
//   +0x4E0
//   +0x4E4
//   +0x4E8
//   +0x4EC
//   +0x4F0
//   +0x4F4
//   +0x4F8
//   +0x4FC
//   +0x500
//   +0x504
//   +0x508
//   +0x50C
//   +0x510
//   +0x514
//   +0x8A4
//   +0xFFFFFFD8
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EC2A34; // 0x00EC2A34

// Reconstructed functions.
uint32_t sub_00642E70(uint32_t in_eax, uint32_t self, uint32_t d0);
uint32_t clAbnmlDekatibi__dtor_009BDEBC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t clAbnmlDekatibi__vslot2_009BDEBC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t clAbnmlDekatibi__vslot3_009BDEBC(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t clAbnmlDekatibi__vslot12_009BDEBC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t clAbnmlDekatibi__member_00873F00(uint32_t in_eax, uint32_t self, uint32_t a0);

} // namespace glue
} // namespace mkdx
