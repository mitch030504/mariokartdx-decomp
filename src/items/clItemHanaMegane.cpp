// ---------------------------------------------------------------------------
// clItemHanaMegane.cpp - clItemHanaMegane (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemHanaMegane.h"
namespace mkdx {
// @lift 006E1900
// @this esi  (this is [ebp+8], loaded into ESI by the prologue)
// @class clItemHanaMegane
// @branches 0
// @indirect 0
// @extra 0x0, 0x1D4  (0x0: vtable store has no +0xNN expression; 0x1D4:
//        reached only by `lea` as the std::string this pointer)
//
// Constructor body with an SEH frame (not reproduced): clItemFront
// construction with (0x2A, 0), the three vtables, sub-object flag 1, effect
// id 0xC0 and the "center" name.
clItemHanaMegane *clItemHanaMegane::Init()
{
    clItemFrontCtor(this, 0x2A, 0); // 0x006D6940
    vtable = reinterpret_cast<GuestVTable *>(0x009E3634);
    vtable_secondary_1 = reinterpret_cast<void *>(0x009E37E8);
    vtable_secondary_2 = reinterpret_cast<void *>(0x009E3800);
    item_state_60 = 1;
    effect_id = 0xC0; // +0x1D0
    StringAssign(reinterpret_cast<char *>(this) + 0x1D4, "center", 6);
    return this;
}
// @lift 006E1990
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemHanaMegane
// @branches 1
// @indirect 1
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Deleting destructor: installs the vtables, runs the clItemFront teardown,
// then when the flag byte is set decrements the live block counter and frees
// `this`.
clItemHanaMegane *clItemHanaMegane::Release(bool deleting)
{
    vtable = reinterpret_cast<GuestVTable *>(0x009E3634);
    vtable_secondary_1 = reinterpret_cast<void *>(0x009E37E8);
    vtable_secondary_2 = reinterpret_cast<void *>(0x009E3800);
    clItemFrontDtor(this); // 0x006D6A30
    if (deleting & 1) {
        --g_liveBlockCount;
        g_operatorDelete(this); // [0x00943480]
    }
    return this;
}
}
