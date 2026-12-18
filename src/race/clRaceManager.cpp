// ---------------------------------------------------------------------------
// clRaceManager.cpp - the ten-state race machine, reconstructed from the lift.
//
// Every function carries the guest VA it was reconstructed from (@lift).
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// The SEH frame the compiler emits in the destructor is not reconstructed.
// ---------------------------------------------------------------------------
#include "clRaceManager.h"
namespace mkdx {
using xelib::clTaskManagerEntry;
// Default task name (literal at 0x009F41C0).
extern const char kRaceDefaultTaskName[];
// Byte at 0x00EAEF1F gating the rank-threshold check (LIKELY "rank display on").
extern uint8_t g_rankThresholdEnable;             // 0x00EAEF1F
// Per-course rank-threshold table: [0x00EB8FA4] indexes an array of int32
// pairs {min, max}, terminated by a leading -1 (docs/plans/re/race-state.md
// unknown 9 calls it the rank-threshold table 0xA7A908).
extern const int32_t *g_rankThresholdTable[];    // 0x00A7A908
// Double constant compared against the squared anchor offset (0x00A179B0).
extern const double kAnchorMaxDistanceSquared;
// ===========================================================================
// clRaceManager - vtable 0x009F420C
// ===========================================================================
// 0x00747DE0 - vtable slot 6. Lazily assigns the default task name and
// returns the character pointer (SSO buffer or heap block).
// @lift 00747DE0
// @this edi   (edi = ecx at entry)
// @class clRaceManager
// @branches 2
// @indirect 0
// @delegated 0x2C,0x30 (TaskName::assign / c_str internals)
// @extra 0x1C (the lift addresses the string buffer with lea, not rd/wr)
const char *clRaceManager::Name()
{
    if (taskName.empty())
        taskName.assign(kRaceDefaultTaskName);
    return taskName.c_str();
}
// 0x00747F00 - MSVC scalar deleting destructor (vtable slot 0).
// @lift 00747F00
// @this esi   (esi = ecx at entry)
// @class clRaceManager
// @branches 1
// @indirect 1
clRaceManager *clRaceManager::Release(bool deleteThis)
{
    this->~clRaceManager();
    if (deleteThis & 1) {
        --g_liveBlockCount;
        ::operator delete(this);
    }
    return this;
}
// 0x00747F60 - destructor body (vtable 0x009F420C installed at entry).
// Tears down the race state, the frame gate, the task-name string and the
// task-list link. When game mode 1 is active it first snapshots each racer's
// current rank into the rival records.
// @lift 00747F60
// @this esi   (esi = ecx at entry)
// @class clRaceManager
// @branches 15
// @indirect 4
// @delegated 0x1C,0x2C,0x30 (TaskName::hasHeapStorage / heapData / reset)
clRaceManager::~clRaceManager()
{
    if (g_gameRoot != nullptr)
        g_gameRoot->field_5FB0 = 0;                   // 0x00EAD0B0 + 0x5FB0

    // Clone/VS mode with rival data present: remember each racer's rank
    // (record stride 0x9C, rank at record +0x180).
    if (g_gameMode == 1 && g_rivalData != nullptr) {
        for (int i = 0; i < 8; ++i) {
            void *racer = g_racerList->GetRacerBySlot(i);   // vtable +0x34
            if (racer == nullptr)
                continue;
            void *info = *reinterpret_cast<void **>(
                static_cast<char *>(racer) + 0xCC);          // [racer+0xCC]
            int32_t rank = (info == nullptr)
                ? 1
                : *reinterpret_cast<int32_t *>(static_cast<char *>(info) + 0x1D4);
            g_rivalData->records[i].rank = rank;
        }
    }

    ReleaseRaceResources(this);                          // 0x00748F00

    if (g_gameRoot->raceDemoObject != nullptr)
        *reinterpret_cast<float *>(static_cast<char *>(g_gameRoot->raceDemoObject) + 0x380) = 0.0f;

    if (state != nullptr) {
        static_cast<clRaceStateInterface *>(state)->~clRaceStateInterface(); // vtable slot 0, arg 1
        state = nullptr;
    }
    if (g_stateGate != nullptr)
        *reinterpret_cast<int32_t *>(static_cast<char *>(g_stateGate) + 8) = 0;

    if (frameBitmap != nullptr) {
        --g_liveBlockCount;
        ::operator delete(frameBitmap);
        frameBitmap = nullptr;
    }
    frameBitmapUsed = 0;

    if (taskName.hasHeapStorage()) {
        --g_liveBlockCount;
        ::operator delete(taskName.heapData());
    }
    taskName.reset();

    // Inlined xelib::clTaskBase destructor: restore the base vtable, unlink
    // from g_taskManager->listsA[taskType].
    *reinterpret_cast<void **>(this) = reinterpret_cast<void *>(0x00A101D0);
    clTaskManagerEntry &entry = g_taskManager->listsA[taskType];
    if (entry.head == this)
        entry.head = taskNext;
    if (entry.tail == this)
        entry.tail = taskPrev;
    if (taskPrev != nullptr)
        taskPrev->taskNext = taskNext;
    if (taskNext != nullptr)
        taskNext->taskPrev = taskPrev;
}
// 0x007491F0 - per-frame manager update (vtable slot 2). Runs the frame gate,
// the live race scene, the state step, the rank algorithm, the camera/sound
// anchor, the HUD link and the rank-threshold check.
// @lift 007491F0
// @this edi
// @class clRaceManager
// @branches 5
// @indirect 1
void clRaceManager::Update(float deltaTime)
{
    // Frame gate: one bit per frame in frameBitmap, indexed by
    // frame % frameBitmapN. NOTE: the lift zeroes edx:eax right before the
    // div (007491F4/007491F9), so the index is always 0 - preserved.
    uint32_t frame = 0;
    uint32_t index = frame / frameBitmapN;
    uint32_t bit = 1u << (frame % frameBitmapN);
    if ((frameBitmap[index] & bit) != 0)
        return;

    if (raceOwner != nullptr)
        raceOwner->Update(deltaTime);                    // vtable slot 2

    Step(deltaTime);                                    // 0x00749520

    if (rankObject != nullptr)
        UpdateRankOrder(rankObject, deltaTime);          // 0x00430460

    UpdateCameraSoundAnchor();                          // 0x00749650

    if (hudLink != nullptr && g_raceSettings != nullptr)
        RaceHudUpdate(hudLink);                          // 0x0074C5C0

    CheckRankThreshold();                               // 0x00749730
}
// 0x00749520 - gated state step: apply a requested state, update the live
// state, and re-apply once when the force-rerun byte was set.
// @lift 00749520
// @this esi   (esi = eax at entry)
// @class clRaceManager
// @branches 3
// @indirect 1
void clRaceManager::Step(float deltaTime)
{
    uint32_t frame = 0;                                 // see Update: index 0
    uint32_t index = frame / frameBitmapN;
    uint32_t bit = 1u << (frame % frameBitmapN);
    if ((frameBitmap[index] & bit) != 0)
        return;

    ApplyRequestedState(this);                          // 0x00749580
    if (state != nullptr)
        state->Update(deltaTime);                       // state vtable slot 3

    if (forceRerun != 0) {
        forceRerun = 0;
        ApplyRequestedState(this);                      // 0x00749580
    }
}
// 0x00749650 - recompute the sound/camera anchor from the player car
// position and hand it to the sound manager (only when the hardware
// context object exists).
// @lift 00749650
// @this eax
// @class clRaceManager
// @branches 2
// @indirect 1
void clRaceManager::UpdateCameraSoundAnchor()
{
    if (g_soundManager == nullptr)                       // 0x00EC2A34
        return;

    float position[3];
    float offset[3];

    void *car = raceOwner->PlayerCar();                  // vtable slot 8
    Vec3Subtract(offset, reinterpret_cast<float *>(static_cast<char *>(car) + 0x360),
                 reinterpret_cast<float *>(static_cast<char *>(car) + 0x354)); // 0x00410140

    float lengthSquared = offset[0] * offset[0] + offset[1] * offset[1];
    // 0x00749691: fcomp with the double at 0x00A179B0; the zeroing runs when
    // the squared length is NOT below the constant (C0 clear).
    if (!(lengthSquared < kAnchorMaxDistanceSquared)) {
        position[0] = 0.0f;
        position[1] = 0.0f;
        position[2] = 0.0f;
    }

    void *node = *reinterpret_cast<void **>(
        static_cast<char *>(g_attractLoader) + 0xEE8);   // 0x00EAF4B0
    SoundManagerPostVector(g_soundManager, position, node,
                           static_cast<char *>(node) + 0x18,
                           this);                        // 0x004B8390
}
// 0x00749730 - when the rank-threshold display is enabled, test the player's
// progress key against the per-course {min,max} table and flag the game root
// on a hit.
// @lift 00749730
// @this edi
// @class clRaceManager
// @branches 9
// @indirect 2
void clRaceManager::CheckRankThreshold()
{
    if (g_rankThresholdEnable == 0)                      // 0x00EAEF1F
        return;
    if (raceOwner == nullptr)
        return;

    void *player = raceOwner->PlayerCar();               // vtable slot 8
    if (player == nullptr)
        return;

    const int32_t *entry = g_rankThresholdTable[g_courseId]; // 0x00A7A908
    if (entry == nullptr)
        return;

    // The original queries the car again instead of reusing the pointer.
    player = raceOwner->PlayerCar();                     // vtable slot 8
    int32_t value = *reinterpret_cast<int32_t *>(
        static_cast<char *>(player) + 0x328);            // progress key

    for (int32_t low = entry[0]; low != -1; ) {
        if (!(low > value) && value <= entry[1]) {        // low <= value <= high
            if (g_gameRoot != nullptr)
                g_gameRoot->rankThresholdHit = 1;        // +0x44A6
            return;
        }
        entry += 2;
        low = entry[0];
    }
}
}
