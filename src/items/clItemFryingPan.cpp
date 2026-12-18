// ---------------------------------------------------------------------------
// clItemFryingPan.cpp - clItemFryingPan (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemFryingPan.h"
namespace mkdx {
// @lift 006E0A70
// @this esi  (the object arrives in ESI; EAX carries the item parameter)
// @class clItemFryingPan
// @branches 0
// @indirect 0
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Constructor body: base construction with item id 0x64, swing angle from
// 0xA17D18, swing state/timer reset, the class vtables, then gate state 1.
clItemFryingPan *clItemFryingPan::Init(int itemParam)
{
    clItemBaseCtor(this, 0x64, itemParam, 0, 0); // 0x006D2B30
    swing_angle = g_itemSwingAngleBase;           // 0x00A17D18
    swing_state = 0;
    item_state_58 = 5;
    swing_timer = 0.0f;
    vtable = reinterpret_cast<GuestVTable *>(0x009E2B0C); // main vtable
    vtable_secondary_1 = reinterpret_cast<void *>(0x009E2C98); // +0x1C
    vtable_secondary_2 = reinterpret_cast<void *>(0x009E2CB0); // +0x20
    gate_state = 1;
    return this;
}
}
