// ---------------------------------------------------------------------------
// clTitleScene.h - reconstructed runtime sources, group "clTitleScene"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 8 functions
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
extern uint32_t g_00A78634; // 0x00A78634
extern uint32_t g_00A9F364; // 0x00A9F364
extern uint32_t g_00A9F368; // 0x00A9F368
extern uint32_t g_00A9F36C; // 0x00A9F36C
extern uint32_t g_00A9F370; // 0x00A9F370
extern uint32_t g_00EAEE58; // 0x00EAEE58
extern uint32_t g_00EAEE6C; // 0x00EAEE6C
extern uint32_t g_00EAEF48; // 0x00EAEF48
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EAF4BC; // 0x00EAF4BC
extern uint32_t g_00EB9249; // 0x00EB9249
extern uint32_t g_00EC2A08; // 0x00EC2A08
// Reconstructed functions.
uint32_t sub_00775E20(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t clTitleScene__vslot6_00A09B54(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_007F8B50(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t clTitleScene__dtor_00A09B54(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_007F8C70(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2);
uint32_t clTitleScene__vslot8_00A09B54(uint32_t in_esi);
uint32_t clTitleScene__vslot12_00A09B54(uint32_t self);
// Reconstructed functions.
uint32_t sub_00775E20(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t sub_007FC0C0(uint32_t self);
    }
}
