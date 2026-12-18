// ---------------------------------------------------------------------------
// Drawer.h - reconstructed glue sources, group "Drawer"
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

#include "mkdx/glue/externals.h"
#include "mkdx/glue/model.h"

namespace mkdx {
namespace glue {

// Owner type in the validated type corpus: Drawer

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EC51D0; // 0x00EC51D0
extern uint32_t g_00EC51D4; // 0x00EC51D4
extern uint32_t g_00EC51D8; // 0x00EC51D8

// Reconstructed functions.
uint32_t sub_00889EB0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_0088EDF0(uint32_t self);
uint32_t sub_00942E50();
uint32_t sub_00942E60();
uint32_t sub_00942E70();

} // namespace glue
} // namespace mkdx
