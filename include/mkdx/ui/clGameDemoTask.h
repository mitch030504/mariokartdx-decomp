// ---------------------------------------------------------------------------
// clGameDemoTask.h - the demo-task family (clGameDemoBaseTask subclasses).
// C08/C20/C27 share one layout; only their static string pointer differs.
// ---------------------------------------------------------------------------
#pragma once
#include "clGameDemoBaseTask.h"
#include "ui_common.h"
namespace mkdx {
// Embedded polymorphic sub-object at owner +0x58: its vtable pointer is the
// first word and the virtuals are called with `this = &sub`.
struct GameDemoSubObject {
    void *vtable;                     // +0x00
};
// Object owned at +0x50 / +0x54 of a demo task.
struct GameDemoObject {
    uint8_t pad00[0x58];               // +0x00
    GameDemoSubObject sub;           // +0x58
    uint8_t pad5C[0x18];             // +0x5C
    uint8_t field74;                 // +0x74
};
class clGameDemoTaskBase {
public:
    virtual void Release(bool deleteThis);          // slot 0 (per class)
    virtual void Configure(GameDemoObject *a, GameDemoObject *b); // slot 7
    virtual void Drive(float dt);                    // slot 15
    virtual void DriveTail();                        // slot 16

    uint8_t field18;                  // +0x18
    uint8_t pad19[0x1F];              // +0x19
    int32_t field38;                  // +0x38
    int32_t field3C;                  // +0x3C
    uint8_t pad40[0x04];              // +0x40
    void *field44;                    // +0x44  clProductCamera (C03)
    uint8_t pad48[0x08];              // +0x48
    GameDemoObject *field50;          // +0x50
    GameDemoObject *field54;          // +0x54
};
// Concrete demo tasks reconstructed in this chunk. Each has its own RTTI
// vtable; only the overridden slots are listed.
class clGameDemoTask_C23 : public clGameDemoTaskBase { // vtable 0x009BC134
public:
    void Release(bool deleteThis) override;        // 0x006195B0
    void Configure(GameDemoObject *a, GameDemoObject *b) override; // 0x006195F0
    void Drive(float dt) override;                 // 0x00619640
    void DriveTail() override;                     // 0x00619670
};
class clGameDemoTask_C03 : public clGameDemoTaskBase { // vtable 0x009BB73C
public:
    void Release(bool deleteThis) override;        // 0x00614600
    void Configure(GameDemoObject *a, GameDemoObject *b) override; // 0x00614640
    void Drive(float dt) override;                 // 0x00614750
    void DriveTail() override;                     // 0x00614790
    void CheckSceneGate(float dt);                 // 0x00619D40
};
class clGameDemoTask_C11 : public clGameDemoTaskBase { // vtable 0x009BBAFC
public:
    void Release(bool deleteThis) override;        // 0x00616040
    void Configure(GameDemoObject *a, GameDemoObject *b) override; // 0x00616080
    void Drive(float dt) override;                 // 0x00616100
    void DriveTail() override;                     // 0x00616150
};
// clGameDemoBaseTask teardown helpers (out of chunk).
void clGameDemoBaseTask_vtable_init(void *task); // 0x00613920
void clGameDemoBaseTask_update_a(void *task);     // 0x00613DA0
void clGameDemoBaseTask_update_b(void *task);     // 0x00613E10
// Invokes the virtual at vtable byte offset `byteOffset` of owner->sub (+0x58).
template <typename... Args>
int32_t InvokeSub58(GameDemoObject *owner, int byteOffset, Args... args)
{
    using Fn = int32_t (*)(GameDemoSubObject *, Args...);
    Fn fn = reinterpret_cast<Fn>(
        reinterpret_cast<void **>(owner->sub.vtable)[byteOffset / 4]);
    return fn(&owner->sub, args...);
}
// The object embedded at [handler+0x58]. Its vtable slots are called with a
// global pointer plus one value; only the slots this batch calls are modelled.
class DemoSceneObject {
public:
    virtual void SceneSlot0();
    virtual void SceneSlot1();
    virtual void SceneSlot2(int32_t arg);                // +0x08
    virtual void SceneSlot3();
    virtual void SceneSlot4();
    virtual void SceneSlot5(void *arg, uint32_t value);  // +0x14
    virtual void SceneSlot6();
    virtual void SceneSlot7();
    virtual uint8_t SceneSlot8(void *arg);               // +0x20
    virtual void SceneSlot9();
    virtual void SceneSlot10();
    virtual void SceneSlot11();
    virtual int32_t SceneSlot12(void *arg);             // +0x30
};
// A scene handler owned at task+0x50. Only the prefix up to the embedded
// object is modelled; the object starts at +0x58 (its vtable is its first
// dword, so the call takes &handler->object58 as `this`).
struct DemoSceneHandler {
    uint8_t pad00[0x58];                            // +0x00
    DemoSceneObject object58;                      // +0x58
};
// Common prefix of the demo tasks. The +0x44..+0x4C dwords and the tail at
// +0x70..+0xA4 are only interpreted by C16 (recorded here so one prefix serves
// the whole family); the other tasks never touch them.
// ---------------------------------------------------------------------------
// Base-task helpers (outside this chunk; resolved by name in the mapping)
// ---------------------------------------------------------------------------
// 0x00613920 - base teardown called by every demo-task destructor after it
// installs its own vtable (symbol map: clGameDemoBaseTask__vtable_init).
void DestroyGameDemoTaskBase(void *object);
// 0x00613DA0 / 0x00613E10 - base update variants; the object is read from EDI
// (custom ABI, symbol map: clGameDemoBaseTask__update / __update_b).
void UpdateGameDemoTaskA(void *object);
void UpdateGameDemoTaskB(void *object);
// Scene-argument globals read by the task slots (one per concrete class).
extern void *g_demoSceneArg_C06;                    // 0x00A95824
extern void *g_demoSceneArg_C10;                    // 0x00A95838
extern void *g_demoSceneArg_C18;                    // 0x00A95868
extern void *g_demoSceneArg_C25;                    // 0x00A95884
// Scene/index singleton [0x00EC29CC]: +0x04 index, +0x10 index table. The
// object selected from it owns +0x2570 (a 0x740-byte block in C10's scene).
extern void *g_demoSceneRoot;                       // 0x00EC29CC
// ---------------------------------------------------------------------------
// Vtables by type
// ---------------------------------------------------------------------------
class clGameDemoTask_C06 : public clGameDemoBaseTask {
public:
    clGameDemoTask_C06 *Release(bool deleteThis);  // 0x006150A0 (slot 0, vtable 0x009BB8E4)
    void Slot7(DemoSceneHandler *sceneHandler, void *second); // 0x006150E0
    void Slot15();                                 // 0x00615130
    void Slot16();                                 // 0x00615160
};
class clGameDemoTask_C10 : public clGameDemoBaseTask {
public:
    clGameDemoTask_C10 *Release(bool deleteThis);  // 0x00615EB0 (slot 0, vtable 0x009BBAB4)
    void Slot7(DemoSceneHandler *sceneHandler, void *second); // 0x00615EF0
    void Slot15();                                 // 0x00615F40
    void RefreshSceneEffect();                     // 0x00615F70
    void Slot16();                                 // 0x00615FE0
};
class clGameDemoTask_C18 : public clGameDemoBaseTask {
public:
    clGameDemoTask_C18 *Release(bool deleteThis);  // 0x00618520 (slot 0, vtable 0x009BBEFC)
    void Slot7(DemoSceneHandler *sceneHandler, void *second); // 0x00618560
    void Slot15();                                 // 0x006185B0
    void Slot16();                                 // 0x006185E0
};
class clGameDemoTask_C25 : public clGameDemoBaseTask {
public:
    clGameDemoTask_C25 *Release(bool deleteThis);  // 0x00619770 (slot 0, vtable 0x009BC1C4)
    void Slot7(DemoSceneHandler *sceneHandler, void *second); // 0x006197B0
    void Slot15();                                 // 0x00619800
    void Slot16();                                 // 0x00619830
};
// One of the eight handler slots at C16 +0x88: a record whose +0x30 state
// gates a call through the object at +0x38 (shape only - roles not established).
struct DemoHandlerSlot {
    uint8_t pad00[0x30];                            // +0x00
    int32_t field30;                               // +0x30
    uint8_t pad34[0x04];                            // +0x34
    void *field38;                                 // +0x38  object with a vtable
};
// Minimal polymorphic view of DemoHandlerSlot::field38.
class DemoSlotTarget {
public:
    virtual void TargetSlot0();
    virtual void TargetSlot1();
    virtual void TargetSlot2(int32_t arg);          // +0x08
    virtual void TargetSlot3(int32_t arg);          // +0x0C
};
// clGameDemoTask_C16 is declared in its own header (clGameDemoTask_C16.h).
// 0x00613600 / 0x00613640 - walk the eight handler slots at object+0x88 and
// call slot 3 of each slot's +0x38 target with 2 / 0. The object arrives in
// EAX (custom ABI), modelled as the parameter.
void WalkDemoHandlerSlotsA(void *object);
void WalkDemoHandlerSlotsB(void *object);
class clGameDemoTask_C08 : public clGameDemoBaseTask {
public:
    void Release(int freeFlag);       // 0x006156F0
    virtual void Slot7(uint32_t a, uint32_t b);   // 0x00615730
    virtual int Slot15();                        // 0x00615780
    virtual void Slot16();                       // 0x006157B0
};
class clGameDemoTask_C20 : public clGameDemoBaseTask {
public:
    void Release(int freeFlag);       // 0x00618C80
    virtual void Slot7(uint32_t a, uint32_t b);   // 0x00618CC0
    virtual int Slot15();                        // 0x00618D10
    virtual void Slot16();                       // 0x00618D40
};
class clGameDemoTask_C27 : public clGameDemoBaseTask {
public:
    void Release(int freeFlag);       // 0x00619CB0
    virtual void Slot7(uint32_t a, uint32_t b);   // 0x00619CF0
    virtual int Slot15();                        // 0x00619D80
    virtual void Slot16();                       // 0x00619DB0
};
}
#include <cstring>
