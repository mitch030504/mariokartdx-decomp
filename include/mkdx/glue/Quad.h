// ---------------------------------------------------------------------------
// Quad.h - reconstructed glue sources, group "Quad"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 6 functions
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
//   +0x10
//   +0x14
//   +0x18
//   +0x20
//   +0x24
//   +0x28
//   +0x38
//   +0x60
//   +0x64
//   +0x68
//   +0x10C
//   +0x110
//   +0x114
//   +0xFFFFFFF4
//   +0xFFFFFFF8
//   +0xFFFFFFFC

// Reconstructed functions.
uint32_t sub_0089A410(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t Quad__vslot6_00A165D4(uint32_t self, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t table_dispatch_0089D900(uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t table_dispatch_0089D970(uint32_t a0);
uint32_t table_dispatch_0089D9A0(uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t table_dispatch_0089DAF0(uint32_t a0);

} // namespace glue
} // namespace mkdx
