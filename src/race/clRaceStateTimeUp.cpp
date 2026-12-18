// ---------------------------------------------------------------------------
// clRaceStateTimeUp.cpp - race state 7 (time up).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// 0x00754BB0 clRaceStateTimeUp::Update
// ---------------------------------------------------------------------------
#include "clRaceStateCommon.h"
#include "clRaceStateHelpers.h"
#include "clRaceManager.h"
#include "mkdx/race/cont2_common.h"
#include "mkdx/race/clRaceStateGoal.h"
namespace mkdx {
const double g_timeUpLimit = 240.0;      // 0x00A17C40
const float g_timeUpGlass = 300.0f;      // 0x0098FE1C
// @lift 007547B0
// @this ebx   (ebx = ecx at entry)
// @class clRaceStateTimeUp
// @branches 45
// @indirect 6
// @indirect_jmp 1
// @extra 0x10 (float accesses via rdf32/wrf32)
void clRaceStateTimeUp::Init()
{
    // 0x7547BC: sound cue 0x19/7, handle kept at +0x18.
    if (g_soundManager != nullptr) {
        field_18 = SoundManagerCue(g_soundManager, 0x19, 0, 7);
    } else {
        field_18 = -1;
    }
    if (g_raceGlobalA38 != nullptr) helper_004889B0(g_raceGlobalA38); // 0x7547ED

    // 0x7547FA: walk five 0x14-byte sound slots at [g_soundManager+0x67C].
    clSoundManagerGoalView *sound =
        reinterpret_cast<clSoundManagerGoalView *>(g_soundManager);
    for (int i = 0; i < 5; i++) {
        clSoundSlot *slot = &sound->slots[i];
        if (slot->tag != 0x876500) break;
        if (g_field_EAF507 == 0) break;
        if (slot->ownerObject != g_field_EAFA0C) break;
        if (slot->flag != 0) break;
        if (slot->handle == nullptr) break;
        if (InvokeThisByte(slot->handle, 0x08) != 0) continue;
        if (InvokeThisByte(slot->handle, 0x2C) == 0) continue;
        helper_008F0EE0(slot, 0);                    // 0x754861
    }

    // 0x754874: stop the cue and release the demo object.
    if (g_soundManager != nullptr) SoundManagerStop(g_soundManager, 3, -1);
    if (g_raceGlobalA3C != nullptr) helper_00494E10(g_raceGlobalA3C);

    // 0x754893: read the rank of the last racer slot.
    void *slotList = *reinterpret_cast<void **>(raceBlock);
    void *racer = InvokeThisPtr(slotList, 0x20);     // slot 8
    int32_t rank = 1;
    if (racer != nullptr) {
        void *status = *reinterpret_cast<void **>(static_cast<uint8_t *>(racer) + 0xCC);
        if (status != nullptr) rank = *reinterpret_cast<int32_t *>(
            static_cast<uint8_t *>(status) + 0x1D4);
    }
    InvokeThisVoid(slotList, 0x40);                  // 0x7548C2 (slot 16)
    recordPlayerStats(reinterpret_cast<clPlayDataPlayerGoalView *>(g_playerData),
                      rank);                        // 0x7548CB

    // 0x7548D0: in one-player mode keep the best rank.
    if (g_gameMode == 1 && g_field_8FD8 == 0) {
        void *best = *reinterpret_cast<void **>(g_raceGlobalEC4);
        int32_t index = *reinterpret_cast<int32_t *>(best);
        int32_t *entry = reinterpret_cast<int32_t *>(
            static_cast<uint8_t *>(best) + index * 4 + 0xCC);
        if (*entry > rank) *entry = rank;
    }

    // 0x7548FC: pack the HUD timer from the race block.
    clRaceBlockView *block = static_cast<clRaceBlockView *>(raceBlock);
    clTimerTriple timer;
    timer.value_ms = block->elapsed_ms;
    timer.value_min = block->elapsed_min_ms;
    timer.value_max = block->elapsed_max_ms;
    timer.dirty = block->elapsed_dirty;
    timer.dirty2 = *(reinterpret_cast<uint8_t *>(block) + 0x39);
    // 0x006F5630 receives the result object [0x00EAEEB8] in EDI as an
    // implicit argument.
    clRaceResultTimerView *resultObject =
        static_cast<clRaceResultTimerView *>(g_raceGlobalEB8);
    goalHelper_006F5630(&timer, resultObject, g_gameMode); // 0x754932
    (void)resultObject;

    // 0x754937: copy the race block elapsed values into the player HUD fields.
    clPlayDataPlayerGoalView *player =
        reinterpret_cast<clPlayDataPlayerGoalView *>(g_playerData);
    int32_t savedB4 = g_field_8FB4;
    int32_t f250 = player->field_250;
    int32_t f254 = player->field_254;
    int32_t f94 = player->field_94;
    int32_t f98 = player->field_98;
    int32_t fB8 = player->field_B8;
    player->field_400 = f250;
    player->field_404 = f254;
    player->field_408 = f94;
    player->field_40C = f98;
    player->field_410 = savedB4;
    player->field_414 = fB8;

    // 0x75498C: class coin sum, then mirror it into the [0xEAEE6C] record.
    int32_t coins = sumClassCoins();
    void *record = g_raceGlobalE6C;
    g_field_8FCC = coins;
    if (record != nullptr) {
        clRacerList *racerList = g_racerList;
        if (racerList != nullptr) {
            void *first = InvokeThisPtr(racerList, 0x20);
            int32_t classId = *reinterpret_cast<int32_t *>(
                static_cast<uint8_t *>(first) + 0x320);
            g_field_9118 = g_coinCounters[classId * 2];
            racerList = g_racerList;
        }
        static_cast<clRaceOutputRecord *>(record)->field_A4 = g_field_9118;
        if (racerList != nullptr) {
            void *first = InvokeThisPtr(racerList, 0x20);
            int32_t classId = *reinterpret_cast<int32_t *>(
                static_cast<uint8_t *>(first) + 0x320);
            g_field_911C = g_coinCounters[classId * 2 + 1];
        }
        static_cast<clRaceOutputRecord *>(record)->field_A8 = g_field_911C;
    }

    // 0x7549FE: mode byte and rank routing.
    int32_t mode = g_gameMode;
    void *rankSource = g_raceGlobalE88;
    int32_t bestRank = *reinterpret_cast<int32_t *>(
        static_cast<uint8_t *>(rankSource) + 0x1D4);
    uint8_t bl = 0;
    if (mode == 0 && bestRank > 3) {
        bl = 1;
        g_field_8FBC++;
        if (g_field_8FBC > 3) g_field_8FBC = 3;
        if (g_field_8FA8 >= 6) {
            helper_006A0D30(&g_gameMode, 1);  // al = 1
            goto afterModeHelper;
        }
        {
            int32_t index = g_field_8FA8 * 5;
            int32_t base = g_field_8FAC + index * 4;
            int32_t offset = g_field_8FB0 + base * 4;
            int32_t value = *reinterpret_cast<uint8_t *>(
                static_cast<uint8_t *>(g_playerData) + offset + 0x1FD3) + 1;
            helper_006A0D30(&g_gameMode, value);
            goto afterModeHelper;
        }
    }
    g_field_8FBC = 0;
    {
        int32_t value;
        uint32_t course = static_cast<uint32_t>(g_field_8FA8);
        if (course > 8) goto badCourse;
        switch (g_courseModeTable[course]) {        // bytes at 0x754B98
        case 0:
            if (g_field_8FA8 < 6) {
                int32_t index = g_field_8FA8 * 5;
                int32_t base = g_field_8FAC + index * 4;
                int32_t offset = g_field_8FB0 + base * 4;
                value = *reinterpret_cast<uint8_t *>(
                    static_cast<uint8_t *>(g_playerData) + offset + 0x1FD3);
            } else {
                value = 0;                          // 0x754A98
            }
            break;
        case 1:
            value = 0;                              // 0x754A98
            break;
        default:                                    // 0x754ABF
        badCourse:
            value = *reinterpret_cast<uint8_t *>(
                static_cast<uint8_t *>(g_playerData) + g_field_8FA8 + 0x21B3);
            break;
        }
        if (g_courseModeTable[course] != 2) value -= 2;  // 0x754ACC
        helper_006A0D30(&g_gameMode, value);
    }
afterModeHelper:
    if (g_raceGlobalE6C != nullptr) {
        reinterpret_cast<clRaceOutputRecord *>(g_raceGlobalE6C)->field_C6 = bl;
    }
    g_field_8FC0 = rank;
    {
        // 0x754B01: rank -> requested state on the HUD object.
        void *hud = *reinterpret_cast<void **>(
            static_cast<uint8_t *>(g_raceGlobalA08) + 0x190);
        void *modeObject = g_raceGlobalEB4;
        if (rank == 1) {
            if (modeObject != nullptr &&
                *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(modeObject) + 0x20) == 2 &&
                *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(modeObject) + 0x24) == 2) {
                return;
            }
            *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(hud) + 0x48) = 7;
            return;
        }
        if (rank == 2) {
            if (modeObject != nullptr &&
                *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(modeObject) + 0x20) == 2 &&
                *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(modeObject) + 0x24) == 2) {
                return;
            }
            *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(hud) + 0x48) = 8;
            return;
        }
        if (rank == 3) {
            if (modeObject != nullptr &&
                *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(modeObject) + 0x20) == 2 &&
                *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(modeObject) + 0x24) == 2) {
                return;
            }
            *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(hud) + 0x48) = 9;
            return;
        }
        if (modeObject != nullptr &&
            *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(modeObject) + 0x20) == 2 &&
            *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(modeObject) + 0x24) == 2) {
            return;
        }
        *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(hud) + 0x48) = 0xA;
    }
}
// @lift 00754BB0
// @this edi   (edi = ecx at entry)
// @class clRaceStateTimeUp
// @branches 20
// @indirect 3
// @extra 0x10 (float accesses via rdf32/wrf32)
// @delegated 0x3C (owner object field written at 0x754C94)
void clRaceStateTimeUp::Update(float deltaTime)
{
    if (field_18 >= 0) {                        // 0x754BB9 (signed)
        void *sound = g_soundManager;
        if (sound != nullptr && SoundManagerQuery(sound) != 0) goto afterSound;
        sound = g_soundManager;
        if (sound != nullptr && *reinterpret_cast<int32_t *>(
                static_cast<uint8_t *>(sound) + 0xBE0) != 0) {
            void *sub = static_cast<uint8_t *>(sound) + 0xBDC;
            if (InvokeThisByte(*reinterpret_cast<void **>(
                    static_cast<uint8_t *>(sub) + 4), 0x08) == 0) {
                int32_t code = -1;
                if (!*reinterpret_cast<uint8_t *>(
                        static_cast<uint8_t *>(sound) + 0xC1F)) {
                    code = helper_008F12A0();
                    *reinterpret_cast<uint8_t *>(
                        static_cast<uint8_t *>(sound) + 0xC1F) = 1;
                    if (code == 0) goto afterSound;
                }
                helper_00830E90(reinterpret_cast<void *>(0x009B3B34), code, 2);
            }
        }
        field_18 = -1;                         // 0x754C27
    }
afterSound:
    if (flag_14 != 0) {                        // 0x754C2E
        void *scene = *reinterpret_cast<void **>(
            static_cast<uint8_t *>(raceBlock) + 0x48);
        if (InvokeThisByte(scene, 0x44) != 0) {
            void *racer = *reinterpret_cast<void **>(g_raceGlobalA40);
            if (*reinterpret_cast<uint8_t *>(
                    static_cast<uint8_t *>(racer) + 0x34A) != 0) {
                flag_14 = 0;
                helper_00626180(*reinterpret_cast<void **>(raceBlock));
                goto afterScene;
            }
            goto afterScene2;
        }
        flag_14 = 0;
        helper_00626180(*reinterpret_cast<void **>(raceBlock)); // 0x754C69
    }
afterScene:
    if (flag_14 != 0) return;                   // 0x754C72
afterScene2:
    {
        void *demo = g_demoCancelBlock;         // 0x00EAF4BC
        if (demo != nullptr) {
            if (*reinterpret_cast<uint8_t *>(static_cast<uint8_t *>(demo) + 0x18) != 0) {
                if (*reinterpret_cast<uint8_t *>(static_cast<uint8_t *>(demo) + 0x1A) == 0) return;
                *reinterpret_cast<int32_t *>(
                    static_cast<uint8_t *>(owner) + 0x3C) = 9;
                return;
            }
        }
    }
    {
        float timer = field_10 + deltaTime;     // 0x754CA4
        field_10 = timer;
        // 0x754CB3: above 240 s the countdown is held while the scene is not
        // in its 0x1A sub-state.
        if (timer > static_cast<float>(g_timeUpLimit)) {
            void *scene = *reinterpret_cast<void **>(
                static_cast<uint8_t *>(raceBlock) + 0x48);
            if (InvokeThisByte(scene, 0x44) != 0) {
                clGoalRacerView *racer = *reinterpret_cast<clGoalRacerView **>(
                    g_raceGlobalA40);
                if (*reinterpret_cast<uint8_t *>(
                        reinterpret_cast<uint8_t *>(racer) + 0x34B) == 0) {
                    field_10 = timer - deltaTime;   // 0x754CE0
                }
            }
        }
        if (g_timeUpGlass < field_10) {          // 0x754CE9 (jp when <=)
            void *scene = *reinterpret_cast<void **>(
                static_cast<uint8_t *>(raceBlock) + 0x48);
            if (*reinterpret_cast<int32_t *>(
                    static_cast<uint8_t *>(scene) + 0x7C) == 0x1A &&
                g_demoCancelBlock != nullptr) {
                uint32_t out[4];
                helper_00421770(out, 0xFF000000);
                helper_0060AF30(g_demoCancelBlock, 1.0f);
            }
        }
    }
}
}
// ---------------------------------------------------------------------------
// clRaceStateTimeUp.cpp - race state 7 (Init 0x007547B0, Update 0x00754BB0)
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Evidence: lift/007547B0.c, lift/00754BB0.c; race-flow.md §6.2/§6.7;
//           race-state.md "Goal 240 s vs TimeUp 300 s bounds" (unknown #6).
//
// Init stores a sound cue handle at +0x18, stops the pending cues, refreshes
// the racer ranks (0x0069EFC0), packs the HUD timer (0x006F5630) and finally
// routes the race manager to state 7/8/9/0xA from the player's rank.
// Update ticks the +0x10 timer against the 240 s / 300 s thresholds.
// ---------------------------------------------------------------------------
