// ---------------------------------------------------------------------------
// clItemPut.h - clItemPut (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_put - base clItemBase, put_state and position vectors.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// Float constant used by the put constructor (0x00992264).
extern float g_itemFloat_992264; // 0x00992264

// 0x006D2B30 (group clTaskBase): clItemBase constructor.
void clItemBaseCtor(void *self, int itemId, int itemParam, int a3, int a4);
// 0x006D3300 (group clItemBase): clItemBase initialiser.
void clItemBaseInit(clItemBase *self);

// 0x006D82E0 - constructor body (this in ESI; item id and two register args).
// Same VA as the 2-argument clItemPutCtor used by clItemBananaGld.
clItemPut *clItemPutConstruct(clItemPut *self, int itemId, int param1,
                              int param2);

// 0x006D83A0 - vtable install then tail jump into clItemBase init.
void clItemPutInit(clItemPut *self);

// 0x006DD3B0 - deleting destructor (ret 4).
clItemPut *clItemPutRelease(clItemPut *self, bool deleting);

// 0x006D83C0 / 0x006D88D0 - slot bodies; DEFERRED (see REPORT.md).

} // namespace mkdx
