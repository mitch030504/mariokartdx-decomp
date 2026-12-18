// ---------------------------------------------------------------------------
// clItemHigeMissile.h - clItemHigeMissile (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_hige_missile - base clItemFrontBack, own fields
//          0x1F4, 0x208, 0x20C, 0x210, 0x214 (not touched by this function).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006D6F10 (group clItemFront): front-item helper.
void clItemFrontHelper_6D6F10(void *self);

class clItemHigeMissile : public clItemFrontBack {
public:
    // 0x006E9DD0 - slot: front helper, +0x124(1), effect spawn 0x117.
    void SlotUpdate();
};

} // namespace mkdx
