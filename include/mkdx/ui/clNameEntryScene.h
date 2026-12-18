// ---------------------------------------------------------------------------
// clNameEntryScene.h - reconstructed runtime sources, group "clNameEntryScene"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 25 functions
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
extern uint32_t g_00A77E98; // 0x00A77E98
extern uint32_t g_00A78278; // 0x00A78278
extern uint32_t g_00A78318; // 0x00A78318
extern uint32_t g_00A783B8; // 0x00A783B8
extern uint32_t g_00A783E0; // 0x00A783E0
extern uint32_t g_00EAEE6C; // 0x00EAEE6C
extern uint32_t g_00EAEE70; // 0x00EAEE70
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EB8FA8; // 0x00EB8FA8
extern uint32_t g_00EC2A08; // 0x00EC2A08
extern uint32_t g_00EC2A34; // 0x00EC2A34

// Reconstructed functions.
uint32_t helper_clNameEntryScene_007A9EF0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t sub_007AA2D0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t clNameEntryScene__init_007AA950(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4);
uint32_t sub_007AAB70(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4);
uint32_t sub_007AADB0(uint32_t in_eax, uint32_t d0);
uint32_t sub_007AAF20(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_007AB040(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1);
uint32_t clNameEntryScene__animation_step_007AB2C0(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);
uint32_t msg_utf16_table_contains_007B62E0(uint32_t d0, uint32_t in_ebx, uint32_t in_edi);
uint32_t msg_utf16_table_rlookup_007B63A0(uint32_t in_eax, uint32_t self, uint32_t in_esi);
uint32_t msg_utf16_table2_contains_007B6400(uint32_t d0, uint32_t in_ebx, uint32_t in_edi);
uint32_t msg_utf16_table2_rlookup_007B64C0(uint32_t in_eax, uint32_t self, uint32_t in_esi);
uint32_t clNameEntryScene__vslot6_00A0943C(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clNameEntryScene__dtor_00A0943C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_007F1840(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2);
uint32_t clNameEntryScene__vslot7_00A0943C(uint32_t self);
uint32_t clNameEntryScene__vslot8_00A0943C(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clNameEntryScene__vslot9_00A0943C(uint32_t self, uint32_t in_esi);
uint32_t clNameEntryScene__vslot12_00A0943C(uint32_t self);
uint32_t clNameEntryScene__vslot14_00A0943C(uint32_t self);
uint32_t clNameEntryScene__vslot15_00A0943C(uint32_t self);
uint32_t clNameEntryScene__vslot16_00A0943C(uint32_t self);
uint32_t clNameEntryScene__vslot17_00A0943C(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clNameEntryScene__vslot18_00A0943C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t table_dispatch_007FFAF0(uint32_t self, uint32_t in_esi, uint32_t in_edi);

} // namespace ui
} // namespace mkdx
