// ---------------------------------------------------------------------------
// ui_common.h - shared declarations for the B19-ui reconstruction (chunk 4)
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/plans/re/... + the lifted bodies in
//          games/mariokartdx/generated/recomp_funcs_*.c
//
// This is a source reconstruction, not a drop-in replacement.  Guest calling
// conventions (this in EAX/ESI/on the stack) are written out as normal C++;
// each function's annotation records the register the lift really uses.
// Layout comments (+0xNN) are byte offsets in the guest object and come from
// the type corpus (docs/re/types/mkdx_types.h) or the lifted stores/loads.
// ---------------------------------------------------------------------------
#pragma once
#include <cstddef>
#include <cstdint>
#include <new>
namespace mkdx {
class clSequenceManager;
class clScene;
class clSceneManager;
struct SequenceResource;
struct SharedBlock;
using u8 = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using f32 = float;
// ---------------------------------------------------------------------------
// Guest globals touched by this subsystem (file-scope objects of the process)
// ---------------------------------------------------------------------------
extern clSequenceManager *g_sequenceManager;      // 0x00EAEE58
extern clSceneManager *g_sceneManager;       // 0x00EAEE6C clSceneManager singleton
extern void *g_networkOwner;                      // 0x00EAEE78
extern void *g_sequenceResource;                  // 0x00EAF014
extern int32_t g_liveBlockCount;                  // 0x00EAF02C
extern void *g_cloneBattleScene;               // 0x00EBC650
extern void *g_cloneBattleSceneRef;            // 0x00EBC654
extern uint8_t g_netSyncFlag;                     // 0x00EAEED4
extern void *g_netSyncObject;                     // 0x00EC3750
    namespace xelib {
struct clTaskManager;
// The network manager [0x00EC3750] (docs/plans/re/classes-managers.md §6.1):
// only the prefix this batch reads is modelled.
struct clNetwork {
    void *vtable;                      // +0x00
    void *field04;                     // +0x04  owner of the slot array
};
// Task name string. The corpus records the MSVC std::string SSO layout
// (16-byte buffer, size at +0x10, capacity at +0x14) but assignment goes
// through the xelib helper 0x00833670, which receives the string in ESI,
// so it is modelled as its own type rather than std::string.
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
    virtual void Slot1();               // slot 1 (no-op in this family)
    virtual void Update(float deltaTime); // slot 2
    virtual void Slot3();               // slot 3 (no-op)
    virtual void Slot4();               // slot 4 (no-op)
    virtual bool Slot5();               // slot 5 (returns false)
    virtual const char *Name();         // slot 6 (0x00754F20)

    int32_t taskType;                   // +0x04
    int32_t taskState;                  // +0x08
    clTaskBase *taskPrev;               // +0x0C
    clTaskBase *taskNext;               // +0x10
    int32_t taskField14;                // +0x14
    uint16_t taskFlags;                 // +0x18
    uint16_t taskPad1A;                 // +0x1A
    TaskName taskName;                  // +0x1C
    uint32_t taskPad34;                 // +0x34 (never written by any ctor)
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
    clTaskManagerEntry *listsA;         // +0x08  task-type index used here
    int32_t field0C;                    // +0x0C
    int32_t field10;                    // +0x10
    clTaskManagerEntry *listsB;         // +0x14
    clTaskManagerEntry *listsC;         // +0x18
    int32_t field1C;                    // +0x1C
};
    }
