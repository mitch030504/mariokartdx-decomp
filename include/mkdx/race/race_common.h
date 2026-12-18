// ---------------------------------------------------------------------------
// race_common.h - shared prefix of the B21-race reconstruction
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Evidence: the lifted bodies (lift/<VA>.c), the type corpus
//           (docs/validation/RE/types/full-1141/mkdx_types.h) and the
//           subsystem documents in docs/plans/re/.
//
// Only the xelib manager prefix, the race-state interface and the process
// globals shared by several race groups live here. Every group header adds
// its own class and includes this one.
//
// Layout comments (+0xNN) are byte offsets in the guest object.
// ---------------------------------------------------------------------------
#pragma once
#include <cstddef>
#include <cstdint>
#include <new>
namespace mkdx {
// ---------------------------------------------------------------------------
// Guest globals shared by several race groups
// ---------------------------------------------------------------------------
class clGameRoot;
class clRacerList;
class clRaceManager;
class clRivalCarData;
class clRaceScene;
class clRaceStateInterface;
class clRaceSettings;
// ---------------------------------------------------------------------------
// clRivalCarData - [0x00EAEEA4], 0x35C bytes (allocated at 0x007708FE and
// constructed by 0x00672E00). cont-ai: the definition moved to ai.h so it can
// lay out the 0x9C records it shares with clRivalProfile; the earlier
// records[8]-at-+0x180 sketch was wrong (0x00747FEF writes record[i] + 0x98:
// 0x180 = 0xE8 + 0x98).
// ---------------------------------------------------------------------------
class clRivalCarData;
    namespace xelib {
// Task-name string. The type corpus records the MSVC std::string SSO layout
// (16-byte buffer, size at +0x10, capacity at +0x14); assignment goes through
// the xelib helper 0x00833670, which receives the string in ESI.
class TaskName {
public:
    bool empty() const { return size_ == 0; }
    void assign(const char *text);      // 0x00833670
    const char *c_str() const
    {
        return capacity_ >= 0x10 ? storage_.heap : storage_.sso;
    }
    bool hasHeapStorage() const { return capacity_ >= 0x10; }
    char *heapData() { return storage_.heap; }
    void reset()
    {
        capacity_ = 0xF;
        size_ = 0;
        storage_.sso[0] = 0;
    }
private:
    union Storage {
        char sso[16];
        char *heap;
    } storage_;                         // object +0x00
    uint32_t size_;                     // object +0x10
    uint32_t capacity_;                 // object +0x14
};
// Common prefix of every manager class ("task node").
// RTTI xelib::clTaskBase, vtable 0xA101D0, 7 slots.
struct clTaskBase {
    explicit clTaskBase(int32_t type);

    virtual ~clTaskBase();              // slot 0
    virtual void Slot1();               // slot 1
    virtual void Update(float deltaTime); // slot 2
    virtual void Slot3();               // slot 3
    virtual void Slot4();               // slot 4
    virtual bool Slot5();               // slot 5
    virtual const char *Name();         // slot 6

    int32_t taskType;                   // +0x04
    int32_t taskState;                  // +0x08
    clTaskBase *taskPrev;               // +0x0C
    clTaskBase *taskNext;               // +0x10
    int32_t taskField14;                // +0x14
    uint16_t taskFlags;                 // +0x18
    uint16_t taskPad1A;                 // +0x1A
    TaskName taskName;                  // +0x1C (buffer, length +0x2C, capacity +0x30)
    uint32_t taskPad34;                 // +0x34
};
struct clTaskManagerEntry {
    clTaskBase *head;                   // +0x00
    clTaskBase *tail;                   // +0x04
    uint8_t flag;                       // +0x08
    uint8_t pad[3];
};
struct clTaskManager {
    void *managerVtable;                // +0x00
    int32_t typeCount;                  // +0x04
    clTaskManagerEntry *listsA;         // +0x08
    int32_t field0C;                    // +0x0C
    int32_t field10;                    // +0x10
    clTaskManagerEntry *listsB;         // +0x14
    clTaskManagerEntry *listsC;         // +0x18
    int32_t field1C;                    // +0x1C
};
    }
extern xelib::clTaskManager *g_taskManager;   // 0x00EC3740
extern int32_t g_liveBlockCount;              // 0x00EAF02C
extern void *g_stateGate;                    // 0x00EC374C
extern clGameRoot *g_gameRoot;               // 0x00EAD0B0
extern clRacerList *g_racerList;              // 0x00EAEE90
extern clRivalCarData *g_rivalData;           // 0x00EAEEA4
extern clRaceSettings *g_raceSettings;        // 0x00EAEE7C
extern int32_t g_gameMode;                   // 0x00EB8F88
extern int32_t g_courseId;                   // 0x00EB8FA4
extern void * g_attractLoader;          // 0x00EAF4B0
extern void *g_soundManager;                  // 0x00EC2A34
// Polymorphic view of any guest object released through vtable slot 0.
#include "mkdx/Releasable.h" // canonical Releasable (union of the family views)
// ---------------------------------------------------------------------------
// clRaceStateInterface - common prefix of the ten race-state objects.
// RTTI clRaceStateInterface, vtable 0x9F42BC, 5 slots. Every state object
// holds the manager at +0x04 and the embedded race block at +0x08.
// ---------------------------------------------------------------------------
class clRaceStateInterface {
public:
    clRaceStateInterface();             // 0x0074FC60 (installs vtable 0x9F42BC)
    virtual ~clRaceStateInterface();    // slot 0
    virtual void Init();                // slot 1
    virtual void Leave();               // slot 2
    virtual void Update(float dt);      // slot 3
    virtual void Slot4();               // slot 4

