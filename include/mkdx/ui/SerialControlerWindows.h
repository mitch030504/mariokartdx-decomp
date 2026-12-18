// ---------------------------------------------------------------------------
// SerialControlerWindows.h - reconstructed runtime sources, group "SerialControlerWindows"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 16 functions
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
extern uint32_t g_00943100; // 0x00943100
extern uint32_t g_00943104; // 0x00943104
extern uint32_t g_00943110; // 0x00943110
extern uint32_t g_00943114; // 0x00943114
extern uint32_t g_00943118; // 0x00943118
extern uint32_t g_0094311C; // 0x0094311C
extern uint32_t g_00943120; // 0x00943120
extern uint32_t g_00943124; // 0x00943124
extern uint32_t g_00943128; // 0x00943128
extern uint32_t g_00943140; // 0x00943140
extern uint32_t g_009431A4; // 0x009431A4
extern uint32_t g_009431C0; // 0x009431C0
extern uint32_t g_009431DC; // 0x009431DC
extern uint32_t g_009431E0; // 0x009431E0
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t helper_SerialControlerWindows_00853AF0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t SerialControlerWindows__dtor_00A11764(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_00853C10(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t SerialControlerWindows__dtor_delete_00A11764(uint32_t self);
uint32_t SerialControlerWindows__vslot2_00A11764(uint32_t self);
uint32_t SerialControlerWindows__vslot3_00A11764(uint32_t self);
uint32_t SerialControlerWindows__vslot4_00A11764(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t sub_00853F30(uint32_t in_esi);
uint32_t SerialControlerWindows__vslot5_00A11764(uint32_t self, uint32_t in_esi, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8);
uint32_t helper_SerialControlerWindows_00854010(uint32_t self, uint32_t in_esi);
uint32_t SerialControlerWindows__vslot6_00A11764(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t SerialControlerWindows__vslot7_00A11764(uint32_t self, uint32_t in_esi);
uint32_t SerialControlerWindows__vslot8_00A11764(uint32_t self, uint32_t in_esi);
uint32_t SerialControlerWindows__vslot9_00A11764(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t SerialControlerWindows__vslot10_00A11764(uint32_t self, uint32_t in_esi);
uint32_t SerialControlerWindows__vslot11_00A11764(uint32_t self, uint32_t in_esi);

} // namespace ui
} // namespace mkdx
