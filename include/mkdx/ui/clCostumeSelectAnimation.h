// ---------------------------------------------------------------------------
// clCostumeSelectAnimation.h - reconstructed runtime sources, group "clCostumeSelectAnimation"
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
extern uint32_t g_00A179F8; // 0x00A179F8
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAEE6C; // 0x00EAEE6C
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EAF498; // 0x00EAF498
extern uint32_t g_00EB8F98; // 0x00EB8F98

// Reconstructed functions.
uint32_t clCostumeSelectAnimation__dtor_delete_009F738C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_00785CD0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7);
uint32_t sub_007861A0(uint32_t in_eax, uint32_t self, uint32_t in_esi);
uint32_t sub_00786340(uint32_t in_eax, uint32_t self, uint32_t in_esi);
uint32_t sub_00786440(uint32_t in_eax, uint32_t in_esi);
uint32_t clCostumeSelectAnimation__vslot2_009F738C(uint32_t self);
uint32_t clCostumeSelectAnimation__dtor_009F738C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);

} // namespace ui
} // namespace mkdx
