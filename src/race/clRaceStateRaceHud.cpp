// ---------------------------------------------------------------------------
// clRaceStateRaceHud.cpp - clRaceStateRace final-lap HUD helper
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Evidence: lift/00753570.c; type corpus mkdx_cl_race_state_race
//           (vtable 0x009F4360) and mkdx_cl_race_block;
//           docs/plans/re/race-flow.md §6.3/§6.7.
// ---------------------------------------------------------------------------
#include "mkdx/race/clRaceStateCont3.h"
namespace mkdx {
// 0x00753570 - called from clRaceStateRace::Update (0x00752D5F) with self on
// the stack (ret 4). In the multiplayer/event modes (3/4/6/8), once a racer is
// on the final lap and the goal has not been latched yet, it stops the BGM
// event pair, resolves the course/cup id pair and writes three HUD slots of
// the [0xEC2A34] manager, then latches goal_reached.
// @lift 00753570
// @this none   (self is [ebp+8])
// @class clRaceStateRace
// @branches 22
// @indirect 2
void race_updateFinalLapHud_00753570(clRaceStateRace *self)
{
    // 0x753573..0x753590: only modes 3, 4, 6 and 8.
    int32_t mode = g_gameMode;
    if (mode != 4 && mode != 3 && mode != 8 && mode != 6)
        return;

    // 0x753599: one shot per race.
    if (self->goal_reached != 0)
        return;

    // 0x7535A3..0x7535F1: find a racer already on the final lap.
    clRaceBlock *block = self->race_block;
    clRaceData *raceData = static_cast<clRaceData *>(g_raceData);
    int32_t count = InvokeSlotInt(block->racer_list, 0x40); // virtual slot 0x40
    if (count <= 0)
        return;
    int32_t i = 0;
    for (; i < count; ++i) {
        void *racer = InvokeSlotIndex(block->racer_list, 0x1C, i); // virtual slot 0x1C
        int32_t lap = 0;
        clRacerStatus *status = *reinterpret_cast<clRacerStatus **>(
            static_cast<uint8_t *>(racer) + 0xCC);
        if (status != nullptr)
            lap = status->lap;                  // +0x1E4
        if (lap == raceData->settings->laps - 1) // +0x10 of the settings block
            break;
    }
    if (i == count)
        return;

    // 0x7535FC..0x75362F: stop the two BGM events of the manager.
    void *manager = g_manager_EC2A34;
    if (manager != nullptr) {
        soundSlotEvent_004B7D00(manager, 0, 0); // 0x4B7D00: owner ECX, slot EAX, arg stack
        manager = g_manager_EC2A34;
        if (manager != nullptr)
            soundSlotEvent_004B7D00(manager, 1, 0);
        manager = g_manager_EC2A34;             // 0x753629
    }

    // 0x75362F..0x753643: course value resolved through 0x76A5E0 (out pointer
    // in ESI, category returned in EAX), then written to HUD slot 0.
    uint32_t courseValue = reinterpret_cast<uint32_t>(g_raceData);
    uint32_t category = resolveHudCategory_0076A5E0(&courseValue);
    if (manager != nullptr)
        hudSlotCommand_004B7AC0(manager, static_cast<int32_t>(category),
                                static_cast<int32_t>(courseValue), 0);

    // 0x75364E..0x7536A7: first id pair (course in the 3/4/6/8 modes, cup
    // otherwise). Tables A and B are indexed four entries per id.
    int32_t mode2 = g_gameMode;
    int32_t course = g_courseId;
    int32_t valueA;
    int32_t valueB;
    if (mode2 == 4 || mode2 == 6 || mode2 == 3 || mode2 == 8) {
        valueA = g_idTableA[course * 4];
        valueB = g_idTableB[course * 4];
    } else {
        int32_t index = resolve_0069E4F0(g_cupId, g_raceField90 != 0 ? 1 : 0);
        valueA = g_idTableA[index * 4];
        valueB = g_idTableB[index * 4];
    }
    if (manager != nullptr)
        hudSlotCommand_004B7AC0(manager, valueB, valueA, 2); // 0x7536B9

    // 0x7536BE..0x753728: second id pair, table C plus table A, HUD slot 3.
    int32_t mode3 = g_gameMode;   // 0x7536BE
    int32_t course3 = g_courseId; // 0x7536C4
    manager = g_manager_EC2A34;   // 0x7536CA
    int32_t index2;
    if (mode3 == 4 || mode3 == 6 || mode3 == 3 || mode3 == 8)
        index2 = course3 * 4;
    else
        index2 = resolve_0069E4F0(g_cupId, g_raceField90 != 0 ? 1 : 0) * 4;
    int32_t valueC = g_idTableC[index2 * 4];
    int32_t valueD = g_idTableA[index2];
    if (manager != nullptr)
        hudSlotCommand_004B7AC0(manager, valueC, valueD, 3); // 0x753723

    // 0x75372B: latch.
    self->goal_reached = 1;
}
}
