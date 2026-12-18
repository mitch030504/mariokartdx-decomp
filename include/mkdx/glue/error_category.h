// ---------------------------------------------------------------------------
// error_category.h - reconstructed glue sources, group "error_category"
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

// Owner type in the validated type corpus: std::error_category

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00A57150; // 0x00A57150
extern uint32_t g_00A57158; // 0x00A57158
extern uint32_t g_00A57160; // 0x00A57160

// Reconstructed functions.
uint32_t table_dispatch_008B2E3A(uint32_t self, uint32_t in_edi, uint32_t a0, uint32_t a1);
uint32_t table_dispatch_008B2E4E(uint32_t self, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t table_dispatch_008B2E6F(uint32_t self, uint32_t in_edi, uint32_t a0, uint32_t a1);
uint32_t error_category__dtor_delete_008B2EA2(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t sub_00942ED8();
uint32_t sub_00942EE3();
uint32_t sub_00942EEE();

} // namespace glue
} // namespace mkdx
