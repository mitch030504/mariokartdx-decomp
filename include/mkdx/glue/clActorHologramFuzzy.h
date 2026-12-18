// ---------------------------------------------------------------------------
// clActorHologramFuzzy.h - reconstructed glue sources, group "clActorHologramFuzzy"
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

// Owner type in the validated type corpus: nsKameck::clActorHologramFuzzy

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
//   +0x5C
//   +0xC4
//   +0x410
//   +0xFFFFFFF4
//   +0xFFFFFFF8
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00A57ABC; // 0x00A57ABC

// Reconstructed functions.
uint32_t sub_007393C0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t sub_00739860(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t clActorHologramFuzzy__matrix_update_00739920(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t clActorHologramFuzzy__vslot13_009F06E8(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t clActorHologramFuzzy__create_00745D40(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);

} // namespace glue
} // namespace mkdx
