// ---------------------------------------------------------------------------
// memcpy.h - reconstructed runtime sources, group "memcpy"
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

#include "mkdx/runtime/externals.h"
#include "mkdx/runtime/model.h"

namespace mkdx {
namespace runtime {

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t addr_taken_005E7B08(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t addr_taken_005E7B1B(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t mid_entry_of_005E7B1B_005E7B24(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t memcpy_dwords_forward_005E84C0(uint32_t in_eax, uint32_t self, uint32_t d0, uint32_t a0, uint32_t a1);
uint32_t memcpy_dword_range_005E9260(uint32_t in_eax, uint32_t self, uint32_t d0, uint32_t a0, uint32_t a1);

} // namespace runtime
} // namespace mkdx
