// ---------------------------------------------------------------------------
// clItemByoyoomPunch.cpp - clItemByoyoomPunch (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemByoyoomPunch.h"
namespace mkdx {
// @lift 006DD410
// @this esi  (the object arrives in ESI; EAX carries the item parameter)
// @class clItemByoyoomPunch
// @branches 0
// @indirect 0
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Constructor body: base construction with item id 0x5E, swing fields, the
// three class vtables, gate state 1 and item state 6.
clItemByoyoomPunch *clItemByoyoomPunch::Init(int itemParam)
{
    clItemBaseCtor(this, 0x5E, itemParam, 0, 0); // 0x006D2B30
    swing_angle = g_itemSwingAngleBase;           // 0x00A17D18
    punch_state = 0;
    vtable = reinterpret_cast<GuestVTable *>(0x009E1244);
    swing_timer = 0.0f;
    vtable_secondary_1 = reinterpret_cast<void *>(0x009E13D0);
    vtable_secondary_2 = reinterpret_cast<void *>(0x009E13E8);
    gate_state = 1;
    item_state_58 = 6;
    return this;
}
// @lift 006DD460
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemByoyoomPunch
// @branches 0
// @indirect 1
//
// Slot 17 (+0x44): calls the item virtual +0x88 with (2, 0), then tail-jumps
// into the shared swing dispatch.
void clItemByoyoomPunch::Slot17()
{
    CallVirtual(this, 0x88, 2, 0);
    clItemSwingDispatch(this); // 0x006D9200 (tail)
}
// @lift 006DD480
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemByoyoomPunch
// @branches 0
// @indirect 3
//
// Slot 74 (+0x128): reads a float from slot +0x14C, feeds it with the
// constant 6 into slot +0x114, then passes the returned float to slot +0x11C.
void clItemByoyoomPunch::Slot74()
{
    float angle = CallVirtualR<float>(this, 0x14C);
    float scaled = CallVirtualR<float>(this, 0x114, 6, angle);
    CallVirtual(this, 0x11C, scaled);
}
}
