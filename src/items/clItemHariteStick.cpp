// ---------------------------------------------------------------------------
// clItemHariteStick.cpp - clItemHariteStick (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemHariteStick.h"
namespace mkdx {
// @lift 006EAA00
// @this esi  (the object arrives in ESI; EAX carries the item parameter)
// @class clItemHariteStick
// @branches 0
// @indirect 0
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Constructor body: base construction with item id 0x60, swing fields, the
// three class vtables and gate state 1.
clItemHariteStick *clItemHariteStick::Init(int itemParam)
{
    clItemBaseCtor(this, 0x60, itemParam, 0, 0); // 0x006D2B30
    swing_angle = g_itemSwingAngleBase;           // 0x00A17D18
    collision_object = nullptr;
    item_state_58 = 5;
    swing_timer = 0.0f;
    vtable = reinterpret_cast<GuestVTable *>(0x009E896C);
    vtable_secondary_1 = reinterpret_cast<void *>(0x009E8AF8);
    vtable_secondary_2 = reinterpret_cast<void *>(0x009E8B10);
    gate_state = 1;
    return this;
}
// @lift 006EAA50
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemHariteStick
// @branches 0
// @indirect 3
//
// Slot 74 (+0x128): reads a float from slot +0x14C, feeds it with the
// constant 3 into slot +0x114, then passes the returned float to slot +0x11C.
void clItemHariteStick::Slot74()
{
    float angle = CallVirtualR<float>(this, 0x14C);
    float scaled = CallVirtualR<float>(this, 0x114, 3, angle);
    CallVirtual(this, 0x11C, scaled);
}
}
