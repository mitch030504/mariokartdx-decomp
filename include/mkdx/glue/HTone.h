// ---------------------------------------------------------------------------
// HTone.h - reconstructed glue sources, group "HTone"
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

// Owner type in the validated type corpus: nus3::HTone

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
//   +0x24
//   +0x28
//   +0x2C
//   +0x30
//   +0x34
//   +0x38
//   +0x3C
//   +0x40
//   +0x44
//   +0xE8
//   +0xEC
//   +0xF0
//   +0xF4
//   +0xFC
//   +0x100
//   +0x104
//   +0x108
//   +0x10C
//   +0x114
//   +0x118
//   +0x11C
//   +0x120
//   +0x124
//   +0x128
//   +0x12C
//   +0x130
//   +0x134
//   +0x138
//   +0x13C
//   +0x140
//   +0x144
//   +0x148
//   +0x14C
//   +0x150
//   +0x154
//   +0x15C

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EC3758; // 0x00EC3758

// Reconstructed functions.
uint32_t sub_00783540(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);

} // namespace glue
} // namespace mkdx
