// ---------------------------------------------------------------------------
// clBlockSelectScene.h - reconstructed runtime sources, group "clBlockSelectScene"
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
extern uint32_t g_0094316C; // 0x0094316C
extern uint32_t g_00943170; // 0x00943170
extern uint32_t g_00943374; // 0x00943374
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_009434CC; // 0x009434CC
extern uint32_t g_00943658; // 0x00943658
extern uint32_t g_0094365C; // 0x0094365C
extern uint32_t g_00943670; // 0x00943670
extern uint32_t g_009907C8; // 0x009907C8
extern uint32_t g_00990984; // 0x00990984
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00A5C33F; // 0x00A5C33F
extern uint32_t g_00A918EC; // 0x00A918EC
extern uint32_t g_00A9CA80; // 0x00A9CA80
extern uint32_t g_00A9CB48; // 0x00A9CB48
extern uint32_t g_00EAEE58; // 0x00EAEE58
extern uint32_t g_00EAEE70; // 0x00EAEE70
extern uint32_t g_00EAEEC4; // 0x00EAEEC4
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EAF4EC; // 0x00EAF4EC
extern uint32_t g_00EC2A08; // 0x00EC2A08
extern uint32_t g_00EC2A34; // 0x00EC2A34
extern uint32_t g_00EC5B68; // 0x00EC5B68

// Reconstructed functions.
uint32_t sub_00772E80(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t msg_area_select_bg_tex_00772F00(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4);
uint32_t sub_007730F0(uint32_t self, uint32_t d0, uint32_t a0);
uint32_t sub_00773160(uint32_t self, uint32_t d0, uint32_t in_esi);
uint32_t sub_007731B0(uint32_t in_eax, uint32_t self);
uint32_t sub_00776220(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t arg_7);
uint32_t clBlockSelectScene__vslot6_00A05024(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_007D5EB0(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t clBlockSelectScene__dtor_00A05024(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_007D5F90(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a6);
uint32_t clBlockSelectScene__vslot8_00A05024(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t clBlockSelectScene__vslot9_00A05024(uint32_t self);
uint32_t clBlockSelectScene__vslot11_00A05024(uint32_t in_eax, uint32_t self);
uint32_t clBlockSelectScene__vslot14_00A05024(uint32_t self);
uint32_t clBlockSelectScene__vslot15_00A05024(uint32_t self, uint32_t in_esi);
uint32_t clBlockSelectScene__vslot16_00A05024(uint32_t self);
uint32_t clBlockSelectScene__vslot17_00A05024(uint32_t self);
uint32_t clBlockSelectScene__vslot18_00A05024(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t clBlockSelectScene__vslot19_00A05024();
uint32_t clBlockSelectScene__member_007D65C0(uint32_t self, uint32_t in_esi, uint32_t in_edi);

} // namespace ui
} // namespace mkdx
