// ---------------------------------------------------------------------------
// clDSMovie.h - reconstructed runtime sources, group "clDSMovie"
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
extern uint32_t g_009431C4; // 0x009431C4
extern uint32_t g_0094386C; // 0x0094386C
extern uint32_t g_00943874; // 0x00943874

// Reconstructed functions.
uint32_t sub_00856FC0(uint32_t in_esi);
uint32_t sub_00857030(uint32_t in_esi, uint32_t in_edi);
uint32_t sub_00857100();

} // namespace ui
} // namespace mkdx
