// ---------------------------------------------------------------------------
// clTestModeMenuAnalog.h - reconstructed runtime sources, group "clTestModeMenuAnalog"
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
#include "mkdx/ui/externals.h"
#include "mkdx/ui/model.h"
namespace mkdx {
    namespace ui {
// Guest globals referenced by this group (image addresses).
extern uint32_t g_009431F0; // 0x009431F0
extern uint32_t g_009433D4; // 0x009433D4
extern uint32_t g_00943464; // 0x00943464
extern uint32_t g_00A17920; // 0x00A17920
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAD0C8; // 0x00EAD0C8
extern uint32_t g_00EAEC58; // 0x00EAEC58
extern uint32_t g_00EAF4A4; // 0x00EAF4A4
extern uint32_t g_00EC29C0; // 0x00EC29C0
extern uint32_t g_00EC29F4; // 0x00EC29F4
extern uint32_t g_00EC2A08; // 0x00EC2A08
// Reconstructed functions.
uint32_t clTestModeMenuAnalog__destroy(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t clTestModeMenuAnalog__dtor_delete_00A0F518(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clTestModeMenuAnalog__vslot2_00A0F518(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
// Reconstructed functions.
uint32_t clTestModeMenuAnalog__destroy(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
    }
}
