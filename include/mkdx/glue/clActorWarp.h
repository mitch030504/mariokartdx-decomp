// ---------------------------------------------------------------------------
// clActorWarp.h - reconstructed glue sources, group "clActorWarp"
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

// Owner type in the validated type corpus: nsKameck::clActorWarp

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x08
//   +0xA4
//   +0xA8
//   +0xC0
//   +0xC4
//   +0x13C  (m_pWarpEffect)

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t sub_0073AB10(uint32_t self, uint32_t in_esi, uint32_t a1);
uint32_t clActorWarp__dtor_009F05F8(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t clActorWarp__vslot2_009F05F8(uint32_t self, uint32_t in_esi);
uint32_t clActorWarp__vslot13_009F05F8(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);

} // namespace glue
} // namespace mkdx
