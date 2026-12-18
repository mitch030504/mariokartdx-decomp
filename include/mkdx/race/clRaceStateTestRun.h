// ---------------------------------------------------------------------------
// clRaceStateTestRun.h - race state 10 (test run clock)
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Evidence: lift/007541A0.c 007541F0.c 007545F0.c 00754640.c; type corpus
//           mkdx_cl_race_state_test_run; race-state.md behaviour map.
//
// Vtable 0x009F43A0 read from the PE: slot0 0x7541A0, slot1 0x7541F0,
// slot2 0x7545F0, slot3 0x754640, slot4 0x625D90. The partition shifted these
// names (it called 0x7541F0 the deleting dtor); the vtable order is used here.
//
// Layout comments (+0xNN) are byte offsets in the guest object.
// ---------------------------------------------------------------------------
#pragma once

#include "cont2_common.h"

namespace mkdx {

// clRaceStateTestRun is declared canonically in clRaceStateCommon.h.

extern const double g_neg60;                   // 0x00A17C90  -60.0
int32_t helper_0064A5B0(void *object, void *array); // 0x0064A5B0
void helper_0065FEA0(void *racer, int32_t one);   // 0x0065FEA0
void helper_006CE820(void *object, float value);  // 0x006CE820
void helper_008F1A20();                          // 0x008F1A20

} // namespace mkdx
