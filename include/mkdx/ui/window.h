// ---------------------------------------------------------------------------
// window.h - reconstructed runtime sources, group "window"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 14 functions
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
extern uint32_t g_00943030; // 0x00943030
extern uint32_t g_0094314C; // 0x0094314C
extern uint32_t g_00943150; // 0x00943150
extern uint32_t g_0094316C; // 0x0094316C
extern uint32_t g_00943170; // 0x00943170
extern uint32_t g_009431DC; // 0x009431DC
extern uint32_t g_009434D4; // 0x009434D4
extern uint32_t g_00943584; // 0x00943584
extern uint32_t g_009435F4; // 0x009435F4
extern uint32_t g_0094362C; // 0x0094362C
extern uint32_t g_00943630; // 0x00943630
extern uint32_t g_00943638; // 0x00943638
extern uint32_t g_0094363C; // 0x0094363C
extern uint32_t g_00943640; // 0x00943640
extern uint32_t g_00943644; // 0x00943644
extern uint32_t g_00943648; // 0x00943648
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00A5C33F; // 0x00A5C33F

// Reconstructed functions.
uint32_t set_field_0x238_00839100(uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t set_field_0x23C(uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t set_field_0x240_00839180(uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t set_field_0x2AC(uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t set_field_0x306_00839BD0(uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t set_field_0x30D(uint32_t a1, uint32_t a0);
uint32_t get_field_0x30F(uint32_t in_ebx, uint32_t a2, uint32_t a0);
uint32_t get_field_0x340_0083A290(uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t get_field_0x344_0083A310(uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t get_addr_0x1C84(uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t window_create(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t window_get_info(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1);
uint32_t window_callback_list_update_00844280(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t window_show(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4);

} // namespace ui
} // namespace mkdx
