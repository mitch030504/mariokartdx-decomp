// ---------------------------------------------------------------------------
// safeseh.h - reconstructed runtime sources, group "safeseh"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 6 functions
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
extern uint32_t g_00A17688; // 0x00A17688
extern uint32_t g_00A178F8; // 0x00A178F8
extern uint32_t g_00A17A78; // 0x00A17A78

// Reconstructed functions.
uint32_t safeseh_handler_004F7538(uint32_t in_ebx, uint32_t in_esi, uint32_t a2);
uint32_t sub_004F7577(uint32_t in_ebx, uint32_t in_esi, uint32_t a0);
uint32_t safeseh_handler_004F75F4(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t safeseh_handler_004F80D3(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t safeseh_handler_004F9384(uint32_t self, uint32_t in_ebx, uint32_t a0);
uint32_t safeseh_handler_004FC258(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t a1);

} // namespace runtime
} // namespace mkdx
