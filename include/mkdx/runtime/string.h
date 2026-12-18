// ---------------------------------------------------------------------------
// string.h - reconstructed runtime sources, group "string"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 12 functions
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
extern uint32_t g_00943440; // 0x00943440
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t string_record_assign_004605E0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a6, uint32_t a0, uint32_t a4, uint32_t a5);
uint32_t string_array9_default_init_0046ED10(uint32_t in_eax);
uint32_t string_triple_dtor_c(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t string_find_char_0047BCE0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t string_slot_reset(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0);
uint32_t string_and_string_array_dtor_005F4440(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t string_double_dtor(uint32_t in_esi, uint32_t in_edi);
uint32_t string_member_release_00706B70(uint32_t in_esi);
uint32_t string_buffer_release(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t string_reset_small(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t string_triple_dtor(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a5);
uint32_t string_exception_unwind(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);

} // namespace runtime
} // namespace mkdx
