// ---------------------------------------------------------------------------
// clRaceStateTimeUpInit.cpp - race state 7 (time up) initialisation.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// 0x007547B0 clRaceStateTimeUp::Init
// ---------------------------------------------------------------------------
#include "clRaceStateCommon.h"
#include "clRaceStateHelpers.h"
#include "clRaceManager.h"
#include "clGameRaceMode.h"
namespace mkdx {
// Reads the player-data byte at index
//   B0 + (AC + (A8 * 5) * 4) * 4 + 0x1FD3
// (lift 00754A69..00754A8C / 00754A9C..00754ABD). `increment` selects the
// +1 the mode-0 path applies.
static uint8_t playerTableByte(int increment)
{
    int32_t index = *reinterpret_cast<int32_t *>(0x00EB8FA8); // g_raceGlobalA8
    int32_t row = g_raceGlobalAC + index * 0x14;      // 0x00EB8FAC
    uintptr_t address = 0x00EB8FB0 + row * 4 +           // g_raceGlobalB0
        reinterpret_cast<uintptr_t>(g_playerData) + 0x1FD3;
    uint8_t value = *reinterpret_cast<uint8_t *>(address);
    return static_cast<uint8_t>(value + increment);
}
// 0x007547B0 - Init (slot 1): requests the sound slot, stops the per-player
// sound lanes, copies the race camera/timer block into the player data,
// selects the race-type value for the current mode and routes the next state
// through [0xEC2A08]+0x190.
// @lift 007547B0
// @this ebx   (ecx = this)
// @class clRaceStateTimeUp
// @branches 45
// @indirect 6
void clRaceStateTimeUp::Init()
{
    // --- sound slot (lift 007547BC..007547E0) -----------------------------
    if (g_soundManager != nullptr)                     // 0x00EC2A34
        field_18 = sound_slot_request_004B75D0(g_soundManager, 0x19, 0, 7); // 0x004B75D0
    else
        field_18 = 0xFFFFFFFFu;                       // +0x18

    // --- race camera object (lift 007547E3..007547F8) --------------------
    if (g_raceGlobalA38 != nullptr)                    // 0x00EC2A38
        camera_object_init_004889B0(g_raceGlobalA38);

    // --- per-player sound lanes (lift 007547F8..00754884) ----------------
    for (int offset = 0; offset < 0x64; offset += 0x14) {
        char *sound = static_cast<char *>(g_soundManager); // 0x00EC2A34
        if (sound == nullptr)
            break;
        char *entry = sound + offset;
        if (*reinterpret_cast<uint32_t *>(entry + 0x684) != 0x876500)
            break;
        if (g_sceneReadyByte == 0)                     // 0x00EAF507
            break;
        if (*reinterpret_cast<uint32_t *>(entry + 0x680) !=
            *reinterpret_cast<uint32_t *>(g_sceneReadyStamp)) // 0x00EAFA0C
            break;
        if (*reinterpret_cast<uint8_t *>(entry + 0x688) != 0)
            break;
        void *object = *reinterpret_cast<void **>(entry + 0x67C);
        if (object == nullptr)
            break;
        void **vtable = *reinterpret_cast<void ***>(object);
        if (reinterpret_cast<uint8_t (*)(void *)>(vtable[2])(object) != 0)
            continue;
        if (reinterpret_cast<uint8_t (*)(void *)>(vtable[0x2C / 4])(object) == 0)
            continue;
        sound_lane_stop_008F0EE0(entry + 0x678, 0);    // 0x008F0EE0
    }

    if (g_soundManager != nullptr)                     // 0x00EC2A34
        sound_all_stop_004B7AC0(g_soundManager, 3, -1); // 0x004B7AC0
    if (g_raceGlobalA3C != nullptr)                    // 0x00EC2A3C
        helper_00494E10(g_raceGlobalA3C);              // 0x00494E10

    // --- player rank (lift 00754893..007548D0) ----------------------------
    char *scene = *reinterpret_cast<char **>(static_cast<char *>(this->raceBlock));
    char *sceneData = *reinterpret_cast<char **>(scene);
    void *playerCar = reinterpret_cast<void *(*)(void *)>(
        *reinterpret_cast<void **>(sceneData + 0x20))(sceneData);
    int32_t rank = 1;
    void *rankBlock = *reinterpret_cast<void **>(static_cast<char *>(playerCar) + 0xCC);
    if (rankBlock != nullptr)
        rank = *reinterpret_cast<int32_t *>(static_cast<char *>(rankBlock) + 0x1D4);
    void **rankVtable = *reinterpret_cast<void ***>(sceneData);
    reinterpret_cast<void (*)(void *)>(rankVtable[0x40 / 4])(sceneData);
    update_player_stats_0069EFC0(g_playerData, rank);  // 0x00EAEE5C, 0x0069EFC0

    // --- best rank record (lift 007548D0..007548FC) -----------------------
    if (g_gameMode == 1 && g_qrProfileFlag == 0) {     // 0x00EB8F88, 0x00EB8FD8
        char *record = *reinterpret_cast<char **>(0x00EAEEC4); // g_raceGlobalC4
        char *array = *reinterpret_cast<char **>(record);
        int32_t index = *reinterpret_cast<int32_t *>(array);
        int32_t *slot = reinterpret_cast<int32_t *>(array + index * 4 + 0xCC);
        if (*slot > rank)
            *slot = rank;
    }

    // --- race timer block (lift 007548FC..00754932) -----------------------
    char *raceBlock = static_cast<char *>(this->raceBlock);
    char *timer = *reinterpret_cast<char **>(raceBlock);
    uint32_t timerFields[4];
    timerFields[0] = *reinterpret_cast<uint32_t *>(timer + 0x2C);
    timerFields[1] = *reinterpret_cast<uint32_t *>(timer + 0x30);
    timerFields[2] = *reinterpret_cast<uint32_t *>(timer + 0x34);
    reinterpret_cast<uint8_t *>(timerFields)[0x0C] = *reinterpret_cast<uint8_t *>(timer + 0x38);
    reinterpret_cast<uint8_t *>(timerFields)[0x0D] = *reinterpret_cast<uint8_t *>(timer + 0x39);
    race_goal_helper_006F5630(timerFields, g_gameMode); // 0x006F5630

    // --- player data camera copy (lift 00754937..0075498C) ----------------
    char *player = static_cast<char *>(g_playerData); // 0x00EAEE5C
    uint32_t source = *reinterpret_cast<uint32_t *>(0x00EB8FB4); // g_raceGlobalB4Value
    uint32_t f250 = *reinterpret_cast<uint32_t *>(player + 0x250);
    uint32_t f254 = *reinterpret_cast<uint32_t *>(player + 0x254);
    uint32_t f094 = *reinterpret_cast<uint32_t *>(player + 0x94);
    uint32_t f098 = *reinterpret_cast<uint32_t *>(player + 0x98);
    uint32_t f0B8 = *reinterpret_cast<uint32_t *>(player + 0xB8);
    *reinterpret_cast<uint32_t *>(player + 0x400) = f250;
    *reinterpret_cast<uint32_t *>(player + 0x404) = f254;
    *reinterpret_cast<uint32_t *>(player + 0x408) = f094;
    *reinterpret_cast<uint32_t *>(player + 0x40C) = f098;
    *reinterpret_cast<uint32_t *>(player + 0x410) = source;
    *reinterpret_cast<uint32_t *>(player + 0x414) = f0B8;
    *reinterpret_cast<uint32_t *>(0x00EB8FC0) = sum_class_coins_0074B880(); // 0x0074B880

    // --- followed racer slot (lift 00754991..007549FE) --------------------
    char *follow = *reinterpret_cast<char **>(0x00EAEE6C); // g_raceGlobal6C
    if (follow != nullptr) {
        if (g_racerList != nullptr) {                  // 0x00EAEE90
            void *raceScene = g_racerList->Slot8();
            int32_t index = *reinterpret_cast<int32_t *>(static_cast<char *>(raceScene) + 0x320);
            *reinterpret_cast<uint32_t *>(0x00EB9118) =
                reinterpret_cast<uint32_t *>(0x00EB90E8)[index * 2];
        }
        *reinterpret_cast<uint32_t *>(follow + 0xA4) = *reinterpret_cast<uint32_t *>(0x00EB9118);
        if (g_racerList != nullptr) {
            void *raceScene = g_racerList->Slot8();
            int32_t index = *reinterpret_cast<int32_t *>(static_cast<char *>(raceScene) + 0x320);
            *reinterpret_cast<uint32_t *>(0x00EB911C) =
                reinterpret_cast<uint32_t *>(0x00EB90EC)[index * 2];
        }
        *reinterpret_cast<uint32_t *>(follow + 0xA8) = *reinterpret_cast<uint32_t *>(0x00EB911C);
    }

    // --- race-type selector (lift 007549FE..00754ACE) --------------------
    // The index arithmetic below is the one in playerTableByte(), which reads
    // g_raceGlobalA8 / g_raceGlobalAC / g_raceGlobalB0 and g_playerData.
    // The jump table 0x00754B8C has three live cases (0x754A8E, 0x754A98,
    // 0x754ABF) selected by the byte table 0x00754B98 = {0,2,2,1,1,2,1,2,1}.
    static const uint8_t kModeCase[9] = { 0, 2, 2, 1, 1, 2, 1, 2, 1 };
    int32_t mode = g_gameMode;                         // 0x00EB8F88
    int32_t racerRank = *reinterpret_cast<int32_t *>(
        *reinterpret_cast<char **>(0x00EAEE88) + 0x1D4); // g_raceGlobal88
    uint8_t value = 0;                                 // bl
    if (mode == 0 && racerRank > 3) {
        int32_t counter = *reinterpret_cast<int32_t *>(0x00EB8FBC); // g_raceGlobalBC
        ++counter;
        *reinterpret_cast<int32_t *>(0x00EB8FBC) = counter > 3 ? 3 : counter;
        if (*reinterpret_cast<int32_t *>(0x00EB8FA8) < 6) // g_raceGlobalA8
            value = playerTableByte(0) + 1;
        else
            value = 1;
    } else {
        *reinterpret_cast<int32_t *>(0x00EB8FBC) = 0;
        if (mode > 8) {
            value = *reinterpret_cast<uint8_t *>(
                static_cast<char *>(g_playerData) + mode + 0x21B3) - 2; // 0x00EAEE5C
        } else {
            switch (kModeCase[mode]) {
            case 0:
                if (*reinterpret_cast<int32_t *>(0x00EB8FA8) < 6)
                    value = playerTableByte(1);
                else
                    value = static_cast<uint8_t>(0 - 2); // 0x754A98: al=0 then -2
                break;
            case 1:
                value = static_cast<uint8_t>(0 - 2);    // 0x754A98
                break;
            default:
                value = *reinterpret_cast<uint8_t *>(
                    static_cast<char *>(g_playerData) + mode + 0x21B3) - 2; // 0x754ABF
                break;
            }
        }
    }
    race_type_store_006A0D30(reinterpret_cast<void *>(0x00EB8F88), value); // 0x006A0D30

    char *global6C = *reinterpret_cast<char **>(0x00EAEE6C);
    if (global6C != nullptr)
        *reinterpret_cast<uint8_t *>(global6C + 0xC6) = 0; // bl

    // --- next-state routing (lift 00754AE7..00754B88) --------------------
    *reinterpret_cast<uint32_t *>(0x00EB8FC0) = timerFields[0]; // [esp+0xC]
    char *next = *reinterpret_cast<char **>(&g_cabinetContext); // 0x00EC2A08
    int32_t *nextState = reinterpret_cast<int32_t *>(next + 0x190);
    char *modeObject = static_cast<char *>(g_raceGlobalB4); // 0x00EAEEB4
    // Per rank: when [0xEAEEB4] is in the (2, 2) configuration the request is
    // skipped, otherwise the state is 7/8/9/0xA (lift 00754B01..00754B88).
    bool mode22 = modeObject != nullptr &&
        *reinterpret_cast<int32_t *>(modeObject + 0x20) == 2 &&
        *reinterpret_cast<int32_t *>(modeObject + 0x24) == 2;
    switch (racerRank) {
    case 1:
        if (mode22) return;
        *nextState = 7;                                // +0x48
        return;
    case 2:
        if (mode22) return;
        *nextState = 8;
        return;
    case 3:
        if (mode22) return;
        *nextState = 9;
        return;
    default:
        if (mode22) return;
        *nextState = 0xA;
        return;
    }
}
}
