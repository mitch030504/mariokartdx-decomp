// ---------------------------------------------------------------------------
// clRaceStateLiveWait.cpp - race state 3 (live wait), 0x410-byte object.
// RTTI clRaceStateLiveWait, vtable 0x009F4330 (from the PE):
//   [0] 0x00754D80 (interface deleting dtor)  [1] 0x00750F20 (Init)
//   [2] 0x007510C0 (Leave)                    [3] 0x00751140 (Update)
//   [4] 0x00625D90 (empty)
// The ctor 0x00750DE0 is not in the vtable.
// ---------------------------------------------------------------------------
#include "clRaceStateCommon.h"
#include "clRaceManager.h"
namespace mkdx {
// 0x00750DE0 - constructor. Original ABI: object in ESI (set by the caller
// after the allocation), owner in EAX, state id in ECX.
// @lift 00750DE0
// @this esi
// @class clRaceStateLiveWait
// @branches 0
// @indirect 0
// @extra 0x10,0x18,0x1C0,0x368,0x36C,0x370,0x374,0x378,0x37C,0x380,0x384,0x388,0x38C,0x390,0x394,0x398,0x39C,0x3A0,0x3A4,0x3A8,0x3AC,0x3B0,0x3B4,0x3B8,0x3C0,0x3C4,0x3CC,0x3D0,0x3D4,0x3D8,0x3DC,0x3E0,0x3E4,0x3E8,0x3EC,0x3F0,0x3F4,0x3F8,0x3FC,0x400,0x404,0x408 (float stores through wrf32, not matched by the integer access regex)
clRaceStateLiveWait::clRaceStateLiveWait(clRaceManager *owner, int32_t id)
{
    this->owner = owner;                               // +0x04
    field_010 = 0.0f;                                  // +0x10
    stateId = id;                                      // +0x0C
    raceBlock = reinterpret_cast<char *>(owner) + 0x48; // +0x08
    // vtable store 0x009F4330 - not modelled
    flag_14 = 0;                                       // +0x14
    CameraParamsInit(&subobj_018);                      // 0x008314E0, +0x18
    CameraParamsInit(&subobj_1C0);                      // 0x008314E0, +0x1C0
    field_368 = 0.0f;                                  // +0x368
    field_36C = 0.0f;                                  // +0x36C
    field_370 = 0.0f;                                  // +0x370
    field_374 = 0.0f;                                  // +0x374
    field_378 = 0.0f;                                  // +0x378
    field_37C = 0.0f;                                  // +0x37C
    field_380 = 0.0f;                                  // +0x380
    field_384 = 0.0f;                                  // +0x384
    field_388 = 0.0f;                                  // +0x388
    field_38C = 0.0f;                                  // +0x38C
    field_390 = 0.0f;                                  // +0x390
    field_394 = 0.0f;                                  // +0x394
    field_398 = 0.0f;                                  // +0x398
    field_39C = 0.0f;                                  // +0x39C
    field_3A0 = 0.0f;                                  // +0x3A0
    field_3A4 = 0.0f;                                  // +0x3A4
    *reinterpret_cast<uint32_t *>(&flag_3BC) = 0;    // +0x3BC (dword store)
    matrixOverride = nullptr;                          // +0x3C8
    field_3A8 = kLiveWaitInitValue;                    // +0x3A8 = 5.0f
    field_3AC = 0.0f;                                  // +0x3AC
    field_3B0 = 0.0f;                                  // +0x3B0
    field_3B4 = 0.0f;                                  // +0x3B4
    field_3B8 = 0.0f;                                  // +0x3B8
    field_3C0 = 0.0f;                                  // +0x3C0
    field_3C4 = 1.0f;                                  // +0x3C4
    field_408 = 0.0f;                                  // +0x408
    field_404 = 0.0f;                                  // +0x404
    field_400 = 0.0f;                                  // +0x400
    field_3FC = 0.0f;                                  // +0x3FC
    field_3F8 = 0.0f;                                  // +0x3F8
    field_3F4 = 0.0f;                                  // +0x3F4
    field_3F0 = 0.0f;                                  // +0x3F0
    field_3EC = 0.0f;                                  // +0x3EC
    field_3E8 = 0.0f;                                  // +0x3E8
    field_3E4 = 0.0f;                                  // +0x3E4
    field_3E0 = 0.0f;                                  // +0x3E0
    field_3DC = 0.0f;                                  // +0x3DC
    field_3D8 = 0.0f;                                  // +0x3D8
    field_3D4 = 0.0f;                                  // +0x3D4
    field_3D0 = 0.0f;                                  // +0x3D0
    field_3CC = 0.0f;                                  // +0x3CC
    flag_40C = 0;                                      // +0x40C
}
// 0x00750F20 - Init (slot 1): reset the racer's start flags, post the course
// setup, stop the demo BGM, reset the camera accumulators, and create the
// sub block at [0x00EAEF44] when the +0x40C gate is set (then update the
// camera), otherwise latch +0x3BC.
// @lift 00750F20
// @this edi   (edi = ecx at entry)
// @class clRaceStateLiveWait
// @branches 13
// @indirect 1
// @extra 0x3CC,0x3D0,0x3D4,0x3D8,0x3DC,0x3E0,0x3E4,0x3E8,0x3EC,0x3F0,0x3F4,0x3F8,0x3FC,0x400,0x404,0x408 (float stores through wrf32, not matched by the integer access regex)
void clRaceStateLiveWait::Init()
{
    if (g_racerSlot != nullptr) {                       // 0x00EC2A40
        clRaceRacerEx *racer = reinterpret_cast<clRaceRacerEx *>(*g_racerSlot);
        racer->flag_333 = 0;                            // +0x333
        if (racer->gateByte_348 == 0)                   // +0x348
            racer->flag_334 = 0;                        // +0x334
        racer->flag_335 = 0;                            // +0x335
        if (racer->gateByte_348 == 0)
            racer->flag_336 = 0;                        // +0x336
        racer->flag_337 = 0;                            // +0x337
        if (racer->gateByte_348 == 0)
            racer->flag_338 = 0;                        // +0x338
        if (g_gameMode != 3 && g_gameMode != 8)         // 0x00EB8F88
            racer->flag_37D = 0;                        // +0x37D
        else
            racer->flag_37D = 1;                        // +0x37D
    }
    if (g_raceGlobalA38 != nullptr)                     // 0x00EC2A38
        helper_004888A0(g_raceGlobalA38, g_courseId, g_mirrorFlag); // 0x004888A0
    if (g_demoCancelBlock != nullptr &&                 // 0x00EAF4BC
        static_cast<uint8_t *>(g_demoCancelBlock)[0x18] != 0)
        race_state_helper_00606B20(g_demoCancelBlock, kBgmFadeArg, 0.0f); // 0x00606B20

    field_404 = 0.0f;                                  // +0x404
    field_400 = 0.0f;                                  // +0x400
    field_3FC = 0.0f;                                  // +0x3FC
    field_3F8 = 0.0f;                                  // +0x3F8
    field_3F0 = 0.0f;                                  // +0x3F0
    field_3EC = 0.0f;                                  // +0x3EC
    field_3E8 = 0.0f;                                  // +0x3E8
    field_3E4 = 0.0f;                                  // +0x3E4
    field_3DC = 0.0f;                                  // +0x3DC
    field_3D8 = 0.0f;                                  // +0x3D8
    field_3D4 = 0.0f;                                  // +0x3D4
    field_3D0 = 0.0f;                                  // +0x3D0
    field_408 = 1.0f;                                  // +0x408
    field_3F4 = 1.0f;                                  // +0x3F4
    field_3E0 = 1.0f;                                  // +0x3E0
    field_3CC = 1.0f;                                  // +0x3CC

    if (g_gameMode == 6 || g_gameMode == 4)             // 0x00EB8F88
        flag_40C = 1;                                  // +0x40C
    if (flag_40C != 0) {
        if (g_raceGlobalEF44 == nullptr) {               // 0x00EAEF44
            clLiveWaitSubBlock *block = reinterpret_cast<clLiveWaitSubBlock *>(
                ::operator new(0x74, std::nothrow));
            if (block != nullptr) {
                block->field_04 = 0;                   // +0x04
                block->field_08 = 0;                   // +0x08
                block->field_0C = 0;                   // +0x0C
                block->field_10 = 0;                   // +0x10
                block->field_14 = 0;                   // +0x14
                block->field_1C = 0;                   // +0x1C
                block->field_20 = 0.0f;                // +0x20
                block->field_24 = 0.0f;                // +0x24
                block->field_28 = 0.0f;                // +0x28
                block->field_2C = 0.0f;                // +0x2C
                block->field_30 = 0.0f;                // +0x30
                block->field_34 = 0.0f;                // +0x34
                block->vtable = reinterpret_cast<void *>(0x009F4324);
            }
            g_raceGlobalEF44 = block;
        }
        // slot 0 of the 0x009F4324 vtable, argument 0x009A03CC
        void **vtable = *reinterpret_cast<void ***>(g_raceGlobalEF44);
        reinterpret_cast<void (*)(void *, void *)>(vtable[0])(
            g_raceGlobalEF44, reinterpret_cast<void *>(0x009A03CC));
        UpdateCamera();                                // 0x00751270
    } else {
        flag_3BC = 1;                                  // +0x3BC
    }
}
// 0x007510C0 - Leave (slot 2): raise the racer start flags and release the
// attract-loader's pending camera objects.
// @lift 007510C0
// @this none
// @branches 5
// @indirect 0
void clRaceStateLiveWait::Leave()
{
    clRaceRacerEx *racer = reinterpret_cast<clRaceRacerEx *>(*g_racerSlot); // 0x00EC2A40
    racer->flag_333 = 1;                               // +0x333
    if (racer->gateByte_348 == 0)                       // +0x348
        racer->flag_334 = 1;                           // +0x334

    if (g_attractLoader != nullptr &&                   // 0x00EAF4B0
        *reinterpret_cast<int32_t *>(static_cast<char *>(g_attractLoader) + 0xEEC) != 0) {
        char *loader = static_cast<char *>(g_attractLoader);
        *reinterpret_cast<int32_t *>(loader + 0xEEC) = 0;
        *reinterpret_cast<void **>(loader + 0xEE8) = loader;
        if (*reinterpret_cast<int32_t *>(loader + 0xEFC) == 0 &&
            0.0f < *reinterpret_cast<float *>(loader + 0xEF0))
            *reinterpret_cast<void **>(loader + 0xEE8) = loader + 0xD40;
        if (*reinterpret_cast<uint8_t *>(loader + 0xF00) != 0)
            *reinterpret_cast<void **>(loader + 0xEE8) = loader + 0x9F0;
        helper_008324F0(g_attractLoader);               // 0x008324F0
    }
}
// 0x00751140 - Update (slot 3): camera pose while +0x40C is set, then the
// start check and timer; when the timer reports done and the start check
// returned true, request race state 5.
// @lift 00751140
// @this edi   (edi = ecx at entry)
// @class clRaceStateLiveWait
// @branches 3
// @indirect 0
// @delegated 0x3C (owner->requestedState: edi is reloaded with the manager at 0x00751178)
void clRaceStateLiveWait::Update(float deltaTime)
{
    if (flag_40C != 0)                                 // +0x40C
        UpdateCameraPose(deltaTime);                   // 0x00751880
    uint8_t started = CheckStart();                     // 0x00751190
    uint8_t timerDone = AdvanceStartTimer(deltaTime);   // 0x00751D40
    if (timerDone == 0 && started != 0) {
        clRaceManager *manager = reinterpret_cast<clRaceManager *>(owner); // +0x04
        manager->requestedState = RaceStateRace;        // +0x3C = 5
    }
}
// 0x00751190 - start check: returns the +0x14 latch (1 once armed). When the
// auto-kart flag is set it returns 1 immediately; otherwise it arms the racer
// flags, walks the race scene racers and marks bit 8 in their gate bitmaps.
// @lift 00751190
// @this edi   (edi = ecx at entry)
// @class clRaceStateLiveWait
// @branches 11
// @indirect 1
uint8_t clRaceStateLiveWait::CheckStart()
{
    if (g_autoKartMode != 0)                            // 0x00EB90A8
        return 1;
    if (flag_3BC == 0)                                 // +0x3BC
        return flag_14;                               // +0x14
    if (flag_14 != 0)                                  // +0x14
        return flag_14;
    if (g_demoCancelBlock != nullptr &&                 // 0x00EAF4BC
        static_cast<uint8_t *>(g_demoCancelBlock)[0x18] != 0 &&
        static_cast<uint8_t *>(g_demoCancelBlock)[0x1A] == 0)
        return flag_14;                               // +0x14
    if (g_racerSlot != nullptr) {                       // 0x00EC2A40
        clRaceRacerEx *racer = reinterpret_cast<clRaceRacerEx *>(*g_racerSlot);
        racer->flag_33B = 1;                            // +0x33B
        if (racer->gateByte_348 == 0)                   // +0x348
            racer->flag_33C = 1;                        // +0x33C
        if (racer->flag_33C == 0)                       // +0x33C
            return 0;
    }
    flag_14 = 1;                                       // +0x14
    void *scene = *reinterpret_cast<void **>(raceBlock); // +0x08 -> +0x00
    int32_t count = reinterpret_cast<clRacerListTail *>(scene)->count; // +0x78
    for (int32_t i = 0; i < count; ++i) {
        void *racer = reinterpret_cast<clRacerList *>(scene)->GetRacer(i); // vtable +0x18
        if (racer != nullptr) {
            helper_00672AD0(racer);                     // 0x00672AD0
            helper_0065FEA0(racer, 1);                  // 0x0065FEA0
        }
    }
    initialize_helper_006260C0(scene);                  // 0x006260C0
    return flag_14;                                    // +0x14
}
// 0x00751D40 - start timer: accumulates deltaTime at +0x10 and arms the racer
// (+0x333/+0x334) when the limit passes. With [0x00EC2A3C] set the limit is
// 6.0 s ("[0x00992264]" is 6.0f); without it 180.0 ("[0x00A17AC0]" is 180.0).
// Returns 0 only when racer +0x334 is set and +0x3BC is set.
// @lift 00751D40
// @this edi   (edi = ecx at entry)
// @class clRaceStateLiveWait
// @branches 10
// @indirect 0
// @extra 0x10 (float accesses through rdf32/wrf32, not matched by the integer access regex)
uint8_t clRaceStateLiveWait::AdvanceStartTimer(float deltaTime)
{
    clRaceRacerEx *racer = reinterpret_cast<clRaceRacerEx *>(*g_racerSlot); // 0x00EC2A40
    if (racer->flag_334 != 0)                           // +0x334
        return flag_3BC == 0 ? 1 : 0;                   // +0x3BC
    if (g_raceGlobalA3C != nullptr) {                    // 0x00EC2A3C
        char *g = static_cast<char *>(g_raceGlobalA3C);
        if (helper_00495160(g) != 0 &&                   // 0x00495160
            *reinterpret_cast<int32_t *>(g + 0x14B4) != 0x7FFF &&
            *reinterpret_cast<int32_t *>(g + 0x14B8) == -1) {
            field_010 += deltaTime;                     // +0x10
            if (field_010 > kStartTimerThreshold) {     // 0x00992264 = 6.0
                if (flag_3BC != 0)                      // +0x3BC
                    helper_007164D0();                 // 0x007164D0
            }
            return 1;
        }
        field_010 = 0.0f;                              // +0x10
        return 1;
    }
    field_010 += deltaTime;                             // +0x10
    if (field_010 > kStartTimerLimit) {                  // 0x00A17AC0 = 180.0
        if (flag_3BC != 0) {                            // +0x3BC
            if (racer->gateByte_348 == 0)                // +0x348
                racer->flag_334 = 1;                    // +0x334
            racer->flag_333 = 1;                        // +0x333
        }
    }
    return 1;
}
// 0x007164D0 - arm the racer's start flags: +0x333 = 1 and, when the gate
// byte +0x348 is clear, +0x334 = 1. The racer slot cell arrives in EAX.
// @lift 007164D0
// @this eax   (the slot cell; [eax] is the racer)
// @class clRaceRacerEx
// @branches 1
// @indirect 0
void live_wait_arm_334_007164D0(void **racerSlot)
{
    clRaceRacerEx *racer = reinterpret_cast<clRaceRacerEx *>(*racerSlot);
    racer->flag_333 = 1;                                // +0x333
    if (racer->gateByte_348 == 0)                       // +0x348
        racer->flag_334 = 1;                            // +0x334
}
// 0x007164F0 - same as 0x007164D0 for +0x337/+0x338.
// @lift 007164F0
// @this eax   (the slot cell; [eax] is the racer)
// @class clRaceRacerEx
// @branches 1
// @indirect 0
void live_wait_arm_338_007164F0(void **racerSlot)
{
    clRaceRacerEx *racer = reinterpret_cast<clRaceRacerEx *>(*racerSlot);
    racer->flag_337 = 1;                                // +0x337
    if (racer->gateByte_348 == 0)                       // +0x348
        racer->flag_338 = 1;                            // +0x338
}
// 0x00672AD0 - racer item hook: notify the item object at racer+0xC40 with
// code 0x83, then with the float 1.0. Racer in ESI.
// @lift 00672AD0
// @this esi
// @class clRacerItemView
// @branches 0
// @indirect 0
void helper_00672AD0(void *racerObject)
{
    clRacerItemView *racer = reinterpret_cast<clRacerItemView *>(racerObject);
    helper_006CF590(racer->itemObject, 0x83);           // 0x006CF590
    helper_006CE820(racer->itemObject, 1.0f);           // 0x006CE820
}
// 0x00832450 - vector helper: out in EAX, source vector in ECX. Computes the
// 3-component difference (out, a, a+3) and discards the float returned by
// 0x0040FA40. Returns out.
// @lift 00832450
// @this none
// @branches 0
// @indirect 0
void helper_00832450(float *out, float *a)
{
    Vec3Subtract(out, a, a + 3);                        // 0x00410140
    (void)helper_0040FA40();                           // 0x0040FA40 (ST0 popped)
}
// 0x00412150 - copy 0x1C-byte entries: destination in EAX, source in ECX,
// end pointer in ESI. The loop copies one entry, advances both pointers by
// 0x1C and repeats while the next source entry != end.
// @lift 00412150
// @this none
// @branches 2
// @indirect 0
void *live_wait_copy_entries_00412150(void *dst, const void *src, const void *end)
{
    RaceEntry1C *d = reinterpret_cast<RaceEntry1C *>(dst);
    const RaceEntry1C *s = reinterpret_cast<const RaceEntry1C *>(src);
    const RaceEntry1C *e = reinterpret_cast<const RaceEntry1C *>(end);
    while (s != e) {
        *d = *s;
        ++s;
        ++d;
    }
    return d;   // final dst, returned in EAX
}
// 0x007BD000 - copy the camera parameter floats to the game-root demo block
// ([0x00EAD0B0]) and clear +0x3D4. Receiver in EAX.
// @lift 007BD000
// @this eax
// @class clRaceStateLiveWait
// @branches 0
// @indirect 0
// @extra 0x370,0x374,0x378,0x37C,0x380,0x384,0x388 (float loads through rdf32)
void clRaceStateLiveWait::PublishCameraParams()
{
    char *root = reinterpret_cast<char *>(g_gameRoot);  // 0x00EAD0B0
    *reinterpret_cast<float *>(root + 0x5F58) = field_370; // +0x370
    *reinterpret_cast<float *>(root + 0x5F5C) = field_374; // +0x374
    *reinterpret_cast<float *>(root + 0x5F60) = field_378; // +0x378
    *reinterpret_cast<float *>(root + 0x5F64) = field_37C; // +0x37C
    *reinterpret_cast<float *>(root + 0x5F68) = field_380; // +0x380
    *reinterpret_cast<float *>(root + 0x5F6C) = field_384; // +0x384
    *reinterpret_cast<float *>(root + 0x5EFC) = field_388; // +0x388
    *reinterpret_cast<uint32_t *>(root + 0x5F00) = field_38C; // +0x38C
    *reinterpret_cast<uint32_t *>(root + 0x5F04) = field_390; // +0x390
    *reinterpret_cast<uint32_t *>(root + 0x5F08) = field_394; // +0x394
    *reinterpret_cast<uint32_t *>(root + 0x5F0C) = field_398; // +0x398
    field_3D4 = 0;                                     // +0x3D4
}
}
