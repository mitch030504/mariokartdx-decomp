// ---------------------------------------------------------------------------
// clRaceStateRace.h - race state 5 (the live race)
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Evidence: lift/00752980.c, lift/00752C10.c; type corpus
//           mkdx_cl_race_state_race; race-flow.md §6.2/§6.3.
//
// Layout comments (+0xNN) are byte offsets in the guest object.
// ---------------------------------------------------------------------------
#pragma once

#include "clRaceStateGoal.h"

namespace mkdx {

// Race-group constants (values read with tools/pe.py).
extern const double g_raceDtDivisor;    // 0x00A17738  60.0
extern const double g_raceWarnWindow;   // 0x00A17A68  15.0
extern const float g_raceWarnValue;     // 0x00A17788  15.0f

extern void *g_raceTable0;             // 0x009B3700
extern void *g_raceTable1;             // 0x009B3708
extern void *g_raceTable2;             // 0x009FC670
extern void *g_raceDispatch;           // 0x00943190
extern int32_t g_musicTableA[];   // 0x00A79CA0
extern int32_t g_musicTableB[];   // 0x00A79B64
extern int32_t g_musicTableC[];   // 0x00A79B6C

// Racer fields the Race state touches (bit array + rank status).
struct clRacerRaceView {
    uint8_t pad_0000[0xCC];             // +0x0000
    void *status;                      // +0x00CC
    uint8_t pad_00D0[0x1C];             // +0x00D0
    uint32_t *bitmap;                  // +0x00EC
    uint32_t modulus;                  // +0x00F0
    uint8_t pad_00F4[0x250];            // +0x00F4
    int32_t field_344;                 // +0x0344
    uint8_t pad_0348[0x44];             // +0x0348
    int32_t field_38C;                 // +0x038C
    int32_t field_398;                 // +0x0398
};

// Race-block pointer at [raceBlock+0x48] used as a scene.
struct clRaceSceneRaceView {
    uint8_t pad_0000[0x48];             // +0x0000
    uint8_t goFlag;                    // +0x0048
    uint8_t pad_0049[0x33];             // +0x0049
    int32_t field_7C;                  // +0x007C
};

// clRaceStateRace is declared canonically in clRaceStateCommon.h.

// Out-of-slice callees of the Race group.
void helper_00430370(void *rankObject);          // 0x00430370
void helper_00753570(clRaceStateRace *self);      // 0x00753570
void helper_00753740(clRaceStateRace *self);      // 0x00753740
void helper_00753310(clRaceStateRace *self);      // 0x00753310
uint8_t helper_00753290(clRaceStateRace *self);   // 0x00753290
uint32_t helper_0076A5E0(void *out);
int32_t helper_0069E4F0(int32_t value, int32_t flag);
void helper_005F7E20(void *hud, int32_t code);
void helper_00486450(void *object);
void helper_004886F0(void *object);
void helper_004889B0(void *object);
void helper_004B7890(void *object, void *record);
void helper_004B7D00(void *manager, int32_t value);
float helper_006A0AF0(void *time);
void helper_006A0A60(void *time, float value);
void helper_0068D2A0(void *object, int32_t a, int32_t b, int32_t c, int32_t d);
void helper_006F7980(void *object, int32_t kind);
uint8_t helper_006F7880(void *object);
void helper_008F0790(void *object, int32_t code);
void helper_007BF630();

} // namespace mkdx
