// ---------------------------------------------------------------------------
// clItemHammer.cpp - clItemHammer (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemHammer.h"
namespace mkdx {
// @lift 006E1830
// @this esi  (the object arrives in ESI; EAX carries the item parameter)
// @class clItemHammer
// @branches 0
// @indirect 0
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Same constructor shape as clItemFryingPan: base construction with item id
// 0x52, swing angle from 0xA17D18, state reset, class vtables, gate state 1.
clItemHammer *clItemHammer::Init(int itemParam)
{
    clItemBaseCtor(this, 0x52, itemParam, 0, 0); // 0x006D2B30
    swing_angle = g_itemSwingAngleBase;           // 0x00A17D18
    hammer_state = 0;
    item_state_58 = 5;
    swing_timer = 0.0f;
    vtable = reinterpret_cast<GuestVTable *>(0x009E32D4); // main vtable
    vtable_secondary_1 = reinterpret_cast<void *>(0x009E3460); // +0x1C
    vtable_secondary_2 = reinterpret_cast<void *>(0x009E3478); // +0x20
    gate_state = 1;
    return this;
}
}
