// ---------------------------------------------------------------------------
// ParameterAccessorConditional.h - reconstructed glue sources, group "ParameterAccessorConditional"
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

// Owner type in the validated type corpus: ParameterAccessorConditional

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04  (m_paramId)
//   +0x08  (m_accessor)
//   +0x0C
//   +0x10
//   +0x14
//   +0x18  (m_pCondition)
//   +0x1C  (m_pConditionRef)
//   +0x40
//   +0x80
//   +0x84
//   +0x8C
//   +0xFFFFFFC8
//   +0xFFFFFFCC
//   +0xFFFFFFF4
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t sub_00886520(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a7, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t ParameterAccessorConditional__dtor_00A14C3C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t ParameterAccessorConditional__dtor_delete_00A14C3C(uint32_t self, uint32_t in_esi);
uint32_t ParameterAccessorConditional__vslot4_00A14C3C();
uint32_t sub_00892330(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);

} // namespace glue
} // namespace mkdx
