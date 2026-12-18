// ---------------------------------------------------------------------------
// clRaceStateGoal.cpp - race state 6 (Goal)
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Goal::Init 0x0074FD30, Goal::Update 0x00750200, Goal::Leave 0x00750190 and
// the 0x007503A0 helper are reconstructed here; the helper group lives in
// clRaceStateGoalHelpers.cpp.
// ---------------------------------------------------------------------------
#include "mkdx/race/clRaceStateGoal.h"
#include "mkdx/race/clRaceStateCommon.h"
namespace mkdx {
// @lift 00750190
// @this none   (this arrives in esi but is only dereferenced through the base prefix)
// @class clRaceStateGoal
// @branches 6
// @indirect 2
void clRaceStateGoal::Leave()
{
    int32_t *hud = reinterpret_cast<int32_t *>(*reinterpret_cast<void **>(
        static_cast<uint8_t *>(g_raceGlobalA08) + 0x190));
    void *modeObject = g_raceGlobalEB4;
    if (modeObject == nullptr ||
        *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(modeObject) + 0x20) != 2 ||
        *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(modeObject) + 0x24) != 2) {
        hud[0x48 / 4] = 2;                          // 0x7501B7
    }
    if (g_raceGlobalA40 == nullptr) return;        // 0x7501BA
    void *list = *reinterpret_cast<void **>(raceBlock);
    if (InvokeThisByte(list, 0x44) == 0) return;   // 0x7501CD
    void *racer = InvokeThisPtr(list, 0x20);        // 0x7501DD
    int32_t gate = *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(racer) + 0x344);
    if (gate < 0) return;                           // 0x7501E7
    uint8_t *record = *reinterpret_cast<uint8_t **>(g_raceGlobalA40);
    record[gate + 0x350] = 1;                       // 0x7501F1
}
// @lift 007503A0
// @this none   (this arrives in ECX; EDI is reused for the auxiliary record)
// @class clRaceStateGoal
// @branches 2
// @indirect 1
// NOTE: the second half (game mode 1) copies the auxiliary record returned by
// 0x00674520 into a 0x90-byte result record. Field roles are neutral; the x87
// chain converts three scaled products to int in sequence.
void clRaceStateGoal::helper_007503A0()
{
    uint32_t frame = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(this));
    uint32_t cookie = g_stackCookieSeed ^ frame;      // 0x7503B7..BE
    clRacerList *list = static_cast<clRacerList *>(*reinterpret_cast<void **>(raceBlock));
    void *racer = InvokeThisPtr(list, 0x20);          // 0x7503DA
    void *status = *reinterpret_cast<void **>(static_cast<uint8_t *>(racer) + 0xCC);
    int32_t rank = 1;
    if (status != nullptr) {
        rank = *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(status) + 0x1D4);
    }
    clRaceBlockView *block = static_cast<clRaceBlockView *>(raceBlock);
    int32_t elapsedMs = block->elapsed_ms;
    uint8_t elapsedDirty = block->elapsed_dirty;
    int32_t elapsedMin = block->elapsed_min_ms;
    int32_t elapsedMax = block->elapsed_max_ms;
    uint8_t elapsedDirty2 = *(reinterpret_cast<uint8_t *>(block) + 0x39);
    uint32_t packedDirty = 0;
    reinterpret_cast<uint8_t *>(&packedDirty)[0] = elapsedDirty;
    reinterpret_cast<uint8_t *>(&packedDirty)[1] = elapsedDirty2;
    uint8_t *rival = static_cast<uint8_t *>(g_raceGlobalA4);
    *reinterpret_cast<int32_t *>(rival + 0x04) = rank;
    *reinterpret_cast<int32_t *>(rival + 0x08) = elapsedMs;
    *reinterpret_cast<int32_t *>(rival + 0x0C) = elapsedMin;
    *reinterpret_cast<int32_t *>(rival + 0x10) = elapsedMax;
    *reinterpret_cast<int32_t *>(rival + 0x14) = packedDirty;
    int32_t aux = helper_00674520(rival);             // 0x75042E
    if (g_gameMode != 1) return;                     // 0x75043C
    {
        clPlayDataPlayerGoalView *player =
            reinterpret_cast<clPlayDataPlayerGoalView *>(g_playerData);
        uint8_t record[0x90];
        for (int i = 0; i < 0x90; i++) record[i] = 0;
        *reinterpret_cast<int32_t *>(record + 0x00) = 0;
        *reinterpret_cast<int32_t *>(record + 0x10) = 0;
        *reinterpret_cast<int32_t *>(record + 0x14) = 0xF;
        *reinterpret_cast<int32_t *>(record + 0x1C) = 0;
        *reinterpret_cast<int32_t *>(record + 0x2C) = 0;
        *reinterpret_cast<int32_t *>(record + 0x30) = 0xF;
        helper_0046C410(record);                     // 0x75047C
        *reinterpret_cast<int32_t *>(record + 0x3C) = player->field_108; // 0x750492
        helper_004047D0(record + 0x1C, player, 0, -1); // 0x750495
        helper_004047D0(record + 0x00,
                        reinterpret_cast<uint8_t *>(player) + 0x38, 0, -1); // 0x7504A4
        clRaceAuxRecord *auxRecord = reinterpret_cast<clRaceAuxRecord *>(
            static_cast<uintptr_t>(aux));
        *reinterpret_cast<int32_t *>(record + 0x60) = auxRecord->field_54;
        *reinterpret_cast<int32_t *>(record + 0x40) = auxRecord->field_40;
        *reinterpret_cast<int32_t *>(record + 0x4C) = auxRecord->field_60;
        *reinterpret_cast<int32_t *>(record + 0x50) = auxRecord->field_64;
        *reinterpret_cast<int32_t *>(record + 0x7C) = auxRecord->field_48;
        *reinterpret_cast<int32_t *>(record + 0x48) = auxRecord->field_50;
        *reinterpret_cast<int32_t *>(record + 0x44) = auxRecord->field_4C;
        *reinterpret_cast<int32_t *>(record + 0x64) = auxRecord->field_70;
        *reinterpret_cast<int32_t *>(record + 0x68) = auxRecord->field_74;
        *reinterpret_cast<int32_t *>(record + 0x6C) = auxRecord->field_78;
        *reinterpret_cast<int32_t *>(record + 0x70) = auxRecord->field_7C;
        *reinterpret_cast<int32_t *>(record + 0x74) = auxRecord->field_80;
        *reinterpret_cast<int32_t *>(record + 0x78) = auxRecord->field_84;
        *reinterpret_cast<int32_t *>(record + 0x54) = auxRecord->field_68;
        *reinterpret_cast<int32_t *>(record + 0x58) = auxRecord->field_6C;
        {
            int32_t v84 = FloatToIntTrunc(
                auxRecord->field_8C * static_cast<float>(g_scale1000));
            int32_t v80 = FloatToIntTrunc(auxRecord->field_88 * static_cast<float>(v84));
            int32_t v88 = FloatToIntTrunc(auxRecord->field_90 * static_cast<float>(v84));
            *reinterpret_cast<int32_t *>(record + 0x84) = v84;
            *reinterpret_cast<int32_t *>(record + 0x80) = v80;
            *reinterpret_cast<int32_t *>(record + 0x88) = v88;
        }
        *reinterpret_cast<int32_t *>(record + 0x8C) = auxRecord->field_94;
        helper_004750C0(reinterpret_cast<uint8_t *>(player) + 0x418, record); // 0x75055A
        helper_005F4C20(record);                     // 0x750561
    }
    __security_check_cookie(cookie ^ frame);          // 0x750579
}
// @lift 0074FD30
// @this ebx   (ebx = ecx at entry)
// @class clRaceStateGoal
// @branches 37
// @indirect 6
// @extra 0x10 (float accesses via rdf32/wrf32)
void clRaceStateGoal::Init()
{
    clRacerList *list = static_cast<clRacerList *>(*reinterpret_cast<void **>(raceBlock));
    if (InvokeThisByte(list, 0x44) == 0) {           // 0x74FD4C
        // 0x74FD66: clear flag bit 0 for the eight racers.
        for (int i = 0; i < 8; i++) {
            clRacerBitsView *racer = static_cast<clRacerBitsView *>(list->GetRacer(i));
            if (racer != nullptr) RacerBitsClear(racer->bitmap, racer->modulus, 0);
        }
    }
    helper_006F7980(*reinterpret_cast<void **>(
        static_cast<uint8_t *>(raceBlock) + 0x40), 3); // 0x74FE19

    // 0x74FE1E: sound cue 0x8E, handle kept at +0x18.
    if (g_soundManager != nullptr) {
        field_18 = SoundManagerCue(g_soundManager, 0x8E, 0, 0);
    } else {
        field_18 = -1;
    }
    helper_007503A0();                              // 0x74FE40

    // 0x74FE45: player rank.
    int32_t rank = 1;
    {
        void *racer = InvokeThisPtr(list, 0x20);
        void *status = *reinterpret_cast<void **>(
            static_cast<uint8_t *>(racer) + 0xCC);
        if (status != nullptr) {
            rank = *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(status) + 0x1D4);
        }
    }
    InvokeThisVoid(list, 0x40);                      // 0x74FE70
    recordPlayerStats(reinterpret_cast<clPlayDataPlayerGoalView *>(g_playerData),
                      rank);                        // 0x74FE79
    if (g_gameMode == 1 && g_field_8FD8 == 0) {      // 0x74FE7E
        void *best = *reinterpret_cast<void **>(g_raceGlobalEC4);
        int32_t index = *reinterpret_cast<int32_t *>(best);
        int32_t *entry = reinterpret_cast<int32_t *>(
            static_cast<uint8_t *>(best) + index * 4 + 0xCC);
        if (*entry > rank) *entry = rank;
    }

    // 0x74FEAA: coin sum into the [0xEAEE6C] record.
    int32_t coins = sumClassCoins();
    g_field_8FCC = coins;
    if (g_raceGlobalE6C != nullptr) {
        clPlayDataPlayerGoalView *player =
            reinterpret_cast<clPlayDataPlayerGoalView *>(g_playerData);
        int32_t classId = 0;
        if (g_racerList != nullptr) {
            void *racer = InvokeThisPtr(g_racerList, 0x20);
            classId = *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(racer) + 0x320);
            g_field_9118 = g_coinCounters[classId * 2];
        }
        reinterpret_cast<clRaceOutputRecord *>(g_raceGlobalE6C)->field_A4 = g_field_9118;
        if (g_racerList != nullptr) {
            void *racer = InvokeThisPtr(g_racerList, 0x20);
            classId = *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(racer) + 0x320);
            g_field_911C = g_coinCounters[classId * 2 + 1];
        }
        reinterpret_cast<clRaceOutputRecord *>(g_raceGlobalE6C)->field_A8 = g_field_911C;
        (void)player;
    }

    // 0x74FF1C: HUD timer from the race block, then the packed time at
    // [player+0x298].
    {
        clRaceBlockView *block = static_cast<clRaceBlockView *>(raceBlock);
        clTimerTriple timer;
        timer.value_ms = block->elapsed_ms;
        timer.value_min = block->elapsed_min_ms;
        timer.value_max = block->elapsed_max_ms;
        timer.dirty = block->elapsed_dirty;
        timer.dirty2 = *(reinterpret_cast<uint8_t *>(block) + 0x39);
        clRaceResultTimerView *resultObject =
            static_cast<clRaceResultTimerView *>(g_raceGlobalEB8);
        goalHelper_006F5630(&timer, resultObject, g_gameMode); // 0x74FF52
        int32_t value = timer.value_ms;
        int32_t totalSeconds = value / 1000;
        int32_t ms = value - totalSeconds * 1000;
        int32_t minutes = totalSeconds / 60;
        int32_t seconds = totalSeconds - minutes * 60;
        int32_t packed = (seconds + minutes * 60) * 1000 + ms;
        static_cast<clPlayDataPlayerGoalView *>(g_playerData)->field_298 =
            static_cast<float>(packed);             // 0x74FFCE
    }

    // 0x74FFD4: copy the race block elapsed values into the player HUD fields.
    {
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
    }

    // 0x75002F: mode byte then rank routing.
    int32_t rankSource = *reinterpret_cast<int32_t *>(
        static_cast<uint8_t *>(g_raceGlobalE88) + 0x1D4);
    uint8_t bl = 0;
    if (g_gameMode == 0 && rankSource > 3) {          // 0x75003D
        bl = 1;
        g_field_8FBC++;
        if (g_field_8FBC > 3) g_field_8FBC = 3;
        int32_t value = modeIndexHelper(&g_gameMode) + 1; // 0x750069 inc al
        helper_006A0D30(&g_gameMode, value);
    } else {
        g_field_8FBC = 0;                             // 0x750072
        int32_t value = modeIndexHelper(&g_gameMode) - 2;
        helper_006A0D30(&g_gameMode, value);
    }
    if (g_raceGlobalE6C != nullptr) {
        reinterpret_cast<clRaceOutputRecord *>(g_raceGlobalE6C)->field_C6 = bl;
    }
    g_field_8FC0 = rank;
    {
        int32_t *hud = reinterpret_cast<int32_t *>(*reinterpret_cast<void **>(
            static_cast<uint8_t *>(g_raceGlobalA08) + 0x190));
        void *modeObject = g_raceGlobalEB4;
        if (rank == 1) {
            if (modeObject != nullptr &&
                *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(modeObject) + 0x20) == 2 &&
                *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(modeObject) + 0x24) == 2) {
                return;
            }
            hud[0x48 / 4] = 7;
            if (modeObject != nullptr &&
                *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(modeObject) + 0x20) == 2) {
                return;
            }
            void *task = g_field_EC372C;
            if (task != nullptr &&
                *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(task) + 0x08) == 4) {
                return;
            }
            hud[0x4C / 4] = 6;
            return;
        }
        if (rank == 2) {
            if (modeObject != nullptr &&
                *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(modeObject) + 0x20) == 2 &&
                *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(modeObject) + 0x24) == 2) {
                return;
            }
            hud[0x48 / 4] = 8;
            return;
        }
        if (rank == 3) {
            if (modeObject != nullptr &&
                *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(modeObject) + 0x20) == 2 &&
                *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(modeObject) + 0x24) == 2) {
                return;
            }
            hud[0x48 / 4] = 9;
            return;
        }
        if (modeObject != nullptr &&
            *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(modeObject) + 0x20) == 2 &&
            *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(modeObject) + 0x24) == 2) {
            return;
        }
        hud[0x48 / 4] = 0xA;
    }
}
// @lift 00750200
// @this edi   (edi = ecx at entry)
// @class clRaceStateGoal
// @branches 21
// @indirect 3
// @extra 0x10 (float accesses via rdf32/wrf32)
// @delegated 0x3C (owner object field written at 0x754C94)
void clRaceStateGoal::Update(float deltaTime)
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
                // 0x7502E2: only while the scene is in its 0x1A sub-state.
                void *scene = *reinterpret_cast<void **>(
                    static_cast<uint8_t *>(raceBlock) + 0x48);
                if (*reinterpret_cast<int32_t *>(
                        static_cast<uint8_t *>(scene) + 0x7C) != 0x1A) goto demoDone;
                if (*reinterpret_cast<uint8_t *>(static_cast<uint8_t *>(demo) + 0x1A) == 0) return;
                *reinterpret_cast<int32_t *>(
                    static_cast<uint8_t *>(owner) + 0x3C) = 9;
                return;
            }
        }
    demoDone:;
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
