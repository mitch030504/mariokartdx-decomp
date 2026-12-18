// ---------------------------------------------------------------------------
// clCourseMirrorSelectScene.h - reconstructed runtime sources, group "clCourseMirrorSelectScene"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 21 functions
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
extern uint32_t g_00943464; // 0x00943464
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A17738; // 0x00A17738
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00A77C30; // 0x00A77C30
extern uint32_t g_00A7AF18; // 0x00A7AF18
extern uint32_t g_00A9C248; // 0x00A9C248
extern uint32_t g_00A9C260; // 0x00A9C260
extern uint32_t g_00A9C6C8; // 0x00A9C6C8
extern uint32_t g_00A9C6E4; // 0x00A9C6E4
extern uint32_t g_00EAD0D0; // 0x00EAD0D0
extern uint32_t g_00EAEE5C; // 0x00EAEE5C
extern uint32_t g_00EAEE6C; // 0x00EAEE6C
extern uint32_t g_00EAEE70; // 0x00EAEE70
extern uint32_t g_00EAEE74; // 0x00EAEE74
extern uint32_t g_00EAEED4; // 0x00EAEED4
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EAF4A4; // 0x00EAF4A4
extern uint32_t g_00EB8F8C; // 0x00EB8F8C
extern uint32_t g_00EB8FF4; // 0x00EB8FF4
extern uint32_t g_00EB8FF8; // 0x00EB8FF8
extern uint32_t g_00EB9006; // 0x00EB9006
extern uint32_t g_00EB9007; // 0x00EB9007
extern uint32_t g_00EB9020; // 0x00EB9020
extern uint32_t g_00EB9024; // 0x00EB9024
extern uint32_t g_00EB9032; // 0x00EB9032
extern uint32_t g_00EB9033; // 0x00EB9033
extern uint32_t g_00EB904C; // 0x00EB904C
extern uint32_t g_00EB9050; // 0x00EB9050
extern uint32_t g_00EB905E; // 0x00EB905E
extern uint32_t g_00EB905F; // 0x00EB905F
extern uint32_t g_00EB9078; // 0x00EB9078
extern uint32_t g_00EB907C; // 0x00EB907C
extern uint32_t g_00EB908A; // 0x00EB908A
extern uint32_t g_00EB908B; // 0x00EB908B
extern uint32_t g_00EC29C0; // 0x00EC29C0
extern uint32_t g_00EC2A08; // 0x00EC2A08
extern uint32_t g_00EC2A34; // 0x00EC2A34
extern uint32_t g_00EC3750; // 0x00EC3750

// Reconstructed functions.
uint32_t sub_00787C30(uint32_t self, uint32_t in_esi, uint32_t a0);
uint32_t sub_00787CB0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1);
uint32_t sub_00787D20(uint32_t in_esi, uint32_t in_edi);
uint32_t sub_00787DE0(uint32_t in_esi, uint32_t in_edi);
uint32_t sub_00787EA0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t helper_clCourseMirrorSelectScene_00787F90(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t sub_00788060(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t clCourseMirrorSelectScene__member_00788760(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t clCourseMirrorSelectScene__vslot6_00A0671C(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_007DEF60(uint32_t d0, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t clCourseMirrorSelectScene__dtor_00A0671C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_007DF020(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2);
uint32_t clCourseMirrorSelectScene__vslot7_00A0671C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t clCourseMirrorSelectScene__vslot8_00A0671C(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clCourseMirrorSelectScene__vslot9_00A0671C(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clCourseMirrorSelectScene__vslot12_00A0671C(uint32_t self, uint32_t in_esi);
uint32_t clCourseMirrorSelectScene__vslot14_00A0671C(uint32_t self);
uint32_t clCourseMirrorSelectScene__vslot15_00A0671C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t clCourseMirrorSelectScene__vslot16_00A0671C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t clCourseMirrorSelectScene__vslot17_00A0671C(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t clCourseMirrorSelectScene__vslot18_00A0671C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);

} // namespace ui
} // namespace mkdx
