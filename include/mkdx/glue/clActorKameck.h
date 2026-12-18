// ---------------------------------------------------------------------------
// clActorKameck.h - reconstructed glue sources, group "clActorKameck"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 5 functions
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

// Owner type in the validated type corpus: nsKameck::clActorKameck

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x08
//   +0xA4
//   +0xA8
//   +0xC4
//   +0x13C  (m_stateMatrix0)
//   +0x140
//   +0x144
//   +0x148
//   +0x14C
//   +0x150
//   +0x154
//   +0x158
//   +0x15C
//   +0x160
//   +0x164
//   +0x168
//   +0x16C
//   +0x170
//   +0x174
//   +0x178
//   +0x17C  (m_stateMatrix1)
//   +0x180
//   +0x184
//   +0x188
//   +0x18C
//   +0x190
//   +0x194
//   +0x198
//   +0x19C
//   +0x1A0
//   +0x1A4
//   +0x1A8
//   +0x1AC
//   +0x1B0
//   +0x1B4
//   +0x1B8
//   +0x1BC  (m_stateMatrix2)
//   +0x1C0
//   +0x1C4
//   +0x1C8
//   +0x1CC
//   +0x1D0
//   +0x1D4
//   +0x1D8
//   +0x1DC
//   +0x1E0
//   +0x1E4
//   +0x1E8
//   +0x1EC
//   +0x1F0
//   +0x1F4
//   +0x1F8
//   +0x1FC  (m_stateMatrix3)
//   +0x200
//   +0x204
//   +0x208
//   +0x20C
//   +0x210
//   +0x214
//   +0x218
//   +0x21C
//   +0x220
//   +0x224
//   +0x228
//   +0x22C
//   +0x230
//   +0x234
//   +0x238
//   +0x23C  (m_nEffectHandle)

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t sub_00739E70(uint32_t in_eax, uint32_t in_esi);
uint32_t clActorKameck__dtor_009F0670(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t clActorKameck__vslot2_009F0670(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t clActorKameck__vslot13_009F0670(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t mem_copy_0073A840(uint32_t self, uint32_t a0, uint32_t a1);

} // namespace glue
} // namespace mkdx
