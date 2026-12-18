// ---------------------------------------------------------------------------
// clRentalKartSelectAnimation.h - reconstructed runtime sources, group "clRentalKartSelectAnimation"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 17 functions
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
extern uint32_t g_009434BC; // 0x009434BC
extern uint32_t g_009434C4; // 0x009434C4
extern uint32_t g_009434D0; // 0x009434D0
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00A785F8; // 0x00A785F8
extern uint32_t g_00A9C7B0; // 0x00A9C7B0
extern uint32_t g_00A9C7B4; // 0x00A9C7B4
extern uint32_t g_00A9C7BC; // 0x00A9C7BC
extern uint32_t g_00A9C7C8; // 0x00A9C7C8
extern uint32_t g_00A9C7F4; // 0x00A9C7F4
extern uint32_t g_00EAEE58; // 0x00EAEE58
extern uint32_t g_00EAEE6C; // 0x00EAEE6C
extern uint32_t g_00EAEE70; // 0x00EAEE70
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EB8F98; // 0x00EB8F98
extern uint32_t g_00EB8FE0; // 0x00EB8FE0
extern uint32_t g_00EC2A34; // 0x00EC2A34
extern uint32_t g_100A9C7B0; // 0x100A9C7B0

// Reconstructed functions.
uint32_t helper_clRentalKartSelectAnimation_00779F70(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_007AC9D0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a10, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8);
uint32_t clRentalKartSelectAnimation__randomize_007ACA50(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t clRentalKartSelectAnimation__dtor_delete_009FAD54(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_007ACC70(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a5, uint32_t a2);
uint32_t clRentalKartSelectAnimation__vslot5_009FAD54(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t clRentalKartSelectAnimation__vslot6_009FAD54(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t clRentalKartSelectAnimation__vslot7_009FAD54(uint32_t self);
uint32_t clRentalKartSelectAnimation__vslot8_009FAD54(uint32_t self);
uint32_t clRentalKartSelectAnimation__vslot9_009FAD54(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t clRentalKartSelectAnimation__vslot10_009FAD54(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t clRentalKartSelectAnimation__vslot12_009FAD54(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t clRentalKartSelectAnimation__vslot13_009FAD54(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t clRentalKartSelectAnimation__vslot15_009FAD54(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clRentalKartSelectAnimation__dtor_009FAD54(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t clRentalKartSelectAnimation__vslot16_009FAD54();
uint32_t clRentalKartSelectAnimation__vslot17_009FAD54(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a1);

} // namespace ui
} // namespace mkdx
