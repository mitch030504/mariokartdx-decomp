// ---------------------------------------------------------------------------
// clItemTakettleBig.cpp - clItemTakettleBig (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemTakettleBig.h"
namespace mkdx {
// @lift 006ED600
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemTakettleBig
// @branches 0
// @indirect 2
//
// Slot 17 of the item vtable (+0x44): the owner object's virtual at +0x108
// with (0x4F, 0), then the item's own virtual at +0xBC with (3, 1, 1).
void clItemTakettleBig::Slot17()
{
    CallVirtual(owner, 0x108, 0x4F, 0); // owner vtable +0x108
    CallVirtual(this, 0xBC, 3, 1, 1);    // clItemBase vtable +0xBC (slot 47)
}
}
