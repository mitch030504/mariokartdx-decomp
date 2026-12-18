// ---------------------------------------------------------------------------
// clItemKinokoInvisible.cpp - clItemKinokoInvisible (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemKinokoInvisible.h"
namespace mkdx {
// @lift 006E4050
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemKinokoInvisible
// @branches 0
// @indirect 2
//
// Slot 17 of the item vtable (+0x44): the owner object's virtual at +0xFC
// (no arguments), then the item's own virtual at +0xBC with (3, 1, 1).
void clItemKinokoInvisible::Slot17()
{
    CallVirtual(owner, 0xFC);           // owner vtable +0xFC
    CallVirtual(this, 0xBC, 3, 1, 1);    // clItemBase vtable +0xBC (slot 47)
}
}
