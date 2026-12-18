// ---------------------------------------------------------------------------
// clImpl.h - reconstructed glue sources, group "clImpl"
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

// Owner type in the validated type corpus: clHudNamcamActionManager::clImpl

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04  (owned_04)
//   +0x08  (owned_08)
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
//   +0x4C
//   +0x4D
//   +0x4F
//   +0x50
//   +0x54
//   +0x58
//   +0x5C
//   +0x60
//   +0x64
//   +0x65
//   +0x67
//   +0x68
//   +0x6C
//   +0x70
//   +0x74
//   +0x78
//   +0x7C
//   +0x80
//   +0x84
//   +0x88
//   +0x8C
//   +0x90
//   +0x94
//   +0x98
//   +0x9C
//   +0xA0
//   +0xA4
//   +0xA8
//   +0xAC
//   +0xB0
//   +0xB4
//   +0xB8
//   +0xBC
//   +0xC0
//   +0xC4
//   +0xC8
//   +0xCC
//   +0xD0
//   +0xD4
//   +0xD8
//   +0xDC
//   +0xE0
//   +0xE4
//   +0xE8
//   +0xEC
//   +0xF0
//   +0xF4
//   +0xF5
//   +0xF7
//   +0x198
//   +0x19C
//   +0x1A0
//   +0x1A8
//   +0x1AC
//   +0x1B0
//   +0x1B4
//   +0x1B8

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t sub_00606680(uint32_t in_eax, uint32_t a0, uint32_t a1);
uint32_t sub_0061B210(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_0061B280(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t sub_006B4030(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_006B43E0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_006B4780(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);

} // namespace glue
} // namespace mkdx
