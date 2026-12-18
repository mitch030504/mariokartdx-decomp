// ---------------------------------------------------------------------------
// clItemSlotScene.h - reconstructed runtime sources, group "clItemSlotScene"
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

#include "mkdx/ui/externals.h"
#include "mkdx/ui/model.h"

namespace mkdx {
namespace ui {

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAEE6C; // 0x00EAEE6C
extern uint32_t g_00EAEE78; // 0x00EAEE78
extern uint32_t g_00EAF014; // 0x00EAF014
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EAF498; // 0x00EAF498
extern uint32_t g_00EC2A08; // 0x00EC2A08

// Reconstructed functions.
uint32_t clItemSlotScene__member_007CD500(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t clItemSlotScene__get_field_0x38_007CE160(uint32_t in_eax, uint32_t self);
uint32_t clItemSlotScene__vslot6_00A06E44(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_007E44D0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t clItemSlotScene__dtor_00A06E44(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_007E49E0(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2);
uint32_t clItemSlotScene__vslot7_00A06E44(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t clItemSlotScene__vslot9_00A06E44(uint32_t self);
uint32_t clItemSlotScene__vslot11_00A06E44();
uint32_t clItemSlotScene__vslot14_00A06E44(uint32_t self);
uint32_t clItemSlotScene__vslot15_00A06E44(uint32_t self);
uint32_t clItemSlotScene__vslot16_00A06E44(uint32_t self);
uint32_t clItemSlotScene__vslot17_00A06E44(uint32_t self);
uint32_t clItemSlotScene__vslot18_00A06E44(uint32_t self, uint32_t in_esi, uint32_t in_edi);

} // namespace ui
} // namespace mkdx
