// ---------------------------------------------------------------------------
// clItemMagnet.cpp - clItemMagnet (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemMagnet.h"
namespace mkdx {
// @lift 006E8050
// @this esi  (this is [ebp+8], loaded into ESI by the prologue)
// @class clItemMagnet
// @branches 0
// @indirect 0
// @extra 0x0, 0x10C  (0x0: vtable store has no +0xNN expression; 0x10C:
//        reached only by `lea` as the std::string this pointer)
//
// Constructor body with an SEH frame (not reproduced): base construction
// with item id 0x4A, state 7, the three magnet vtables, effect id 0xAC and one
// "center" string assignment.
clItemMagnet *clItemMagnet::Init(int itemParam)
{
    clItemBaseCtor(this, 0x4A, itemParam, 0, 0); // 0x006D2B30
    item_state_58 = 7;
    vtable = reinterpret_cast<GuestVTable *>(0x009E74A4);
    vtable_secondary_1 = reinterpret_cast<void *>(0x009E762C);
    vtable_secondary_2 = reinterpret_cast<void *>(0x009E7644);
    item_array_108_type = 0xAC;
    StringAssign(reinterpret_cast<char *>(this) + 0x10C, "center", 6);
    return this;
}
// @lift 006E80E0
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemMagnet
// @branches 0
// @indirect 2
//
// Slot 17 (+0x44): copies a float from the item parameter object (+0xF0) into
// the owner's field +0xC74, calls the owner virtual +0x108 with (0x33, 0),
// then the item state dispatcher +0xBC with (3, 1, 1).
void clItemMagnet::Slot17()
{
    float value = *reinterpret_cast<float *>(
        reinterpret_cast<char *>(item_param_ptr) + 0x1C);
    *reinterpret_cast<float *>(reinterpret_cast<char *>(owner) + 0xC74) = value;
    CallVirtual(owner, 0x108, 0x33, 0); // owner vtable +0x108
    CallVirtual(this, 0xBC, 3, 1, 1);   // clItemBase vtable +0xBC (slot 47)
}
}
