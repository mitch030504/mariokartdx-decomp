// ---------------------------------------------------------------------------
// clTestModeMenuClosingTime.h - reconstructed runtime sources, group "clTestModeMenuClosingTime"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 5 functions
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
extern uint32_t g_00A17800; // 0x00A17800
extern uint32_t g_00A17920; // 0x00A17920
extern uint32_t g_00A5C920; // 0x00A5C920
extern uint32_t g_00A5C92C; // 0x00A5C92C
extern uint32_t g_00A5C944; // 0x00A5C944
extern uint32_t g_00A5C974; // 0x00A5C974
extern uint32_t g_00A5C978; // 0x00A5C978
extern uint32_t g_00A5C97C; // 0x00A5C97C
extern uint32_t g_00A5C994; // 0x00A5C994
extern uint32_t g_00EAD0C8; // 0x00EAD0C8
extern uint32_t g_00EAEC58; // 0x00EAEC58
extern uint32_t g_00EAF4A4; // 0x00EAF4A4
extern uint32_t g_00EC29C0; // 0x00EC29C0
extern uint32_t g_00EC29F4; // 0x00EC29F4
extern uint32_t g_00EC2A08; // 0x00EC2A08

// Reconstructed functions.
uint32_t clTestModeMenuClosingTime__dtor_delete_00A0FECC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t clTestModeMenuClosingTime__vslot2_00A0FECC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t clTestModeMenuClosingTime__vslot3_00A0FECC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t sub_0080F280(uint32_t in_eax, uint32_t self);
uint32_t sub_0082D880(uint32_t in_esi, uint32_t in_edi);

} // namespace ui
} // namespace mkdx