// The task manager singleton [0x00EC3740] (declared after xelib types).
extern xelib::clTaskManager *g_taskManager;        // 0x00EC3740
extern void *g_stateGate;                         // 0x00EC374C
extern xelib::clNetwork *g_network;                // 0x00EC3750
extern void *g_sequenceNetState;                   // 0x00EAEE74
extern int32_t g_netOwnSlot;                   // 0x00A7AF18 own network slot 0..3
extern void *g_player;                            // 0x00EAEE5C
extern void *g_cardState;                         // 0x00EC3738  role LIKELY: card-state object reset by the Banapass sequence
extern void *g_raceSettings;                      // 0x00EC2A34  race settings block (race-flow.md:507)
extern void *g_qrScanState;                       // 0x00EC3758  LIKELY QR scan state (global-tables.md entry 20)
extern void *g_raceData;                          // 0x00EAEE7C  clRaceData singleton
extern void *g_raceManager;                       // 0x00EAEE80  race manager task
extern void *g_titleSelectOwner;                  // 0x00EAEE70
extern void *g_cloneLoadOwner;                    // 0x00EC2A0C
extern void *g_menuRoot;                          // 0x00EC2A08
extern uint8_t g_demoLoaderFlag;                   // 0x00EAD0ED  LIKELY: demo-loader active byte
extern void *g_cloneLoadHandlerTable[];            // 0x00A7A170
// Guest operator new (0x00830CA0) and operator delete (IAT 0x00943480).
void *AllocGuestBlock(size_t size);
// Minimal polymorphic view of a guest object's vtable. Slots are numbered
// after MSVC order; only the ones this batch calls are named.
#include "mkdx/Releasable.h" // canonical Releasable (union of the family views)
// Shared-ownership control block used by the clone-battle-scene globals.
struct SharedBlock {
    int32_t strong;                     // +0x00
    int32_t weak;                       // +0x04
    uint32_t strongCount;               // +0x00  // recovered from batch variant
    uint32_t weakCount;                 // +0x04  // recovered from batch variant
};
// Container at [0x00EAF014]: destroyed by 0x00755CD0.
struct SequenceResource {
    virtual ~SequenceResource();        // +0x00
    uint8_t resourcePad04[0x0C];         // +0x04..0x10
    void *resourceElements;             // +0x10  array of 0xA elements, 0x38 bytes each
    uint8_t resourcePad14[0x230];        // +0x14..0x244
    void *resourceOwnedObject;          // +0x244
};
// ---------------------------------------------------------------------------
// External (out-of-batch) functions referenced by name
// ---------------------------------------------------------------------------
void ReleaseNetworkOwner(void *owner);                 // 0x007BAA80
void ConstructCloneBattleScene(void *scene);           // 0x007DA0A0
void UpdateQrScene(void *qr);                          // 0x0079A310
void CopyQrSlot(void *dst);                            // 0x00799550 (ring source in ESI)
void *BuildRaceBlock(void *block);                     // 0x00749A90
void ReleaseSceneObject(void *object, int arg);         // 0x00800B20
void DestroySequenceVector(void *begin, uint32_t elemSize,
                           uint32_t count, void (*dtor)(void *)); // 0x008C69E3
