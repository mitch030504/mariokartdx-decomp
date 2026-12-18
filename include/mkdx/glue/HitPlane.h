// ---------------------------------------------------------------------------
// HitPlane.h - reconstructed glue sources, group "HitPlane"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 14 functions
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

// Owner type in the validated type corpus: xelib::HitPlane

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04  (m_point_count)
//   +0x08  (m_points)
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
//   +0x38  (m_edges)
//   +0x44
//   +0x48
//   +0x4C
//   +0x50
//   +0x54
//   +0x58
//   +0x5C
//   +0x60
//   +0x64
//   +0x68  (m_normal)
//   +0x6C
//   +0x70
//   +0x74  (m_distance)
//   +0xB1
//   +0x410
//   +0x2548
//   +0x2550
//   +0x2590
//   +0x2594
//   +0x2598
//   +0x25AC
//   +0x25B0
//   +0x2608
//   +0x2610
//   +0x2618
//   +0x2644
//   +0x2648
//   +0x264C
//   +0x2650
//   +0x2658
//   +0x265C
//   +0x265E
//   +0x44A7
//   +0x10424
//   +0xC77BC
//   +0x18CC54
//   +0x18CC58
//   +0x18CC98
//   +0xFFFFFFF4
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAD0B0; // 0x00EAD0B0
extern uint32_t g_00EAEE88; // 0x00EAEE88
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EAF4B0; // 0x00EAF4B0
extern uint32_t g_00EAF4C4; // 0x00EAF4C4
extern uint32_t g_00EAF4C8; // 0x00EAF4C8

// Reconstructed functions.
uint32_t sub_0060CCD0(uint32_t in_esi);
uint32_t sub_0060CD20(uint32_t in_esi);
uint32_t sub_0073B450(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t HitPlane__member_0073BCC0(uint32_t in_eax, uint32_t in_edi);
uint32_t HitPlane__member_0073F990(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t HitPlane__member_0073FC60(uint32_t in_esi, uint32_t in_edi);
uint32_t HitPlane__member_0073FCF0(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t fnptr_cltaskbase_vtable_init_00740_00740F90(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t sub_007460B0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t sub_00847E60(uint32_t in_eax, uint32_t self, uint32_t in_esi);
uint32_t sub_0085B3F0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t sub_0085B4D0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_0085B560(uint32_t self, uint32_t in_esi, uint32_t a1);
uint32_t sub_00872BF0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);

} // namespace glue
} // namespace mkdx
