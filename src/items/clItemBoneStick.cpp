// ---------------------------------------------------------------------------
// clItemBoneStick.cpp - clItemBoneStick (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemBoneStick.h"
namespace mkdx {
// @lift 006DD250
// @this esi  (the object arrives in ESI; EAX carries the item parameter)
// @class clItemBoneStick
// @branches 0
// @indirect 0
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Constructor body: base construction with item id 0x73, swing fields, the
// three class vtables and gate state 1.
clItemBoneStick *clItemBoneStick::Init(int itemParam)
{
    clItemBaseCtor(this, 0x73, itemParam, 0, 0); // 0x006D2B30
    swing_angle = g_itemSwingAngleBase;           // 0x00A17D18
    stick_state = 0;
    item_state_58 = 5;
    swing_timer = 0.0f;
    vtable = reinterpret_cast<GuestVTable *>(0x009E0CEC);
    vtable_secondary_1 = reinterpret_cast<void *>(0x009E0E78);
    vtable_secondary_2 = reinterpret_cast<void *>(0x009E0E90);
    gate_state = 1;
    return this;
}
// @lift 006DD2A0
// @this ecx
// @class clItemBoneStick
// @branches 0
// @indirect 0
//
// One tail jump into the shared swing dispatch; registers pass through.
void clItemBoneStick::Slot17()
{
    clItemSwingDispatch(this); // 0x006D9200 (tail)
}
}
