// ---------------------------------------------------------------------------
// clItemKiller.cpp - clItemKiller (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemKiller.h"
namespace mkdx {
// @lift 006E3CD0
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemKiller
// @branches 0
// @indirect 2
//
// Slot 17 of the item vtable (+0x44). Two guest virtual calls and no direct
// call: the owner object's virtual at +0xDC, then the item's own virtual at
// +0xBC with the constant arguments (3, 1, 1).
void clItemKiller::Slot17()
{
    CallVirtual(owner, 0xDC);            // owner vtable +0xDC
    CallVirtual(this, 0xBC, 3, 1, 1);    // clItemBase vtable +0xBC (slot 47)
}
}
