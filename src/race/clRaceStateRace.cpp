// ---------------------------------------------------------------------------
// clRaceStateRace.cpp - race state 5 (live race).
// RTTI clRaceStateRace, vtable 0x009F4360 (from the PE):
//   [0] 0x00754D80 (interface deleting dtor)  [1] 0x00752980 (Init)
//   [2] 0x00752B60 (Leave)                    [3] 0x00752C10 (Update)
//   [4] 0x00753860
// ---------------------------------------------------------------------------
#include "clRaceStateCommon.h"
#include "clRaceManager.h"
#include "mkdx/race/cont2_common.h"
#include "mkdx/race/clRaceStateGoal.h"
#include "mkdx/race/clRaceStateRace.h"
namespace mkdx {
// 0x00752930 - constructor. Original ABI: object in EAX, owner in ECX,
// state id at [ebp+8]. Installs vtable 0x009F4360 and clears the race state
// fields; also clears the byte at [0x00EAD0B0]+0x5F8C when the game root
// exists.
// @lift 00752930
// @this eax
// @class clRaceStateRace
// @branches 1
// @indirect 0
// @extra 0x1C (float store through wrf32)
clRaceStateRace::clRaceStateRace(clRaceManager *owner, int32_t id)
{
    this->owner = owner;                               // +0x04
    remainingTimeS = 0.0f;                              // +0x1C
    stateId = id;                                      // +0x0C
    raceBlock = reinterpret_cast<char *>(owner) + 0x48; // +0x08
    // vtable store 0x009F4360 - not modelled
    followPlayer = -1;                                 // +0x10
    goalReached = 0;                                   // +0x14
    lapIndex = 0;                                      // +0x18
    timeWarningLatched = 0;                            // +0x20
    if (g_gameRoot != nullptr)                          // 0x00EAD0B0
        static_cast<uint8_t *>(static_cast<void *>(g_gameRoot))[0x5F8C] = 0;
}
const double g_raceDtDivisor = 60.0;    // 0x00A17738
const double g_raceWarnWindow = 15.0;   // 0x00A17A68
const float g_raceWarnValue = 15.0f;    // 0x00A17788
const float g_raceHudScale = 16.0f;     // 0x00A17C78
float g_raceHudValueA = 0.0f;           // 0x00A182C4
float g_raceHudValueB = 0.0f;           // 0x00A182C8
float g_raceHudValueC = 0.0f;           // 0x00A182CC
float g_raceHudValueD = 0.0f;           // 0x00A182D0
float g_raceHudValueE = 0.0f;           // 0x00A182D4
const float g_raceHudValueF = 18.0f;    // 0x0098BEE8
const float g_raceHudValueG = 6.0f;     // 0x00992264
const float g_raceHudValueH = 36.0f;    // 0x00A17DA0
float g_raceHudValueI = 0.0f;           // 0x0098C61C
void *g_raceTable0 = nullptr;           // 0x009B3700
void *g_raceTable1 = nullptr;           // 0x009B3708
void *g_raceTable2 = nullptr;           // 0x009FC670
void *g_raceDispatch = nullptr;         // 0x00943190
int32_t g_musicTableA[64] = {0};        // 0x00A79CA0
int32_t g_musicTableB[64] = {0};        // 0x00A79B64
int32_t g_musicTableC[64] = {0};        // 0x00A79B6C
// 0x75303D/0x753142/0x753242: the modes that use the common music tables.
static bool RaceModeUsesCommonMusic(int32_t mode)
{
    return mode == 4 || mode == 6 || mode == 3 || mode == 8;
}
// @lift 00752980
// @this ebx   (ebx = ecx at entry)
// @class clRaceStateRace
// @branches 13
// @indirect 6
// @extra 0x1C (float store via wrf32, not matched by the integer access regex)
void clRaceStateRace::Init()
{
    remaining_time_s = 0.0f;                        // 0x75298B
    follow_player = -1;                            // 0x752991
    lap_index = 0;                                 // 0x752998

    g_sceneWordA = 0;
    if (g_sceneObjectA != nullptr) {                 // 0x7529AC
        ReleaseObjectSlot0(g_sceneObjectA, 1);
        g_sceneObjectA = nullptr;
    }
    g_sceneWordB = 0;
    if (g_sceneObjectB != nullptr) {                 // 0x7529CB
        ReleaseObjectSlot0(g_sceneObjectB, 1);
        g_sceneObjectB = nullptr;
    }

    clRacerSlots *slots = *reinterpret_cast<clRacerSlots **>(raceBlock);
    for (int i = 0; i < 8; i++) {                    // 0x7529F0
        clRacerBitsView *racer = static_cast<clRacerBitsView *>(slots->racers[i]);
        if (racer != nullptr) RacerBitsSet(racer->bitmap, racer->modulus, 0);
    }

    helper_00430370(*reinterpret_cast<void **>(
        static_cast<uint8_t *>(raceBlock) + 0x04)); // 0x752A96 (rank object)
    helper_00749430();                              // 0x752A9B

    void *list = *reinterpret_cast<void **>(raceBlock);
    // 0x752AB4 / 0x752B07: release the record at [task+0x44] and replace it
    // with an 8-byte {racer, 0.0f} entry.
    auto attachRecord = [](void *taskOwnerGlobal, void *racer) {
        clTaskOwnerView *taskOwner = static_cast<clTaskOwnerView *>(taskOwnerGlobal);
        clTaskNodeView *node = static_cast<clTaskNodeView *>(taskOwner->task);
        if (node->released != nullptr) {
            g_liveBlockCount--;
            reinterpret_cast<void (*)(void *)>(g_guestDelete)(node->released);
            node->released = nullptr;
        }
        if (racer == nullptr) return;
        uint32_t *record = static_cast<uint32_t *>(operator_new(8));
        if (record != nullptr) {
            record[0] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(racer));
            *reinterpret_cast<float *>(&record[1]) = 0.0f;
        }
        node->released = record;
    };
    attachRecord(g_raceGlobal60, InvokeThisPtr(list, 0x20)); // 0x752AAA
    attachRecord(g_raceGlobal64, InvokeThisPtr(list, 0x20)); // 0x752B03
}
// @lift 00752C10
// @this ebx   (ebx = ecx at entry)
// @class clRaceStateRace
// @branches 58
// @indirect 6
// @delegated 0x3C (owner object field written at 0x752EE6)
// @delegatedGlobals 0x908998 (SEH scope table; exception machinery is dropped)
void clRaceStateRace::Update(float deltaTime)
{
    uint32_t frame = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&deltaTime));
    uint32_t cookie = g_stackCookieSeed ^ frame;

    // 0x752C47: frame delta in milliseconds ((dt / 60.0) * 1000.0).
    float frameMsFloat = deltaTime / static_cast<float>(g_raceDtDivisor) *
                         static_cast<float>(g_scale1000);
    int32_t frameMs = FloatToIntTrunc(frameMsFloat);  // 0x008F1A20

    clRaceBlockView *block = static_cast<clRaceBlockView *>(raceBlock);
    int32_t elapsed = block->elapsed_ms + frameMs;     // 0x752C84
    if (elapsed > block->elapsed_max_ms) elapsed = block->elapsed_max_ms;
    else if (elapsed < block->elapsed_min_ms) elapsed = block->elapsed_min_ms;
    block->elapsed_ms = elapsed;
    block->elapsed_dirty = 1;
    int32_t remaining = block->remaining_ms - frameMs; // 0x752CAD
    int32_t clamped;
    if (remaining > block->remaining_max_ms) clamped = block->remaining_max_ms;
    else if (remaining < block->remaining_min_ms) clamped = block->remaining_min_ms;
    else clamped = remaining;
    block->remaining_ms = clamped;
    block->remaining_dirty = 1;

    // 0x752CF6: time-low indicator (frames left, 15-frame window).
    float framesLeft = (clamped != 0)
                           ? static_cast<float>(clamped) / frameMsFloat
                           : 0.0f;
    int32_t low = FloatToIntTrunc(static_cast<float>(g_raceWarnWindow) - framesLeft);
    if (low < 0) low = 0;
    static_cast<clPlayDataPlayerGoalView *>(g_playerData)->field_3B4 = low;

    // 0x753... : the HUD timer pack (0x6A0AA0 x3) and its publication.
    auto raceHudTimer = [&]() {
        uint8_t *hud = static_cast<uint8_t *>(g_playerData) + 0x110;
        *reinterpret_cast<int32_t *>(hud + 0x18C) = 1;
        clTimerTriple timer;
        timer.value_ms = block->elapsed_ms;
        timer.value_min = block->elapsed_min_ms;
        timer.value_max = block->elapsed_max_ms;
        timer.dirty = block->elapsed_dirty;
        timer.dirty2 = *(reinterpret_cast<uint8_t *>(block) + 0x39);
        (void)timer;
        uint32_t out0[3], out1[3], out2[3];
        helper_006A0AA0(out0, &timer);
        int32_t seconds = static_cast<int32_t>(out0[0] & 0xFF) * 60;
        helper_006A0AA0(out1, &timer);
        int32_t ms = (static_cast<int32_t>(out1[1] & 0xFF) + seconds) * 1000;
        helper_006A0AA0(out2, &timer);
        int32_t packed = static_cast<int32_t>(out2[2] & 0xFFFF) + ms;
        *reinterpret_cast<int32_t *>(hud + 0x2A4) = 0xF;
        *reinterpret_cast<float *>(hud + 0x188) = static_cast<float>(packed);
    };
    // 0x752DC5: five sound slots at [g_soundManager+0x67C].
    auto raceSoundSlotScan = [&]() {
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
            helper_008F0EE0(slot, 0);
        }
    };

    void *list = *reinterpret_cast<void **>(raceBlock);
    int32_t carry = 0;                                // [esp+0x18]
    {
        clRacerRaceView *racer =
            static_cast<clRacerRaceView *>(InvokeThisPtr(list, 0x20));
        if (racer != nullptr && racer->status != nullptr) {
            carry = *reinterpret_cast<int32_t *>(
                static_cast<uint8_t *>(racer->status) + 0x1E4);
        }
    }
    {
        clRacerRaceView *racer =
            static_cast<clRacerRaceView *>(InvokeThisPtr(list, 0x20));
        if (racer != nullptr && racer->status != nullptr) {
            (void)*reinterpret_cast<int32_t *>(
                static_cast<uint8_t *>(racer->status) + 0x1D4);
        }
    }
    bool lapChanged = lap_index != carry;             // [esp+0x1F]
    helper_00753570(this);
    helper_00753740(this);

    clRacerRaceView *racer =
        static_cast<clRacerRaceView *>(InvokeThisPtr(list, 0x20));
    if (RacerBitsTest(racer->bitmap, racer->modulus, 2)) {
        // 0x752D9E: the player is past the goal.
        *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(owner) + 0x3C) = 7;
        if (g_raceGlobalA38 != nullptr) {
            helper_004886F0(g_raceGlobalA38);
            if (g_raceGlobalA38 != nullptr) helper_004889B0(g_raceGlobalA38);
        }
        raceSoundSlotScan();
        if (g_soundManager != nullptr) SoundManagerStop(g_soundManager, 3, -1);
        raceHudTimer();
        {
            // 0x752E93: the dispatch table fills two dwords for the HUD owner.
            uint32_t pair[2] = {0, 0};
            reinterpret_cast<void (*)(uint32_t *)>(g_raceDispatch)(pair);
            if (g_raceGlobalE6C != nullptr) {
                *reinterpret_cast<int32_t *>(
                    static_cast<uint8_t *>(g_raceGlobalE6C) + 0xBC) = pair[1];
                *reinterpret_cast<int32_t *>(
                    static_cast<uint8_t *>(g_raceGlobalE6C) + 0xB8) = pair[0];
            }
        }
        // 0x752EC4: message on the stack, 3 in EAX.
        helper_00830E90(g_raceTable2, 0, 3);
        if (g_raceGlobalE6C != nullptr) helper_007BF630(); // 0x752FA4
    } else if (block->remaining_ms == 0) {
        // 0x752ED1: time is up.
        *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(owner) + 0x3C) = 8;
        if (g_raceGlobalA38 != nullptr) helper_004886F0(g_raceGlobalA38);
        raceHudTimer();
    } else if (time_warning_latched == 0 && helper_00753290(this) != 0) {
        // 0x752FDB: one-shot warning when the timer drops below 15 s.
        void *time = static_cast<uint8_t *>(raceBlock) + 0x1C;
        if (helper_006A0AF0(time) > static_cast<float>(g_raceWarnWindow)) {
            helper_006A0A60(time, g_raceWarnValue);
        }
        *(static_cast<uint8_t *>(raceBlock) + 0x29) = 1;
        time_warning_latched = 1;
    } else if (lapChanged) {
        // 0x753021: lap transition bookkeeping.
        uint8_t *settingsBlock = *reinterpret_cast<uint8_t **>(
            reinterpret_cast<uint8_t *>(g_raceSettings) + 0x4);
        int32_t lastLap = *reinterpret_cast<int32_t *>(settingsBlock + 0x10) - 1;
        int32_t *hud = reinterpret_cast<int32_t *>(*reinterpret_cast<void **>(
            static_cast<uint8_t *>(g_raceGlobalA08) + 0x190));
        if (carry == lastLap) {
            // 0x75303D: final lap. The music id is selected from the course
            // and mode tables (0xA79CA0 / 0xA79B64 / 0xA79B6C).
            if (!RaceModeUsesCommonMusic(g_gameMode)) {
                if (g_soundManager != nullptr) helper_004B7D00(g_soundManager, 0);
                if (g_soundManager != nullptr) helper_004B7D00(g_soundManager, 1);
            }
            uint32_t local14 = 0;
            uint32_t ret = helper_0076A5E0(&local14); // 0x75309A, two dwords
            if (g_soundManager != nullptr) {
                SoundManagerStop(g_soundManager, ret, local14);
            }
            int32_t musicIndex;
            int32_t musicValue;
            if (RaceModeUsesCommonMusic(g_gameMode)) {
                musicIndex = g_courseId;
                musicValue = g_musicTableA[musicIndex];
            } else {
                int32_t flag = g_field_8F90 != 0;
                int32_t id = helper_0069E4F0(g_field_8FAC, flag);
                musicValue = g_musicTableA[id];
                musicIndex = id;
            }
            int32_t tableValue = g_musicTableB[musicIndex * 4];
            if (g_soundManager != nullptr) {
                SoundManagerStop(g_soundManager, tableValue, musicValue);
            }
            // 0x753142: second music selection.
            if (RaceModeUsesCommonMusic(g_gameMode)) {
                musicIndex = g_courseId * 4;
            } else {
                int32_t flag = g_field_8F90 != 0;
                musicIndex = helper_0069E4F0(g_field_8FAC, flag) * 4;
            }
            {
                int32_t valueB = g_musicTableC[musicIndex];
                int32_t valueA = g_musicTableA[musicIndex];
                if (g_soundManager != nullptr) {
                    SoundManagerStop(g_soundManager, valueB, valueA);
                }
            }
        } else {
            // 0x7531B9: not the final lap. A registration record is built in
            // the local frame and passed to the sound manager.
            uint32_t record[9];
            record[0] = reinterpret_cast<uint32_t>(g_raceTable1); // 0x9B3708
            record[1] = 0;
            record[2] = 0;
            record[3] = 0x876500;
            record[4] = 0;
            record[0] = reinterpret_cast<uint32_t>(g_raceTable0); // 0x9B3700
            helper_008F0790(static_cast<uint8_t *>(g_soundManager) + 0x40, 0x8F);
            helper_004B7890(g_soundManager, record);
            helper_00486450(record);
            record[8] = 0xFFFFFFFF;
            if (carry == *reinterpret_cast<int32_t *>(settingsBlock + 0x10) - 2) {
                helper_005F7E20(hud, 5);              // 0x75322D
            }
        }
        // 0x7531A0: finish-order bookkeeping for the HUD.
        helper_006F7980(*reinterpret_cast<void **>(
            static_cast<uint8_t *>(raceBlock) + 0x40), 2);
        helper_005F7E20(hud, 6);                     // 0x75322D
        // 0x753232: request state 6 when the player is the leader.
        {
            void *modeObject = g_raceGlobalEB4;
            bool leader = modeObject != nullptr &&
                          *reinterpret_cast<int32_t *>(
                              static_cast<uint8_t *>(modeObject) + 0x20) == 2;
            if (!leader && g_field_EC372C != nullptr &&
                *reinterpret_cast<int32_t *>(
                    static_cast<uint8_t *>(g_field_EC372C) + 0x08) != 4) {
                hud[3] = 5;                          // [hud+0xC]
            }
        }
        // 0x753257: add the lap bonus and clamp the remaining timer.
        {
            int32_t value = *reinterpret_cast<int32_t *>(settingsBlock + 0x18) *
                                1000 +
                            block->remaining_ms;
            if (value > block->remaining_max_ms) {
                block->remaining_ms = block->remaining_max_ms;
            } else {
                if (value < block->remaining_min_ms) {
                    value = block->remaining_min_ms;
                }
                block->remaining_ms = value;
            }
        }
    }
    helper_00753310(this);                           // 0x752FAF
    lap_index = carry;                               // 0x752FB8
    __security_check_cookie(cookie ^ frame);
}
}
// ---------------------------------------------------------------------------
// clRaceStateRace.cpp - race state 5 (Init 0x00752980, Update 0x00752C10)
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Evidence: lift/00752980.c, lift/00752C10.c; race-flow.md §6.2/§6.3;
//           type corpus mkdx_cl_race_state_race / mkdx_cl_race_block.
// ---------------------------------------------------------------------------
