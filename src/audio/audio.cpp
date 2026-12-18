// ---------------------------------------------------------------------------
// audio.cpp - family "audio", part 1: the 0x00486xxx/0x004B6xxx clusters
//
// Reconstructed from the lifted bodies in games/mariokartdx/generated
// (extract under ../lift/<VA>.c). Every function carries `// @lift <VA>`;
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/audio/audio.h"
#include <cstring>
namespace mkdx {
// Element ctors/dtors passed as immediates to the guest array helpers.
void HPlayerConstruct(void *p) { new (p) nus3::HPlayer; }   // 0x004862C0
void HPlayerDestroy(void *p) { static_cast<nus3::HPlayer *>(p)->~HPlayer(); } // 0x004863D0
void HToneConstruct(void *p) { new (p) nus3::HTone; }      // 0x00486430
void CHandleDestroy(void *p) { static_cast<nus3::CHandle *>(p)->~CHandle(); } // 0x00486450
// ===========================================================================
// nus3 handle helpers
// ===========================================================================
// ===========================================================================
// clMenuSound
// ===========================================================================
// ===========================================================================
// nusound: mixer bootstrap
// ===========================================================================
// ===========================================================================
// clCarSoundManager - vtable 0x009B3710, one slot (scalar deleting dtor)
// ===========================================================================
// 0x004860E0 - constructor. The object is pushed by the caller and returned in
// EAX (`ret 4`), which is why this is written as a normal constructor.
// Builds the six 0xF8-byte player slots, the four-tone handle pool, the
// embedded tone handle and the sound matrix, then warms up every player.
// @lift 004860E0
// @this edi   (edi = [ebp+8]: the object arrives on the stack)
// @class clCarSoundManager
// @branches 5
// @indirect 0
// @extra 0x4,0x608 (array bases passed by lea), 0x5EC,0x5F0,0x5F4,0x5F8 (wrf32 float stores are not rd/wr32 accesses)
clCarSoundManager::clCarSoundManager()
{
    vtable = 0x009B3710;                        // clCarSoundManager vtable

    // 0x008C6920: construct six nus3::HPlayer elements at +0x04.
    __ArrayConstruct(carSoundSlots, sizeof(nus3::HPlayer), 6,
                     HPlayerConstruct, HPlayerDestroy);

    soundParam0 = 0.0f;                         // +0x5EC..+0x5F8
    soundParam1 = 0.0f;
    soundParam2 = 0.0f;
    soundParam3 = 0.0f;
    slotSoundId0 = 0;                           // +0x5D4..+0x5E8
    slotSoundId1 = 0;
    slotSoundId2 = 0;
    slotSoundId3 = 0;
    slotSoundId4 = 0;
    slotSoundId5 = 0;
    soundFlag0 = 0;                             // +0x5FC
    soundFlag1 = 0;                             // +0x600
    soundHandle = nullptr;                      // +0x604

    // 0x008C6920: construct four nus3::HTone handles at +0x608.
    __ArrayConstruct(handlePool, sizeof(nus3::HTone), 4,
                     HToneConstruct, CHandleDestroy);

    // Embedded nus3::CHandle at +0x658.
    handleVtable = 0x009B3708;                  // nus3::CHandle live vtable
    handleObject = nullptr;
    handleGeneration = 0;
    handleId = 0x876500;                        // invalid-handle sentinel
    handleFlags = 0;

    // The matrix rows are initialised by InitHandles below; the ctor only
    // clears row 0 and the tail words.
    soundMatrix00 = 0;                          // +0x66C..+0x678
    soundMatrix01 = 0;
    soundMatrix02 = 0;
    soundMatrix03 = 0;
    soundTailAC = 0;                            // +0x6AC
    soundTailB0 = 0;                            // +0x6B0
    soundTailB4 = 0x01010000;                    // +0x6B4
    soundTailB8 = 0;                            // +0x6B8

    // Warm up every player slot: clear the per-slot field at +0xCC and, when
    // the sound system is enabled, attach the shared resource handle.
    for (int i = 0; i < 6; ++i) {
        nus3::HPlayer *player = &carSoundSlots[i];
        player->field0CC = 0;
        if (g_soundReadyB == 0 && g_soundReadyA != 0) {
            void *resource = nullptr;
            if (QuerySoundResource(&resource, g_soundResourceTable) == 0)
                player->assign(resource);          // nus3::CHandle::assign
        }
        player->soundFlag = 1;                  // +0x28
        player->soundState = 1;                 // +0x30
    }

    InitHandles();                              // 0x00486600, edx = this
}
// 0x00486290 - MSVC scalar deleting destructor (vtable slot 0).
// @lift 00486290
// @this esi
// @class clCarSoundManager
// @branches 1
// @indirect 1
clCarSoundManager *clCarSoundManager::Release(bool deleteThis)
{
    this->~clCarSoundManager();
    if (deleteThis & 1) {
        --g_liveBlockCount;
        operator_free(this);                    // [0x00943480]
    }
    return this;
}
// 0x004864F0 - destructor body: tears the players down, then the tone handles.
// @lift 004864F0
// @this ebx
// @class clCarSoundManager
// @branches 6
// @indirect 0
// @extra 0x4,0x608 (array bases passed by lea to the unwind helper)
clCarSoundManager::~clCarSoundManager()
{
    vtable = 0x009B3710;
    ReleaseHandles();                           // 0x004866F0, edx = this

    // Release the per-player sound request and mark the slot idle.
    for (int i = 0; i < 6; ++i) {
        nus3::HPlayer *player = &carSoundSlots[i];
        ReleaseSoundRequest(player);            // 0x008EFCB0
        if (player->soundState == 1)            // +0x30
            player->soundState = 2;
        player->soundFlag = 0;                  // +0x28
    }

    // Embedded CHandle at +0x658: release the target then forget it.
    void *object = handleObject;                // +0x65C
    handleVtable = 0x009B3700;                  // back to the base vtable
    if (object != nullptr) {
        if (g_handleRefcountGate != 0 &&
            handleGeneration == g_handleTypeId) {   // +0x660
            uint32_t *refcount = reinterpret_cast<uint32_t *>(
                static_cast<char *>(object) + 0x1C);
            if (*refcount != 0)
                --*refcount;
        }
    }
    handleObject = nullptr;
    handleFlags = 0;                           // +0x668

    __ArrayUnwind(handlePool, sizeof(nus3::HTone), 4, CHandleDestroy);
    __ArrayUnwind(carSoundSlots, sizeof(nus3::HPlayer), 6, HPlayerDestroy);
}
// ===========================================================================
// nus3 handle classes
// ===========================================================================
// 0x004862C0 - nus3::HPlayer constructor (this in ECX, returned in EAX).
// @lift 004862C0
// @this esi   (esi = ecx at entry)
// @class HPlayer
// @branches 0
// @indirect 0
// @extra 0x34 (array base passed by lea), 0x9C,0xA0,0xA4,0xA8,0xB4,0xB8,0xBC,0xC0,0xC4,0xC8 (wrf32 float stores are not rd/wr32 accesses)
nus3::HPlayer::HPlayer()
{
    vtable = 0x009B3B00;                        // nus3::HPlayer vtable
    target = nullptr;                          // +0x04
    targetType = 0;                            // +0x08
    magic = 0x876500;                          // +0x0C
    valid = 0;                                 // +0x10

    toneVtable = 0x009B3708;                    // +0x14 embedded tone handle
    toneTarget = nullptr;                      // +0x18
    toneTargetType = 0;                        // +0x1C
    toneMagic = 0x876500;                      // +0x20
    toneValid = 0;                             // +0x24

    soundFlag = 0;                             // +0x28
    soundId = -1;                              // +0x2C
    soundState = 0;                            // +0x30

    // 0x008C6920: four CHandle elements at +0x34.
    __ArrayConstruct(handleArray34, sizeof(CHandle), 4,
                     HToneConstruct, CHandleDestroy);

    soundParam84 = 0;                          // +0x84
    soundParam88 = 0;
    soundParam8C = 0;
    soundParam90 = 0;
    soundParam94 = 0;
    soundParam98 = 0;
    soundFloat9C = 0.0f;                        // +0x9C..+0xA8
    soundFloatA0 = 0.0f;
    soundFloatA4 = 0.0f;
    soundFloatA8 = 0.0f;
    soundParamAC = 0;                          // +0xAC
    soundParamB0 = 0;                          // +0xB0
    vecB4x = 0.0f;                              // +0xB4..+0xC8
    vecB4y = 0.0f;
    vecB4z = 0.0f;
    vecC0x = 0.0f;
    vecC0y = 0.0f;
    vecC0z = 0.0f;
}
// 0x004863D0 - nus3::HPlayer array-element destructor.
// @lift 004863D0
// @this esi
// @class HPlayer
// @branches 0
// @indirect 0
// @extra 0x34 (array base passed by lea to the unwind helper)
nus3::HPlayer::~HPlayer()
{
    __ArrayUnwind(handleArray34, sizeof(CHandle), 4, CHandleDestroy);
    DestroyToneHandles(this);                   // 0x004B6540
}
// 0x00486430 - nus3::HTone constructor (inlined into the array helper).
// @lift 00486430
// @this eax   (eax = ecx at entry)
// @class HTone
// @branches 0
// @indirect 0
nus3::HTone::HTone()
{
    vtable = 0x009B3708;
    target = nullptr;
    targetType = 0;
    magic = 0x876500;
    valid = 0;
}
// 0x00486450 - nus3::CHandle destructor (non-deleting).
// @lift 00486450
// @this none  (this arrives in ECX but is only used through the state words)
// @class CHandle
// @branches 4
// @indirect 0
nus3::CHandle::~CHandle()
{
    void *object = target;                      // +0x04
    vtable = 0x009B3700;
    if (object != nullptr && g_handleRefcountGate != 0 &&
        targetType == g_handleTypeId) {         // +0x08
        uint32_t *refcount = reinterpret_cast<uint32_t *>(
            static_cast<char *>(object) + 0x1C);
        if (*refcount != 0)
            --*refcount;
    }
    target = nullptr;
    valid = 0;                                  // +0x10
}
// 0x00486490 - nus3::CHandle deleting destructor (vtable slot 0).
// @lift 00486490
// @this esi   (esi = ecx at entry)
// @class CHandle
// @branches 5
// @indirect 1
nus3::CHandle *nus3::CHandle::Release(bool deleteThis)
{
    void *object = target;                      // +0x04
    vtable = 0x009B3700;
    if (object != nullptr && g_handleRefcountGate != 0 &&
        targetType == g_handleTypeId) {         // +0x08
        uint32_t *refcount = reinterpret_cast<uint32_t *>(
            static_cast<char *>(object) + 0x1C);
        if (*refcount > 0)
            --*refcount;
    }
    target = nullptr;
    valid = 0;                                  // +0x10
    if (deleteThis & 1) {
        --g_liveBlockCount;
        operator_free(this);                    // [0x00943480]
    }
    return this;
}
// ===========================================================================
// Sound curve / fade helpers
// ===========================================================================
// 0x00487860 - (re)start one fade unit: latch the previous ttl as the fade
// rate, apply the new level/volume/pan, then move the ramp by one 0.2 step
// towards its bound and tick the countdown. 16 bytes of arguments.
// @lift 00487860
// @this ecx
// @class SoundFadeUnit
// @branches 6
// @indirect 0
// @extra 0x18,0x1C,0x20,0x24 (wrf32 float stores are not rd/wr32 accesses)
void SoundFadeStart(SoundFadeUnit *unit, float delta, float level,
                    float volume, float pan)
{
    uint32_t previousTtl = unit->ttl;                 // +0x14
    unit->level = level;                             // +0x1C
    unit->fadeRate = -static_cast<int32_t>(previousTtl); // +0x28
    unit->volume = volume;                           // +0x20
    unit->ttl = 0;                                   // +0x14
    unit->pan = pan;                                 // +0x24
    if (unit->fadeRate != 0)
        unit->state = 5;                             // +0x2C

    if (delta < 0.5f && unit->state == 0) {           // ramp up
        unit->ramp += 0.2f;                          // +0x18 (double at 0x00A17880)
        if (unit->ramp > 1.0f)
            unit->ramp = 1.0f;
    } else {                                         // ramp down
        unit->ramp -= 0.2f;
        if (unit->ramp < 0.0f)
            unit->ramp = 0.0f;
    }
    if (unit->state > 0)                             // +0x2C
        --unit->state;
}
// 0x00487AC0 - sample a piecewise-linear curve of {x, y} float pairs.
// ABI: table in ESI, count in EDX, x on the stack; the result is in ST0.
// @lift 00487AC0
// @this none
// @branches 5
// @indirect 0
float CurveSample(const CurvePoint *points, int count, float x)
{
    const int last = count - 1;
    if (x <= points[0].x)
        return points[0].y;
    if (x >= points[last].x)
        return points[last].y;

    int i = 0;
    while (points[i + 1].x < x)
        ++i;

    // Linear interpolation inside [i, i+1].
    return points[i].y + (x - points[i].x) *
           (points[i + 1].y - points[i].y) / (points[i + 1].x - points[i].x);
}
// 0x00487900 - evaluate one record of the sound curve table. Returns a bool
// in AL; ret 0x14 (five arguments: index, table, flag out, three float outs).
// @lift 00487900
// @this none
// @branches 21
// @indirect 0
bool SoundCurveEval(int index, SoundCurveTable *table, int *outFlag,
                    float *out0, float *out1, float *out2)
{
    if (index < 0 || index >= table->count)
        return false;

    SoundCurveRecord *record = &table->records[index];
    *outFlag = 2;

    // Decide whether the record is active; the selector is a 13-entry jump
    // table at 0x00487A88 read from the PE.
    bool active;
    switch (record->mode) {                          // +0x0C
    case 0:
        active = true;
        break;
    case 1:
        active = 0.0f < table->field18;
        break;
    case 2:
        active = 0.0f >= table->field18;
        break;
    case 3:
        active = 0.5f <= table->field1C;
        break;
    case 4:
        active = table->field28 > 0;
        break;
    case 5:
        active = table->field28 < 0;
        break;
    default:                                          // 6..12
        active = record->mode - 5 == table->field14;
        break;
    }

    // Track the per-index active bit; report a change through outFlag.
    uint32_t bit = 1u << index;
    bool wasActive = (table->mask10 & bit) != 0;
    if (wasActive != active) {
        if (active) {
            *outFlag = 0;
            table->mask10 |= bit;
        } else {
            *outFlag = 1;
            table->mask10 &= ~bit;
        }
    }

    if (!active) {
        *out0 = 0.0f;
        *out1 = -99.0f;                              // silence floor (literal 0x0099B624)
        *out2 = 1.0f;
        return true;
    }

    // Input value of the three curve samples.
    float value = 0.0f;
    if (record->source == 0)                          // +0x10
        value = table->field24;
    else if (record->source == 1)
        value = table->field20;

    *out0 = CurveSample(&table->points[record->field14], record->field18, value);
    *out1 = CurveSample(&table->points[record->field1C], record->field20, value);
    *out2 = CurveSample(&table->points[record->field24], record->field28, value);

    if (record->mode == 1) {
        // Logarithmic volume floor added to the middle output.
        *out1 += 20.0f * PowerOfTen(table->field18);
    }
    return true;
}
// ===========================================================================
// clCourseSoundManager - vtable 0x009B3874
// ===========================================================================
// 0x00487B70 - constructor. Object pushed by the caller, returned in EAX
// (`ret 4`). Builds the four embedded HBus handles, the four name strings and
// the draw-layer tail.
// @lift 00487B70
// @this ebx   (ebx = [ebp+8]: the object arrives on the stack)
// @class clCourseSoundManager
// @branches 0
// @indirect 0
// @extra 0x7C (string array base passed by lea), 0x140,0x144,0x148 (tail vector fields reached through lea esi)
clCourseSoundManager::clCourseSoundManager()
{
    vtable = 0x009B3874;                       // clCourseSoundManager vtable
    field04 = 0;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field14 = 0x16;                            // 22
    field18 = 6;
    field1C = 0;
    field20 = 0;
    field24 = 0;

    // Four embedded nus3::HBus handles (0x14 bytes each), alternating between
    // the two HBus vtables.
    bus0Vtable = 0x009B3864;                   // +0x28
    bus0Target = 0;                     // +0x2C
    bus0Type = 0;                       // +0x30
    bus0Magic = 0x876500;                      // +0x34
    bus0Valid = 0;                            // +0x38
    bus1Vtable = 0x009B386C;                   // +0x3C
    bus1Target = 0;                     // +0x40
    bus1Type = 0;                       // +0x44
    bus1Magic = 0x876500;                      // +0x48
    bus1Valid = 0;                            // +0x4C
    bus2Vtable = 0x009B3864;                   // +0x50
    bus2Target = 0;                     // +0x54
    bus2Type = 0;                       // +0x58
    bus2Magic = 0x876500;                      // +0x5C
    bus2Valid = 0;                            // +0x60
    bus3Vtable = 0x009B386C;                   // +0x64
    bus3Target = 0;                     // +0x68
    bus3Type = 0;                       // +0x6C
    bus3Magic = 0x876500;                      // +0x70
    bus3Valid = 0;                            // +0x74

    bgmEnabled = 0;                            // +0x78
    // 0x008C6920: four 0x1C-byte std::string elements at +0x7C.
    __ArrayConstruct(names, 0x1C, 4, StringConstruct, StringDestroy);

    fieldFC = -1;                              // +0xFC
    field100 = 0;
    field104 = 0;
    field108 = 0;
    field10C = 1;                              // +0x10C
    field110 = 0;
    field114 = 0;
    field118 = 0;
    field120 = 0;
    field124 = 0;
    field128 = 0;
    field130 = 0;
    field134 = 0;
    field138 = 0;

    // Draw-layer tail at +0x140: {begin = 0, capacity = 0x20, end = 0}.
    field140 = 0;
    field144 = 0x20;
    field148 = 0;
    DrawLayerDestroy(&field140, true);          // 0x004BA630

    LoadCourseAmbientTrigger(this);             // 0x00487F40
}
// 0x00487CF0 - scalar deleting destructor (vtable slot 0).
// @lift 00487CF0
// @this esi
// @class clCourseSoundManager
// @branches 1
// @indirect 1
clCourseSoundManager *clCourseSoundManager::Release(bool deleteThis)
{
    this->~clCourseSoundManager();
    if (deleteThis & 1) {
        --g_liveBlockCount;
        operator_free(this);                   // [0x00943480]
    }
    return this;
}
// 0x00487D20 - nus3::CHandle destructor variant used by the course sound
// manager (this in EDX).
// @lift 00487D20
// @this edx
// @class HBus
// @branches 4
// @indirect 0
nus3::HBus::~HBus()
{
    void *object = target;                     // +0x04
    vtable = 0x009B3700;
    if (object != nullptr && g_handleRefcountGate != 0 &&
        targetType == g_handleTypeId) {         // +0x08
        uint32_t *refcount = reinterpret_cast<uint32_t *>(
            static_cast<char *>(object) + 0x1C);
        if (*refcount != 0)
            --*refcount;
    }
    target = nullptr;
    valid = 0;                                 // +0x10
}
// 0x00487D60 - destructor body.
// @lift 00487D60
// @this esi
// @class clCourseSoundManager
// @branches 20
// @indirect 4
// @extra 0x7C (string array base passed by lea)
clCourseSoundManager::~clCourseSoundManager()
{
    vtable = 0x009B3874;
    ReleaseCourseSound(this);                  // 0x004881F0

    // Release the heap object at +0x140 and clear the tail vector.
    if (field140 != 0) {
        --g_liveBlockCount;
        operator_free(reinterpret_cast<void *>(field140));
        field140 = 0;
    }
    field148 = 0;

    if (field130 != 0) {
        --g_liveBlockCount;
        operator_free(reinterpret_cast<void *>(field130));
    }
    field130 = 0;
    field134 = 0;
    field138 = 0;

    if (field120 != 0) {
        --g_liveBlockCount;
        operator_free(reinterpret_cast<void *>(field120));
    }
    field120 = 0;
    field124 = 0;
    field128 = 0;

    if (field110 != 0) {
        --g_liveBlockCount;
        operator_free(reinterpret_cast<void *>(field110));
    }
    // 0x008C69E3: unwind the four name strings at +0x7C.
    __ArrayUnwind(names, 0x1C, 4, StringDestroy);
    field110 = 0;
    field114 = 0;
    field118 = 0;

    // Release the embedded handles at +0x64, +0x50, +0x3C and +0x28.
    bus3Vtable = 0x009B3700;
    if (bus3Target != 0 && g_handleRefcountGate != 0 &&
        bus3Type == g_handleTypeId) {
        uint32_t *refcount = reinterpret_cast<uint32_t *>(
            reinterpret_cast<char *>(static_cast<uintptr_t>(bus3Target)) + 0x1C);
        if (*refcount > 0)
            --*refcount;
    }
    bus3Target = 0;
    bus3Valid = 0;

    bus2Vtable = 0x009B3700;
    if (bus2Target != 0 && g_handleRefcountGate != 0 &&
        bus2Type == g_handleTypeId) {
        uint32_t *refcount = reinterpret_cast<uint32_t *>(
            reinterpret_cast<char *>(static_cast<uintptr_t>(bus2Target)) + 0x1C);
        if (*refcount > 0)
            --*refcount;
    }
    bus2Target = 0;
    bus2Valid = 0;

    bus1Vtable = 0x009B3700;
    if (bus1Target != 0 && g_handleRefcountGate != 0 &&
        bus1Type == g_handleTypeId) {
        uint32_t *refcount = reinterpret_cast<uint32_t *>(
            reinterpret_cast<char *>(static_cast<uintptr_t>(bus1Target)) + 0x1C);
        if (*refcount > 0)
            --*refcount;
    }
    bus1Target = 0;
    bus1Valid = 0;

    bus0Vtable = 0x009B3700;
    if (bus0Target != 0 && g_handleRefcountGate != 0 &&
        bus0Type == g_handleTypeId) {
        uint32_t *refcount = reinterpret_cast<uint32_t *>(
            reinterpret_cast<char *>(static_cast<uintptr_t>(bus0Target)) + 0x1C);
        if (*refcount > 0)
            --*refcount;
    }
    bus0Target = 0;
    bus0Valid = 0;
}
// ===========================================================================
// clCourseSoundManager BGM EQ checks
// ===========================================================================
// 0x00488630 - if the course sound is enabled and the BGM bus is free,
// request the "jumping" EQ preset when the bus object is not busy.
// @lift 00488630
// @this none  (this arrives in EAX; field accesses go through subobject pointers)
// @class clCourseSoundManager
// @branches 4
// @indirect 1
// @extra 0x50,0x64 (embedded handle subobjects reached by lea)
void clCourseSoundManager::CheckBgmEqJumping()
{
    if (!bgmEnabled)                            // +0x78
        return;
    if (nus3::BgmEqRequest("BGM_Bus") != 0)      // literal at 0x009B3788
        return;
    nus3::ResolveBusHandle(&bus2Vtable, &bus3Vtable);        // 0x008F0890: esi = +0x50, eax = +0x64
    if (bus2Target == 0)
        return;
    if (CallVirtual(reinterpret_cast<void *>(static_cast<uintptr_t>(bus2Target)),
                    0x08) != 0)
        return;
    nus3::SendSoundCommand("BGM_EQ_Jumping", 500); // literal at 0x009B3790
}
// 0x00488690 - same shape for the underwater EQ preset.
// @lift 00488690
// @this none  (this arrives in EAX; field accesses go through subobject pointers)
// @class clCourseSoundManager
// @branches 4
// @indirect 1
// @extra 0x50,0x64 (embedded handle subobjects reached by lea)
void clCourseSoundManager::CheckBgmEqUnderWater()
{
    if (!bgmEnabled)                            // +0x78
        return;
    if (nus3::BgmEqRequest("BGM_Bus") != 0)
        return;
    nus3::ResolveBusHandle(&bus2Vtable, &bus3Vtable);        // 0x008F0890
    if (bus2Target == 0)
        return;
    if (CallVirtual(reinterpret_cast<void *>(static_cast<uintptr_t>(bus2Target)),
                    0x08) != 0)
        return;
    nus3::SendSoundCommand("BGM_EQ_UnderWater", 200); // literal at 0x009B37A0
}
// 0x004886F0 - default EQ: attaches the BGM bus handle, then asks the
// application manager for its settings object and sends the default-EQ level
// selected by bit 1 of the +0x810 flag word.
// @lift 004886F0
// @this none  (this arrives in EAX; field accesses go through subobject pointers)
// @class clCourseSoundManager
// @branches 8
// @indirect 2
// @extra 0x50,0x64 (embedded handle subobjects reached by lea)
void clCourseSoundManager::CheckBgmEqDefault()
{
    if (g_soundReadyB != 0 || g_soundReadyA == 0)
        return;

    void *object = nus3::FindNamedObject(0, "BGM_Bus"); // 0x008ECF00
    if (object == nullptr)
        return;
    int32_t err = reinterpret_cast<nus3::CHandle *>(&bus3Vtable)->assign(object); // 0x008EFBE0
    if (err != 0)
        return;

    nus3::ResolveBusHandle(&bus2Vtable, &bus3Vtable);        // 0x008F0890
    if (bus2Target == 0)
        return;
    if (CallVirtual(reinterpret_cast<void *>(static_cast<uintptr_t>(bus2Target)),
                    0x08) != 0)
        return;

    // [0x00EAEE90] is an application manager; vtable +0x20 returns its
    // settings object, +0x810 is a flag word.
    void *appManager = g_appManager;            // 0x00EAEE90
    uint32_t settings = CallVirtual(appManager, 0x20);
    uint32_t flags = *reinterpret_cast<uint32_t *>(
        reinterpret_cast<char *>(static_cast<uintptr_t>(settings)) + 0x810);
    if ((flags >> 1) & 1)
        nus3::SendSoundCommand("BGM_EQ_Default", 200); // literal at 0x009B37B4
    else
        nus3::SendSoundCommand("BGM_EQ_Default", 500);
}
// 0x004887B0 - record a new state word and forward the two interesting bits
// to the sound-manager notification (this in ECX).
// @lift 004887B0
// @this ecx
// @class clCourseSoundManager
// @branches 5
// @indirect 0
void clCourseSoundManager::NotifyStateChange(uint32_t flags)
{
    if (field100 == flags)                      // +0x100
        return;
    field104 = field100;                        // +0x104
    field100 = flags;                           // +0x100

    if (flags & 0x40000) {
        if (g_soundManager != nullptr)        // 0x00EC2A34
            SoundManagerNotify(g_soundManager, 0, 0x683);
        return;
    }
    if (flags & 0x80000) {
        if (g_soundManager != nullptr)
            SoundManagerNotify(g_soundManager, 0, 0x684);
    }
}
// 0x00488810 - search the "EnvironmentReverb" bus and send its level
// command when the resolved bus object is not busy. Object on the stack,
// this in EDI, `ret 4`.
// @lift 00488810
// @this edi   (edi = [ebp+8])
// @class clCourseSoundManager
// @branches 7
// @indirect 1
// @extra 0x28,0x2C,0x3C (embedded handle subobjects reached by lea)
void clCourseSoundManager::CheckEnvironmentReverb()
{
    if (g_soundReadyB != 0 || g_soundReadyA == 0)
        return;

    void *object = nus3::FindNamedObject(0, "EnvironmentReverb"); // 0x008ECF00
    if (object == nullptr)
        return;
    int32_t err = reinterpret_cast<nus3::CHandle *>(&bus1Vtable)->assign(object); // 0x008EFBE0
    if (err != 0)
        return;

    nus3::ResolveBusHandle(&bus0Vtable, &bus1Vtable);  // 0x008F0890
    if (bus0Target == 0)
        return;
    if (CallVirtual(reinterpret_cast<void *>(static_cast<uintptr_t>(bus0Target)),
                    0x08) != 0)
        return;

    int32_t bankIndex = LookupSoundIndex(0xC8);  // 0x00489700
    nus3::SendSoundCommand(reinterpret_cast<void *>(
        bankIndex * 0x2D0 + field24 + 4));       // 0x008F1770, one argument
}
// 0x004888A0 - update the environment-reverb bus: store the two incoming
// words, refresh the default EQ, resolve the bus and send the level command.
// Object on the stack, this in ECX, `ret 4`.
// @lift 004888A0
// @this ebx   (ebx = [ebp+8])
// @class clCourseSoundManager
// @branches 7
// @indirect 1
// @extra 0x28,0x2C,0x3C (embedded handle subobjects reached by lea)
void clCourseSoundManager::UpdateEnvironmentReverb(uint32_t a, uint32_t b)
{
    field14 = a;                                // +0x14
    field18 = b;                                // +0x18
    CheckBgmEqDefault();                        // 0x004886F0

    if (g_soundReadyB != 0 || g_soundReadyA == 0)
        goto log_and_update;

    {
        void *object = nus3::FindNamedObject(0, "EnvironmentReverb");
        if (object == nullptr)
            goto log_and_update;
        int32_t err = reinterpret_cast<nus3::CHandle *>(&bus1Vtable)->assign(object);
        if (err != 0)
            goto log_and_update;

        nus3::ResolveBusHandle(&bus0Vtable, &bus1Vtable);
        if (bus0Target == 0)
            goto after_send;
        if (CallVirtual(reinterpret_cast<void *>(static_cast<uintptr_t>(bus0Target)),
                        0x08) != 0)
            goto after_send;

        int32_t bankIndex = LookupSoundIndex(0xC8);
        nus3::SendSoundCommand(reinterpret_cast<void *>(
            bankIndex * 0x2D0 + field24 + 4));
        goto after_send;
    }

log_and_update:
    LogPrintf("nus3::SearchBus(EnvironmentReverb)"); // literal 0x009B37D8

after_send:
    UpdatePlayerSound(this);                    // 0x004897A0
    UpdatePlayerSound2(this);                   // 0x00489D10
    UpdateAttractionSound(this);                // 0x0048A280
}
// 0x00487F40 - lazily build the three course sound-edit tables (+0x1C
// ambient trigger, +0x20 ambient zone, +0x24 reverb zone) from their .bin
// files, then reset the per-course name/state arrays.
// @lift 00487F40
// @this none  (this arrives in EDI; the table accesses are lea/subobject based)
// @class clCourseSoundManager
// @branches 9
// @indirect 0
void clCourseSoundManager::LoadCourseSoundTables()
{
    // Each block follows the same shape: a 0x30-byte stack table object is
    // zeroed, loaded from a descriptor, then its element array is copied into
    // a freshly allocated guest block.
    if (field1C == 0) {                          // +0x1C ambient trigger
        SoundEditTable table;
        memset(&table, 0, sizeof(table));        // 0x008C6F7E
        AssetBinLoad("Sound/Edit/Course_AmbientTrigger.bin", &table); // 0x00433F80, descriptor 0x009B3718
        int count = table.count;                 // [table+0x10]
        field1C = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(
            operator_new(count * 0x320)));       // 0x00830CA0
        memset(reinterpret_cast<void *>(static_cast<uintptr_t>(field1C)),
               0, count * 0x320);
        uintptr_t source = table.data != nullptr
            ? reinterpret_cast<uintptr_t>(table.data) + 0x30 : 0;
        memcpy(reinterpret_cast<void *>(static_cast<uintptr_t>(field1C)),
               reinterpret_cast<void *>(source), count * 0x320);                  // 0x008C6E50
        AssetObjectDestroy(&table);             // 0x008494D0
    }

