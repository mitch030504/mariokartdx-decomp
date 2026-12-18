// ---------------------------------------------------------------------------
// clTestModeMenuContentsCheck.h - reconstructed runtime sources, group "clTestModeMenuContentsCheck"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 3 functions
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
extern uint32_t g_00A5C908; // 0x00A5C908
extern uint32_t g_00EAD0C8; // 0x00EAD0C8
extern uint32_t g_00EAD0D0; // 0x00EAD0D0
extern uint32_t g_00EC29C0; // 0x00EC29C0
extern uint32_t g_00EC2A0C; // 0x00EC2A0C
extern uint32_t g_00EC2A18; // 0x00EC2A18
extern uint32_t g_00EC2A20; // 0x00EC2A20

// Reconstructed functions.
uint32_t clTestModeMenuContentsCheck__dtor_delete_00A0FEFC(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clTestModeMenuContentsCheck__vslot2_00A0FEFC(uint32_t self, uint32_t in_esi);
uint32_t sub_0082DBB0(uint32_t in_esi, uint32_t in_edi);

} // namespace ui
} // namespace mkdx