    void *owner;                        // +0x04
    void *raceBlock;                    // +0x08
    int32_t stateId;                    // +0x0C

    clRaceStateInterface *Destroy(bool deleteThis); // 0x00754D80 (slot 0, ret 4)
};
// ---------------------------------------------------------------------------
// clFrameTick - an object stepped once per frame. Only the guest's slot 7
// (vtable +0x1C) is called in this batch; the six preceding slots are not
// modelled.
// ---------------------------------------------------------------------------
class clFrameTick {
public:
    virtual void Tick(float deltaTime);  // guest vtable slot 7 (+0x1C)
};
// ---------------------------------------------------------------------------
// clRaceScene - the object pointed to by clRaceManager's race block at +0x48.
// Only the slots this batch calls are named; the vtable layout is LIKELY.
// ---------------------------------------------------------------------------
class clRaceScene {
public:
    virtual void Slot0();               // slot 0
    virtual void Slot1();               // slot 1
    virtual void Update(float dt);      // slot 2 (vtable +0x08)
    virtual void Slot3();               // slot 3
    virtual void Slot4();               // slot 4
    virtual void Slot5();               // slot 5
    virtual void Slot6();               // slot 6
    virtual void Slot7();               // slot 7
    virtual void *PlayerCar();          // slot 8 (vtable +0x20) LIKELY
};
// ---------------------------------------------------------------------------
// clGameRoot - [0x00EAD0B0], the game/demo root object. Only the fields this
// batch touches are named (from the lifts that use them).
// ---------------------------------------------------------------------------
class clGameRoot {
public:
    uint8_t pad_0000[0x4498];            // +0x0000
    void *raceDemoObject;               // +0x4498  float field at +0x380 is cleared
    uint8_t pad_449C[0xA];               // +0x449C
    uint8_t rankThresholdHit;           // +0x44A6
    uint8_t pad_44A7[0x1B09];            // +0x44A7
    int32_t field_5FB0;                  // +0x5FB0
};
// ---------------------------------------------------------------------------
// clRacerList - [0x00EAEE90]. vtable +0x18 returns racer i (race-flow.md
// §1.1); +0x34 is the per-slot query used by the race-manager destructor.
// ---------------------------------------------------------------------------
class clRacerList {
public:
    virtual void *GetRacer(int index);       // slot 6 (vtable +0x18)
    virtual void *Slot7();                   // slot 7
    virtual void *Slot8();                   // slot 8
    virtual void *Slot9();                   // slot 9
    virtual void *Slot10();                  // slot 10
    virtual void *Slot11();                  // slot 11
    virtual void *Slot12();                  // slot 12
    virtual void *GetRacerBySlot(int slot);   // slot 13 (vtable +0x34) LIKELY
};
// ---------------------------------------------------------------------------
// clRivalCarData - [0x00EAEEA4]. The race-manager destructor snapshots each
// racer's rank into records of 0x9C bytes starting at object +0x180.
// ---------------------------------------------------------------------------
struct clRivalRecord {
    int32_t rank;                       // +0x0000 (object +0x180 + i*0x9C)
    uint8_t pad_0004[0x98];              // +0x0004
};
class clRivalCarData {
public:
    uint8_t pad_0000[0x180];             // +0x0000
    clRivalRecord records[8];           // +0x0180, stride 0x9C
};
// ---------------------------------------------------------------------------
// clRaceMapObject - base of the race map objects (partition group
// clRaceMapObject; the shared helper 0x0072E840 lives there). Only the fields
// the map-object vtable slots touch are named.
// ---------------------------------------------------------------------------
class clRaceMapObject {
public:
    virtual bool Slot4();               // slot 4 (vtable +0x10)
    void MapObjectNotify();             // 0x0072E840 (called with this in ECX)
    uint8_t pad_0004[0x60];              // +0x0004
    int32_t *bitArray;                  // +0x0064
    int32_t bitCount;                   // +0x0068
    uint8_t pad_006C[0x8];               // +0x006C
    float field_74;                     // +0x0074
};
}
