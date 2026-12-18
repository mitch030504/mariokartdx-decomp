// ---------------------------------------------------------------------------
// clGameRaceMode.cpp - the race game-mode object (vtable 0x00A09F74)
//
// The object is 8 bytes: vtable + loader cell. It creates the 0x82C race
// block, steps it every frame and releases the race-mode singletons.
// The SEH frames in the lifts are compiler output and are not reconstructed.
// ---------------------------------------------------------------------------
#include "clGameRaceMode.h"
#include "clRaceManager.h"
namespace mkdx {
// 0x00605270 - unpack a packed 0xAARRGGBB colour into four floats scaled by
// the double at 0x00A17920. Output pointer in ECX, colour in EAX.
// @lift 00605270
// @this none   (the output float[4] pointer arrives in ecx, the colour in eax)
// @class none
// @branches 0
// @indirect 0
void UnpackColor(float *out, uint32_t color)
{
    out[0] = static_cast<float>(((color >> 16) & 0xFF) * kColorByteScale);
    out[1] = static_cast<float>(((color >> 8) & 0xFF) * kColorByteScale);
    out[2] = static_cast<float>((color & 0xFF) * kColorByteScale);
    out[3] = static_cast<float>(((color >> 24) & 0xFF) * kColorByteScale);
}
// 0x007728D0 - destroy a loader cell and the object it owns, then free the
// cell itself. Returns the cell pointer (EAX = ESI).
// @lift 007728D0
// @this esi
// @class clInitialDataLoader
// @branches 1
// @indirect 2
// @extra 0x00 (the lift accesses [esi] with no offset expression)
clInitialDataLoader *ReleaseModeHolder(clInitialDataLoader *holder)
{
    HolderTouch(holder);                     // 0x00690C30
    void *owned = holder->raceHandle;         // +0x00
    if (owned != nullptr) {
        ObjectRelease(owned);                // 0x006904E0
        --g_liveBlockCount;
        ::operator delete(owned);
        holder->raceHandle = nullptr;
    }
    --g_liveBlockCount;
    ::operator delete(holder);
    return holder;
}
// 0x00801130 - constructor. Original ABI: the object is passed on the stack
// and returned in EAX (`ret 4`); it creates the 4-byte loader cell and the
// 0x82C race block inside it.
// @lift 00801130
// @this esi   (esi = [ebp+8])
// @class clGameRaceMode
// @branches 3
// @indirect 1
clGameRaceMode::clGameRaceMode()
{
    loader = nullptr;                        // +0x04
    CrtStaticInit();                         // 0x0042FDF0

    if (g_raceManager != nullptr) {           // 0x00EAEE80
        delete g_raceManager;                // vtable slot 0, arg 1
        g_raceManager = nullptr;
    }

    clInitialDataLoader *cell =
        static_cast<clInitialDataLoader *>(::operator new(4)); // 0x00830CA0
    if (cell != nullptr) {
        cell->raceHandle = nullptr;
        void *block = ::operator new(0x82C);
        if (block != nullptr) {
            cell->raceHandle = RaceBlockInit(block); // 0x00749A90
            loader = cell;
        } else {
            cell->raceHandle = nullptr;
            loader = cell;
        }
    } else {
        loader = nullptr;
    }
}
// 0x00801200 - deleting destructor (vtable slot 0). Releases the mode
// resources, destroys the loader cell, restores the base vtable and frees
// the object when the delete flag (byte [ebp+8]) has bit 0.
// @lift 00801200
// @this edi   (edi = ecx at entry)
// @class clGameRaceMode
// @branches 2
// @indirect 1
clGameRaceMode *clGameRaceMode::Destroy(bool deleteThis)
{
    ReleaseMode();                           // 0x008013D0
    if (loader != nullptr) {
        ObjectDelete(loader);                // 0x007673A0
        loader = nullptr;
    }
    if (deleteThis & 1) {
        --g_liveBlockCount;
        ::operator delete(this);
    }
    return this;
}
// 0x00801290 - create the race-mode singletons when missing. No `this`: it
// is a free function over the mode globals.
// @lift 00801290
// @this none
// @branches 11
// @indirect 0
void InitRaceModeGlobals()
{
    if (g_raceSettings == nullptr) {          // 0x00EAEE7C
        void *settings = ::operator new(8);
        if (settings != nullptr)
            RaceDataInit(settings);          // 0x007478C0
        else
            settings = nullptr;
        g_raceSettings = static_cast<clRaceSettings *>(settings);
    }

    if (g_colorTarget != nullptr)            // 0x00EAF49C
        UnpackColor(g_colorTarget, 0xFF000000);       // 0x00605270

    if (g_raceUpdateA == nullptr) {           // 0x00EAEE60
        void *object = ::operator new(0x20);
        if (object != nullptr)
            object = GameInputInit(object);  // 0x006CA210 (this in EAX)
        else
            object = nullptr;
        g_raceUpdateA = static_cast<clFrameTick *>(object);
    }

    if (g_raceSceneHolder == nullptr) {       // 0x00EAEE68
        clInitialDataLoader *cell =
            static_cast<clInitialDataLoader *>(::operator new(4));
        if (cell != nullptr) {
            void *task = ::operator new(0xC3C);
            cell->raceHandle = (task != nullptr) ? TaskBaseInit(task) : nullptr; // 0x00690430
        } else {
            cell = nullptr;
        }
        g_raceSceneHolder = cell;
    }

    if (g_raceHudObject == nullptr) {         // 0x00EAEE9C
        void *object = ::operator new(0x5CC);
        g_raceHudObject = static_cast<clRaceHudObject *>(
            (object != nullptr) ? ItemManagerLoadTables(object) : nullptr); // 0x006CB4C0
    }

    if (g_cabinetContext != nullptr) {        // 0x00EC2A08
        BootMemberA();                       // 0x005F6220
        BootMemberB(1);                      // 0x005F62C0
    }
}
// 0x008013D0 - release the race-mode globals (vtable slot 2). Ignores `this`.
// @lift 008013D0
// @this none
// @branches 6
// @indirect 4
void clGameRaceMode::ReleaseMode()
{
    if (g_colorTarget != nullptr)
        UnpackColor(g_colorTarget, 0xFF000000);       // 0x00605270

    if (g_raceData != nullptr) {              // 0x00EAEEB4
        delete g_raceData;
        g_raceData = nullptr;
    }
    if (g_raceManager != nullptr) {           // 0x00EAEE80
        delete g_raceManager;
        g_raceManager = nullptr;
    }

    CrtStaticInit();                         // 0x0042FDF0

    if (g_raceHudObject != nullptr) {         // 0x00EAEE9C
        delete g_raceHudObject;
        g_raceHudObject = nullptr;
    }
    if (g_raceSceneHolder != nullptr) {       // 0x00EAEE68
        ReleaseModeHolder(static_cast<clInitialDataLoader *>(g_raceSceneHolder)); // 0x007728D0
        g_raceSceneHolder = nullptr;
    }
    if (g_raceSettings != nullptr) {          // 0x00EAEE7C
        delete g_raceSettings;
        g_raceSettings = nullptr;
    }
}
// 0x00801470 - per-frame update (vtable slot 3): step both global objects and
// the race block.
// @lift 00801470
// @this esi   (esi = ecx at entry)
// @class clGameRaceMode
// @branches 2
// @indirect 2
void clGameRaceMode::Update(float deltaTime)
{
    if (g_raceUpdateA != nullptr)             // 0x00EAEE60
        g_raceUpdateA->Tick(deltaTime);           // slot 7 (vtable +0x1C)
    if (g_raceUpdateB != nullptr)             // 0x00EAEE64
        g_raceUpdateB->Tick(deltaTime);           // slot 7 (vtable +0x1C)
    RaceBlockUpdate(loader->raceHandle);      // 0x00749D20
}
}
