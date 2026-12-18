// ---------------------------------------------------------------------------
// clTankLocalStep3_Daily.h - reconstructed glue sources, group "clTankLocalStep3_Daily"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 1 functions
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

// Owner type in the validated type corpus: clTankLocalStep3_Daily

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x08
//   +0x0C
//   +0x10
//   +0x14
//   +0x18
//   +0x1C
//   +0x20  (m_nDailyState)
//   +0x24  (m_bDailyDone)
//   +0x28
//   +0xF8
//   +0x27C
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
//   +0x550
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
//   +0x598

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00EAEE68; // 0x00EAEE68
extern uint32_t g_00EAEEB8; // 0x00EAEEB8

// Reconstructed functions.
uint32_t clTankLocalStep3_Daily__vslot2_009BDB84(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);

} // namespace glue
} // namespace mkdx
