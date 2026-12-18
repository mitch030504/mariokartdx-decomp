// ---------------------------------------------------------------------------
// Coroutine.h - reconstructed glue sources, group "Coroutine"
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

// Owner type in the validated type corpus: xelib::Coroutine

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04  (state)
//   +0x08  (_reserved_0008)
//   +0x0C
//   +0x10
//   +0x14
//   +0x44
//   +0x48
//   +0x150
//   +0x154
//   +0x158
//   +0x15C
//   +0x15E
//   +0x15F
//   +0x160
//   +0x164
//   +0x168
//   +0x16C
//   +0x178
//   +0x17C
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A7AF18; // 0x00A7AF18
extern uint32_t g_00EAD0D0; // 0x00EAD0D0
extern uint32_t g_00EAEE6C; // 0x00EAEE6C
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EB924A; // 0x00EB924A
extern uint32_t g_00EB924B; // 0x00EB924B
extern uint32_t g_00EC2A08; // 0x00EC2A08
extern uint32_t g_00EC372C; // 0x00EC372C
extern uint32_t g_00EC373C; // 0x00EC373C
extern uint32_t g_00EC3750; // 0x00EC3750

// Reconstructed functions.
uint32_t coroutine_helper_0069E690(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t sub_006F9830(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t Coroutine__dtor_009EDDDC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t Coroutine__member_00716D60(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_00718510(uint32_t self, uint32_t in_esi, uint32_t in_edi);

} // namespace glue
} // namespace mkdx
