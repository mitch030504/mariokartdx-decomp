// ---------------------------------------------------------------------------
// QuadElement.h - reconstructed glue sources, group "QuadElement"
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

#include "mkdx/glue/externals.h"
#include "mkdx/glue/model.h"

namespace mkdx {
namespace glue {

// Owner type in the validated type corpus: bm3::QuadElement

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04
//   +0x08
//   +0x0C
//   +0x10
//   +0x14
//   +0x18
//   +0x1C
//   +0x20
//   +0x28
//   +0x2C
//   +0x30
//   +0x34
//   +0x38
//   +0x3C
//   +0x40
//   +0x44
//   +0x48
//   +0x4C
//   +0x54
//   +0x58
//   +0x5C
//   +0x60
//   +0x64
//   +0x68
//   +0x6C
//   +0x70
//   +0x74
//   +0x78
//   +0xFFFFFFD0
//   +0xFFFFFFD4
//   +0xFFFFFFD8
//   +0xFFFFFFDC
//   +0xFFFFFFE0
//   +0xFFFFFFE4
//   +0xFFFFFFE8
//   +0xFFFFFFEC
//   +0xFFFFFFF0
//   +0xFFFFFFF4
//   +0xFFFFFFF8
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00EC2AF4; // 0x00EC2AF4
extern uint32_t g_00EC2B28; // 0x00EC2B28
extern uint32_t g_00EC2B50; // 0x00EC2B50

// Reconstructed functions.
uint32_t get_chain_0089C5D0(uint32_t self);
uint32_t table_dispatch_0089C5E0(uint32_t self);
uint32_t sub_0089E840(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1);

} // namespace glue
} // namespace mkdx
