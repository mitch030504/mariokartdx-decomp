// ---------------------------------------------------------------------------
// clKingTeresaStampScene.h - reconstructed runtime sources, group "clKingTeresaStampScene"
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
extern uint32_t g_00EAEE5C; // 0x00EAEE5C
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EAF4BC; // 0x00EAF4BC
extern uint32_t g_00EAF507; // 0x00EAF507
extern uint32_t g_00EAFA0C; // 0x00EAFA0C
extern uint32_t g_00EB8F98; // 0x00EB8F98
extern uint32_t g_00EC2A08; // 0x00EC2A08
extern uint32_t g_00EC2A34; // 0x00EC2A34

// Reconstructed functions.
uint32_t sub_007A2FD0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1);
uint32_t sub_007A3040(uint32_t in_esi);
uint32_t sub_007A33D0(uint32_t self, uint32_t in_esi);
uint32_t sub_007A3420(uint32_t self, uint32_t in_esi);
uint32_t sub_007A3460(uint32_t self, uint32_t in_esi);
uint32_t clKingTeresaStampScene__vslot6_00A0845C(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_007E6AE0(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0);
uint32_t clKingTeresaStampScene__dtor_00A0845C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_007E6D10(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a5, uint32_t a2);
uint32_t clKingTeresaStampScene__vslot7_00A0845C(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clKingTeresaStampScene__vslot11_00A0845C(uint32_t self, uint32_t in_esi);
uint32_t clKingTeresaStampScene__vslot18_00A0845C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t clKingTeresaStampScene__vslot19_00A0845C();
uint32_t table_dispatch_007F56F0(uint32_t self, uint32_t in_esi);

} // namespace ui
} // namespace mkdx
