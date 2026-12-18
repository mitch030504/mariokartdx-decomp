// ---------------------------------------------------------------------------
// clGameDemoTask.cpp - demo-task family: C08, C20 and C27.  The three classes
// have byte-identical bodies; only the static string pointer differs
// (0xA95830 / 0xA95870 / 0xA9588C).
// ---------------------------------------------------------------------------
#include "mkdx/ui/clGameDemoTask.h"
namespace mkdx {
// 0x00613DA0 / 0x00613E10: base-task update hooks (object through the task).
void clGameDemoBaseTaskUpdateA(void *task);
void clGameDemoBaseTaskUpdateB(void *task);
// Calls slot 5 of the object at task+0x58 (the task's scene interface).
static void CallSlot5(void *task, void *name, int flag)
{
    uint8_t *slot = static_cast<uint8_t *>(task) + 0x58;
    void *object = *reinterpret_cast<void **>(slot);
    void **vtable = *reinterpret_cast<void ***>(object);
    using Fn = void (*)(void *, void *, int);
    reinterpret_cast<Fn>(vtable[5])(slot, name, flag);
}
// Calls slot 8 of the object at task+0x58 and returns the raw result.
static uint32_t CallSlot8(void *task, void *name)
{
    uint8_t *slot = static_cast<uint8_t *>(task) + 0x58;
    void *object = *reinterpret_cast<void **>(slot);
    void **vtable = *reinterpret_cast<void ***>(object);
    using Fn = uint32_t (*)(void *, void *);
    return reinterpret_cast<Fn>(vtable[8])(slot, name);
}
// --- clGameDemoTask_C08 ----------------------------------------------------
// @lift 006156F0
// @this esi
// @class clGameDemoTask_C08
// @branches 1
// @indirect 1
void clGameDemoTask_C08::Release(int freeFlag)
{
    // Scalar deleting destructor (slot 0); own vtable 0x009BB9BC.
    this->~clGameDemoBaseTask();   // inlined base destructor in the guest
    if (freeFlag & 1) {
        --g_crtBlockCount;
        FreeGuestBlock(this);
    }
}
// @lift 00615730
// @this edi
// @class clGameDemoTask_C08
// @branches 2
// @indirect 1
void clGameDemoTask_C08::Slot7(uint32_t a, uint32_t b)
{
    field_50 = reinterpret_cast<void *>(a);
    if (a)
        clGameDemoBaseTaskUpdateA(this);
    field_54 = reinterpret_cast<void *>(b);
    if (b)
        clGameDemoBaseTaskUpdateB(this);
    void *owner = field_50;
    field_38 = 0;
    // [0xA95830] is this class's static string pointer.
    CallSlot5(owner, *reinterpret_cast<void **>(0x00A95830), 1);
    field_3C = 1;
}
// @lift 00615780
// @this esi
// @class clGameDemoTask_C08
// @branches 2
// @indirect 1
int clGameDemoTask_C08::Slot15()
{
    uint32_t result =
        CallSlot8(field_50, *reinterpret_cast<void **>(0x00A95830));
    if (static_cast<uint8_t>(result) == 2 || static_cast<uint8_t>(result) == 4)
        field_3C = 6;
    return static_cast<int>(result);
}
// @lift 006157B0
// @this esi
// @class clGameDemoTask_C08
// @branches 0
// @indirect 1
void clGameDemoTask_C08::Slot16()
{
    CallSlot5(field_50, *reinterpret_cast<void **>(0x00A95830), 0);
    field_18 = 1;
}
// --- clGameDemoTask_C20 (same bodies, string 0x00A95870) -------------------
// @lift 00618C80
// @this esi
// @class clGameDemoTask_C20
// @branches 1
// @indirect 1
void clGameDemoTask_C20::Release(int freeFlag)
{
    // Scalar deleting destructor (slot 0); own vtable 0x009BBF8C.
    this->~clGameDemoBaseTask();   // inlined base destructor in the guest
    if (freeFlag & 1) {
        --g_crtBlockCount;
        FreeGuestBlock(this);
    }
}
// @lift 00618CC0
// @this edi
// @class clGameDemoTask_C20
// @branches 2
// @indirect 1
void clGameDemoTask_C20::Slot7(uint32_t a, uint32_t b)
{
    field_50 = reinterpret_cast<void *>(a);
    if (a)
        clGameDemoBaseTaskUpdateA(this);
    field_54 = reinterpret_cast<void *>(b);
    if (b)
        clGameDemoBaseTaskUpdateB(this);
    void *owner = field_50;
    field_38 = 0;
    CallSlot5(owner, *reinterpret_cast<void **>(0x00A95870), 1);
    field_3C = 1;
}
// @lift 00618D10
// @this esi
// @class clGameDemoTask_C20
// @branches 2
// @indirect 1
int clGameDemoTask_C20::Slot15()
{
    uint32_t result =
        CallSlot8(field_50, *reinterpret_cast<void **>(0x00A95870));
    if (static_cast<uint8_t>(result) == 2 || static_cast<uint8_t>(result) == 4)
        field_3C = 6;
    return static_cast<int>(result);
}
// @lift 00618D40
// @this esi
// @class clGameDemoTask_C20
// @branches 0
// @indirect 1
void clGameDemoTask_C20::Slot16()
{
    CallSlot5(field_50, *reinterpret_cast<void **>(0x00A95870), 0);
    field_18 = 1;
}
// --- clGameDemoTask_C27 (same bodies, string 0x00A9588C) -------------------
// @lift 00619CB0
// @this esi
// @class clGameDemoTask_C27
// @branches 1
// @indirect 1
void clGameDemoTask_C27::Release(int freeFlag)
{
    // Scalar deleting destructor (slot 0); own vtable 0x009BC2D4.
    this->~clGameDemoBaseTask();   // inlined base destructor in the guest
    if (freeFlag & 1) {
        --g_crtBlockCount;
        FreeGuestBlock(this);
    }
}
// @lift 00619CF0
// @this edi
// @class clGameDemoTask_C27
// @branches 2
// @indirect 1
void clGameDemoTask_C27::Slot7(uint32_t a, uint32_t b)
{
    field_50 = reinterpret_cast<void *>(a);
    if (a)
        clGameDemoBaseTaskUpdateA(this);
    field_54 = reinterpret_cast<void *>(b);
    if (b)
        clGameDemoBaseTaskUpdateB(this);
    void *owner = field_50;
    field_38 = 0;
    CallSlot5(owner, *reinterpret_cast<void **>(0x00A9588C), 1);
    field_3C = 1;
}
// @lift 00619D80
// @this esi
// @class clGameDemoTask_C27
// @branches 2
// @indirect 1
int clGameDemoTask_C27::Slot15()
{
    uint32_t result =
        CallSlot8(field_50, *reinterpret_cast<void **>(0x00A9588C));
    if (static_cast<uint8_t>(result) == 2 || static_cast<uint8_t>(result) == 4)
        field_3C = 6;
    return static_cast<int>(result);
}
// @lift 00619DB0
// @this esi
// @class clGameDemoTask_C27
// @branches 0
// @indirect 1
void clGameDemoTask_C27::Slot16()
{
    CallSlot5(field_50, *reinterpret_cast<void **>(0x00A9588C), 0);
    field_18 = 1;
}
}
