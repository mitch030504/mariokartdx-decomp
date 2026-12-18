// ---------------------------------------------------------------------------
// clRaceStateTestRun.cpp - race state 10 (test run): destructor, leave and the
// start-countdown update shared with clRaceStateStartCount.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// 0x007541A0 ~clRaceStateTestRun (slot 0)
// 0x007545F0 Leave (slot 2)
// 0x00753AB0 clRaceStateStartCount::Update
// ---------------------------------------------------------------------------
#include "clRaceStateCommon.h"
#include "clRaceStateHelpers.h"
#include "clRaceManager.h"
#include "mkdx/race/cont2_common.h"
#include "mkdx/race/clRaceStateTestRun.h"
namespace mkdx {
// 0x00753AB0 - clRaceStateStartCount::Update(dt): the READY/1/2/3 countdown.
// While the +0x25 gate is set, the race manager's +0x90 object may clear it.
// The +0x28 timer counts down; when it crosses zero the race scene's +0x48
// byte is set (the GO handoff), then the state either waits on 0x00753B40 or
// updates through 0x00753CA0.
// @lift 00753AB0
// @this esi   (ecx = this)
// @class clRaceStateStartCount
// @extra 0x28
// @branches 9
// @indirect 0
void clRaceStateStartCount::Update(float deltaTime)
{
    if (configByte != 0) {                                 // +0x25
        char *manager = reinterpret_cast<char *>(g_raceManager); // 0x00EAEE80
        void *gate = *reinterpret_cast<void **>(manager + 0x90);
        if (gate != nullptr && race_count_gate_006A9F40(manager) != 0)
            configByte = 0;                                // +0x25
    }

    if (timer > 0.0f) {                                     // +0x28
        timer -= deltaTime;                               // +0x28
        if (timer > 0.0f)
            return;
        char *raceBlock = static_cast<char *>(this->raceBlock); // +0x08
        void *scene = *reinterpret_cast<void **>(raceBlock + 0x48);
        if (scene != nullptr)
            *reinterpret_cast<uint8_t *>(static_cast<char *>(scene) + 0x48) = 1;
    }

    if (flag_24 == 0) {                                   // +0x24
        if (start_count_helper_00753B40(this) != 0)
            return;
        if (flag_24 == 0)
            return;
    }
    start_count_update_00753CA0(this, deltaTime);          // 0x00753CA0
}
void *g_guestDelete = nullptr;  // 0x00943480
const double g_neg60 = -60.0;     // 0x00A17C90
void GuestDelete(void *block)
{
    typedef void (*DeleteFn)(void *);
    reinterpret_cast<DeleteFn>(g_guestDelete)(block);
}
// @lift 007541A0
// @this none   (this arrives in ecx but every access is made through esi)
// @class clRaceStateTestRun
// @branches 2
// @indirect 2
clRaceStateTestRun *clRaceStateTestRun::Destroy(bool deleteThis)
{
    // The guest free function is reached through the [0x943480] pointer.
    auto freeBlock = [](void *block) {
        reinterpret_cast<void (*)(void *)>(g_guestDelete)(block);
    };
    if (owned_object != nullptr) {              // 0x007541B6
        g_liveBlockCount--;                     // 0x00EAF02C
        freeBlock(owned_object);
        owned_object = nullptr;
    }
    if (deleteThis & 1) {                       // 0x007541CD
        g_liveBlockCount--;
        freeBlock(this);
    }
    return this;                                // 0x007541E6
}
// @lift 007545F0
// @this none
// @class clRaceStateTestRun
// @branches 2
// @indirect 2
void clRaceStateTestRun::Leave()
{
    auto freeBlock = [](void *block) {
        reinterpret_cast<void (*)(void *)>(g_guestDelete)(block);
    };
    // Two task nodes ([0xEAEE60], [0xEAEE64]) each hold a pointer at +0x44.
    clTaskOwnerView *owner = static_cast<clTaskOwnerView *>(g_raceGlobal60);
    clTaskNodeView *node = static_cast<clTaskNodeView *>(owner->task);
    if (node->released != nullptr) {             // 0x00754603
        g_liveBlockCount--;
        freeBlock(node->released);
        node->released = nullptr;
    }
    owner = static_cast<clTaskOwnerView *>(g_raceGlobal64);
    node = static_cast<clTaskNodeView *>(owner->task);
    if (node->released != nullptr) {             // 0x00754626
        g_liveBlockCount--;
        freeBlock(node->released);
        node->released = nullptr;
    }
}
// @lift 007541F0
// @this none   (this arrives in ECX and is reloaded from [ebp-4] throughout)
// @class clRaceStateTestRun
// @branches 32
// @indirect 8
void clRaceStateTestRun::Init()
{
    clRacerSlots *slots = *reinterpret_cast<clRacerSlots **>(raceBlock);
    for (int i = 0; i < 8; i++) {                    // 0x754210: set bit 0
        clRacerBitsView *racer = static_cast<clRacerBitsView *>(slots->racers[i]);
        if (racer != nullptr) RacerBitsSet(racer->bitmap, racer->modulus, 0);
    }
    for (int i = 0; i < 8; i++) {                    // 0x7542C0: clear bit 6
        clRacerBitsView *racer = static_cast<clRacerBitsView *>(slots->racers[i]);
        if (racer != nullptr) RacerBitsClear(racer->bitmap, racer->modulus, 6);
    }

    // 0x754371: lap sync and remaining-time reset.
    {
        void *racer = InvokeThisPtr(slots, 0x20);
        void *status = *reinterpret_cast<void **>(static_cast<uint8_t *>(racer) + 0xCC);
        int32_t sync = *reinterpret_cast<int32_t *>(
            static_cast<uint8_t *>(status) + 0x1E4);
        clRaceBlockView *block = static_cast<clRaceBlockView *>(raceBlock);
        last_sync = static_cast<uint32_t>(sync);     // +0x2C
        int32_t hi = block->remaining_max_ms;
        int32_t lo = block->remaining_min_ms;
        int32_t value;
        if (hi < 0xF3E58) value = hi;
        else if (lo > 0xF3E58) value = lo;
        else value = 0xF3E58;
        block->remaining_ms = value;                // 0x7543B2
        block->remaining_dirty = 0;
        void *scene = block->scene;
        *reinterpret_cast<uint8_t *>(static_cast<uint8_t *>(scene) + 0x48) = 1;
    }

    g_sceneWordA = 0;                               // 0x7543C3
    if (g_sceneObjectA != nullptr) {
        ReleaseObjectSlot0(g_sceneObjectA, 1);
        g_sceneObjectA = nullptr;
    }
    g_sceneWordB = 0;                               // 0x7543E6
    if (g_sceneObjectB != nullptr) {
        ReleaseObjectSlot0(g_sceneObjectB, 1);
        g_sceneObjectB = nullptr;
    }

    {
        // 0x754405: gate object state.
        uint8_t *gate = *reinterpret_cast<uint8_t **>(g_raceGlobalA40);
        *reinterpret_cast<int32_t *>(gate + 0x344) = 1;
        if (*reinterpret_cast<uint8_t *>(gate + 0x348) == 0) {
            *reinterpret_cast<int32_t *>(gate + 0x344) = 3;
        }
    }
    helper_00749430();                              // 0x754429

    // 0x75442E: replace the two task records with {racer, 0.0f} and create the
    // owned 0xC-byte record {0x78, 0, 0}.
    {
        void *racer = InvokeThisPtr(slots, 0x20);
        auto replaceTaskRecord = [](void *taskOwnerGlobal, void *object) {
            clTaskOwnerView *taskOwner =
                static_cast<clTaskOwnerView *>(taskOwnerGlobal);
            clTaskNodeView *node = static_cast<clTaskNodeView *>(taskOwner->task);
            if (node->released != nullptr) {
                g_liveBlockCount--;
                reinterpret_cast<void (*)(void *)>(g_guestDelete)(node->released);
                node->released = nullptr;
            }
            if (object == nullptr) return;
            uint32_t *record = static_cast<uint32_t *>(operator_new(8));
            if (record != nullptr) {
                record[0] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(object));
                *reinterpret_cast<float *>(&record[1]) = 0.0f;
            }
            node->released = record;
        };
        replaceTaskRecord(g_raceGlobal60, racer);    // 0x754444
        replaceTaskRecord(g_raceGlobal64, racer);    // 0x75449D
        uint32_t *owned = static_cast<uint32_t *>(operator_new(0xC));
        if (owned != nullptr) {
            owned[0] = 0x78;                        // 0x7544E7
            owned[1] = 0;
            *reinterpret_cast<uint8_t *>(&owned[2]) = 0;
        } else {
            owned = nullptr;
        }
        owned_object = owned;                       // 0x7544FA
    }

