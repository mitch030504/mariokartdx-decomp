// ---------------------------------------------------------------------------
// clItemKinokoPowder.h - clItemKinokoPowder (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_kinoko_powder - base clItemPowerUp, no own storage.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x00832FB0 (group crt): queries a per-object mode value; called with EAX =
// 4 and the object in ECX, returns the mode in EAX.
int QueryObjectMode(void *self, int kind);

class clItemKinokoPowder : public clItemPowerUp {
public:
    // Guest vtable +0x44 (slot 17).
    void Slot17();
};

} // namespace mkdx
