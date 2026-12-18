// ---------------------------------------------------------------------------
// eh.h - reconstructed runtime sources, group "eh"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 8 functions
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

// Reconstructed functions.
uint32_t eh_restore_handler_004294B9(uint32_t in_esi, uint32_t a1);
uint32_t eh_restore_handler_0046B51C(uint32_t in_esi, uint32_t a1);
uint32_t eh_restore_handler_0047CB0A(uint32_t in_esi, uint32_t a1);
uint32_t eh_restore_handler_0047CC5C(uint32_t in_esi, uint32_t a1);
uint32_t eh_restore_handler_007127AD(uint32_t in_esi, uint32_t a1);
uint32_t eh_restore_handler_0071343D(uint32_t in_esi, uint32_t a1);
uint32_t eh_restore_handler_007C124C(uint32_t in_esi, uint32_t a1);
uint32_t eh_restore_handler_007C12EC(uint32_t in_esi, uint32_t a1);

} // namespace runtime
} // namespace mkdx
