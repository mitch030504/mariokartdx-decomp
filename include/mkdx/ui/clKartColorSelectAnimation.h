// ---------------------------------------------------------------------------
// clKartColorSelectAnimation.h - reconstructed runtime sources, group "clKartColorSelectAnimation"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 7 functions
//
// Every declaration carries the guest VA in its comment; the corresponding
// lifted body is kept under lift/<VA>.c of the batch directory. This is a
// source reconstruction, not a drop-in replacement.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/ui/externals.h"
#include "mkdx/ui/model.h"

namespace mkdx {
namespace ui {

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAEE6C; // 0x00EAEE6C
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EAF498; // 0x00EAF498
extern uint32_t g_00EB8F9C; // 0x00EB8F9C

// Reconstructed functions.
uint32_t clKartColorSelectAnimation__dtor_delete_009FA768(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_0079F970(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t sub_007A0100(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_007A02A0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clKartColorSelectAnimation__dtor_009FA768(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t clKartColorSelectAnimation__vslot2_009FA768(uint32_t self);
uint32_t clKartColorSelectAnimation__vslot4_009FA768(uint32_t self);

} // namespace ui
} // namespace mkdx
