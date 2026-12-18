// ---------------------------------------------------------------------------
// error.h - reconstructed glue sources, group "error"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 13 functions
//
// Every declaration carries the guest VA in its comment; the corresponding
// lifted body is kept under lift/<VA>.c of the batch directory. This is a
// source reconstruction, not a drop-in replacement.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/glue/externals.h"
#include "mkdx/glue/model.h"

namespace mkdx {
namespace glue {

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04
//   +0x08
//   +0x0C
//   +0x10
//   +0x14
//   +0x18
//   +0x1C
//   +0x38
//   +0x44
//   +0x48
//   +0x54
//   +0x58
//   +0x74
//   +0x75
//   +0x78
//   +0x79
//   +0x7A
//   +0x7B
//   +0x7C
//   +0x80
//   +0x90
//   +0xA0
//   +0x163
//   +0x190
//   +0x1A1
//   +0xA7C
//   +0x998472

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00A7AF24; // 0x00A7AF24
extern uint32_t g_00EABAA8; // 0x00EABAA8
extern uint32_t g_00EAD0D0; // 0x00EAD0D0
extern uint32_t g_00EAEEC0; // 0x00EAEEC0
extern uint32_t g_00EB924A; // 0x00EB924A
extern uint32_t g_00EC2470; // 0x00EC2470
extern uint32_t g_00EC2488; // 0x00EC2488
extern uint32_t g_00EC29C4; // 0x00EC29C4
extern uint32_t g_00EC2A08; // 0x00EC2A08
extern uint32_t g_00EC2A34; // 0x00EC2A34
extern uint32_t g_00EC372C; // 0x00EC372C

// Reconstructed functions.
uint32_t message_queue_push(uint32_t in_eax, uint32_t d0, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t error_selector_frame_update(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t error_selector_remove(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t error_selector_should_display_00608E00(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t error_selector_show_first(uint32_t in_esi, uint32_t in_edi);
uint32_t sub_006090F0(uint32_t in_esi, uint32_t in_edi);
uint32_t sub_00609170(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t sub_006091F0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t error_selector_update_006092E0(uint32_t in_esi, uint32_t in_edi);
uint32_t error_selector_read_row(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t fnptr_clijsonserializer_member_006_00609580(uint32_t self, uint32_t in_edi);
uint32_t error_selector_select_id(uint32_t self, uint32_t in_edi, uint32_t a0);
uint32_t error_selector_has_displayable(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);

} // namespace glue
} // namespace mkdx
