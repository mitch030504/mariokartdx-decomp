// ---------------------------------------------------------------------------
// clRaceStateStartCount.h - race state 4, the READY/1/2/3 countdown
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Evidence: lift/007538E0.c, lift/00753AB0.c; type corpus
//           mkdx_cl_race_state_start_count; race-state.md §A1;
//           race-flow.md §6.2.
//
// The pre-roll rule and the time-limit clamp are the two documented behaviours:
//   pre  = (a < 3000) ? a : (b > 3000 ? b : 3000)       with a = +0x18, b = +0x14
//   limit = clamp(settings.time_limit_s * 1000, raceBlock[+0x20], raceBlock[+0x24])
// and Update subtracts dt from the float countdown at +0x28.
//
// Layout comments (+0xNN) are byte offsets in the guest object.
// ---------------------------------------------------------------------------
#pragma once

#include "cont2_common.h"

namespace mkdx {

class clRaceStateStartCount;

// clRaceScene as touched here: only the GO flag at +0x48.
struct clRaceSceneGo {
    uint8_t pad_0000[0x48];             // +0x0000
    uint8_t goFlag;                    // +0x0048
};

// The HUD/start-gate object [0x00EC2A30]: the word at +0x6B4 is set to 0x0101.
struct clStartGateHud {
    uint8_t pad_0000[0x6B4];            // +0x0000
    uint16_t word_6B4;                 // +0x06B4
};

// clRaceData settings (type corpus mkdx_cl_race_data_settings).
struct clRaceDataSettingsView {
    uint8_t pad_0000[0x10];             // +0x0000
    int32_t laps;                      // +0x0010
    int32_t time_limit_s;              // +0x0014
};

// [0x00EAEE7C] + 4 -> settings block (type corpus mkdx_cl_race_data).
struct clRaceSettingsView {
    uint8_t pad_0000[0x4];              // +0x0000
    clRaceDataSettingsView *settings;   // +0x0004
};

extern void *g_startGate;              // 0x00EC2A30  holds clStartGateHud at +0

// 0x00626050(list, 1) and 0x006260C0(list) - racer-list helpers also used by
// clRaceStateInitialize (cont-state notes: bit 8 marker).
void initialize_helper_00626050(void *racerList, int32_t one);   // 0x00626050
void initialize_helper_006260C0(void *racerList);                // 0x006260C0
uint8_t start_count_helper_006A9F40(void *object);               // 0x006A9F40
uint8_t start_count_helper_00753B40(clRaceStateStartCount *self); // 0x00753B40
void start_count_helper_00753CA0(clRaceStateStartCount *self, float dt); // 0x00753CA0

// ---------------------------------------------------------------------------
// clRaceStateStartCount - vtable 0x009F4388, factory case 4.
// ---------------------------------------------------------------------------
// clRaceStateStartCount is declared canonically in clRaceStateCommon.h.

} // namespace mkdx
