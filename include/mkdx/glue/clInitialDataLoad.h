// ---------------------------------------------------------------------------
// clInitialDataLoad.h - reconstructed glue sources, group "clInitialDataLoad"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 11 functions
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

// Owner type in the validated type corpus: clInitialDataLoad

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04  (loader)
//   +0x08
//   +0x0C
//   +0x14
//   +0x18
//   +0x1C
//   +0x20
//   +0x37
//   +0x64
//   +0x74
//   +0x8C
//   +0x304
//   +0xFFFFFD30
//   +0xFFFFFD34
//   +0xFFFFFD38
//   +0xFFFFFD3C
//   +0xFFFFFFF0
//   +0xFFFFFFF4
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_009434C4; // 0x009434C4
extern uint32_t g_00995F54; // 0x00995F54
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00A61990; // 0x00A61990
extern uint32_t g_00A61F10; // 0x00A61F10
extern uint32_t g_00A61F90; // 0x00A61F90
extern uint32_t g_00A90820; // 0x00A90820
extern uint32_t g_00A909B0; // 0x00A909B0
extern uint32_t g_00A90A28; // 0x00A90A28
extern uint32_t g_00A9C6D0; // 0x00A9C6D0
extern uint32_t g_00EAEE68; // 0x00EAEE68
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EC29C8; // 0x00EC29C8
extern uint32_t g_00EC29D0; // 0x00EC29D0
extern uint32_t g_00EC29D4; // 0x00EC29D4
extern uint32_t g_00EC372C; // 0x00EC372C
extern uint32_t g_00EC374C; // 0x00EC374C
extern uint32_t g_00EC3758; // 0x00EC3758
extern uint32_t g_00EC3834; // 0x00EC3834
extern uint32_t g_00EC3840; // 0x00EC3840

// Reconstructed functions.
uint32_t sub_0067E0A0(uint32_t in_eax, uint32_t self);
uint32_t clInitialDataLoad__get_field_0x4_0067E0F0(uint32_t self, uint32_t d0, uint32_t in_esi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t sub_00771DF0(uint32_t self, uint32_t a1);
uint32_t sub_007966D0(uint32_t self, uint32_t in_esi);
uint32_t sub_0079A5B0(uint32_t in_eax, uint32_t self, uint32_t in_esi);
uint32_t sub_00801680(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t clInitialDataLoad__dtor_00A0DEE4(uint32_t self, uint32_t in_esi, uint32_t a1);
uint32_t clInitialDataLoad__vslot3_00A0DEE4(uint32_t self);
uint32_t clInitialDataLoad__vslot2_00A0DEE4(uint32_t self, uint32_t in_esi);
uint32_t sub_008024F0(uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_0084A700(uint32_t self, uint32_t d0, uint32_t a3, uint32_t a0, uint32_t a1);

} // namespace glue
} // namespace mkdx
