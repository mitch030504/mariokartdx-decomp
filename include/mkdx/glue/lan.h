// ---------------------------------------------------------------------------
// lan.h - reconstructed glue sources, group "lan"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 1 functions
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
//   +0xEAEEE0

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00A7AF18; // 0x00A7AF18
extern uint32_t g_00EAEED4; // 0x00EAEED4
extern uint32_t g_00EAEED6; // 0x00EAEED6
extern uint32_t g_00EC3750; // 0x00EC3750

// Reconstructed functions.
uint32_t lan_slot_active_predicate(uint32_t in_eax, uint32_t self, uint32_t in_esi);

} // namespace glue
} // namespace mkdx
