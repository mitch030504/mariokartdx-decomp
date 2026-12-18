// ---------------------------------------------------------------------------
// clRaceStateInitialize.cpp - race state 1 and the state factory.
// RTTI clRaceStateInitialize, vtable 0x009F430C, 5 slots.
// ---------------------------------------------------------------------------
#include "clRaceStateCommon.h"
#include <initializer_list>
#include "clRaceManager.h"
namespace mkdx {
// 0x00749870 - the race-state factory. Selector in EAX (id), manager at
// [ebp+8]. Each case allocates the class object (sizes from the lift) and
// either fills the interface prefix inline or tail-calls the class
// constructor. Returns null for an unknown id or a failed allocation.
// Jump table 0x00749A68, ten entries, indexed by id - 1.
// @lift 00749870
// @this none   (the allocation result is in eax, not a receiver)
// @branches 21
// @indirect 0
clRaceStateInterface *CreateRaceState(int32_t stateId, clRaceManager *manager)
{
    switch (stateId) {
    case RaceStateInitialize: {                        // 0x0074988D
        void *mem = ::operator new(0x1C, std::nothrow);
        if (mem == nullptr)
            return nullptr;
        return new (mem) clRaceStateInitialize(manager, stateId);
    }
    case RaceStatePreStartDemo: {                      // 0x007498C2
        void *mem = ::operator new(0x30, std::nothrow);
        if (mem == nullptr)
            return nullptr;
        return CreateRaceStatePreStartDemo(mem, manager, stateId); // 0x007520C0
    }
    case RaceStateLiveWait: {                          // 0x007498E4
        void *mem = ::operator new(0x410, std::nothrow);
        if (mem == nullptr)
            return nullptr;
        return new (mem) clRaceStateLiveWait(manager, stateId);    // 0x00750DE0
    }
    case RaceStateStartCount: {                        // 0x00749913
        void *mem = ::operator new(0x2C, std::nothrow);
        if (mem == nullptr)
            return nullptr;
        return new (mem) clRaceStateStartCount(manager, stateId);
    }
    case RaceStateRace: {                              // 0x00749958
        void *mem = ::operator new(0x24, std::nothrow);
        if (mem == nullptr)
            return nullptr;
        return new (mem) clRaceStateRace(manager, stateId);        // 0x00752930
    }
    case RaceStateGoal: {                              // 0x0074997A
        void *mem = ::operator new(0x1C, std::nothrow);
        if (mem == nullptr)
            return nullptr;
        return new (mem) clRaceStateGoal(manager, stateId);
    }
    case RaceStateTimeUp: {                            // 0x007499B6
        void *mem = ::operator new(0x1C, std::nothrow);
        if (mem == nullptr)
            return nullptr;
        return new (mem) clRaceStateTimeUp(manager, stateId);
    }
    case RaceStateEnd: {                               // 0x007499D2
        void *mem = ::operator new(0x10, std::nothrow);
        if (mem == nullptr)
            return nullptr;
        return new (mem) clRaceStateEnd(manager, stateId);
    }
    case RaceStateVSWait: {                            // 0x007499FA
        void *mem = ::operator new(0x30, std::nothrow);
        if (mem == nullptr)
            return nullptr;
        return new (mem) clRaceStateVSWait(manager, stateId);      // 0x00754D40
    }
    case RaceStateTestRun: {                           // 0x00749A18
        void *mem = ::operator new(0x34, std::nothrow);
        if (mem == nullptr)
            return nullptr;
        return new (mem) clRaceStateTestRun(manager, stateId);
    }
    default:                                            // 0x00749A60
        return nullptr;
    }
}
// 0x00750590 - deleting destructor (slot 0 of vtable 0x009F430C): release the
// owned state object at +0x18, reinstall the interface vtable, and free the
// object when the stack flag bit 0 is set (ret 4). The SEH frame in the lift
// is the guest's stack unwind registration, not game logic.
// @lift 00750590
// @this esi   (esi = ecx at entry)
// @class clRaceStateInitialize
// @branches 2
// @indirect 2
clRaceStateInitialize *clRaceStateInitialize::Destroy(bool deleteThis)
{
    if (subState != nullptr) {                          // +0x18
        reinterpret_cast<Releasable *>(subState)->Release(true); // vtable slot 0, arg 1
        subState = nullptr;                             // +0x18
    }
    // vtable store 0x009F42BC (interface) - not modelled
    if (deleteThis & 1) {
        --g_liveBlockCount;                             // 0x00EAF02C
        ::operator delete(this);
    }
    return this;
}
// 0x00750610 - Init (slot 1): create the +0x18 sub-state object once,
// initialise it, then run the post-init helper and the race-data init.
// The sub-state is clRaceStateVSWait (ctor 0x00754D40, state id 2); which
// game modes create it comes from the byte table 0x007506D0: modes 0, 7 and
// 9 do not, mode 1 only when the QR flag [0x00EB8FD8] is set, modes 2-6
// and 8 always.
// @lift 00750610
// @this esi   (esi = ecx at entry)
// @class clRaceStateInitialize
// @branches 9
// @indirect 1
// @delegated 0x99 (the inlined clRaceStateVSWait ctor sets [owner + 0x99])
void clRaceStateInitialize::Init()
{
    if (subState == 0) {                                // +0x18
        switch (g_gameMode) {                           // 0x00EB8F88
        case 0:
        case 7:
        case 9:
            break;                                      // 0x007506A7
        case 1:
            if (g_qrProfileFlag != 0) {                  // 0x00EB8FD8
                void *mem = ::operator new(0x30, std::nothrow);
                if (mem != nullptr)
                    subState = new (mem) clRaceStateVSWait(reinterpret_cast<clRaceManager *>(owner), 2); // 0x00754D40
            }
            break;
        default:                                        // 2-6, 8
        {
            void *mem = ::operator new(0x30, std::nothrow);
            if (mem != nullptr)
                subState = new (mem) clRaceStateVSWait(reinterpret_cast<clRaceManager *>(owner), 2); // inlined ctor
            break;
        }
        }
    }
    if (subState != 0)
        subState->Init(); // vtable slot 1
    race_state_helper_00750B30(this, 1);                 // 0x00750B30
    initialize_helper_007492B0(this);                        // 0x007492B0 (tail)
}
// 0x00750870 - Update (slot 3): advance the +0x18 sub-state, run the racer
// loops, then decide the next requested race state from the game mode.
// The mode table 0x00750B24 maps mode -> target:
//   0 -> 0x750A70 (try to start), 1 -> 0x750A63 (QR check, then start),
//   2-6, 8 -> return, 7 -> requested = 0xA (test run), 9 -> requested = 5.
// @lift 00750870
// @this edi   (edi = ecx at entry)
// @class clRaceStateInitialize
// @branches 40
// @indirect 5
void clRaceStateInitialize::Update(float deltaTime)
{
    clRaceManager *manager = reinterpret_cast<clRaceManager *>(owner); // +0x04

    if (subState != 0)                                  // +0x18
        subState->Update(deltaTime); // vtable +0x0C

    if (g_raceControl != nullptr) {                     // 0x00EBBC40
        if (race_state_helper_0072D870(
                reinterpret_cast<char *>(g_raceControl) + 0x9C) != 0) // receiver in EDI
            return;
    }

    clRacerListTail *racerList = reinterpret_cast<clRacerListTail *>(g_racerList);
    if (g_racerList != nullptr) {                       // 0x00EAEE90
        int32_t count = racerList->count;               // +0x78
        for (int32_t i = 0; i < count; ++i)
            race_state_helper_0064E950(g_racerList->GetRacer(i)); // vtable +0x18
        for (int32_t i = 0; i < count; ++i) {
            void *racer = g_racerList->GetRacer(i);
            int32_t state = *reinterpret_cast<int32_t *>(
                static_cast<char *>(racer) + 0xC3C);
            if (state == 4) {
                race_state_helper_0064E650(g_racerList->GetRacer(i));
                return;
            }
            if (state != 5)
                return;                                // 0x750B05
        }
    }

    if (subState != 0)                                  // +0x18
        static_cast<clRaceStateVSWait *>(subState)->flag_2C = 1; // +0x2C

    if (g_loaderCell != nullptr) {                      // 0x00EAEE68
        if (race_state_helper_00690760(
                *reinterpret_cast<void **>(g_loaderCell)) != 0)
            return;
    }
    if (g_itemManager != nullptr &&                    // 0x00EAEE9C
        static_cast<char *>(g_itemManager)[0x5C9] != 0)
        return;
    if (race_state_helper_00750B30(this, 0) != 0)      // 0x00750B30
        return;

    void *blockField40 = *reinterpret_cast<void **>(
        static_cast<char *>(raceBlock) + 0x40);        // +0x08 -> +0x40
    if (blockField40 != nullptr) {
        if (race_state_helper_006F7880(blockField40) == 0) // receiver in EAX
            return;
    }
    void *scene = *reinterpret_cast<void **>(static_cast<char *>(raceBlock) + 0x48);
    if (scene != nullptr &&
        *reinterpret_cast<int32_t *>(static_cast<char *>(scene) + 0x7C) == 0)
        return;
    if (g_raceGlobal84 != nullptr) {                    // 0x00EAEE84
        void *obj = *reinterpret_cast<void **>(static_cast<char *>(g_raceGlobal84) + 0x38);
        if (static_cast<uint8_t *>(obj)[0x265C] == 0)
            return;
    }

    if (subState != 0 &&                               // +0x18
        static_cast<clRaceStateVSWait *>(subState)->flag_2D != 0) { // +0x2D
        clRaceRacerEx *racer = reinterpret_cast<clRaceRacerEx *>(*g_racerSlot); // [0x00EC2A40]
        if (racer->flag_33A != 0) {                     // +0x33A
            manager->requestedState = RaceStateLiveWait; // +0x3C
            manager->forceRerun = 1;                   // +0x98
        }
        racer->flag_339 = 1;                           // +0x339
        if (racer->gateByte_348 == 0)                   // +0x348
            racer->flag_33A = 1;                       // +0x33A
    }

    if (g_raceGlobalB4 != nullptr &&                    // 0x00EAEEB4
        *reinterpret_cast<int32_t *>(static_cast<char *>(g_raceGlobalB4) + 0x20) == 2) {
        manager->requestedState = RaceStateStartCount; // +0x3C
        return;
    }

    switch (g_gameMode) {                              // 0x00EB8F88
    case 0:
        if (vs_gate_helper_007238F0() != 0) {           // 0x750A70
            VSObjectRelease();                         // 0x007238D0
            if (g_demoCancelBlock != nullptr)           // 0x00EAF4BC
                race_state_helper_00606B20(g_demoCancelBlock, 1.0f, 0.0f);
            manager->requestedState = RaceStateLiveWait; // +0x3C
        }
        break;
    case 1:
        if (g_qrProfileFlag != 0)                       // 0x00EB8FD8
            return;
        if (vs_gate_helper_007238F0() != 0) {           // 0x750A63 -> 0x750A70
            VSObjectRelease();                         // 0x007238D0
            if (g_demoCancelBlock != nullptr)
                race_state_helper_00606B20(g_demoCancelBlock, 1.0f, 0.0f);
            manager->requestedState = RaceStateLiveWait; // +0x3C
        }
        break;
    case 7:
        if (g_demoCancelBlock != nullptr)               // 0x750ADE
            race_state_helper_00606B20(g_demoCancelBlock, 1.0f, 0.0f);
        manager->requestedState = RaceStateTestRun;   // +0x3C
        break;
    case 9:
        if (g_demoCancelBlock != nullptr)               // 0x750AAE
            race_state_helper_00606B20(g_demoCancelBlock, 1.0f, 0.0f);
        manager->requestedState = RaceStateRace;      // +0x3C
        break;
    default:                                           // 2-6, 8
        break;
    }
}
// 0x007506E0 - Leave (slot 2): release the demo/VS objects, the two owned
// objects at +0x10/+0x14, the race-scene racer helpers, and append the
// followed-racer keys to the player's int vector at +0x588.
// @lift 007506E0
// @this ebx   (ebx = ecx at entry)
// @class clRaceStateInitialize
// @branches 18
// @indirect 5
// @extra 0x10,0x14,0x18 (reached through pointer arithmetic / a reloaded stack copy)
void clRaceStateInitialize::Leave()
{
    if (g_demoCancelBlock != nullptr &&                // 0x00EAF4BC
        static_cast<uint8_t *>(g_demoCancelBlock)[0x18] != 0) {
        void *vsObject = g_vsObject;                    // 0x00EBBB78
        g_vsObjectFlag = 0;                            // 0x00EBBB7C
        if (vsObject != nullptr) {
            reinterpret_cast<Releasable *>(vsObject)->Release(true); // vtable slot 0
            g_vsObject = nullptr;
        }
    }

    for (void **slot : {&ownedA, &ownedB}) {           // +0x10, +0x14
        if (*slot != nullptr) {
            reinterpret_cast<Releasable *>(*slot)->Release(true); // vtable slot 0
            *slot = nullptr;
        }
    }

    void *raceScene = *reinterpret_cast<void **>(raceBlock); // +0x08 -> +0x00
    initialize_helper_00625EF0(raceScene);              // 0x00625EF0
    race_rank_helper_00430370(
        *reinterpret_cast<void **>(reinterpret_cast<char *>(g_raceManager) + 0x4C)); // 0x00430370
    initialize_helper_006260C0(*reinterpret_cast<void **>(raceBlock)); // 0x006260C0

    IntVector *vec = reinterpret_cast<IntVector *>(
        static_cast<char *>(g_playerData) + 0x588);   // 0x00EAEE5C
    {
        // Six racers through the race scene's vtable slot 13 (+0x34).
        for (int32_t i = 0; i < 6; ++i) {
            struct SceneVtable {
                void *slots[13];
                void *(*racer)(void *self, int32_t index); // +0x34
            };
            void *scene = *reinterpret_cast<void **>(raceBlock);
            void *racer = reinterpret_cast<SceneVtable *>(
                *reinterpret_cast<void **>(scene))->racer(scene, i);
            if (racer == nullptr)
                continue;
            int32_t key = *reinterpret_cast<int32_t *>(static_cast<char *>(racer) + 0x38C);
            if (key == 0x16 || key == 0x15)
                continue;
            int32_t value = key;
            if (reinterpret_cast<char *>(&value) < reinterpret_cast<char *>(vec->end) &&
                reinterpret_cast<char *>(&value) >= reinterpret_cast<char *>(vec->begin)) {
                // the inlined STL path handles a value that aliases an element
                int32_t index = static_cast<int32_t>(
                    reinterpret_cast<int32_t *>(&value) - vec->begin);
                if (vec->end == vec->capacity)
                    VectorReserve(vec, 1);             // 0x008915C0
                if (vec->end != nullptr)
                    *vec->end = vec->begin[index];
            } else {
                if (vec->end == vec->capacity)
                    VectorReserve(vec, 1);             // 0x008915C0
                if (vec->end != nullptr)
                    *vec->end = value;
            }
            ++vec->end;                                // [player+0x58C] += 4
        }
    }

    if (subState != nullptr)                           // +0x18
        subState->Leave();                             // vtable slot 2 (+0x08)
}
// 0x007238F0 - byte predicate on the VS object [0x00EBBB78]. When +0x54 is
// clear it reports whether +0x40 == 4; otherwise it compares
// (float)(+0x58 * 420.0) against the float at +0x48 and returns 1 only when
// the scaled value is strictly below it (x87 compare: 1 iff C0 set and not
// unordered).
// @lift 007238F0
// @this none
// @branches 3
// @indirect 0
uint8_t vs_gate_helper_007238F0()
{
    clVSObjectView *vsObject = reinterpret_cast<clVSObjectView *>(g_vsObject); // 0x00EBBB78
    if (vsObject == nullptr)
        return 0;
    if (vsObject->byte_54 == 0)                         // +0x54
        return vsObject->field_40 == 4 ? 1 : 0;         // +0x40
    double scaled = static_cast<double>(vsObject->field_58) * kVSObjectScale; // +0x58 * 420.0
    return scaled < static_cast<double>(vsObject->field_48) ? 1 : 0;           // +0x48
}
// 0x007492B0 - race initialisation helper tail-called by
// clRaceStateInitialize::Init. It marks bit 5 in the gate bitmap of the eight
// racer objects held by [0x00EAEE90], then clears the race-scene task slots at
// [g_raceGlobal84]+0x38 (+0x2558..+0x257C, releasing fields +0x40 then +0x3C)
// and sets the byte at [0x00EAEE94]+0x430. The incoming self (ECX) is only a
// scratch stack slot, so the function has no receiver.
// @lift 007492B0
// @this none
// @branches 14
// @indirect 0
void initialize_helper_007492B0(void *self)
{
    (void)self;
    if (g_racerList != nullptr) {                      // 0x00EAEE90
        clRacerListSlots *slots = reinterpret_cast<clRacerListSlots *>(g_racerList);
        for (int32_t n = 0; n < 8; ++n) {
            clRacerGateView *racer = reinterpret_cast<clRacerGateView *>(slots->racers[n]);
            if (racer == nullptr)
                continue;
            uint32_t word = 5 / racer->modulus;          // +0xF0
            racer->bitmap[word] |= 1u << (5 % racer->modulus); // +0xEC
        }
    }
    if (g_raceGlobal84 != nullptr) {                    // 0x00EAEE84
        clRaceSceneTasks *tasks = *reinterpret_cast<clRaceSceneTasks **>(
            static_cast<char *>(g_raceGlobal84) + 0x38);
        tasks->flag_265E = 1;                           // +0x265E
        *reinterpret_cast<int32_t *>(reinterpret_cast<char *>(g_gameRoot) + 0x450C) = 0; // 0x00EAD0B0
        for (int32_t i = 0; i < 5; ++i) {
            clRaceSceneTaskEntry *entry = tasks->slotsA[i]; // +0x2558
            if (entry != nullptr && entry->field_40 != nullptr) { // +0x40
                helper_005E5CB0(entry->field_40);       // 0x005E5CB0
                entry->field_40 = nullptr;
            }
        }
        for (int32_t i = 0; i < 5; ++i) {
            clRaceSceneTaskEntry *entry = tasks->slotsB[i]; // +0x256C
            if (entry != nullptr && entry->field_3C != nullptr) { // +0x3C
                helper_005E5CB0(entry->field_3C);       // 0x005E5CB0
                entry->field_3C = nullptr;
            }
        }
    }
    if (g_raceGlobal94 != nullptr)                     // 0x00EAEE94
        static_cast<uint8_t *>(g_raceGlobal94)[0x430] = 1;
}
// 0x006260C0 - mark bit 8 in the gate bitmap of the eight racer objects held
// by the racer list (receiver in EAX). Same shape as the first loop of
// 0x007492B0, which marks bit 5.
// @lift 006260C0
// @this eax   (the racer-list object)
// @class clRacerList
// @branches 5
// @indirect 0
void initialize_helper_006260C0(void *racerList)
{
    char *slots = static_cast<char *>(racerList) + 0x04; // racer pointers +0x04..+0x24
    for (int32_t n = 0; n < 8; ++n) {
        clRacerGateView *racer = reinterpret_cast<clRacerGateView *>(
            reinterpret_cast<void **>(slots)[n]);
        if (racer == nullptr)
            continue;
        uint32_t word = 8 / racer->modulus;             // +0xF0
        racer->bitmap[word] |= 1u << (8 % racer->modulus); // +0xEC
    }
}
}
