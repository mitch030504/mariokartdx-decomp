// ---------------------------------------------------------------------------
// clItemCloudSnow.h - clItemCloudSnow (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_cloud_snow - base clItemCloud, no own storage.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006DA510 (group clItemTeresa): cloud/obsess actor-data fill.
void CloudActorDataFill(void *self);

class clItemCloudSnow : public clItemCloud {
public:
    // Guest vtable +0x1CC (slot 115).
    void Slot115();
};

} // namespace mkdx
