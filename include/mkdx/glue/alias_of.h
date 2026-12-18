// ---------------------------------------------------------------------------
// alias_of.h - reconstructed glue sources, group "alias_of"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 9 functions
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
//   +0x7C
//   +0x84
//   +0x330
//   +0xFFFFFFF0
//   +0xFFFFFFF4

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t alias_of___ftol2_0061F520(uint32_t in_eax, uint32_t self, uint32_t a2);
uint32_t alias_of___ftol2_00648BD0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t a3);
uint32_t alias_of___security_check_cookie_00657A70(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0);
uint32_t alias_of___security_check_cookie_00657ACA(uint32_t in_esi, uint32_t in_edi, uint32_t a6, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a12);
uint32_t alias_of___ftol2_006A09E0(uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t alias_of___ftol2_006A0A60(uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t alias_of___security_check_cookie_0074D32D(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t alias_of___ArrayConstruct_0076BAE0(uint32_t self, uint32_t in_esi);
uint32_t alias_of___ftol2_00786ED0(uint32_t in_esi);

} // namespace glue
} // namespace mkdx
