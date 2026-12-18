// ---------------------------------------------------------------------------
// clItemShieldDon.cpp - clItemShieldDon (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemShieldDon.h"
namespace mkdx {
// @lift 006ECEF0
// @this esi  (this is [ebp+8], loaded into ESI by the prologue)
// @class clItemShieldDon
// @branches 0
// @indirect 0
// @extra 0x0, 0x10C  (0x0: vtable store has no +0xNN expression; 0x10C:
//        reached only by `lea` as the std::string this pointer)
//
// Constructor body with an SEH frame (not reproduced): base construction
// with item id 0x72, state 7, the three shield vtables, effect id 0xB6 and one
// "center" string assignment.
clItemShieldDon *clItemShieldDon::Init(int itemParam)
{
    clItemBaseCtor(this, 0x72, itemParam, 0, 0); // 0x006D2B30
    item_state_58 = 7;
    vtable = reinterpret_cast<GuestVTable *>(0x009E9CA4);
    vtable_secondary_1 = reinterpret_cast<void *>(0x009E9E2C);
    vtable_secondary_2 = reinterpret_cast<void *>(0x009E9E44);
    item_array_108_type = 0xB6;
    StringAssign(reinterpret_cast<char *>(this) + 0x10C, "center", 6);
    return this;
}
// @lift 006ECF80
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemShieldDon
// @branches 0
// @indirect 2
//
// Slot 17 (+0x44): owner virtual +0x108 with (0x4C, 0), then the item state
// dispatcher +0xBC with (3, 1, 1).
void clItemShieldDon::Slot17()
{
    CallVirtual(owner, 0x108, 0x4C, 0); // owner vtable +0x108
    CallVirtual(this, 0xBC, 3, 1, 1);   // clItemBase vtable +0xBC (slot 47)
}
}
