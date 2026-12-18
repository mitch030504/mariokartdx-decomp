// ---------------------------------------------------------------------------
// clItemSuperMike.cpp - clItemSuperMike (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemSuperMike.h"
namespace mkdx {
// @lift 006ED5D0
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemSuperMike
// @branches 1
// @indirect 0
//
// Slot 17 (+0x44): runs the roll-up slot 17 body (0x006D9E20), spawns the
// effect with id 0xFB and the name literal at 0x0099CEA0, stores the effect
// object at +0x100, and marks the object's byte at +0x09 when it exists.
void clItemSuperMike::Slot17()
{
    ItemRollUpSlot17(this);

    void *effect = ItemEffectSpawn(0xFB, this,
                                   reinterpret_cast<const char *>(0x0099CEA0), 0);
    item_resource_100 = effect;
    if (effect)
        *reinterpret_cast<uint8_t *>(reinterpret_cast<char *>(effect) + 0x09) = 1;
}
}
