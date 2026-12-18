// ---------------------------------------------------------------------------
// clItemTriKinokoDash.cpp - clItemTriKinokoDash (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemTriKinokoDash.h"
namespace mkdx {
// @lift 006E4250
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemTriKinokoDash
// @branches 0
// @indirect 2
//
// Slot 17 of the item vtable (+0x44): the owner object's virtual at +0xA8
// with (1), then the item's own virtual at +0xBC with (3, 1, 1).
void clItemTriKinokoDash::Slot17()
{
    CallVirtual(owner, 0xA8, 1);        // owner vtable +0xA8
    CallVirtual(this, 0xBC, 3, 1, 1);    // clItemBase vtable +0xBC (slot 47)
}
}
