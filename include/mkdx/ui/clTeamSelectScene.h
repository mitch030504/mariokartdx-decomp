// ---------------------------------------------------------------------------
// clTeamSelectScene.h - reconstructed runtime sources, group "clTeamSelectScene"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 22 functions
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
extern uint32_t g_00943180; // 0x00943180
extern uint32_t g_009431C0; // 0x009431C0
extern uint32_t g_00943374; // 0x00943374
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_009434CC; // 0x009434CC
extern uint32_t g_00943658; // 0x00943658
extern uint32_t g_0094365C; // 0x0094365C
extern uint32_t g_00A17738; // 0x00A17738
extern uint32_t g_00A177D8; // 0x00A177D8
extern uint32_t g_00A187E0; // 0x00A187E0
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00A7AF18; // 0x00A7AF18
extern uint32_t g_00A9C6C8; // 0x00A9C6C8
extern uint32_t g_00A9C8E0; // 0x00A9C8E0
extern uint32_t g_00A9C8E4; // 0x00A9C8E4
extern uint32_t g_00A9C8E8; // 0x00A9C8E8
extern uint32_t g_00A9C8EC; // 0x00A9C8EC
extern uint32_t g_00EAEE58; // 0x00EAEE58
extern uint32_t g_00EAEE6C; // 0x00EAEE6C
extern uint32_t g_00EAEE70; // 0x00EAEE70
extern uint32_t g_00EAEE74; // 0x00EAEE74
extern uint32_t g_00EAEED4; // 0x00EAEED4
extern uint32_t g_00EAEED6; // 0x00EAEED6
extern uint32_t g_00EAEEE0; // 0x00EAEEE0
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EAF4A4; // 0x00EAF4A4
extern uint32_t g_00EAF507; // 0x00EAF507
extern uint32_t g_00EAFA0C; // 0x00EAFA0C
extern uint32_t g_00EB8FA0; // 0x00EB8FA0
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
extern uint32_t g_00EC2A08; // 0x00EC2A08
extern uint32_t g_00EC2A34; // 0x00EC2A34
extern uint32_t g_00EC373C; // 0x00EC373C
extern uint32_t g_00EC3750; // 0x00EC3750

// Reconstructed functions.
uint32_t sub_007B3280(uint32_t self, uint32_t in_esi, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t sub_007B37E0(uint32_t self);
uint32_t helper_clTeamSelectScene_007B3850(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t helper_clTeamSelectScene_007B38E0(uint32_t self, uint32_t in_esi);
uint32_t clTeamSelectScene__member_007D6650(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clTeamSelectScene__vslot6_00A099DC(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_007F6B30(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1);
uint32_t clTeamSelectScene__dtor_00A099DC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_007F6E90(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7);
uint32_t clTeamSelectScene__vslot8_00A099DC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t clTeamSelectScene__vslot9_00A099DC(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clTeamSelectScene__vslot11_00A099DC(uint32_t self, uint32_t in_ebx, uint32_t in_esi);
uint32_t clTeamSelectScene__vslot12_00A099DC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t clTeamSelectScene__vslot14_00A099DC(uint32_t self);
uint32_t clTeamSelectScene__vslot15_00A099DC(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clTeamSelectScene__vslot16_00A099DC(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clTeamSelectScene__vslot17_00A099DC(uint32_t self);
uint32_t clTeamSelectScene__vslot18_00A099DC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t helper_clTeamSelectScene_007F88F0(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);
uint32_t clTeamSelectScene__vslot19_00A099DC();
uint32_t clTeamSelectScene__vslot22_00A099DC();
uint32_t clTeamSelectScene__member_007FB8A0(uint32_t in_eax, uint32_t self, uint32_t d0, uint32_t a0);

} // namespace ui
} // namespace mkdx
