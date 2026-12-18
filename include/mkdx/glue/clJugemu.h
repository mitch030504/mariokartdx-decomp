// ---------------------------------------------------------------------------
// clJugemu.h - reconstructed glue sources, group "clJugemu"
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

// Owner type in the validated type corpus: clJugemu

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04
//   +0x08
//   +0x0C
//   +0x10
//   +0x14
//   +0x18
//   +0x19
//   +0x1C  (name_buffer)
//   +0x20
//   +0x24
//   +0x28
//   +0x2C
//   +0x30
//   +0x34  (_reserved_0034)
//   +0x38  (sub_objects)
//   +0x3C
//   +0x40
//   +0x44
//   +0x48  (manager)
//   +0x4C  (sub_object_4c)
//   +0x50  (sub_object_50)
//   +0x54  (sub_object_54)
//   +0x58  (field_58)
//   +0x5C  (bit_array)
//   +0x60  (bit_count)
//   +0x64  (field_64)
//   +0x68  (state)
//   +0x80  (object_array)
//   +0x84  (pair_array)
//   +0x108
//   +0x134
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EB8F8C; // 0x00EB8F8C
extern uint32_t g_00EB8FA8; // 0x00EB8FA8
extern uint32_t g_00EC3740; // 0x00EC3740

// Reconstructed functions.
uint32_t clJugemu__vslot6_009ECD84(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clJugemu__dtor_009ECD84(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_006F7020(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t sub_006F7420(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7);
uint32_t clJugemu__vslot2_009ECD84(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t clJugemu__vslot3_009ECD84(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t clJugemu__reset_006F7BB0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_006F7D50(uint32_t in_eax, uint32_t self, uint32_t in_edi, uint32_t a2);
uint32_t sub_006F7E50(uint32_t self, uint32_t in_edi);

} // namespace glue
} // namespace mkdx
