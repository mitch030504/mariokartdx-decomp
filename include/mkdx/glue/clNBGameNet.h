// ---------------------------------------------------------------------------
// clNBGameNet.h - reconstructed glue sources, group "clNBGameNet"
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
//   +0x28
//   +0x281C
//   +0x2820
//   +0x12170
//   +0xEAEEE0
//   +0xFFFFFFF4
//   +0xFFFFFFF8
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943180; // 0x00943180
extern uint32_t g_009431C0; // 0x009431C0
extern uint32_t g_00943374; // 0x00943374
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_009434CC; // 0x009434CC
extern uint32_t g_00943658; // 0x00943658
extern uint32_t g_0094365C; // 0x0094365C
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00A7AF18; // 0x00A7AF18
extern uint32_t g_00EAEED4; // 0x00EAEED4
extern uint32_t g_00EAEED6; // 0x00EAEED6
extern uint32_t g_00EAEEE0; // 0x00EAEEE0
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EC373C; // 0x00EC373C
extern uint32_t g_00EC3750; // 0x00EC3750

// Reconstructed functions.
uint32_t sub_00718570(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a6, uint32_t a2);
uint32_t clNBGameNet__vslot4_009EDE7C(uint32_t self, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t clNBGameNet__dtor_delete_009EDE7C(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t clNBGameNet__vslot2_009EDE7C(uint32_t self, uint32_t a2, uint32_t a0);
uint32_t clNBGameNet__vslot3_009EDE7C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t clNBGameNet__dtor_009EDE7C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_00718880(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a8, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t clNBGameNet__mutex_transaction(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);

} // namespace glue
} // namespace mkdx
