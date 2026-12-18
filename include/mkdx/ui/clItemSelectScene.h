// ---------------------------------------------------------------------------
// clItemSelectScene.h - reconstructed runtime sources, group "clItemSelectScene"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 38 functions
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
extern uint32_t g_00943374; // 0x00943374
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_009434C8; // 0x009434C8
extern uint32_t g_009434CC; // 0x009434CC
extern uint32_t g_009434D0; // 0x009434D0
extern uint32_t g_00943658; // 0x00943658
extern uint32_t g_0094365C; // 0x0094365C
extern uint32_t g_00A17738; // 0x00A17738
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00A77C34; // 0x00A77C34
extern uint32_t g_00A7AF18; // 0x00A7AF18
extern uint32_t g_00A9C6C8; // 0x00A9C6C8
extern uint32_t g_00A9C6E0; // 0x00A9C6E0
extern uint32_t g_00A9EB00; // 0x00A9EB00
extern uint32_t g_00EAEE5C; // 0x00EAEE5C
extern uint32_t g_00EAEE6C; // 0x00EAEE6C
extern uint32_t g_00EAEE70; // 0x00EAEE70
extern uint32_t g_00EAEE74; // 0x00EAEE74
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EAF4BC; // 0x00EAF4BC
extern uint32_t g_00EB8F88; // 0x00EB8F88
extern uint32_t g_00EB8FE4; // 0x00EB8FE4
extern uint32_t g_00EB8FE8; // 0x00EB8FE8
extern uint32_t g_00EB8FEC; // 0x00EB8FEC
extern uint32_t g_00EB8FF0; // 0x00EB8FF0
extern uint32_t g_00EB8FF1; // 0x00EB8FF1
extern uint32_t g_00EB8FF2; // 0x00EB8FF2
extern uint32_t g_00EB90A8; // 0x00EB90A8
extern uint32_t g_00EC2A08; // 0x00EC2A08
extern uint32_t g_00EC2A34; // 0x00EC2A34
extern uint32_t g_1007BC5FB; // 0x1007BC5FB
extern uint32_t g_1007E30EB; // 0x1007E30EB
extern uint32_t g_1007E420F; // 0x1007E420F
// Reconstructed functions.
uint32_t sub_0079BA90(uint32_t in_esi, uint32_t in_edi);
uint32_t helper_clItemSelectScene_0079C2A0(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);
uint32_t clItemSelectScene__get_field_0x8_0079C520(uint32_t in_esi);
uint32_t sub_0079C550(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_0079C640(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_0079CDF0(uint32_t in_esi);
uint32_t sub_0079D1A0(uint32_t in_eax, uint32_t self, uint32_t in_esi);
uint32_t clItemSelectScene__member_0079D290(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t helper_clItemSelectScene_0079D3C0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t sub_0079D460(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t helper_clItemSelectScene_0079D520(uint32_t in_eax, uint32_t in_esi);
uint32_t clItemSelectScene__member_0079E890(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t sub_0079EC40(uint32_t in_eax, uint32_t self);
uint32_t clItemSelectScene__member_0079ED10(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_0079F1C0(uint32_t in_edi, uint32_t a0);
uint32_t sub_0079F290(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t sub_007BC5E0(uint32_t in_esi, uint32_t in_edi);
uint32_t sub_007BC680(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t sub_007BC7B0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t helper_clItemSelectScene_007BC8B0(uint32_t self);
uint32_t sub_007BC8F0(uint32_t in_eax);
uint32_t clItemSelectScene__vslot6_00A06D94(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_007E2F10(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0);
uint32_t clItemSelectScene__dtor_00A06D94(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_007E31A0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t clItemSelectScene__vslot7_00A06D94(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clItemSelectScene__vslot9_00A06D94(uint32_t self, uint32_t in_esi);
uint32_t clItemSelectScene__vslot11_00A06D94(uint32_t self, uint32_t in_esi);
uint32_t clItemSelectScene__vslot12_00A06D94(uint32_t self, uint32_t in_esi);
uint32_t clItemSelectScene__vslot14_00A06D94(uint32_t self);
uint32_t clItemSelectScene__vslot15_00A06D94(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clItemSelectScene__vslot16_00A06D94(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clItemSelectScene__vslot17_00A06D94(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t clItemSelectScene__vslot18_00A06D94(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t clItemSelectScene__vslot19_00A06D94();
uint32_t sub_007E42D0(uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t refcounted_ptr_assign_007E4420(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);
uint32_t clItemSelectScene__member_008001F0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t clItemSelectScene__member_0079E890(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a8);
uint32_t sub_0079F290(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
    }
}