    if (field20 == 0) {                         // +0x20 ambient zone
        SoundEditTable table;
        memset(&table, 0, sizeof(table));
        AssetBinLoad("Sound/Edit/Course_AmbientZone.bin", &table); // descriptor 0x009B3740
        int count = table.count;
        field20 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(
            operator_new(count * 0x5F0)));
        memset(reinterpret_cast<void *>(static_cast<uintptr_t>(field20)),
               0, count * 0x5F0);
        uintptr_t source = table.data != nullptr
            ? reinterpret_cast<uintptr_t>(table.data) + 0x30 : 0;
        memcpy(reinterpret_cast<void *>(static_cast<uintptr_t>(field20)),
               reinterpret_cast<void *>(source), count * 0x5F0);
        AssetObjectDestroy(&table);
    }

    if (field24 == 0) {                         // +0x24 reverb zone
        SoundEditTable table;
        memset(&table, 0, sizeof(table));
        AssetBinLoad("Sound/Edit/Course_ReverbZone.bin", &table); // descriptor 0x009B3764
        int count = table.count;
        field24 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(
            operator_new(count * 0x2D0)));
        memset(reinterpret_cast<void *>(static_cast<uintptr_t>(field24)),
               0, count * 0x2D0);
        uintptr_t source = table.data != nullptr
            ? reinterpret_cast<uintptr_t>(table.data) + 0x30 : 0;
        memcpy(reinterpret_cast<void *>(static_cast<uintptr_t>(field24)),
               reinterpret_cast<void *>(source), count * 0x2D0);
        AssetObjectDestroy(&table);
    }

    // Reset the four course-name strings and the parallel 5 x int32 state
    // words at +0xEC..+0xFC.
    fieldFC = -1;                               // +0xFC
    for (int i = 0; i < 4; ++i) {
        StringAssign(&names[i], "");             // 0x00404BA0, empty literal 0x0099CEA0
        (&fieldEC)[i] = -1;
    }
    for (uint32_t i = 0; i < field148; ++i)      // +0x148 count, +0x140 array
        reinterpret_cast<uint32_t *>(static_cast<uintptr_t>(field140))[i] = 0;
    field108 = 0;                               // +0x108
}
// ===========================================================================
// nus3 player / sound-manager helpers (0x004B6xxx cluster)
// ===========================================================================
// 0x004B6540 - release the embedded tone handle at +0x14 and then the base
// CHandle of one player. Argument on the stack.
// @lift 004B6540
// @this esi   (esi = [ebp+8])
// @class HPlayer
// @branches 8
// @indirect 0
void DestroyToneHandles(nus3::HPlayer *player)
{
    ReleaseSoundRequest(player);               // 0x008EFCB0
    player->soundState = 3;                    // +0x30

    // Embedded CHandle at +0x14.
    void *toneObject = player->toneTarget;      // +0x18
    player->toneVtable = 0x009B3700;            // +0x14
    if (toneObject != nullptr && g_handleRefcountGate != 0 &&
        player->toneTargetType == g_handleTypeId) { // +0x1C
        uint32_t *refcount = reinterpret_cast<uint32_t *>(
            static_cast<char *>(toneObject) + 0x1C);
        if (*refcount > 0)
            --*refcount;
    }
    player->toneTarget = nullptr;              // +0x18
    player->toneValid = 0;                     // +0x24

    // Base CHandle.
    void *object = player->target;              // +0x04
    player->vtable = 0x009B3700;                // +0x00
    if (object != nullptr && g_handleRefcountGate != 0 &&
        player->targetType == g_handleTypeId) { // +0x08
        uint32_t *refcount = reinterpret_cast<uint32_t *>(
            static_cast<char *>(object) + 0x1C);
        if (*refcount > 0)
            --*refcount;
    }
    player->target = nullptr;                  // +0x04
    player->valid = 0;                         // +0x10
}
// 0x004B6600 - apply a 3-float vector to a player: z is negated. The player
// is on the stack, the vector pointer in EDI, `ret 4`.
// @lift 004B6600
// @this none  (EDI holds the vector; the player is on the stack)
// @class HPlayer
// @branches 2
// @indirect 1
void ApplyPlayerPosition(nus3::HPlayer *player, const float *position)
{
    AssertVector3Finite("..\\AppSystem\\Sound\\NuObjectWrapper.cpp",
                        position, 0x236);            // 0x00838840, literal 0x009B3AC4
    if (player->target != 0 &&
        CallVirtual(player->target,
                    0x08) == 0) {
        SetPlayerPosition(player, position[0], position[1], -position[2]); // 0x008F15E0
    }
}
// 0x004B6930 - read a whole file into a fresh guest block. The file name
// arrives in EAX, the out pointer at [ebp+8], a flag byte at [ebp+0xC].
// @lift 004B6930
// @this none  (file name in EAX)
// @class none
// @branches 3
// @indirect 5
void LoadSoundConfigFile(const char *fileName, void **outBuffer, bool notify)
{
    HANDLE file = CreateFileA(fileName,
                              0x80000000, 1, nullptr, 3, 0x80, nullptr); // [0x009431E0]
    if (reinterpret_cast<uintptr_t>(file) == kInvalidHandleValue)
        return;

    uint32_t size = GetFileSize(file, nullptr); // [0x009431E4]
    void *buffer = operator_new(size);          // 0x00830CA0
    *outBuffer = buffer;
    if (buffer != nullptr) {
        uint32_t read = 0;
        ReadFile(file, buffer, size, &read, nullptr); // [0x009431E8]
        if (notify)
            PublishSoundConfig(buffer, size);   // 0x008EFA80
        else
            PublishSoundConfigQuiet(buffer, size); // 0x008EFAC0
    }
    CloseHandle(file);                          // [0x009431A4]
}
// 0x004B69C0 - true for the sound ids that this cluster treats specially.
// Argument in ECX, result in AL.
// @lift 004B69C0
// @this none
// @class none
// @branches 0
// @indirect 0
bool IsSpecialSoundId(int32_t soundId)
{
    return soundId == 0x11 || soundId == 0x0F || soundId == 0x0C ||
           soundId == 0x0A || soundId == 9 || soundId == 8 || soundId == 7 ||
           soundId == 6 || soundId == 5 || soundId == 4 || soundId == 3 ||
           soundId == 0;
}
// ===========================================================================
// clSoundManagerNu
// ===========================================================================
// 0x004B6C10 - scalar deleting destructor (vtable slot 0).
// @lift 004B6C10
// @this esi   (esi = ecx at entry)
// @class clSoundManagerNu
// @branches 1
// @indirect 1
clSoundManagerNu *clSoundManagerNu::Release(bool deleteThis)
{
    this->~clSoundManagerNu();
    if (deleteThis & 1) {
        --g_liveBlockCount;
        operator_free(this);                   // [0x00943480]
    }
    return this;
}
// 0x004B6C40 - destructor body: shuts the sound engine down, then releases
// every embedded array and handle.
// @lift 004B6C40
// @this esi   (esi = ecx at entry)
// @class clSoundManagerNu
// @branches 16
// @indirect 5
// @extra 0x3C,0x678,0x6DC,0xD20 (embedded array bases reached by lea)
clSoundManagerNu::~clSoundManagerNu()
{
    vtable = 0x009B3BD0;

    // Shut the engine down once.
    if (g_soundReadyB == 0 && g_soundReadyA != 0 && ShutdownSoundEngine() == 0) {
        g_soundReadyA = 0;
        g_soundReadyB = 1;
    }

    // Four heap-held arrays, freed through the guest free pointer.
    if (fieldC18 != 0) {
        --g_liveBlockCount;
        operator_free(reinterpret_cast<void *>(static_cast<uintptr_t>(fieldC18)));
        fieldC18 = 0;
    }
    if (fieldC14 != 0) {
        --g_liveBlockCount;
        operator_free(reinterpret_cast<void *>(static_cast<uintptr_t>(fieldC14)));
        fieldC14 = 0;
    }
    if (fieldC10 != 0) {
        --g_liveBlockCount;
        operator_free(reinterpret_cast<void *>(static_cast<uintptr_t>(fieldC10)));
        fieldC10 = 0;
    }
    if (fieldC0C != 0) {
        --g_liveBlockCount;
        operator_free(reinterpret_cast<void *>(static_cast<uintptr_t>(fieldC0C)));
        fieldC0C = 0;
    }

    // 64 x 8-byte records at +0xD20 (element dtor 0x00625D90).
    __ArrayUnwind(reinterpret_cast<void *>(reinterpret_cast<uintptr_t>(this) + 0xD20),
                  8, 0x40, ElementDestroy);

    // std::string at +0xBF0.
    if (fieldC04 >= 0x10)
        operator_free(reinterpret_cast<void *>(static_cast<uintptr_t>(fieldBF0)));
    fieldC04 = 0xF;
    fieldC00 = 0;
    fieldBF0 = 0;

    // Embedded CHandle at +0xBDC.
    fieldBDC = 0x009B3700;
    if (fieldBE0 != 0 && g_handleRefcountGate != 0 &&
        fieldBE4 == g_handleTypeId) {
        uint32_t *refcount = reinterpret_cast<uint32_t *>(
            reinterpret_cast<char *>(static_cast<uintptr_t>(fieldBE0)) + 0x1C);
        if (*refcount > 0)
            --*refcount;
    }
    fieldBE0 = 0;
    fieldBEC = 0;

    // 64 CHandle elements at +0x6DC.
    __ArrayUnwind(reinterpret_cast<void *>(reinterpret_cast<uintptr_t>(this) + 0x6DC),
                  0x14, 0x40, CHandleDestroy);

    // 5 CHandle elements at +0x678.
    __ArrayUnwind(reinterpret_cast<void *>(reinterpret_cast<uintptr_t>(this) + 0x678),
                  0x14, 5, CHandleDestroy);

    // 0x13 bank slots at +0x3C (element dtor 0x004B6260).
    __ArrayUnwind(reinterpret_cast<void *>(reinterpret_cast<uintptr_t>(this) + 0x3C),
                  0x54, 0x13, NuBankSlotDestroy);

    // Embedded CHandle at +0x28.
    void *object = reinterpret_cast<void *>(static_cast<uintptr_t>(handleTarget));
    handleVtable = 0x009B3700;
    if (object != nullptr && g_handleRefcountGate != 0 &&
        handleType == g_handleTypeId) {
        uint32_t *refcount = reinterpret_cast<uint32_t *>(
            static_cast<char *>(object) + 0x1C);
        if (*refcount > 0)
            --*refcount;
    }
    handleTarget = 0;
    handleValid = 0;
}
// 0x004B7500 - initialize one bank slot: clear three words, resolve the bank
// name from the id table and store it into the slot string. Index on the
// stack, this in ECX, `ret 4`.
// @lift 004B7500
// @this none  (the object is ECX but every member is reached through a computed slot address; ECX is reused as a char pointer)
// @class clSoundManagerNu
// @branches 3
// @indirect 1
// @extra 0x3C (bank slot array base reached by lea)
void clSoundManagerNu::InitBankSlot(int index)
{
    NuBankSlot *slot = reinterpret_cast<NuBankSlot *>(
        reinterpret_cast<char *>(this) + 0x3C + index * 0x54);
    slot->field2C = 0;                          // +0x2C
    slot->field4C = 0;                          // +0x4C
    slot->field50 = 0;                          // +0x50

    const char *bankName = reinterpret_cast<const char *>(
        *reinterpret_cast<uint32_t *>(0x0099A7B4 + index * 8)); // name pointer table
    const char *resolved;
    if (g_bankNameSource == 0)                  // 0x00EC3744
        resolved = "";
    else
        resolved = ResolveBankName(g_bankNameSource, 0, bankName); // 0x00609990
    if (resolved == nullptr)
        resolved = "";

    GuestString name;
    StringAssignFromRange(&name, resolved, strlen(resolved)); // 0x00404BA0
    InitBankSlotString(slot, &name);            // 0x004B6300
    if (name.capacity >= 0x10) {
        --g_liveBlockCount;
        operator_free(name.storage.heap);
    }
}
// 0x004B75D0 - notify the sound manager: either dispatch into a bank slot or
// route a special sound id through the handle path. Manager in EDX, two
// stack arguments, `ret 8`.
// @lift 004B75D0
// @this none  (the manager is [ebp+8]; EDX is the sound id)
// @class clSoundManagerNu
// @branches 2
// @indirect 0
void SoundManagerNotify(clSoundManagerNu *manager, int32_t soundId, uint32_t argument)
{
    NuBankSlot *slot;
    if (soundId != 0) {
        slot = reinterpret_cast<NuBankSlot *>(
            reinterpret_cast<char *>(manager) + 0x40 + soundId * 0x54);
        SendBankCommand(reinterpret_cast<uint32_t>(slot) + 4, argument); // 0x008F0790
        return;                                 // result -1
    }

    if (!IsSpecialSoundId(soundId)) {            // 0x004B69C0
        slot = reinterpret_cast<NuBankSlot *>(
            reinterpret_cast<char *>(manager) + 0x3C);
        SendBankCommand(reinterpret_cast<uint32_t>(slot) + 4, argument);
        return;                                 // result -1
    }

    nus3::CHandle handle;                       // stack temporary
    handle.vtable = 0x009B3708;
    handle.target = nullptr;
    handle.targetType = 0;
    handle.magic = 0x876500;
    handle.valid = 0;
    SendBankCommand(reinterpret_cast<uint32_t>(&handle) + 4, argument); // 0x008F0790
    NuSoundRequest(manager, &handle);           // 0x004B7890
    handle.~CHandle();                          // 0x00486450
}
// ===========================================================================
// clSoundManagerNu: bank handle helpers (0x004B7xxx)
// ===========================================================================
// 0x004B76B0 - issue a sound request through one bank slot. Index in ESI,
// argument in EDI, manager on the stack, `ret 4`.
// @lift 004B76B0
// @this none  (manager is [ebp+8]; ESI/EDI carry the index/argument)
// @class clSoundManagerNu
// @branches 1
// @indirect 0
void RequestBankSound(clSoundManagerNu *manager, int index, uint32_t argument)
{
    NuBankSlot *slot = reinterpret_cast<NuBankSlot *>(
        reinterpret_cast<char *>(manager) + 0x3C + index * 0x54);

    if (IsSpecialSoundId(index)) {              // 0x004B69C0
        nus3::CHandle handle;
        handle.vtable = 0x009B3708;
        handle.target = nullptr;
        handle.targetType = 0;
        handle.magic = 0x876500;
        handle.valid = 0;
        InitBankCommand(reinterpret_cast<uint32_t>(slot) + 4, argument); // 0x008F0810
        NuSoundRequest(manager, &handle);       // 0x004B7890
        handle.~CHandle();                     // 0x00486450
        return;
    }
    InitBankCommand(reinterpret_cast<uint32_t>(slot) + 4, argument); // 0x008F0810
}
// 0x004B7780 - dispatch a bank command to the slot handle or to the resolved
// special handle. Manager at [ebp+8], index in ECX, sound id in EDX, two more
// arguments; `ret 0xC`. Returns -1 on the direct path or the request result.
// @lift 004B7780
// @this none  (manager is [ebp+8]; ECX/EDX carry index/id)
// @class clSoundManagerNu
// @branches 6
// @indirect 2
int32_t SoundBankDispatch(clSoundManagerNu *manager, int index,
                          int32_t soundId, uint32_t a, uint32_t b)
{
    if (soundId != 0) {
        NuBankSlot *slot = reinterpret_cast<NuBankSlot *>(
            reinterpret_cast<char *>(manager) + index * 0x54);
        uint32_t handle;
        if (slot->targetAt08 != 0 &&
            CallVirtual(reinterpret_cast<void *>(
                static_cast<uintptr_t>(slot->targetAt08)), 0x08) == 0)
            handle = slot->field50;             // +0x50
        else
            handle = 0xFFFFFFFF;
        DispatchBankCommand(soundId, b, handle, a); // 0x004B6660
        return -1;
    }

    if (!IsSpecialSoundId(index))              // 0x004B69C0
        return -1;

    nus3::CHandle temporary;
    temporary.vtable = 0x009B3708;
    temporary.target = nullptr;
    temporary.targetType = 0;
    temporary.magic = 0x876500;
    temporary.valid = 0;

    NuBankSlot *slot = reinterpret_cast<NuBankSlot *>(
        reinterpret_cast<char *>(manager) + index * 0x54);
    uint32_t handle;
    if (slot->targetAt08 != 0 &&
        CallVirtual(reinterpret_cast<void *>(
            static_cast<uintptr_t>(slot->targetAt08)), 0x08) == 0)
        handle = slot->field50;                 // +0x50
    else
        handle = 0xFFFFFFFF;

    DispatchBankCommand(index, b, handle, a, &temporary); // 0x004B6660
    int32_t result = NuSoundRequest(manager, &temporary);  // 0x004B7890
    temporary.~CHandle();                      // 0x00486450
    return result;
}
// 0x004B7D00 - check one 0x14-byte handle of the +0x678 array and run its
// stop path. Index in EAX, argument on the stack, `ret 4`.
// @lift 004B7D00
// @this none  (the object register is reused for the handle target)
// @class clSoundManagerNu
// @branches 7
// @indirect 2
// @delegatedGlobals 0xEAF507,0xEAFA0C (read by the inlined handle guard)
void clSoundManagerNu::CheckBankHandle(int index, uint32_t argument)
{
    nus3::CHandle *handle = reinterpret_cast<nus3::CHandle *>(
        reinterpret_cast<char *>(this) + 0x678 + index * 0x14);
    if (nus3::CanRelease(*handle)) {
        if (CallVirtual(handle->target, 0x08) != 0)
            ReleaseSoundObject(argument); // 0x008F0EE0
    }
}
// 0x004B7D70 - same check for the +0x6DC handle array; returns the target's
// second slot result through a tail jump, or false.
// @lift 004B7D70
// @this none  (index in EAX, manager in ECX)
// @class clSoundManagerNu
// @branches 6
// @indirect 1
// @delegatedGlobals 0xEAF507,0xEAFA0C (read by the inlined handle guard)
bool QueryBankHandle(clSoundManagerNu *manager, int index)
{
    nus3::CHandle *handle = reinterpret_cast<nus3::CHandle *>(
        reinterpret_cast<char *>(manager) + 0x6DC + index * 0x14);
    if (nus3::CanRelease(*handle)) {
        if (CallVirtual(handle->target, 0x08) == 0)
            return CallVirtual(handle->target, 0x2C) != 0;
    }
    return false;
}
// ===========================================================================
// Sound volume nodes (0x004B7DD0 / 0x004B7F00)
// ===========================================================================
// 0x004B7DD0 - set a node's linear volume (clamped to [0,1], NaN preserved),
// convert it to dB and push the dB value to the "Volume_Offset_Group" handle.
// @lift 004B7DD0
// @this edi   (the node)
// @class SoundVolumeNode
// @branches 9
// @indirect 0
// @extra 0x10,0x18 (wrf32 float stores are not rd/wr32 accesses)
void SoundVolumeNode::SetVolumeClamped(float volume)
{
    if (volume > 1.0f)
        volume = 1.0f;
    else if (volume < 0.0f)
        volume = 0.0f;

    field10 = volume;                          // +0x10 linear volume
    field18 = LinearToDb(volume);               // +0x18, 0x008EF680

    nus3::CHandle handle;
    handle.vtable = 0x009B3700;
    handle.target = nullptr;
    handle.targetType = 0;
    handle.magic = 0x876500;
    handle.valid = 0;
    handle.vtable = 0x009B3AF0;
    if (g_soundReadyB == 0 && g_soundReadyA != 0) {
        void *object = nus3::FindNamedObject(8, "Volume_Offset_Group"); // 0x009B3B54
        if (object != nullptr)
            handle.assign(object);             // 0x008EFBE0
    }
    SetNodeVolume(&handle, field18);           // 0x008F1670

    // Inlined nus3::CHandle destructor.
    void *target = handle.target;
    handle.vtable = 0x009B3700;
    if (target != nullptr && g_handleRefcountGate != 0 &&
        handle.targetType == g_handleTypeId) {
        uint32_t *refcount = reinterpret_cast<uint32_t *>(
            static_cast<char *>(target) + 0x1C);
        if (*refcount != 0)
            --*refcount;
    }
    handle.target = nullptr;
    handle.valid = 0;
}
// 0x004B7F00 - set a node's dB volume, derive the linear value and push the
// dB value to the "Volume_Offset_Group" handle.
// @lift 004B7F00
// @this edi   (the node)
// @class SoundVolumeNode
// @branches 7
// @indirect 0
// @extra 0x10,0x18 (wrf32 float stores are not rd/wr32 accesses)
void SoundVolumeNode::SetVolumeDb(float db)
{
    field18 = db;                              // +0x18 dB volume
    field10 = DbToLinear(db);                  // +0x10, 0x008EF6C0

    nus3::CHandle handle;
    handle.vtable = 0x009B3700;
    handle.target = nullptr;
    handle.targetType = 0;
    handle.magic = 0x876500;
    handle.valid = 0;
    handle.vtable = 0x009B3AF0;
    if (g_soundReadyB == 0 && g_soundReadyA != 0) {
        void *object = nus3::FindNamedObject(8, "Volume_Offset_Group");
        if (object != nullptr)
            handle.assign(object);
    }
    SetNodeVolume(&handle, field18);           // 0x008F1670
    // Inlined nus3::CHandle destructor.
    void *target = handle.target;
    handle.vtable = 0x009B3700;
    if (target != nullptr && g_handleRefcountGate != 0 &&
        handle.targetType == g_handleTypeId) {
        uint32_t *refcount = reinterpret_cast<uint32_t *>(
            static_cast<char *>(target) + 0x1C);
        if (*refcount != 0)
            --*refcount;
    }
    handle.target = nullptr;
    handle.valid = 0;
}
// ===========================================================================
// nusound: small setters and request helpers
// ===========================================================================
// 0x008D95E0 - store a mixer configuration value; negative values become 1.
// @lift 008D95E0
// @this none
// @class none
// @branches 1
// @indirect 0
void SetMixerConfig(int32_t value)
{
    g_mixerConfig = static_cast<uint32_t>(value); // 0x00A58AC8
    if (value < 0)
        g_mixerConfig = 1;
}
// 0x008D9600 - publish a 4x4 source matrix: copies two qwords from the
// argument into the globals at 0x00EABB98/0x00EABBA0 and points the matrix
// pointer at them; a null argument clears the pointer.
// @lift 008D9600
// @this none
// @class none
// @branches 1
// @indirect 0
void SetSourceMatrix(const uint64_t *matrix)
{
    if (matrix != nullptr) {
        *reinterpret_cast<uint64_t *>(&g_sourceMatrix[0]) = matrix[0]; // 0x00EABB98
        *reinterpret_cast<uint64_t *>(&g_sourceMatrix[2]) = matrix[1]; // 0x00EABBA0
        g_sourceMatrixPtr = 0x00EABB98;         // 0x00EAFB1C
    } else {
        g_sourceMatrixPtr = 0;                 // 0x00EAFB1C
    }
}
// 0x008ED310 - find a registered object by id in the list at [0x00EABAD8]+0x14.
// Returns the node whose +0x08 equals the id, or null.
// @lift 008ED310
// @this none  (id in ECX)
// @class none
// @branches 3
// @indirect 0
void *FindRegisteredObject(uint32_t id)
{
    NuRegistryNode *node = *reinterpret_cast<NuRegistryNode **>(
        reinterpret_cast<char *>(g_registryArray) + 0x14);     // [0x00EABAD8]+0x14
    while (node != nullptr) {
        if (node->id == id)                    // +0x08
            return node;
        node = node->next;                     // +0x0C
    }
    return node;
}
// 0x008EF6C0 - dB to linear: exp(db * 0.05 * ln 10) = 10^(db/20).
// @lift 008EF6C0
// @this none  (input in XMM0)
// @class none
// @branches 0
// @indirect 1
float DbToLinear(float db)
{
    float scaled = db * 0.05f * 2.3025849f;    // constants 0x00992690 / 0x00A17718
    return ExpFloat(scaled);                   // [0x00A58ABC] = 0x00421750
}
// 0x008EFE40 - release one sound object: run the callback at +0x30 with
// &object+0x60, then clear the object pointer.
// @lift 008EFE40
// @this esi  (esi = [ebp+8])
// @class SoundRequestObject
// @branches 0
// @indirect 1
void SoundRequestObject::Release()
{
    CallFunction1(callback,
                  static_cast<uint32_t>(reinterpret_cast<uintptr_t>(this)) + 0x60); // callback at +0x30
    field00 = 0;                               // +0x00
}
// 0x008D7640 - submit a "blnk" sound request. The out slot is ESI, the
// payload ESI-relative; returns an HRESULT.
// @lift 008D7640
// @this none
// @class none
// @branches 3
// @indirect 0
int32_t CommandBlnk(NuRequestSlot *request, uint32_t value)
{
    if (request == nullptr)
        return 0x80000015;                     // invalid argument
    if (InitRequestStub(request) < 0)          // 0x008D7230(&request)
        return 0x80000015;

    NuSoundCommand command;
    command.tag = 0x6B6E6C62;                  // "blnk"
    command.size = 8;
    command.source = g_commandBaseB1;           // 0x00EABBD0
    command.value = value;
    int32_t result = SubmitSoundCommand(&command); // 0x008D6750
    if (result < 0) {
        request->field00 = 0;
        return 0x8000000B;
    }
    request->field00 = value;
    return 0;
}
// 0x008D76B0 - submit a "vlkt" sound request with four arguments.
// @lift 008D76B0
// @this none
// @class none
// @branches 5
// @indirect 0
int32_t CommandVlkt(NuRequestSlot *request, uint32_t source,
                          uint32_t arg1, uint32_t arg2)
{
    if (request == nullptr || source == 0 || arg1 == 0)
        return 0x80000015;

    if (InitRequestStubEx(request, arg1, arg2) < 0) // 0x008D72D0
        return 0x80000015;

    NuSoundCommand command;
    command.tag = 0x746B6C76;                  // "vlkt"
    command.size = 8;
    command.source = g_commandBaseB2;           // 0x00EABBCC
    command.value = source;
    int32_t result = SubmitSoundCommand(&command); // 0x008D6750
    if (result < 0) {
        request->field00 = 0;
        return 0x8000000B;
    }
    request->field00 = source;
    return 0;
}
// 0x008D7740 - submit a "vlkt" sound request (three arguments).
// @lift 008D7740
// @this none
// @class none
// @branches 4
// @indirect 0
int32_t CommandVlktEx(NuRequestSlot *request, uint32_t source,
                            uint32_t arg1, uint32_t arg2)
{
    if (request == nullptr || source == 0)
        return 0x80000015;

    if (InitRequestStubEx(request, arg1, arg2) < 0) // 0x008D72D0
        return 0x80000015;

    NuSoundCommand command;
    command.tag = 0x746B6C76;                  // "vlkt"
    command.size = 8;
    command.source = g_commandBaseB2;           // 0x00EABBCC
    command.value = arg1;
    int32_t result = SubmitSoundCommand(&command); // 0x008D6750
    if (result < 0) {
        request->field00 = 0;
        return 0x8000000B;
    }
    request->field00 = arg1;
    return 0;
}
// ===========================================================================
// Sound object registry (lock at 0x00EABAD0, object array at 0x00EABAD8)
// ===========================================================================
// 0x008ECD90 - insert one object at the end of a registry list (under the
// registry lock). Index on the stack; the object is ESI; returns 0.
// @lift 008ECD90
// @this none  (the inserted object is ESI)
// @class none
// @branches 5
// @indirect 2
int32_t RegistryInsert(int index, RegistryNode *object)
{
    if (g_registryLock != 0)                    // 0x00EABAD0
        WaitForLock(g_registryLock);           // [0x009431C0]
    {
        RegistryObject *registry = &g_registryArray[index]; // 0x00EABAD8
        object->ownerRegistry = registry;         // +0x18
        RegistryNode *node = registry->listHead; // +0x14
        if (node != nullptr) {
            while (node->next != nullptr)       // +0x0C
                node = node->next;
            node->next = object;
            object->prev = node;               // +0x10
        } else {
            registry->listHead = object;       // +0x14
        }
    }
    if (g_registryLock != 0)
        ReleaseLock(g_registryLock);           // [0x00943180]
    return 0;
}
// 0x008ECEA0 - find a registry node by id (under the registry lock).
// Index on the stack, id in EDI.
// @lift 008ECEA0
// @this none  (id in EDI)
// @class none
// @branches 5
// @indirect 2
RegistryNode *RegistryFindById(int index, uint32_t id)
{
    if (g_registryLock != 0)
        WaitForLock(g_registryLock);
    RegistryObject *registry = &g_registryArray[index]; // 0x00EABAD8
    RegistryNode *node = registry->listHead; // +0x14
    if (node != nullptr) {
        while (node->id != id) {                // +0x08
            node = node->next; // +0x0C
            if (node == nullptr)
                break;
        }
    }
    if (g_registryLock != 0)
        ReleaseLock(g_registryLock);
    return node;
}
// 0x008ECF00 - resolve a registry node by name (under the registry lock).
// Index on the stack.
// @lift 008ECF00
// @this none
// @class none
// @branches 3
// @indirect 2
void *RegistryFindByName(int index, const char *name)
{
    if (g_registryLock != 0)
        WaitForLock(g_registryLock);
    RegistryObject *registry = &g_registryArray[index]; // 0x00EABAD8
    void *result = nullptr;
    RegistryNode *node = registry->listHead; // +0x14
    if (node != nullptr)
        result = LookupNodeByName(node, name);  // 0x008EF3C0
    if (g_registryLock != 0)
        ReleaseLock(g_registryLock);
    return result;
}
// 0x008ED4D0 - publish the 0x28-byte object at [0x00EAFA70] into the globals
// at 0x00EC22D0..0x00EC22F0, release it and mark the block committed.
// @lift 008ED4D0
// @this none
// @class none
// @branches 1
// @indirect 0
void CommitSourceObject()
{
    uint32_t object = g_sourceObject;          // 0x00EAFA70
    if (object != 0) {
        const uint64_t *source = reinterpret_cast<const uint64_t *>(
            static_cast<uintptr_t>(object));
        uint64_t *destination = g_sourceMatrixConstants; // 0x00EC22D0
        for (int i = 0; i < 5; ++i)             // +0x00..+0x28, 5 qwords
            destination[i] = source[i];
        ReleaseSourceObject(object);           // 0x008ED470
        g_sourceObject = 0;                    // 0x00EAFA70
    }
    g_sourceCommitted = 1;                     // 0x00EAFA74
}
// ===========================================================================
// nus3 handle command setters (0x008F0BD0-0x008F0DD7)
// ===========================================================================
// Every setter validates the handle (the guard inlined as IsReady), then
// queues a command {tag, size, target, payload...} through 0x008ECDF0.
// 0x008F0BD0 - set the low-pass filter ("lpfi").
// @lift 008F0BD0
// @this esi   (esi = the handle)
// @class CHandle
// @branches 6
// @indirect 1
// @delegatedGlobals 0xEAF507,0xEAFA0C (read by the guard inlined as IsReady())
// @delegated 0x4,0x8,0xC,0x10 (the guard is written as IsReady())
int32_t nus3::SetLowPassFilter(CHandle *handle, float value)
{
    if (!handle->IsReady())
        return kSoundHandleInvalid;
    HandleCommand command = { 0x6966706C /* "lpfi" */, 4,
                              static_cast<uint32_t>(reinterpret_cast<uintptr_t>(handle->target)), value, 0.0f };
    return QueueHandleCommand(&command);       // 0x008ECDF0
}
// 0x008F0C50 - set the pitch ("pitc").
// @lift 008F0C50
// @this esi   (esi = the handle)
// @class CHandle
// @branches 6
// @indirect 1
// @delegatedGlobals 0xEAF507,0xEAFA0C (read by the guard inlined as IsReady())
// @delegated 0x4,0x8,0xC,0x10 (the guard is written as IsReady())
int32_t nus3::SetPitch(CHandle *handle, float value)
{
    if (!handle->IsReady())
        return kSoundHandleInvalid;
    HandleCommand command = { 0x63746970 /* "pitc" */, 4,
                              static_cast<uint32_t>(reinterpret_cast<uintptr_t>(handle->target)), value, 0.0f };
    return QueueHandleCommand(&command);       // 0x008ECDF0
}
// 0x008F0CD0 - set the volume ("volu"): float level and one more word.
// @lift 008F0CD0
// @this esi   (esi = the handle)
// @class CHandle
// @branches 6
// @indirect 1
// @delegatedGlobals 0xEAF507,0xEAFA0C (read by the guard inlined as IsReady())
// @delegated 0x4,0x8,0xC,0x10 (the guard is written as IsReady())
int32_t nus3::SetVolume(CHandle *handle, float value, uint32_t extra)
{
    if (!handle->IsReady())
        return kSoundHandleInvalid;
    HandleCommand command = { 0x756C6F76 /* "volu" */, 8,
                              static_cast<uint32_t>(reinterpret_cast<uintptr_t>(handle->target)),
                              value, static_cast<float>(extra) };
    return QueueHandleCommand(&command);       // 0x008ECDF0
}
// 0x008F0D60 - set the mute flag ("mute").
// @lift 008F0D60
// @this esi   (esi = the handle)
// @class CHandle
// @branches 6
// @indirect 1
// @delegatedGlobals 0xEAF507,0xEAFA0C (read by the guard inlined as IsReady())
// @delegated 0x4,0x8,0xC,0x10 (the guard is written as IsReady())
int32_t nus3::SetMute(CHandle *handle, uint8_t mute)
{
    if (!handle->IsReady())
        return kSoundHandleInvalid;
    HandleCommand command = { 0x6574756D /* "mute" */, 4,
                              static_cast<uint32_t>(reinterpret_cast<uintptr_t>(handle->target)),
                              static_cast<float>(mute), 0.0f };
    return QueueHandleCommand(&command);       // 0x008ECDF0
}
}
