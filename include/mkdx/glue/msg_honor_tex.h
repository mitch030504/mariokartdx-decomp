// ---------------------------------------------------------------------------
// msg_honor_tex.h - reconstructed glue sources, group "msg_honor_tex"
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

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x8C
//   +0x94
//   +0x9C
//   +0xA4
//   +0xAC
//   +0x114
//   +0x130
//   +0x1A8
//   +0x1AC
//   +0x1B0
//   +0x1B4
//   +0x1BC
//   +0x244
//   +0x248
//   +0x348
//   +0x578
//   +0x630
//   +0x638
//   +0x884
//   +0x958
//   +0x95C
//   +0x960
//   +0xDF0
//   +0xDF4
//   +0xDF8
//   +0xDFC
//   +0xF08
//   +0xF10

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAEE5C; // 0x00EAEE5C
extern uint32_t g_00EAEE90; // 0x00EAEE90
extern uint32_t g_00EB8FA8; // 0x00EB8FA8
extern uint32_t g_00EB8FAC; // 0x00EB8FAC

// Reconstructed functions.
uint32_t sub_006A3170(uint32_t self);
uint32_t sub_006A31E0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t sub_006A47F0(uint32_t self, uint32_t in_esi);
uint32_t sub_006A4E60(uint32_t in_esi, uint32_t in_edi);
uint32_t sub_006A5700(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);

} // namespace glue
} // namespace mkdx
