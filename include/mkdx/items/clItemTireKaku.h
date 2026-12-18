// ---------------------------------------------------------------------------
// clItemTireKaku.h - clItemTireKaku (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_tire_kaku - base clItemTire, no own storage.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006F1040 (group clItemTire): clItemTire constructor (arg 0x16).
void clItemTireCtor(void *self, int variant);

class clItemTireKaku : public clItemTire {
public:
    // 0x006F1150 - constructor body (this in ESI, no stack cleanup).
    clItemTireKaku *Init();
};

} // namespace mkdx
