// ---------------------------------------------------------------------------
// clItemBananaGld.cpp - clItemBananaGld (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemBananaGld.h"
namespace mkdx {
// @lift 006D1290
// @this esi  (this is [ebp+8], loaded into ESI by the prologue)
// @class clItemBananaGld
// @branches 0
// @indirect 0
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Constructor body: clItemPut construction with 0x3A, gate state 1 and the
// three gold-banana vtables.
clItemBananaGld *clItemBananaGld::Init()
{
    clItemPutCtor(this, 0x3A); // 0x006D82E0
    gate_state = 1;
    vtable = reinterpret_cast<GuestVTable *>(0x009DDFAC);
    vtable_secondary_1 = reinterpret_cast<void *>(0x009DE15C);
    vtable_secondary_2 = reinterpret_cast<void *>(0x009DE174);
    return this;
}
}
