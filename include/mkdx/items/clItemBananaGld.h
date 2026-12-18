// ---------------------------------------------------------------------------
// clItemBananaGld.h - clItemBananaGld (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_banana_gld - base clItemBanana, no own storage.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006D82E0 (group clItemPut): clItemPut constructor (arg 0x3A here).
void clItemPutCtor(void *self, int arg);

class clItemBananaGld : public clItemPut { // corpus base: clItemBanana (not mirrored)
public:
    // 0x006D1290 - constructor body (this on the stack, ret 4).
    clItemBananaGld *Init();
};

} // namespace mkdx
