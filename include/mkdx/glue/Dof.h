// ---------------------------------------------------------------------------
// Dof.h - reconstructed glue sources, group "Dof"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 2 functions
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

// Owner type in the validated type corpus: bm3::obj::filter::Dof

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04  (owned_resource_04)
//   +0x08  (owned_resource_08)
//   +0x0C  (owned_resource_0C)
//   +0x10  (owned_resource_10)
//   +0x14  (owned_resource_14)
//   +0x1C  (owned_block_1C)

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EC2B28; // 0x00EC2B28
extern uint32_t g_00EC2B50; // 0x00EC2B50
extern uint32_t g_00EC2B68; // 0x00EC2B68

// Reconstructed functions.
uint32_t sub_0089CCA0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_0089CCE0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t a0, uint32_t a1);

} // namespace glue
} // namespace mkdx
