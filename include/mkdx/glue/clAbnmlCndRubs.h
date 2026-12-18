// ---------------------------------------------------------------------------
// clAbnmlCndRubs.h - reconstructed glue sources, group "clAbnmlCndRubs"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 9 functions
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

// Owner type in the validated type corpus: clAbnmlCndRubs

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
//   +0x30  (m_sound_handle)
//   +0x34  (m_target_kart)
//   +0x38  (m_unk_38)
//   +0x3C  (m_effect_slot0_owner)
//   +0x40  (m_effect_slot0_effect)
//   +0x44  (m_effect_slot1_owner)
//   +0x48  (m_effect_slot1_effect)
//   +0x4C  (m_effect_slot2_owner)
//   +0x50  (m_effect_slot2_effect)
//   +0x54  (m_effect_slot3_owner)
//   +0x58  (m_effect_slot3_effect)
//   +0x5C  (m_effect_slot4_owner)
//   +0x60  (m_effect_slot4_effect)
//   +0x64  (m_effect_slot5_owner)
//   +0x68  (m_effect_slot5_effect)
//   +0x9C
//   +0xA0
//   +0xA8
//   +0xBC
//   +0xCC
//   +0xD0
//   +0xF8
//   +0x136
//   +0x138
//   +0x13C
//   +0x158
//   +0x254
//   +0x348
//   +0x76C
//   +0x770
//   +0x774
//   +0x804
//   +0xC3C
//   +0xFFFFFEAC
//   +0xFFFFFEB0
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAED9C; // 0x00EAED9C
extern uint32_t g_00EAEE68; // 0x00EAEE68
extern uint32_t g_00EAEE9C; // 0x00EAEE9C
extern uint32_t g_00EAEEA8; // 0x00EAEEA8
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EC2A08; // 0x00EC2A08
extern uint32_t g_00EC2A34; // 0x00EC2A34

// Reconstructed functions.
uint32_t clAbnmlCndRubs__effect_update(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7, uint32_t a3, uint32_t a4);
uint32_t clAbnmlCndRubs__sound_update(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7, uint32_t a3);
uint32_t sub_00642630(uint32_t in_eax, uint32_t self, uint32_t d0);
uint32_t clAbnmlCndRubs__vslot16_009BDE24(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t table_dispatch_00642700(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t table_dispatch_00642750(uint32_t self, uint32_t a0);
uint32_t sub_00643920(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_0066A230(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t sub_006CE460(uint32_t in_eax);

} // namespace glue
} // namespace mkdx
