// ---------------------------------------------------------------------------
// clItemKartPie.h - clItemKartPie (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_kart_pie - base clItemPowerUp, no own storage.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006D3300 (group clItemBase): clItemBase initialiser.
void clItemBaseInit(clItemBase *self);
// 0x0068B9F0 (group clItemManager): releases one ref-counted sub-object.
void ItemManagerHelper_68B9F0(void *object);

class clItemKartPie : public clItemPowerUp {
public:
    // 0x006E3BE0 - destructor body (this in ECX).
    void Destroy();

    // 0x006E3BB0 - deleting destructor (ret 4).
    clItemKartPie *Release(bool deleting);

    // 0x006E3C90 - slot: owner virtual +0xE4 then +0xBC(3,1,1).
    void SlotUpdate();
};

} // namespace mkdx
