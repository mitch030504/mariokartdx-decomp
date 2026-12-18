// ---------------------------------------------------------------------------
// clItemPie.h - clItemPie (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_pie - base clItemBack, seven own floats.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006D6940 (group clItemFront): clItemFront constructor.
void clItemFrontCtor(void *self, int arg, int mode);

// Float constants read by the constructor (roles from the corpus comments).
extern float g_itemFloat_99239C; // 0x0099239C
extern float g_itemFloat_992264; // 0x00992264
extern float g_itemFloat_98CF10; // 0x0098CF10
extern float g_itemFloat_9916A8; // 0x009916A8

// 0x006EAA80 - constructor body (this in ESI, no stack cleanup). The layout
// is clItemPie in ItemTypes.h.
clItemPie *clItemPieInit(clItemPie *self);

} // namespace mkdx
