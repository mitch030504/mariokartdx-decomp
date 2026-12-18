// ---------------------------------------------------------------------------
// clItemPie.cpp - clItemPie (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemPie.h"
namespace mkdx {
// @lift 006EAA80
// @this esi  (the object arrives in ESI)
// @class clItemPie
// @branches 0
// @indirect 0
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Constructor body: clItemFront construction with (0x36, 0), then the pie's
// timer/scale fields seeded from four float constants and the three class
// vtables.
clItemPie *clItemPieInit(clItemPie *self)
{
    clItemFrontCtor(self, 0x36, 0); // 0x006D6940
    self->timer_accum = g_itemFloat_99239C; // +0x1F4, 0x0099239C
    self->item_state_58 = 1;
    self->elapsed_time = 0.0f; // +0x1F8
    self->vtable = reinterpret_cast<GuestVTable *>(0x009E8B1C);
    self->vtable_secondary_1 = reinterpret_cast<void *>(0x009E8CD0);
    self->elapsed_threshold = g_itemFloat_992264; // +0x1FC, 0x00992264
    self->vtable_secondary_2 = reinterpret_cast<void *>(0x009E8CE8);
    self->duration_limit = g_itemFloat_98CF10; // +0x200, 0x0098CF10
    self->duration_divisor = g_itemFloat_9916A8; // +0x204, 0x009916A8
    self->fade_step = g_itemFloat_9916A8; // +0x208 (same constant)
    self->timer_rate = g_itemFloat_9916A8; // +0x20C (same constant)
    return self;
}
}
