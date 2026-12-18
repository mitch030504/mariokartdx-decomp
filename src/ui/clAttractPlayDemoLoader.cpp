// ---------------------------------------------------------------------------
// clAttractPlayDemoLoader.cpp - attract play-demo loader
// (vtable 0x009BC3E4, base 0x009BC42C).
//
// Reconstructed in chunk 3: the deleting destructor and five small slots.
// The constructor 0x0060B290 and the large helpers 0x0061B3A0 / 0x0061B5A0 /
// 0x00690830 are recorded as deferred in REPORT.md.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clDemoLoaders.h"
namespace mkdx {
void ConstructPlayDemoPart(void *object);  // 0x0061B5A0 (arg pushed)
void RunPlayDemoStep();                    // 0x0061B3A0
void InitSpriteSystem(void *table);         // 0x008C6AED
void CreateDemoSprite(void *owner, int a, void *b, int c); // 0x00868D60
// 0x0061A230 - slot 7: constant 2.
// @lift 0061A230
// @this none
// @class clAttractPlayDemoLoader
// @branches 0
// @indirect 0
int32_t clAttractPlayDemoLoader::Slot7()
{
    return 2;
}
// 0x0061A240 - MSVC scalar deleting destructor (slot 0, `ret 4`): installs
// the play-loader vtable, releases the owner at [0xEAEEB4] through its slot 0
// (argument 1), restores the base vtable and the demo flag, then frees.
// @lift 0061A240
// @this esi   (esi = ecx at entry)
// @class clAttractPlayDemoLoader
// @branches 2
// @indirect 2
clAttractPlayDemoLoader *clAttractPlayDemoLoader::Release(bool deleteThis)
{
    if (g_demoLoaderOwner != nullptr) { // 0x00EAEEB4
        static_cast<Releasable *>(g_demoLoaderOwner)->Release(true); // [vtable+0x00]
        g_demoLoaderOwner = nullptr;   // 0x00EAEEB4
    }
    scene = nullptr;                   // +0x08
    g_demoLoaderFlag = 0;              // 0x00EAD0ED
    if (deleteThis & 1) {
        --g_liveBlockCount;            // 0x00EAF02C
        ::operator delete(this);       // [0x00943480]
    }
    return this;
}
// 0x0061A360 - slot 2: calls the loader's own slot 8 and the demo step, then
// forces state 2.
// @lift 0061A360
// @this esi   (esi = ecx at entry)
// @class clAttractPlayDemoLoader
// @branches 1
// @indirect 1
bool clAttractPlayDemoLoader::Slot2()
{
    CallVtableSlot(this, 8);           // own [vtable+0x20]
    RunPlayDemoStep();                // 0x0061B3A0
    if (state != 2)                   // +0x04
        state = 2;                    // +0x04
    return true;
}
// 0x0061A380 - slot 3: one-time sprite-system init, creates the play sprite,
// calls the loader's own slot 9, clears the scene counters and releases the
// +0x1C part.
// @lift 0061A380
// @this edi   (edi = ecx at entry)
// @class clAttractPlayDemoLoader
// @branches 1
// @indirect 1
bool clAttractPlayDemoLoader::Slot3()
{
    if ((g_spriteInitFlag & 1) == 0) { // 0x00EC3858
        g_spriteInitFlag |= 1;        // 0x00EC3858
        g_spriteInitOwner = nullptr;   // 0x00EC3860
        InitSpriteSystem(reinterpret_cast<void *>(0x00942600)); // 0x008C6AED
    }
    CreateDemoSprite(g_spriteInitOwner, 3,
                     reinterpret_cast<void *>(0x009BC39C), 0x1C); // 0x00868D60
    CallVtableSlot(this, 9);           // own [vtable+0x24]
    DemoLoaderScene *object = static_cast<DemoLoaderScene *>(scene); // +0x08
    object->field20 = 0;              // +0x20
    object->field24 = 0;              // +0x24
    ConstructPlayDemoPart(object->field1C); // 0x0061B5A0, +0x1C
    return true;
}
// 0x0061A540 - slot 12: true when the race manager exists and either its
// +0x38 sub-state is at least 5, or its +0x44 object equals its +0x3C field.
// @lift 0061A540
// @this none
// @class clAttractPlayDemoLoader
// @branches 5
// @indirect 0
bool clAttractPlayDemoLoader::Slot12(uint32_t arg)
{
    (void)arg;
    struct RaceManagerFields {
        uint8_t pad00[0x38];          // +0x00
        uint8_t *field38;             // +0x38
        int32_t field3C;              // +0x3C
        int32_t field40;              // +0x40
        int32_t field44;              // +0x44
    };
    RaceManagerFields *manager = static_cast<RaceManagerFields *>(g_raceManager); // 0x00EAEE80
    if (manager == nullptr)
        return false;
    if (manager->field38 != nullptr) {
        int32_t value = *reinterpret_cast<int32_t *>(manager->field38 + 0x0C); // +0x0C
        if (value < 5)
            return false;
        return true;
    }
    int32_t object = manager->field44; // +0x44
    if (object == 0)
        return false;
    return object == manager->field3C; // +0x3C
}
// 0x0061A580 - slot 14: when the state gate's first object's slot 4 reports 0,
// clears the loader owner's +0x20/+0x24 counters, constructs its +0x1C part
// and returns true; otherwise false.
// @lift 0061A580
// @this none
// @class clAttractPlayDemoLoader
// @branches 2
// @indirect 1
bool clAttractPlayDemoLoader::Slot14(uint32_t arg)
{
    (void)arg;
    void *gateObject = *reinterpret_cast<void **>(g_stateGate); // 0x00EC374C
    if (gateObject != nullptr && CallVtableSlot(gateObject, 4) != 0)
        return false;
    DemoLoaderScene *owner = static_cast<DemoLoaderScene *>(g_demoLoaderOwner); // 0x00EAEEB4
    owner->field20 = 0;               // +0x20
    owner->field24 = 0;               // +0x24
    ConstructPlayDemoPart(owner->field1C); // 0x0061B5A0, +0x1C
    return true;
}
// 0x006908E0 - clears `value` from two parallel 0x185-entry arrays at +0x00
// and +0x614 of the object in ECX.
// @lift 006908E0
// @this ecx   (custom ABI: object in ecx, value in edx)
// @class clAttractPlayDemoLoader
// @branches 4
// @indirect 0
void ClearDemoArray(void *array, uint32_t value)
{
    uint32_t *first = static_cast<uint32_t *>(array);
    uint32_t *second = reinterpret_cast<uint32_t *>(
        static_cast<uint8_t *>(array) + 0x614); // +0x614
    if (value == 0)
        return;
    for (uint32_t i = 0; i < 0x185; ++i) {
        if (first[i] == value)
            first[i] = 0;
        if (second[i] == value)
            second[i] = 0;
    }
}
}
