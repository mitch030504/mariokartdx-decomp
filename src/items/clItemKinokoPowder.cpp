// ---------------------------------------------------------------------------
// clItemKinokoPowder.cpp - clItemKinokoPowder (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemKinokoPowder.h"
namespace mkdx {
// @lift 006E4080
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemKinokoPowder
// @branches 6
// @indirect 10  (the lift duplicates the +0xBC call per case; kept as-is)
//
// Slot 17 (+0x44): switches on QueryObjectMode(this, 4). Cases 0..3 call a
// different owner virtual and then the item state dispatcher; case 4 calls
// owner +0xA8(1) and falls into the shared dispatcher; the default path runs
// only the dispatcher.
void clItemKinokoPowder::Slot17()
{
    switch (QueryObjectMode(this, 4)) { // 0x00832FB0
    case 0:
        CallVirtual(owner, 0x108, 0x2E, 0);
        CallVirtual(this, 0xBC, 3, 1, 1);
        return;
    case 1:
        CallVirtual(owner, 0x100);
        CallVirtual(this, 0xBC, 3, 1, 1);
        return;
    case 2:
        CallVirtual(owner, 0x108, 0x30, 0);
        CallVirtual(this, 0xBC, 3, 1, 1);
        return;
    case 3:
        CallVirtual(owner, 0xFC);
        CallVirtual(this, 0xBC, 3, 1, 1);
        return;
    case 4:
        CallVirtual(owner, 0xA8, 1);
        break;
    default:
        break;
    }
    CallVirtual(this, 0xBC, 3, 1, 1); // clItemBase vtable +0xBC (slot 47)
}
}
