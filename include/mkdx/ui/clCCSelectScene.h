// ---------------------------------------------------------------------------
// clCCSelectScene.h - reconstructed runtime sources, group "clCCSelectScene"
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
extern uint32_t g_00000000; // 0x00000000
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAEE5C; // 0x00EAEE5C
extern uint32_t g_00EAEE6C; // 0x00EAEE6C
extern uint32_t g_00EAEE70; // 0x00EAEE70
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EAF498; // 0x00EAF498
extern uint32_t g_00EB8F8C; // 0x00EB8F8C
extern uint32_t g_00EB8FA8; // 0x00EB8FA8
extern uint32_t g_00EB8FBC; // 0x00EB8FBC
extern uint32_t g_00EC2A08; // 0x00EC2A08
extern uint32_t g_00EC2A34; // 0x00EC2A34
// Reconstructed functions.
uint32_t clCCSelectScene__destroy(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7);
uint32_t sub_007777E0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_007779F0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t sub_00777AD0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t sub_00777B30(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t clCCSelectScene__update(uint32_t in_esi, uint32_t in_edi);
uint32_t sub_007BE890(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t clCCSelectScene__vslot6_00A057B4(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clCCSelectScene__dtor_00A057B4(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_007D6AE0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a6);
uint32_t clCCSelectScene__vslot7_00A057B4(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t clCCSelectScene__vslot8_00A057B4(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t clCCSelectScene__vslot9_00A057B4(uint32_t self, uint32_t in_esi);
uint32_t clCCSelectScene__vslot12_00A057B4(uint32_t self);
uint32_t clCCSelectScene__vslot14_00A057B4(uint32_t self);
uint32_t clCCSelectScene__vslot15_00A057B4(uint32_t self, uint32_t in_edi);
uint32_t clCCSelectScene__vslot16_00A057B4(uint32_t self, uint32_t in_esi);
uint32_t clCCSelectScene__vslot17_00A057B4(uint32_t self, uint32_t in_ebx, uint32_t in_esi);
uint32_t clCCSelectScene__vslot18_00A057B4(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t table_dispatch_007DB650();
uint32_t table_dispatch_007F1990();
uint32_t clCCSelectScene__update(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
    }
}
