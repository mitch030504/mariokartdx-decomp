// ---------------------------------------------------------------------------
// clItemShot.h - clItemShot (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_shot - base clItemBase, no own storage.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006D3300 (group clItemBase): clItemBase initialiser.
void clItemBaseInit(clItemBase *self);

struct clItemShot : clItemBase {};

// 0x006D9DA0 - installs the shot vtables and tail-calls clItemBase init.
void clItemShotInit(clItemShot *self);

// 0x006D9D60 - deleting destructor (ret 4).
clItemShot *clItemShotRelease(clItemShot *self, bool deleting);

} // namespace mkdx
