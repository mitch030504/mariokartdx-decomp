// ---------------------------------------------------------------------------
// clGameDemoTask_C23.cpp - demo task C23 (vtable 0x009BC134) from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clGameDemoTask.h"
namespace mkdx {
// Per-class singletons read by the slot bodies (addresses only, roles not
// established).
extern void *g_c23Object;             // 0x00A9587C
// 0x006195B0 - deleting destructor: install vtable 0x009BC134, run the base
// teardown, then free when the flag byte has bit 0.
// @lift 006195B0
// @this esi   (esi = ecx at entry)
// @class clGameDemoTask_C23
// @branches 1
// @indirect 1
void clGameDemoTask_C23::Release(bool deleteThis)
{
    clGameDemoBaseTask_vtable_init(this);          // 0x00613920
    if (deleteThis & 1) {
        --g_liveBlockCount;                        // 0x00EAF02C
        ::operator delete(this);                   // [0x00943480]
    }
}
// 0x006195F0 - slot 7: binds the two owned objects and drives the +0x58
// sub-object once.
// @lift 006195F0
// @this edi   (edi = ecx at entry)
// @class clGameDemoTask_C23
// @branches 2
// @indirect 1
void clGameDemoTask_C23::Configure(GameDemoObject *a, GameDemoObject *b)
{
    field50 = a;                                   // +0x50
    if (a != nullptr)
        clGameDemoBaseTask_update_a(this);         // 0x00613DA0
    field54 = b;                                   // +0x54
    if (b != nullptr)
        clGameDemoBaseTask_update_b(this);         // 0x00613E10
    field38 = 0;                                   // +0x38
    InvokeSub58(field50, 0x14, g_c23Object, 1);    // 0xA9587C
    field3C = 1;                                   // +0x3C
}
// 0x00619640 - slot 15: drives the sub-object and switches to state 6 when it
// reports 2 or 4.
// @lift 00619640
// @this esi   (esi = ecx at entry)
// @class clGameDemoTask_C23
// @branches 2
// @indirect 1
void clGameDemoTask_C23::Drive(float dt)
{
    (void)dt;
    uint8_t result = static_cast<uint8_t>(
        InvokeSub58(field50, 0x20, g_c23Object));   // +0x50; 0xA9587C
    if (result == 2 || result == 4)
        field3C = 6;                               // +0x3C
}
// 0x00619670 - slot 16: drives the sub-object and marks +0x18.
// @lift 00619670
// @this esi   (esi = ecx at entry)
// @class clGameDemoTask_C23
// @branches 0
// @indirect 1
void clGameDemoTask_C23::DriveTail()
{
    InvokeSub58(field50, 0x14, g_c23Object, 0);    // +0x50; 0xA9587C
    field18 = 1;                                   // +0x18
}
}