void DestroySequenceElement(void *element);             // 0x00625D90
int32_t QueryNetworkSyncState();                       // 0x0071D870
bool QueryStateGate(void *gate);                        // 0x00605730
// Default task name literal stored at 0x009F48D0 ("f:\workspace\rom...").
extern const char kDefaultTaskName[];
// MSVCR100 sprintf_s, imported at IAT 0x009434C4.
extern "C" int sprintf_s(char *buffer, size_t size, const char *format, ...);
// Demo cancel block (race-flow.md:111): the +0x1A byte cancels the running demo.
struct DemoCancelBlock {
    uint8_t pad00[0x1A];               // +0x00
    uint8_t cancelFlag;               // +0x1A
};
extern DemoCancelBlock *g_demoCancelBlock;        // 0x00EAF4BC
// Minimal view of clGameInput (+0x0C state block); the full class lives in
// mkdx/game/input/clGameInput.h and includes a different family of headers.
struct clGameInputView {
    uint8_t pad_00[0x0C];
    int32_t field_0C;                   // +0x0C
};
extern clGameInputView *g_gameInput;              // 0x00EAEE60
// Camera state (symbols-structures.md:255): [0x00EC29F4] -> +0x10 view, +0x80 word.
struct CameraView {
    uint8_t pad00[0x80];               // +0x00
    uint32_t flags80;                 // +0x80
};
struct CameraState {
    uint8_t pad00[0x10];               // +0x00
    union {
        CameraView *view;             // +0x10
        uint8_t *field_10;            // +0x10  byte view used by clSequenceEnding
    };
};
using clCameraState = CameraState;
extern CameraState *g_cameraState;            // 0x00EC29F4 camera state (symbols-structures.md)
extern void *g_fontData;                          // 0x00A8F474  font data object (asset_txbn argument)
extern void *g_sceneObject;                       // 0x00EAEE90
extern void *g_cursorRegistry;                    // 0x00EAEE9C
extern void *g_appCameraManager;                  // 0x00EAD0B4  clAppCameraManager (classes-managers.md)
extern void *g_gameState;                         // 0x00EC29CC  "game state" / dstate (race-flow.md:116)
// Model of a guest virtual call: fetches vtable[slot] (slot = byte offset / 4)
// and calls it with the object as `this` and one stack argument. Used where a
// deep scene interface's slot meaning is not established.
inline bool CallVtableSlotBool(void *object, int slot)
{
    void **vtable = *reinterpret_cast<void ***>(object);
    typedef bool (*Fn)(void *);
    return reinterpret_cast<Fn>(vtable[slot])(object);
}
inline int CallVtableSlot(void *object, int slot, int arg = 0)
{
    void **vtable = *reinterpret_cast<void ***>(object);
    typedef int (*Fn)(void *, int);
    return reinterpret_cast<Fn>(vtable[slot])(object, arg);
}
inline int CallVtableSlot2(void *object, int slot, int arg0, int arg1)
{
    void **vtable = *reinterpret_cast<void ***>(object);
    typedef int (*Fn)(void *, int, int);
    return reinterpret_cast<Fn>(vtable[slot])(object, arg0, arg1);
}
using i32 = int32_t;
// ---------------------------------------------------------------------------
// Guest globals with an established role (address in the comment)
// ---------------------------------------------------------------------------
extern int32_t g_crtBlockCount;               // 0x00EAF02C crt block count (global-tables #7)
extern void *g_pNetwork;                       // 0x00EC3750 MKDX_GLOBAL_G_PNETWORK
extern void *g_netState;                       // 0x00EAEE74 last-built SequenceNetState
extern void *g_qrScene;                        // 0x00EC3758 QR scan state singleton
extern void *g_pRaceData;                      // 0x00EAEE7C MKDX_GLOBAL_G_PRACEDATA
extern void *g_pRaceManager;                   // 0x00EAEE80 MKDX_GLOBAL_G_PRACEMANAGER
extern void *g_pSequenceManager;              // 0x00EAEE58 MKDX_GLOBAL_G_PSEQUENCEMANAGER
extern void *g_pGameInput;                    // 0x00EAEE60 MKDX_GLOBAL_G_PGAMEINPUT
extern void *g_pMenuObject;                   // 0x00EAEE70 cabinet/menu object (boot-sequence.md)
extern void *g_pTaskManager;                  // 0x00EC3740 MKDX_GLOBAL_G_PTASKMANAGER
// The guest allocator/free used through the IAT (0x00830CA0 / 0x00943480).
void *AllocGuestBlock(u32 size);
void FreeGuestBlock(void *block);
// ---------------------------------------------------------------------------
// Sequence helper objects
// ---------------------------------------------------------------------------
// 8-byte helper owned by clSequenceMenuNetBase at +0x2C.
class SequenceNetSlots {
public:
    SequenceNetSlots();                 // 0x006F7F40
    u32 field_00;                       // +0x00
    u32 field_04;                       // +0x04
};
// One 0x14-byte channel record inside SequenceNetState.  The 0x14 stride is
// proven by the unrolled ctor 0x00720610 (sentinels at +0x00/+0x08, the 0x4650
// timeout at +0x04, the phase word at +0x0C, the state byte at +0x0E and the
// dword at +0x10).  The +0x10 word is written as a byte in the ctor loop but as
// a dword for the last record (0x0072061F), so both views are kept.
struct SequenceNetChannel {
    int32_t field_00;                   // +0x00 initialised to -1
    int32_t timeout;                    // +0x04 initialised to 0x4650
    int32_t field_08;                   // +0x08 initialised to -1
    uint16_t phase;                     // +0x0C
    uint8_t state;                      // +0x0E
    uint8_t flag_0F;                    // +0x0F never written
    union {
        int32_t tail;                   // +0x10 sentinel -1 / net slot index
        uint8_t field_10;               // +0x10 byte view stored by the ctor loop
    };
};
static_assert(sizeof(SequenceNetChannel) == 0x14, "lift 0x00720610 strides channels by 0x14");
// 0x60-byte network state object owned by the menu-net sequences at +0x28.
// Layout proven by the ctor 0x00720610: word +0x58, dword +0x5C, and the
// dword at +0x54 is the last channel record's +0x10 word.
class SequenceNetState {
public:
    SequenceNetState();                 // 0x00720610
    uint8_t active;                     // +0x00 (g_netSyncObject != 0)
    uint8_t pad_01[3];                  // +0x01
    uint8_t flag_04;                    // +0x04
    uint8_t pad_05[3];                  // +0x05
    SequenceNetChannel channels[4];     // +0x08, stride 0x14
    uint16_t field_58;                  // +0x58
    uint16_t pad_5A;                    // +0x5A
    int32_t field_5C;                   // +0x5C
};
static_assert(sizeof(SequenceNetState) == 0x60, "lift 0x00720610 touches up to +0x5C");
// clSequenceManager is declared canonically in clSequenceManager.h; only the
// forward declaration at the top of this file is needed here.
// ---------------------------------------------------------------------------
// clSceneManager - canonical definition (merged from clSequenceManager.h and
// clScene.h; the two views are both kept, with unions where they overlap).
// ---------------------------------------------------------------------------
class clSceneManager {
public:
    void ReleaseResources();            // 0x007BD8C0
    void AdvancePhase();                // 0x007BDAA0

