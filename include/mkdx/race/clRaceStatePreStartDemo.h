// ---------------------------------------------------------------------------
// clRaceStatePreStartDemo.h - race state 2 (pre-start camera/demo)
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Evidence: lift/00752470.c; type corpus mkdx_cl_race_state_pre_start_demo.
//
// Vtable 0x009F4348 slot 2 is 0x00752470 (Leave); the partition labelled it
// update. Update 0x00752630 is outside this slice.
//
// Layout comments (+0xNN) are byte offsets in the guest object.
// ---------------------------------------------------------------------------
#pragma once

#include "cont2_common.h"

namespace mkdx {

// [0x00EAF4B0] attract loader: the camera-selection fields Leave releases.
struct clAttractLoaderView {
    uint8_t pad_0000[0x9F0];            // +0x0000
    uint8_t cameraBlock_9F0[0x350];     // +0x09F0
    uint8_t cameraBlock_D40[0x1A8];     // +0x0D40  second camera block
    void *field_EE8;                   // +0x0EE8  selected camera source
    uint32_t field_EEC;                 // +0x0EEC  selection active flag
    float field_EF0;                   // +0x0EF0
    uint8_t pad_0EF4[0x8];              // +0x0EF4
    uint32_t field_EFC;                 // +0x0EFC
    uint8_t field_F00;                  // +0x0F00
};

void helper_008324F0(void *object);     // 0x008324F0
void helper_0064A6B0(void *array);      // 0x0064A6B0

// clRaceStatePreStartDemo is declared canonically in clRaceStateCommon.h.

} // namespace mkdx
