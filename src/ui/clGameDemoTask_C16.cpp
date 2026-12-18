// ---------------------------------------------------------------------------
// clGameDemoTask_C16.cpp - from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clGameDemoTask_C16.h"
#include "mkdx/ui/clGameDemoTask.h"
namespace mkdx {
// 0x006120C0 - guarded tail call into 0x00613600 with the +0x4C object in EAX.
// @lift 006120C0
// @this ecx
// @class clGameDemoTask_C16
// @branches 3
// @indirect 0
void clGameDemoTask_C16::RunHandlerA()
{
    if (field44 == 0 || field38 != 2 || field4C == nullptr)  // +0x44, +0x38, +0x4C
        return;
    RunC16HandlerA(field4C);                                  // 0x00613600
}
// 0x006120E0 - same guard, tail call into 0x00613640.
// @lift 006120E0
// @this ecx
// @class clGameDemoTask_C16
// @branches 3
// @indirect 0
void clGameDemoTask_C16::RunHandlerB()
{
    if (field44 == 0 || field38 != 2 || field4C == nullptr)  // +0x44, +0x38, +0x4C
        return;
    RunC16HandlerB(field4C);                                  // 0x00613640
}
// 0x00613590 - task helper over the object at +0x48 (symbol map:
// game_demo_task_helper_00613590); task in ECX, argument on the stack.
void GameDemoTaskHelper(void *task, void *arg);
// 0x00617440 - MSVC scalar deleting destructor (slot 0, `ret 4`).
// @lift 00617440
// @this esi   (esi = ecx at entry)
// @class clGameDemoTask_C16
// @branches 1
// @indirect 1
clGameDemoTask_C16 *clGameDemoTask_C16::Release(bool deleteThis)
{
    DestroyGameDemoTaskBase(this);     // 0x00613920
    if (deleteThis & 1) {
        --g_liveBlockCount;            // 0x00EAF02C
        ::operator delete(this);       // [0x00943480]
    }
    return this;
}
// 0x00613600 - walks the eight slots at object+0x88; for each non-null slot
// whose +0x30 state is >= 2 (signed), calls slot 3 of the +0x38 target with 2.
// @lift 00613600
// @this eax   (custom ABI: object arrives in eax)
// @class clGameDemoTask_C16
// @branches 3
// @indirect 1
// @delegated 0x30 (eax is reloaded with the slot pointer; the offset is
//   DemoHandlerSlot::field30, not a field of the task)
void WalkDemoHandlerSlotsA(void *object)
{
    DemoHandlerSlot **slots =
        reinterpret_cast<DemoHandlerSlot **>(static_cast<uint8_t *>(object) + 0x88); // +0x88
    for (int i = 0; i < 8; ++i) {
        DemoHandlerSlot *slot = slots[i];
        if (slot == nullptr)
            continue;
        if (slot->field30 < 2)          // +0x30 (signed compare)
            continue;
        DemoSlotTarget *target = static_cast<DemoSlotTarget *>(slot->field38); // +0x38
        target->TargetSlot3(2);              // [vtable+0x0C]
    }
}
// 0x00613640 - same walk as 0x00613600 with argument 0.
// @lift 00613640
// @this eax   (custom ABI: object arrives in eax)
// @class clGameDemoTask_C16
// @branches 3
// @indirect 1
// @delegated 0x30 (eax is reloaded with the slot pointer; the offset is
//   DemoHandlerSlot::field30, not a field of the task)
void WalkDemoHandlerSlotsB(void *object)
{
    DemoHandlerSlot **slots =
        reinterpret_cast<DemoHandlerSlot **>(static_cast<uint8_t *>(object) + 0x88); // +0x88
    for (int i = 0; i < 8; ++i) {
        DemoHandlerSlot *slot = slots[i];
        if (slot == nullptr)
            continue;
        if (slot->field30 < 2)          // +0x30 (signed compare)
            continue;
        DemoSlotTarget *target = static_cast<DemoSlotTarget *>(slot->field38); // +0x38
        target->TargetSlot3(0);              // [vtable+0x0C]
    }
}
// 0x00617620 - slot 8: runs the +0x48 helper, then releases the +0x74 object
// through its vtable slot 2 (argument 1).
// @lift 00617620
// @this esi   (esi = ecx at entry)
// @class clGameDemoTask_C16
// @branches 2
// @indirect 1
void clGameDemoTask_C16::Slot8()
{
    if (field48 != 0)                  // +0x48
        GameDemoTaskHelper(this, reinterpret_cast<void *>(field48)); // 0x00613590
    if (field74 != 0) {                // +0x74
        DemoSlotTarget *target = static_cast<DemoSlotTarget *>(
            reinterpret_cast<void *>(field74));
        target->TargetSlot2(1);              // [vtable+0x08]
    }
}
// 0x00617650 - slot 9: runs handler walk A on +0x48, then calls slot 2 of the
// +0x74 object with argument 2.
// @lift 00617650
// @this esi   (esi = ecx at entry)
// @class clGameDemoTask_C16
// @branches 2
// @indirect 1
void clGameDemoTask_C16::Slot9()
{
    if (field48 != 0)                  // +0x48
        WalkDemoHandlerSlotsA(reinterpret_cast<void *>(field48));  // 0x00613600
    if (field74 != 0) {                // +0x74
        DemoSlotTarget *target = static_cast<DemoSlotTarget *>(
            reinterpret_cast<void *>(field74));
        target->TargetSlot2(2);              // [vtable+0x08]
    }
}
// 0x00617680 - slot 10: runs handler walk B on +0x48, then calls slot 2 of the
// +0x74 object with argument 0.
// @lift 00617680
// @this esi   (esi = ecx at entry)
// @class clGameDemoTask_C16
// @branches 2
// @indirect 1
void clGameDemoTask_C16::Slot10()
{
    if (field48 != 0)                  // +0x48
        WalkDemoHandlerSlotsB(reinterpret_cast<void *>(field48));  // 0x00613640
    if (field74 != 0) {                // +0x74
        DemoSlotTarget *target = static_cast<DemoSlotTarget *>(
            reinterpret_cast<void *>(field74));
        target->TargetSlot2(0);              // [vtable+0x08]
    }
}
}
// ---------------------------------------------------------------------------
// clGameDemoTask_C16.cpp - demo task C16 from the lift (vtable 0x009BBE04).
//
// C16 is the richest of the demo tasks in this chunk: besides the shared
// prefix it owns two objects at +0x48/+0x4C, an object at +0x44, an object at
// +0x74, an eight-entry handler array at +0x88, and a scene handler at +0x50.
// This file reconstructs the small slot accessors and the two handler walks;
// the large slots (00617480, 006176B0, 006178B0, 00617B30) are recorded as
// deferred in REPORT.md.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clGameDemoTask.h"