    uint32_t scenePad00[4];             // +0x00..0x10
    union { int32_t scenePhase; int32_t field_10; }; // +0x10  -1 = idle
    union { void *sceneWholeScene; clScene *activeScene; }; // +0x14
    void *sceneField18;                // +0x18
    void *sceneCreditCount;            // +0x1C
    void *sceneCredit;                 // +0x20
    void *sceneRevision;               // +0x24
    uint8_t scenePad28[0x64];           // +0x28..0x8C
    uint8_t sceneB2F;                   // +0x2F
    uint8_t sceneB60;                  // +0x60
    uint8_t sceneB6B;                  // +0x6B
    uint32_t sceneField70;             // +0x70
    uint32_t sceneField74;             // +0x74
    uint8_t sceneB7C;                   // +0x7C
    uint8_t sceneB7D;                  // +0x7D
    uint8_t sceneC5;                    // +0xC5
    void *sceneField8C;                // +0x8C
    void *sceneField90;                // +0x90
    void *sceneArray94[4];             // +0x94..0xA4
    uint8_t pad_A4[0xD4 - 0xA4];       // +0xA4..0xD4
    int32_t field_D4;                 // +0xD4
    uint8_t field_D8;                 // +0xD8
    uint8_t field_D9;                 // +0xD9
    uint8_t pad_DA[2];
    int32_t field_DC;                 // +0xDC
    int32_t field_E0;                 // +0xE0
};
}
// MSVCR100 secure formatted output.  Reached in the guest through the IAT
// slot at 0x009434C4; the lift sees an indirect call, not a direct one.
extern "C" int sprintf_s(char *buffer, size_t size, const char *format, ...);
