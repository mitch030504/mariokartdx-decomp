// ---------------------------------------------------------------------------
// clCamActonLanding.h - reconstructed glue sources, group "clCamActonLanding"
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

// Owner type in the validated type corpus: clCamActonLanding

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04
//   +0x08
//   +0x0C
//   +0x10  (spring_state)
//   +0x14
//   +0x18
//   +0x30
//   +0x34
//   +0x38
//   +0x50
//   +0x51
//   +0xA0
//   +0xAC
//   +0xCC
//   +0xF8
//   +0x1EC
//   +0x2C5
//   +0x2F7
//   +0x2F8
//   +0x2F9
//   +0x348
//   +0x434

// Guest globals referenced by this group (image addresses).
extern uint32_t g_0094316C; // 0x0094316C
extern uint32_t g_00943170; // 0x00943170
extern uint32_t g_009434CC; // 0x009434CC
extern uint32_t g_00943658; // 0x00943658
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00A5C33F; // 0x00A5C33F
extern uint32_t g_00EAEE68; // 0x00EAEE68
extern uint32_t g_00EAEEA8; // 0x00EAEEA8
extern uint32_t g_00EAEF1F; // 0x00EAEF1F
extern uint32_t g_00EAEF50; // 0x00EAEF50

// Reconstructed functions.
uint32_t clCamActonLanding__dtor_delete_009BC58C(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t sub_0061E9C0(uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_0065E110(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t clCamActonLanding__get_field_0x348_00668DA0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t clCamActonLanding__member_00846320(uint32_t in_esi, uint32_t in_edi);

} // namespace glue
} // namespace mkdx
