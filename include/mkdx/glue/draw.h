// ---------------------------------------------------------------------------
// draw.h - reconstructed glue sources, group "draw"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 10 functions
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

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04
//   +0x08
//   +0x0C
//   +0x18
//   +0x19
//   +0x1C
//   +0x38
//   +0x3C
//   +0x44
//   +0x110
//   +0x120
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EC337C; // 0x00EC337C
extern uint32_t g_00EC38AC; // 0x00EC38AC
extern uint32_t g_00EC38B0; // 0x00EC38B0

// Reconstructed functions.
uint32_t draw_object_any_active_006118C0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t draw_kart_helper_00620940(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t draw_obj_create_00677380(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t draw_obj_create_006A1000(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t draw_obj_create_0076DD40(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t draw_obj_transform_apply_38_0076DE10(uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t draw_obj_create_0076EB60(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t draw_obj_transform_apply_3c_0076EBC0(uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t draw_obj_set_float_param_00847D10(uint32_t in_esi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t draw_primitive_count_008A8340(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);

} // namespace glue
} // namespace mkdx
