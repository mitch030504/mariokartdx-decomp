// ---------------------------------------------------------------------------
// clCreditAnimation.h - reconstructed runtime sources, group "clCreditAnimation"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 9 functions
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
extern uint32_t g_00A183B0; // 0x00A183B0
extern uint32_t g_00A1845C; // 0x00A1845C
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00A7AF24; // 0x00A7AF24
extern uint32_t g_00EAD0D0; // 0x00EAD0D0
extern uint32_t g_00EAD0D1; // 0x00EAD0D1
extern uint32_t g_00EAEE58; // 0x00EAEE58
extern uint32_t g_00EAEE6C; // 0x00EAEE6C
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EC2A08; // 0x00EC2A08
extern uint32_t g_00EC2A0C; // 0x00EC2A0C
extern uint32_t g_00EC3740; // 0x00EC3740

// Reconstructed functions.
uint32_t clCreditAnimation__vslot6_009F9814(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clCreditAnimation__dtor_009F9814(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_0078BBD0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a5, uint32_t a2);
uint32_t sub_0078BF60(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t sub_0078C110(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);
uint32_t alias_of_get_field_0x4_0071DC60_0078C210(uint32_t in_esi);
uint32_t sub_0078C240(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_0078C330(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t clCreditAnimation__vslot2_009F9814(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);

} // namespace ui
} // namespace mkdx
