// ---------------------------------------------------------------------------
// clItemPowerUp.h - clItemPowerUp (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_power_up - no own fields over clItemBase.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006D3300 (group clItemBase): clItemBase initialiser.
void clItemBaseInit(clItemBase *self);

// 0x006D97C0 - installs the power-up vtables and tail-calls clItemBase init.
void clItemPowerUpInit(clItemPowerUp *self);

// 0x006EB780 - deleting destructor (ret 4).
clItemPowerUp *clItemPowerUpRelease(clItemPowerUp *self, bool deleting);

} // namespace mkdx
