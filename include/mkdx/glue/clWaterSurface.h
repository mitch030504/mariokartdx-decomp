// ---------------------------------------------------------------------------
// clWaterSurface.h - reconstructed glue sources, group "clWaterSurface"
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

// Owner type in the validated type corpus: clWaterSurface

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04
//   +0x08
//   +0x0C
//   +0x10
//   +0x1C  (name_buffer)
//   +0x2C
//   +0x30
//   +0x3C  (surface_object)
//   +0x40  (list_node)
//   +0xFFFFFFF4

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EC3740; // 0x00EC3740

// Reconstructed functions.
uint32_t clWaterSurface__vslot6_009F60A0(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clWaterSurface__dtor_009F60A0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_0076EA70(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t clWaterSurface__vslot2_009F60A0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t clWaterSurface__vslot7_009F60A0(uint32_t self, uint32_t in_esi, uint32_t in_edi);

} // namespace glue
} // namespace mkdx
