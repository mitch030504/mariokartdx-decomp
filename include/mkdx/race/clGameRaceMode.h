// ---------------------------------------------------------------------------
// clGameRaceMode.h - the race game-mode object (vtable 0x00A09F74)
//
// RTTI clGameRaceMode, base clModeBase (vtable 0x00A09F48), 10 slots.
// The object is 8 bytes: vtable + a cell at +0x04 that holds the race block
// handle (corpus name: loader). The mode owns the 0x82C race block created by
// 0x749A90 and the global race-mode singletons released by Release().
// ---------------------------------------------------------------------------
#pragma once
#include "race_common.h"
namespace mkdx {
class clInitialDataLoader;
class clGameRaceMode;
class clRaceManager;
// clModeBase - RTTI clModeBase, vtable 0x00A09F48, 10 slots, 4-byte object.
// Only the slots this batch runs are named; the rest are placeholders.
class clModeBase {
public:
    virtual ~clModeBase();              // slot 0
    virtual void Slot1();               // slot 1
    virtual void Slot2();               // slot 2
    virtual void Slot3();               // slot 3
    virtual void Slot4();               // slot 4
    virtual void Slot5();               // slot 5
    virtual void Slot6();               // slot 6
    virtual void Slot7();               // slot 7
    virtual void Slot8();               // slot 8
    virtual void Slot9();               // slot 9
};
// 4-byte cell at clGameRaceMode+0x04 (corpus name: clInitialDataLoader*).
class clInitialDataLoader {
public:
    void *raceHandle;                   // +0x00  result of 0x749A90(race block)
};
// clGameRaceMode - RTTI, vtable 0x00A09F74, 10 slots, 8 bytes.
class clGameRaceMode : public mkdx::clModeBase {
public:
    clGameRaceMode();                   // 0x00801130 (this on the stack)
    ~clGameRaceMode() override;         // declared only: slot 0 is the deleting destructor below
    clGameRaceMode *Destroy(bool deleteThis); // 0x00801200 (slot 0, delete flag at [ebp+8])
    void ReleaseMode();                 // 0x008013D0 (slot 2)
    void Update(float deltaTime);       // 0x00801470 (slot 3)

    clInitialDataLoader *loader;        // +0x04
};
// Free functions of this group.
void InitRaceModeGlobals();             // 0x00801290
clInitialDataLoader *ReleaseModeHolder(clInitialDataLoader *holder); // 0x007728D0
void UnpackColor(float *out, uint32_t color);         // 0x00605270
// Minimal polymorphic views for released singletons whose classes live in
// other batches (only the vtable slot 0 release is used here).
class clRaceSettings { public: virtual ~clRaceSettings(); };
class clRaceDataNode { public: virtual ~clRaceDataNode(); };
class clRaceHudObject { public: virtual ~clRaceHudObject(); };
// Mode globals (roles LIKELY unless the subsystem doc proves them).
extern clRaceManager *g_raceManager;    // 0x00EAEE80  (race-flow.md §1.3)
extern float *g_colorTarget;            // 0x00EAF49C  float[4] written by UnpackColor
extern clRaceDataNode *g_raceData;      // 0x00EAEEB4  released by clGameRaceMode::Release
extern clFrameTick *g_raceUpdateA;      // 0x00EAEE60  per-frame object (vtable slot 7)
extern clFrameTick *g_raceUpdateB;      // 0x00EAEE64  per-frame object (vtable slot 7)
extern void *g_raceSceneHolder;         // 0x00EAEE68  4-byte cell -> 0xC3C-byte task
extern clRaceHudObject *g_raceHudObject; // 0x00EAEE9C  0x5CC-byte item-manager object
extern void *g_cabinetContext;          // 0x00EC2A08  cabinet/board context (race-flow.md §1.1)
// Helpers outside this group (guest VA in the comment).
void CrtStaticInit();                   // 0x0042FDF0
void ObjectDelete(void *object);        // 0x007673A0
void HolderTouch(clInitialDataLoader *holder); // 0x00690C30 (get_field_0x78 heuristic)
void ObjectRelease(void *object);      // 0x006904E0
void *RaceBlockInit(void *block);       // 0x00749A90  builds the 0x82C race block
void RaceBlockUpdate(void *handle);     // 0x00749D20
void *GameInputInit(void *object);      // 0x006CA210
void *TaskBaseInit(void *object);       // 0x00690430
void *ItemManagerLoadTables(void *object); // 0x006CB4C0
void BootMemberA();                    // 0x005F6220
void BootMemberB(int32_t value);        // 0x005F62C0
void RaceDataInit(void *settings);      // 0x007478C0
extern const double kColorByteScale;    // 0x00A17920
}
