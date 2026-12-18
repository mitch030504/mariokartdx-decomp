// ---------------------------------------------------------------------------
// clEggSlot.h - reconstructed glue sources, group "clEggSlot"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 7 functions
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

// Owner type in the validated type corpus: clEggSlot

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04
//   +0x08
//   +0x0C
//   +0x10
//   +0x14
//   +0x18
//   +0x19
//   +0x1C  (name_buffer)
//   +0x20
//   +0x24
//   +0x2C
//   +0x30
//   +0x34  (_reserved_0034)
//   +0x38  (scene_object)
//   +0x3C
//   +0x68
//   +0x7C
//   +0x90
//   +0x98
//   +0x9C
//   +0xA0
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
//   +0xF8
//   +0xFC
//   +0x100
//   +0x104
//   +0x108
//   +0x10C
//   +0x110
//   +0x140
//   +0x144
//   +0x148
//   +0x14C
//   +0x150
//   +0x154
//   +0x158
//   +0x15C
//   +0x160
//   +0x164
//   +0x168
//   +0x16C
//   +0x17C
//   +0x180
//   +0x184
//   +0x188
//   +0x18C
//   +0x194
//   +0x1A8
//   +0x1BC
//   +0x1D0
//   +0x1D4
//   +0x1D8
//   +0x1DC
//   +0x374
//   +0x378
//   +0x37C
//   +0x380
//   +0x384
//   +0x388
//   +0x38C
//   +0x390
//   +0x394
//   +0x398
//   +0x4C0
//   +0x4C4
//   +0x554
//   +0x55C
//   +0x560
//   +0x564
//   +0x568
//   +0x5BC
//   +0x5C4
//   +0x5C8
//   +0x5D0
//   +0x5D4
//   +0x5D8
//   +0x6D8
//   +0x77C
//   +0x84F
//   +0x850
//   +0x854
//   +0x858
//   +0x85C
//   +0x8A5
//   +0x8A7
//   +0x8A8
//   +0x8A9
//   +0x8AB
//   +0x8B0
//   +0x8B1
//   +0x8B2
//   +0x8BA
//   +0x8BE
//   +0x8BF
//   +0xB10
//   +0xB20
//   +0xB24
//   +0xB34
//   +0xB40
//   +0xB64
//   +0xB68
//   +0xB6C
//   +0xB70
//   +0xB74
//   +0xB78
//   +0xB7C
//   +0xB80
//   +0xB84
//   +0xB88
//   +0xB8C
//   +0xB90
//   +0xB94
//   +0x4468
//   +0x4478
//   +0x447C
//   +0x4498
//   +0x5E61
//   +0x5E64
//   +0x5E68
//   +0x5E6C
//   +0x5EFC
//   +0x107DC
//   +0x111D0
//   +0xFFFFFFD8
//   +0xFFFFFFF0
//   +0xFFFFFFF4
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00A7537C; // 0x00A7537C
extern uint32_t g_00EAD0B0; // 0x00EAD0B0
extern uint32_t g_00EAF004; // 0x00EAF004
extern uint32_t g_00EAF008; // 0x00EAF008
extern uint32_t g_00EAF00C; // 0x00EAF00C
extern uint32_t g_00EAF010; // 0x00EAF010
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EAF4B8; // 0x00EAF4B8
extern uint32_t g_00EAF507; // 0x00EAF507
extern uint32_t g_00EAFA0C; // 0x00EAFA0C
extern uint32_t g_00EC2A34; // 0x00EC2A34
extern uint32_t g_00EC3740; // 0x00EC3740

// Reconstructed functions.
uint32_t clEggSlot__vslot6_00A048D0(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clEggSlot__destroy(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t sub_007CB700(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t clEggSlot__dtor_00A048D0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_007CDFB0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a6, uint32_t a2);
uint32_t clEggSlot__vslot2_00A048D0(uint32_t self, uint32_t a2, uint32_t a0);
uint32_t sub_007D4B90(uint32_t in_esi, uint32_t in_edi);

} // namespace glue
} // namespace mkdx
