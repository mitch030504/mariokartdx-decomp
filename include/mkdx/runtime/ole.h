// ---------------------------------------------------------------------------
// ole.h - reconstructed runtime sources, group "ole"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 3 functions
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
extern uint32_t g_0094316C; // 0x0094316C
extern uint32_t g_00943170; // 0x00943170
extern uint32_t g_00943868; // 0x00943868
extern uint32_t g_0094386C; // 0x0094386C
extern uint32_t g_00943870; // 0x00943870
extern uint32_t g_00943874; // 0x00943874
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00AAAC3C; // 0x00AAAC3C

// Reconstructed functions.
uint32_t uses_ole_00401000(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t sub_0084C070(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t ole_taskmem_release_0084C0D0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);

} // namespace runtime
} // namespace mkdx
