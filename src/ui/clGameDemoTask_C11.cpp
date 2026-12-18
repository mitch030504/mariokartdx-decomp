// ---------------------------------------------------------------------------
// clGameDemoTask_C11.cpp - demo task C11 (vtable 0x009BBAFC) from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clGameDemoTask.h"
namespace mkdx {
// Per-class singletons read by the slot bodies (addresses only, roles not
// established).
extern void *g_c11Object0;            // 0x00A9583C
extern void *g_c11Object1;            // 0x00A95840
extern void *g_c11Object2;            // 0x00A95844
// 0x00616040 - deleting destructor: install vtable 0x009BBAFC, run the base
// teardown, then free when the flag byte has bit 0.
// @lift 00616040
// @this esi   (esi = ecx at entry)
// @class clGameDemoTask_C11
// @branches 1
// @indirect 1
void clGameDemoTask_C11::Release(bool deleteThis)
{
    clGameDemoBaseTask_vtable_init(this);          // 0x00613920
    if (deleteThis & 1) {
        --g_liveBlockCount;                        // 0x00EAF02C
        ::operator delete(this);                   // [0x00943480]
    }
}
// 0x00616080 - slot 7: binds the two owned objects and issues three calls on
// the +0x58 sub-object of +0x50.
// @lift 00616080
// @this edi   (edi = ecx at entry)
// @class clGameDemoTask_C11
// @branches 2
// @indirect 3
void clGameDemoTask_C11::Configure(GameDemoObject *a, GameDemoObject *b)
{
    field50 = a;                                   // +0x50
    if (a != nullptr)
        clGameDemoBaseTask_update_a(this);         // 0x00613DA0
    field54 = b;                                   // +0x54
    if (b != nullptr)
        clGameDemoBaseTask_update_b(this);         // 0x00613E10
    field38 = 0;                                   // +0x38
    InvokeSub58(field50, 0x14, g_c11Object0, 1);   // 0xA9583C
    InvokeSub58(field50, 0x14, g_c11Object1, 1);   // 0xA95840
    InvokeSub58(field50, 0x14, g_c11Object2, 1);   // 0xA95844
    field3C = 1;                                   // +0x3C
}
// 0x00616100 - slot 15: drives +0x50 and, when it reports 2 or 4, +0x54;
// state 6 when the second check also reports 2 or 4.
// @lift 00616100
// @this esi   (esi = ecx at entry)
// @class clGameDemoTask_C11
// @branches 4
// @indirect 2
void clGameDemoTask_C11::Drive(float dt)
{
    (void)dt;
    uint8_t result = static_cast<uint8_t>(
        InvokeSub58(field50, 0x20, g_c11Object1));  // +0x50; 0xA95840
    if (result == 2 || result == 4) {
        uint8_t result2 = static_cast<uint8_t>(
            InvokeSub58(field54, 0x20, g_c11Object0)); // +0x54; 0xA9583C
        if (result2 == 2 || result2 == 4)
            field3C = 6;                           // +0x3C
    }
}
// 0x00616150 - slot 16: three sub-object calls and the +0x18 flag.
// @lift 00616150
// @this esi   (esi = ecx at entry)
// @class clGameDemoTask_C11
// @branches 0
// @indirect 3
void clGameDemoTask_C11::DriveTail()
{
    InvokeSub58(field54, 0x14, g_c11Object0, 0);   // +0x54; 0xA9583C
    InvokeSub58(field50, 0x14, g_c11Object1, 0);   // +0x50; 0xA95840
    InvokeSub58(field50, 0x14, g_c11Object2, 0);   // +0x50; 0xA95844
    field18 = 1;                                   // +0x18
}
}
