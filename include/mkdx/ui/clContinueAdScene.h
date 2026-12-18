// ---------------------------------------------------------------------------
// clContinueAdScene.h - reconstructed runtime sources, group "clContinueAdScene"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 10 functions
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
extern uint32_t g_00EAEE58; // 0x00EAEE58
extern uint32_t g_00EAEE6C; // 0x00EAEE6C
extern uint32_t g_00EAEE70; // 0x00EAEE70
extern uint32_t g_00EAEE74; // 0x00EAEE74
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EC2A08; // 0x00EC2A08
extern uint32_t g_00EC2A34; // 0x00EC2A34

// Reconstructed functions.
uint32_t clContinueAdScene__vslot6_00A064A4(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_007DD810(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0);
uint32_t clContinueAdScene__dtor_00A064A4(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_007DD8F0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7);
uint32_t clContinueAdScene__vslot7_00A064A4();
uint32_t clContinueAdScene__vslot10_00A064A4(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);
uint32_t clContinueAdScene__vslot8_00A064A4(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4);
uint32_t clContinueAdScene__vslot9_00A064A4(uint32_t self);
uint32_t clContinueAdScene__vslot12_00A064A4(uint32_t self);
uint32_t clContinueAdScene__vslot18_00A064A4(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);

} // namespace ui
} // namespace mkdx
