// ---------------------------------------------------------------------------
// clStampScene.h - reconstructed runtime sources, group "clStampScene"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 20 functions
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
extern uint32_t g_0098BEE8; // 0x0098BEE8
extern uint32_t g_0098C108; // 0x0098C108
extern uint32_t g_0098C118; // 0x0098C118
extern uint32_t g_00991618; // 0x00991618
extern uint32_t g_00991620; // 0x00991620
extern uint32_t g_00992374; // 0x00992374
extern uint32_t g_00992668; // 0x00992668
extern uint32_t g_00996E80; // 0x00996E80
extern uint32_t g_00A176D0; // 0x00A176D0
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAD0D0; // 0x00EAD0D0
extern uint32_t g_00EAEE5C; // 0x00EAEE5C
extern uint32_t g_00EAEE78; // 0x00EAEE78
extern uint32_t g_00EAEF7C; // 0x00EAEF7C
extern uint32_t g_00EAEF80; // 0x00EAEF80
extern uint32_t g_00EAEF84; // 0x00EAEF84
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EAF4BC; // 0x00EAF4BC
extern uint32_t g_00EAF507; // 0x00EAF507
extern uint32_t g_00EAFA0C; // 0x00EAFA0C
extern uint32_t g_00EC2A08; // 0x00EC2A08
extern uint32_t g_00EC2A34; // 0x00EC2A34

// Reconstructed functions.
uint32_t sub_007B03C0(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_007B0490(uint32_t in_esi, uint32_t in_edi);
uint32_t sub_007B04E0(uint32_t in_esi);
uint32_t helper_clStampScene_007B0560(uint32_t self);
uint32_t sub_007B0FA0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t sub_007B1690(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t sub_007B19D0(uint32_t self, uint32_t in_esi);
uint32_t sub_007B1A00(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t sub_007B1AA0(uint32_t self, uint32_t in_esi);
uint32_t helper_clStampScene_007B1AD0(uint32_t self);
uint32_t helper_clStampScene_007B1C90(uint32_t self);
uint32_t clStampScene__vslot6_00A096BC(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_007F50A0(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1);
uint32_t clStampScene__dtor_00A096BC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_007F54B0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a6, uint32_t a2);
uint32_t clStampScene__vslot7_00A096BC(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clStampScene__vslot11_00A096BC(uint32_t self, uint32_t in_esi);
uint32_t clStampScene__vslot18_00A096BC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t clStampScene__vslot19_00A096BC();
uint32_t sub_007F5E40(uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);

} // namespace ui
} // namespace mkdx
