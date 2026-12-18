// ---------------------------------------------------------------------------
// clItemTireKaku.cpp - clItemTireKaku (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemTireKaku.h"
namespace mkdx {
// @lift 006F1150
// @this esi  (the object arrives in ESI)
// @class clItemTireKaku
// @branches 0
// @indirect 0
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Constructor body: clItemTire construction with variant 0x16, then
// +0x60 = ([+0xDD] == 0) (sete), and the three class vtables.
clItemTireKaku *clItemTireKaku::Init()
{
    clItemTireCtor(this, 0x16); // 0x006F1040
    item_state_60 = (item_flag_dd == 0) ? 1 : 0; // sete al
    vtable = reinterpret_cast<GuestVTable *>(0x009EB554);
    vtable_secondary_1 = reinterpret_cast<void *>(0x009EB708);
    vtable_secondary_2 = reinterpret_cast<void *>(0x009EB720);
    return this;
}
}
