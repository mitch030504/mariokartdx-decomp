// ---------------------------------------------------------------------------
// clCloneCourseSelectScene.h - reconstructed runtime sources, group "clCloneCourseSelectScene"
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
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A17738; // 0x00A17738
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00A77C30; // 0x00A77C30
extern uint32_t g_00A8F4A8; // 0x00A8F4A8
extern uint32_t g_00EAEE5C; // 0x00EAEE5C
extern uint32_t g_00EAEE6C; // 0x00EAEE6C
extern uint32_t g_00EAEE70; // 0x00EAEE70
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EB8F88; // 0x00EB8F88
extern uint32_t g_00EB8F8C; // 0x00EB8F8C
extern uint32_t g_00EB8F90; // 0x00EB8F90
extern uint32_t g_00EB8FA4; // 0x00EB8FA4
extern uint32_t g_00EB8FA8; // 0x00EB8FA8
extern uint32_t g_00EB8FAC; // 0x00EB8FAC
extern uint32_t g_00EB8FB0; // 0x00EB8FB0
extern uint32_t g_00EB8FB8; // 0x00EB8FB8
extern uint32_t g_00EB8FD8; // 0x00EB8FD8
extern uint32_t g_00EBDD08; // 0x00EBDD08
extern uint32_t g_00EBDDC8; // 0x00EBDDC8
extern uint32_t g_00EBE2AC; // 0x00EBE2AC
extern uint32_t g_00EBE2B4; // 0x00EBE2B4
extern uint32_t g_00EBE2C8; // 0x00EBE2C8
extern uint32_t g_00EBE948; // 0x00EBE948
extern uint32_t g_00EC2A08; // 0x00EC2A08
extern uint32_t g_00EC2A34; // 0x00EC2A34
extern uint32_t g_100EBE260; // 0x100EBE260
extern uint32_t g_100EBE264; // 0x100EBE264
extern uint32_t g_100EBE268; // 0x100EBE268
extern uint32_t g_100EBE26C; // 0x100EBE26C
extern uint32_t g_100EBE270; // 0x100EBE270
extern uint32_t g_100EBE274; // 0x100EBE274
extern uint32_t g_100EBE278; // 0x100EBE278
extern uint32_t g_100EBE27C; // 0x100EBE27C
extern uint32_t g_100EBE290; // 0x100EBE290
extern uint32_t g_100EBE298; // 0x100EBE298

// Reconstructed functions.
uint32_t sub_00780970(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t sub_007810A0(uint32_t self, uint32_t in_esi, uint32_t a0);
uint32_t sub_00781120(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t sub_007811D0(uint32_t in_eax, uint32_t self, uint32_t in_esi);
uint32_t sub_00781290(uint32_t in_eax, uint32_t self, uint32_t in_esi);
uint32_t sub_00781350(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_00781420(uint32_t self, uint32_t a0, uint32_t a1);
uint32_t clCloneCourseSelectScene__vslot6_00A05CEC(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_007DBFF0(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t clCloneCourseSelectScene__dtor_00A05CEC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_007DC0B0(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2);
uint32_t clCloneCourseSelectScene__vslot7_00A05CEC(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clCloneCourseSelectScene__vslot8_00A05CEC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t clCloneCourseSelectScene__vslot9_00A05CEC(uint32_t self, uint32_t in_esi);
uint32_t clCloneCourseSelectScene__vslot11_00A05CEC(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clCloneCourseSelectScene__vslot12_00A05CEC(uint32_t self, uint32_t in_esi);
uint32_t clCloneCourseSelectScene__vslot14_00A05CEC(uint32_t self);
uint32_t clCloneCourseSelectScene__vslot15_00A05CEC(uint32_t self);
uint32_t clCloneCourseSelectScene__vslot16_00A05CEC(uint32_t self);
uint32_t clCloneCourseSelectScene__vslot17_00A05CEC(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clCloneCourseSelectScene__vslot18_00A05CEC(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);

} // namespace ui
} // namespace mkdx
