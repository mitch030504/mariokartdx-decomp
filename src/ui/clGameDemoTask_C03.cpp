// ---------------------------------------------------------------------------
// clGameDemoTask_C03.cpp - demo task C03 (vtable 0x009BB73C) from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clGameDemoTask.h"
#include "mkdx/ui/ui_externs.h"
namespace mkdx {
// Per-class singleton read by the slot bodies (address only, role not
// established).
extern void *g_c03Object;             // 0x00A95818
// 0x00614600 - deleting destructor: install vtable 0x009BB73C, run the base
// teardown, then free when the flag byte has bit 0.
// @lift 00614600
// @this esi   (esi = ecx at entry)
// @class clGameDemoTask_C03
// @branches 1
// @indirect 1
void clGameDemoTask_C03::Release(bool deleteThis)
{
    clGameDemoBaseTask_vtable_init(this);          // 0x00613920
    if (deleteThis & 1) {
        --g_liveBlockCount;                        // 0x00EAF02C
        ::operator delete(this);                   // [0x00943480]
    }
}
// 0x00614640 - slot 7: binds +0x50/+0x54, releases the old +0x44 camera,
// creates a 0x208-byte clProductCamera (0x0061FA10) and initialises it.
// The SEH frame (handler 0x008FE8CB) only guards the allocation.
// @lift 00614640
// @this ebx   (ebx = ecx at entry)
// @class clGameDemoTask_C03
// @branches 5
// @indirect 6
void clGameDemoTask_C03::Configure(GameDemoObject *a, GameDemoObject *b)
{
    field50 = a;                                   // +0x50
    if (a != nullptr)
        clGameDemoBaseTask_update_a(this);         // 0x00613DA0
    field54 = b;                                   // +0x54
    if (b != nullptr)
        clGameDemoBaseTask_update_b(this);         // 0x00613E10
    field38 = 0;                                   // +0x38
    if (field44 != nullptr) {                       // +0x44
        void **vt = *reinterpret_cast<void ***>(field44);
        reinterpret_cast<void (*)(void *, int)>(vt[0])(field44, 1); // slot 0
        field44 = nullptr;
    }
    void *memory = AllocGuestBlock(0x208);          // 0x00830CA0
    field44 = memory != nullptr                    // +0x44
        ? ConstructProductCamera(memory)           // 0x0061FA10
        : nullptr;
    // NOTE: the guest dereferences +0x44 without a null check after a failed
    // allocation; the reconstruction keeps that.
    void **vt = *reinterpret_cast<void ***>(field44);
    reinterpret_cast<void (*)(void *)>(vt[2])(field44);               // +0x08
    reinterpret_cast<void (*)(void *, const void *)>(vt[4])(field44, reinterpret_cast<void *>(0x009BB708)); // +0x10
    if (field44 != *reinterpret_cast<void **>(
            reinterpret_cast<uint8_t *>(g_appCameraManager) + 0x38)) { // 0x00EAD0B4
        stl_runtime_insert();                      // 0x00405100
    }
    stl_list_append(field44);                      // 0x00405660
    reinterpret_cast<void (*)(void *, float)>(vt[0x40 / 4])(field44, 0.0f); // +0x40
    reinterpret_cast<void (*)(void *)>(vt[0x14 / 4])(field44);          // +0x14
    InvokeSub58(field50, 0x14, g_c03Object, 1);    // +0x50; 0xA95818
    field3C = 1;                                   // +0x3C
}
// 0x00614750 - slot 15: polls the +0x44 object's slot 0x34 and, when it
// reports, drives the sub-object; state 6 on 2/4.
// @lift 00614750
// @this esi   (esi = ecx at entry)
// @class clGameDemoTask_C03
// @branches 3
// @indirect 2
void clGameDemoTask_C03::Drive(float dt)
{
    (void)dt;
    void *camera = field44;                        // +0x44
    void **vt = *reinterpret_cast<void ***>(camera);
    bool polled = reinterpret_cast<bool (*)(void *)>(vt[0x34 / 4])(camera) != 0;
    if (polled) {
        uint8_t result = static_cast<uint8_t>(
            InvokeSub58(field50, 0x20, g_c03Object)); // +0x50; 0xA95818
        if (result == 2 || result == 4)
            field3C = 6;                           // +0x3C
    }
}
// 0x00614790 - slot 16: polls the +0x44 object's slot 0x1C, drives the
// sub-object and marks +0x18.
// @lift 00614790
// @this esi   (esi = ecx at entry)
// @class clGameDemoTask_C03
// @branches 0
// @indirect 2
void clGameDemoTask_C03::DriveTail()
{
    void *camera = field44;                        // +0x44
    void **vt = *reinterpret_cast<void ***>(camera);
    reinterpret_cast<void (*)(void *)>(vt[0x1C / 4])(camera);
    InvokeSub58(field50, 0x14, g_c03Object, 0);    // +0x50; 0xA95818
    field18 = 1;                                   // +0x18
}
// 0x00619D40 - when the +0x50 object's +0x74 byte is set and the game-state
// object at [0xEC29CC] has a live +0x18 object, submit a vtable call and move
// to state 4.
// @lift 00619D40
// @this esi   (esi = ecx at entry)
// @class clGameDemoTask_C03
// @branches 3
// @indirect 1
void clGameDemoTask_C03::CheckSceneGate(float dt)
{
    (void)dt;
    GameDemoObject *owner = field50;               // +0x50
    if (owner->field74 == 0)                        // +0x74
        return;
    void *state = g_gameState;                      // 0x00EC29CC
    void *node = *reinterpret_cast<void **>(
        reinterpret_cast<uint8_t *>(state) + 0x18); // +0x18
    if (node != nullptr && *reinterpret_cast<uint8_t *>(
            reinterpret_cast<uint8_t *>(node) + 0x74) != 0) {  // +0x74
        uint8_t *sub = reinterpret_cast<uint8_t *>(node) + 0x58; // +0x58
        void **vt = *reinterpret_cast<void ***>(sub);
        reinterpret_cast<void (*)(void *, int, int)>(vt[0x14 / 4])(sub, 0x1113504D, 0);
    }
    field3C = 4;                                   // +0x3C
}
}
