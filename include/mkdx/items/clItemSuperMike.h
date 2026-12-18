// ---------------------------------------------------------------------------
// clItemSuperMike.h - clItemSuperMike (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_super_mike - RTTI clItemSuperMike, base clItemRollUp,
//          no own storage.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006D9E20 (group clItemRollUp): clItemRollUp slot 17 (+0x44).
void ItemRollUpSlot17(clItemBase *self);

class clItemSuperMike : public clItemRollUp {
public:
    // Guest vtable +0x44 (slot 17).
    void Slot17();
};

} // namespace mkdx
