// ---------------------------------------------------------------------------
// clKartSelectAnimation.h - reconstructed runtime sources, group "clKartSelectAnimation"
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
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A179F8; // 0x00A179F8
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00A78768; // 0x00A78768
extern uint32_t g_00EAEE5C; // 0x00EAEE5C
extern uint32_t g_00EAEE6C; // 0x00EAEE6C
extern uint32_t g_00EAEE70; // 0x00EAEE70
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EAF498; // 0x00EAF498
extern uint32_t g_00EB8F98; // 0x00EB8F98
extern uint32_t g_00EB8F9C; // 0x00EB8F9C
extern uint32_t g_00EB8FE0; // 0x00EB8FE0
extern uint32_t g_00EC2A34; // 0x00EC2A34

// Reconstructed functions.
uint32_t clKartSelectAnimation__vector_reserve_00779D70(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t clKartSelectAnimation__dtor_delete_009FA784(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_007A1080(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a6);
uint32_t clKartSelectAnimation__vslot5_009FA784(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t helper_clKartSelectAnimation_007A1490(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6);
uint32_t helper_clKartSelectAnimation_007A1620(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_007A1830(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi);
uint32_t clKartSelectAnimation__vslot6_009FA784(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t clKartSelectAnimation__vslot7_009FA784(uint32_t self);
uint32_t clKartSelectAnimation__vslot8_009FA784(uint32_t self);
uint32_t clKartSelectAnimation__vslot9_009FA784(uint32_t self, uint32_t in_esi);
uint32_t clKartSelectAnimation__vslot10_009FA784(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_007A1B00(uint32_t self, uint32_t d0, uint32_t in_esi, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t sub_007A1B40(uint32_t self, uint32_t d0, uint32_t in_esi, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t clKartSelectAnimation__vslot11_009FA784(uint32_t in_eax, uint32_t self, uint32_t a0);
uint32_t clKartSelectAnimation__vslot12_009FA784(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t clKartSelectAnimation__vslot13_009FA784(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t clKartSelectAnimation__vslot14_009FA784(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t clKartSelectAnimation__vslot15_009FA784(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clKartSelectAnimation__dtor_009FA784(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t clKartSelectAnimation__vslot17_009FA784(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t sub_007A2590(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a10, uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9, uint32_t a15, uint32_t a11);

} // namespace ui
} // namespace mkdx
