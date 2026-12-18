// ---------------------------------------------------------------------------
// clItemBiriStick.cpp - clItemBiriStick (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemBiriStick.h"
namespace mkdx {
// @lift 006DC0E0
// @this esi  (the object arrives in ESI; EAX carries the item parameter)
// @class clItemBiriStick
// @branches 0
// @indirect 0
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Constructor body: base construction with item id 0x4E, swing fields,
// the three class vtables and gate state 1.
clItemBiriStick *clItemBiriStick::Init(int itemParam)
{
    clItemBaseCtor(this, 0x4E, itemParam, 0, 0); // 0x006D2B30
    swing_angle = g_itemSwingAngleBase;           // 0x00A17D18
    stick_state = 0;
    item_state_58 = 5;
    swing_timer = 0.0f;
    vtable = reinterpret_cast<GuestVTable *>(0x009E0744);
    vtable_secondary_1 = reinterpret_cast<void *>(0x009E08D0);
    vtable_secondary_2 = reinterpret_cast<void *>(0x009E08E8);
    gate_state = 1;
    return this;
}
// @lift 006DC1A0
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemBiriStick
// @branches 0
// @indirect 3
//
// Slot 74 (+0x128): reads a float from slot +0x14C, feeds it with the
// constant 0xB into slot +0x114, then passes the returned float to slot
// +0x11C. All three calls use this as the receiver.
void clItemBiriStick::Slot74()
{
    float angle = CallVirtualR<float>(this, 0x14C);
    float scaled = CallVirtualR<float>(this, 0x114, 0xB, angle);
    CallVirtual(this, 0x11C, scaled);
}
}
