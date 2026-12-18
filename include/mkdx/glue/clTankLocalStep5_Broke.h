// ---------------------------------------------------------------------------
// clTankLocalStep5_Broke.h - reconstructed glue sources, group "clTankLocalStep5_Broke"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 13 functions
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

// Owner type in the validated type corpus: clTankLocalStep5_Broke

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04
//   +0x08
//   +0x0C
//   +0x10
//   +0x14
//   +0x18
//   +0x1C
//   +0x20  (m_nPhase)
//   +0x24  (m_pEffect)
//   +0x28  (m_nEffectId)
//   +0x2C  (m_bEffectActive)
//   +0x34
//   +0x54
//   +0xCC
//   +0x27C
//   +0x348
//   +0x518
//   +0x51C
//   +0x520
//   +0x524
//   +0x528
//   +0x52C
//   +0x530
//   +0x534
//   +0x538
//   +0x53C
//   +0x540
//   +0x544
//   +0x548
//   +0x54C
//   +0x554
//   +0x558
//   +0x55C
//   +0x560
//   +0x564
//   +0x568
//   +0x56C
//   +0x570
//   +0x574
//   +0x578
//   +0x57C
//   +0x580
//   +0x584
//   +0x588
//   +0x58C
//   +0x590
//   +0x594
//   +0x598
//   +0x59C
//   +0x5A0
//   +0x814
//   +0x844
//   +0x9E4
//   +0xC08
//   +0x2704
//   +0x2708
//   +0x270C
//   +0x2714
//   +0x2718
//   +0x271C
//   +0x2728
//   +0x272C
//   +0x2730
//   +0x273C
//   +0x2740
//   +0x2744
//   +0xFFFFFFDC
//   +0xFFFFFFE0
//   +0xFFFFFFE4
//   +0xFFFFFFE8
//   +0xFFFFFFEC
//   +0xFFFFFFF0
//   +0xFFFFFFF4
//   +0xFFFFFFF8
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_009434D0; // 0x009434D0
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAEDF8; // 0x00EAEDF8
extern uint32_t g_00EAEE5C; // 0x00EAEE5C
extern uint32_t g_00EAEE9C; // 0x00EAEE9C
extern uint32_t g_00EAEEB8; // 0x00EAEEB8
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EC2A34; // 0x00EC2A34

// Reconstructed functions.
uint32_t clTankLocalStep5_Broke__member_006280D0(uint32_t in_eax, uint32_t self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
uint32_t clTankLocalStep5_Broke__member_00629E80(uint32_t self, uint32_t a0);
uint32_t clTankLocalStep5_Broke__member_00629F60(uint32_t self, uint32_t a0);
uint32_t sub_006399D0(uint32_t d0, uint32_t in_esi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t sub_00639A60(uint32_t self, uint32_t in_esi, uint32_t a0, uint32_t a1);
uint32_t clTankLocalStep5_Broke__vslot2_009BDBA4(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t clTankLocalStep5_Broke__dtor_009BDBA4(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t clTankLocalStep5_Broke__member_00680250(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t clTankLocalStep5_Broke__member_006806E0(uint32_t in_esi, uint32_t a1);
uint32_t clTankLocalStep5_Broke__member_00680740(uint32_t in_eax, uint32_t self, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t clTankLocalStep5_Broke__effect_update(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0);
uint32_t clTankLocalStep5_Broke__member_0069EA20(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t clTankLocalStep5_Broke__member_0069F6E0(...);  // argument list not established: flattened guest ABI

} // namespace glue
} // namespace mkdx
