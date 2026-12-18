// ---------------------------------------------------------------------------
// clActorHologram.h - reconstructed glue sources, group "clActorHologram"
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

// Owner type in the validated type corpus: nsKameck::clActorHologram

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x08
//   +0x48
//   +0x4C
//   +0x50
//   +0xA4
//   +0xA8
//   +0xC0
//   +0xC4
//   +0x13C  (m_matrices)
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
//   +0x17C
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
//   +0x1BC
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
//   +0x1FC  (m_apSubObjects)
//   +0x200
//   +0x204
//   +0x208  (m_nActiveIndex)
//   +0xFFFFFFF4
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAEE90; // 0x00EAEE90

// Reconstructed functions.
uint32_t sub_0073A280(uint32_t in_eax, uint32_t in_esi);
uint32_t sub_0073A400(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t helper_clActorHologram_0073A5D0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1);
uint32_t racemapobj_kameck__0073A660(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t table_dispatch_0073A7F0(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clActorHologram__vslot13_009F06AC(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);

} // namespace glue
} // namespace mkdx
