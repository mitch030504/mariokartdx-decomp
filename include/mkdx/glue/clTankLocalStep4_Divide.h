// ---------------------------------------------------------------------------
// clTankLocalStep4_Divide.h - reconstructed glue sources, group "clTankLocalStep4_Divide"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 4 functions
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

// Owner type in the validated type corpus: clTankLocalStep4_Divide

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04
//   +0x08
//   +0x0C
//   +0x10
//   +0x14
//   +0x18
//   +0x1C
//   +0x20  (m_nStarted)
//   +0x24  (m_pTargetCar)
//   +0x28  (m_nTargetResetFlag)
//   +0x2C  (m_bHandleAttached)

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EC2A34; // 0x00EC2A34

// Reconstructed functions.
uint32_t sub_006397E0(uint32_t d0, uint32_t in_esi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t table_dispatch_00639870(uint32_t self, uint32_t in_esi);
uint32_t clTankLocalStep4_Divide__vslot2_009BDB94(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clTankLocalStep4_Divide__dtor_009BDB94(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);

} // namespace glue
} // namespace mkdx
