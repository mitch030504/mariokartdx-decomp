// ---------------------------------------------------------------------------
// clItemIchigoCake.cpp - clItemIchigoCake (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemIchigoCake.h"
namespace mkdx {
// @lift 006E2F10
// @this esi  (the object arrives in ESI)
// @class clItemIchigoCake
// @branches 0
// @indirect 0
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Constructor body: clItemFront construction with (0x71, 0), then the cake's
// angle/scale/timer fields seeded from four float constants and the three
// class vtables.
clItemIchigoCake *clItemIchigoCake::Init()
{
    clItemFrontCtor(this, 0x71, 0); // 0x006D6940
    angle_offset = g_itemFloat_99239C; // 0x0099239C
    item_state_58 = 1;
    angle_velocity = 0.0f;
    vtable = reinterpret_cast<GuestVTable *>(0x009E46E4);
    vtable_secondary_1 = reinterpret_cast<void *>(0x009E4898);
    scale_start = g_itemFloat_992264; // 0x00992264
    vtable_secondary_2 = reinterpret_cast<void *>(0x009E48B0);
    scale_end = g_itemFloat_98CF10; // 0x0098CF10
    scale_speed = g_itemFloat_9916A8; // 0x009916A8
    timer_decay_rate = g_itemFloat_9916A8; // 0x009916A8 (same constant)
    angle_accum = g_itemFloat_9916A8; // 0x009916A8 (same constant)
    return this;
}
}
