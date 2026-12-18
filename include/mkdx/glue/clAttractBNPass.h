// ---------------------------------------------------------------------------
// clAttractBNPass.h - reconstructed glue sources, group "clAttractBNPass"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 12 functions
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

// Owner type in the validated type corpus: clAttractBNPass

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04
//   +0x08
//   +0x0C
//   +0x10
//   +0x14
//   +0x18
//   +0x1C  (name_buffer)
//   +0x21
//   +0x24
//   +0x2C  (name_length)
//   +0x30  (name_capacity)
//   +0x34  (_reserved_0034)
//   +0x40
//   +0x4C
//   +0x50
//   +0x58
//   +0x59
//   +0x5C
//   +0x70
//   +0x98  (bn_effect)
//   +0xF0
//   +0xFC
//   +0x108
//   +0x128  (callback_node)
//   +0x130  (step_index)
//   +0x15C  (label_buffer)
//   +0x16C  (label_length)
//   +0x170  (label_capacity)
//   +0x178  (frame_counter)
//   +0x17C  (counter_gate)
//   +0x17E  (paused)
//   +0x482
//   +0xFFFFFFF0
//   +0xFFFFFFF4
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAEE60; // 0x00EAEE60
extern uint32_t g_00EAEE6C; // 0x00EAEE6C
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EC3738; // 0x00EC3738
extern uint32_t g_00EC3740; // 0x00EC3740
extern uint32_t g_00EC3858; // 0x00EC3858
extern uint32_t g_00EC3860; // 0x00EC3860

// Reconstructed functions.
uint32_t sub_007739B0(uint32_t in_eax);
uint32_t sub_007739F0(uint32_t in_eax);
uint32_t sub_00773A20(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t sub_007747F0(uint32_t in_eax, uint32_t self, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a6, uint32_t a3, uint32_t a4);
uint32_t clAttractBNPass__vslot6_009FC60C(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clAttractBNPass__dtor_009FC60C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_007B6840(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7);
uint32_t clAttractBNPass__member_007B71A0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t clAttractBNPass__member_007B80D0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t clAttractBNPass__member_007B8100(uint32_t in_ebx, uint32_t in_esi);
uint32_t clAttractBNPass__vslot2_009FC60C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t sub_007B8620(uint32_t in_esi);

} // namespace glue
} // namespace mkdx
