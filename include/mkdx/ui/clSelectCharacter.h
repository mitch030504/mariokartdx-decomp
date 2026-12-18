// ---------------------------------------------------------------------------
// clSelectCharacter.h - reconstructed runtime sources, group "clSelectCharacter"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 4 functions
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
extern uint32_t g_00992668; // 0x00992668
extern uint32_t g_00A17908; // 0x00A17908
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAD0B0; // 0x00EAD0B0
extern uint32_t g_00EAEEB0; // 0x00EAEEB0
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EAF4B0; // 0x00EAF4B0
extern uint32_t g_00EAF4B8; // 0x00EAF4B8
extern uint32_t g_00EC3740; // 0x00EC3740

// Reconstructed functions.
uint32_t clSelectCharacter__vslot6_00A04AA4(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clSelectCharacter__dtor_00A04AA4(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_007CF6C0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7);
uint32_t clSelectCharacter__vslot2_00A04AA4(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);

} // namespace ui
} // namespace mkdx
