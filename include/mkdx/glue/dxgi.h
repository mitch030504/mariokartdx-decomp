// ---------------------------------------------------------------------------
// dxgi.h - reconstructed glue sources, group "dxgi"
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
//   +0x04
//   +0x08
//   +0x0C
//   +0x14
//   +0x20
//   +0x2C
//   +0xFFFFFFF8
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_0094316C; // 0x0094316C
extern uint32_t g_00943170; // 0x00943170
extern uint32_t g_00A5C33F; // 0x00A5C33F
extern uint32_t g_00EAF9C4; // 0x00EAF9C4

// Reconstructed functions.
uint32_t dxgi_factory_create_0086DE90(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a1);

} // namespace glue
} // namespace mkdx