    if (g_autoKartMode == 0) return;                 // 0x7544FD
    void *racerListObject = *reinterpret_cast<void **>(raceBlock);
    int32_t count = *reinterpret_cast<int32_t *>(
        static_cast<uint8_t *>(racerListObject) + 0x78); // racer list count
    if (count <= 0) return;                          // 0x754516
    for (int32_t i = 0; i < count; i++) {            // 0x754520
        void *racer = slots->racers[i];
        if (racer == nullptr) continue;
        uint8_t *item = *reinterpret_cast<uint8_t **>(
            static_cast<uint8_t *>(racer) + 0xC40);
        void *itemVtable = *reinterpret_cast<void **>(item);
        *reinterpret_cast<int32_t *>(item + 0xC4) = 0x83;   // 0x75453F
        *reinterpret_cast<int32_t *>(item + 0xBC) = 3;      // 0x754549
        *reinterpret_cast<uint8_t *>(static_cast<uint8_t *>(itemVtable) + 0xC38) = 1;
        if (g_autoKartMode != 0) {
            if (*reinterpret_cast<int32_t *>(item + 0xA8) < 0) {   // 0x754563
                int32_t found = 0;
                if (*reinterpret_cast<int32_t *>(item + 0x94) > 0) {
                    int32_t target = *reinterpret_cast<int32_t *>(item + 0xC4);
                    uint8_t *entry = item + 4;
                    for (; found < *reinterpret_cast<int32_t *>(item + 0x94);
                         found++, entry += 0x10) {
                        if (*reinterpret_cast<int32_t *>(entry) == target) break;
                    }
                    if (found < *reinterpret_cast<int32_t *>(item + 0x94)) {
                        *reinterpret_cast<int32_t *>(item + 0xA8) = found;
                    }
                }
                if (*reinterpret_cast<int32_t *>(item + 0xA8) < 0) {
                    *reinterpret_cast<int32_t *>(item + 0xA8) = 0;  // 0x7545A1
                }
                *reinterpret_cast<int32_t *>(item + 0xAC) =
                    *reinterpret_cast<int32_t *>(item + 0xA8);      // 0x7545B4
            }
        }
        helper_006CE820(item, 1.0f);                 // 0x7545C7
        helper_0065FEA0(racer, 1);                   // 0x7545CE
    }
}
// @lift 00754640
// @this esi   (esi = ecx at entry)
// @class clRaceStateTestRun
// @branches 10
// @indirect 3
// @extra 0x20 (float store via wrf32, not matched by the integer access regex)
void clRaceStateTestRun::Update(float deltaTime)
{
    // 0x00754643: dt / -60.0 * 1000.0, truncated by 0x008F1A20.
    float scaled = deltaTime / static_cast<float>(g_neg60) *
                   static_cast<float>(g_scale1000);
    int32_t frameMs = FloatToIntTrunc(scaled);  // 0x008F1A20

    clRaceBlockView *block = static_cast<clRaceBlockView *>(raceBlock);
    int32_t ms = block->remaining_ms - frameMs; // 0x0075466D
    if (ms > block->remaining_max_ms) ms = block->remaining_max_ms;
    else if (ms < block->remaining_min_ms) ms = block->remaining_min_ms;
    block->remaining_ms = ms;                   // 0x0075467D
    block->remaining_dirty = 1;                 // 0x00754680

    void *racer = InvokeThisPtr(*reinterpret_cast<void **>(raceBlock), 0x20); // 0x0075468E
    int32_t sync = *reinterpret_cast<int32_t *>(
        static_cast<uint8_t *>(*reinterpret_cast<void **>(
            static_cast<uint8_t *>(racer) + 0xCC)) + 0x1E4); // +0x1E4
    int32_t value = static_cast<int32_t>(timer_ms) - frameMs; // 0x007546A5
    if (value > static_cast<int32_t>(timer_max)) value = timer_max;
    else if (value < static_cast<int32_t>(timer_min)) value = timer_min;
    timer_ms = value;                          // 0x007546B8
    timer_dirty = 1;                           // 0x007546BB
    if (last_sync != static_cast<uint32_t>(sync)) {  // 0x007546C1
        // Pack timer_ms into minutes/seconds/milliseconds and rotate the
        // display triple (0x7546C6..0x75471D). The magic divides are the
        // compiler's /1000 and /60.
        int32_t packed = static_cast<int32_t>(display_packed);
        display_prev2 = display_prev;           // 0x007546CF
        display_prev = static_cast<uint32_t>(packed); // 0x007546D2
        int32_t msValue = static_cast<int32_t>(timer_ms);
        int32_t minutes = msValue / 1000 / 60;  // 0x7546DA..E4
        int32_t seconds = msValue / 1000 - minutes * 60;
        int32_t millis = msValue - (msValue / 1000) * 1000;
        uint32_t packedOut =
            (static_cast<uint32_t>(minutes) & 0xFF) |
            ((static_cast<uint32_t>(seconds) & 0xFF) << 8) |
            ((static_cast<uint32_t>(millis) & 0xFFFF) << 16);
        display_packed = packedOut;            // 0x0075471D
        // 0x754720..0x754737: re-clamp timer_ms against the bounds.
        uint32_t clamped;
        if (static_cast<int32_t>(timer_max) < 0) {
            clamped = timer_max;
        } else {
            clamped = (static_cast<int32_t>(timer_min) <= 0) ? timer_min : 0;
        }
        timer_ms = clamped;
        timer_dirty = 0;
        last_sync = static_cast<uint32_t>(sync);
    }
    if (owned_object == nullptr) return;        // 0x00754740
    {
        void *racers[8];
        clRacerList *list = *reinterpret_cast<clRacerList **>(raceBlock);
        for (int i = 0; i < 8; i++) racers[i] = list->GetRacer(i);
        if (helper_0064A5B0(owned_object, racers) == 0) return;
        g_liveBlockCount--;
        reinterpret_cast<void (*)(void *)>(g_guestDelete)(owned_object);
        owned_object = nullptr;
    }
}
}
// ---------------------------------------------------------------------------
// clRaceStateTestRun.cpp - race state 10
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Evidence: lift/007541A0.c 007541F0.c 007545F0.c 00754640.c; type corpus
//           mkdx_cl_race_state_test_run.
// ---------------------------------------------------------------------------
