// ---------------------------------------------------------------------------
// gameeffect.h - reconstructed glue sources, group "gameeffect"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 4 functions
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
//   +0x09
//   +0x18
//   +0x4C
//   +0x50
//   +0x54
//   +0x58
//   +0x60
//   +0x64
//   +0x68
//   +0x78
//   +0x7C
//   +0x108
//   +0x138
//   +0x14C
//   +0x154
//   +0x158
//   +0x15C
//   +0x160
//   +0x164
//   +0x168
//   +0x17C
//   +0x180
//   +0x184
//   +0x188
//   +0xA95970

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00EAD0C0; // 0x00EAD0C0

// Reconstructed functions.
uint32_t msg_eff_vapour_r_0068B790(uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t gameeffect__00690940(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t gameeffect__00690A30(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t gameeffect_spawn_by_id_00691160(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);

} // namespace glue
} // namespace mkdx
