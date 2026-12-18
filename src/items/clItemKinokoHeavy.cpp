// ---------------------------------------------------------------------------
// clItemKinokoHeavy.cpp - clItemKinokoHeavy (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemKinokoHeavy.h"
namespace mkdx {
// @lift 006E3F60
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemKinokoHeavy
// @branches 0
// @indirect 2
//
// Slot 17 of the item vtable (+0x44): the owner object's virtual at +0x100
// (no arguments), then the item's own virtual at +0xBC with (3, 1, 1).
void clItemKinokoHeavy::Slot17()
{
    CallVirtual(owner, 0x100);          // owner vtable +0x100
    CallVirtual(this, 0xBC, 3, 1, 1);    // clItemBase vtable +0xBC (slot 47)
}
}
