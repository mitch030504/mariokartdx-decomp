// ---------------------------------------------------------------------------
// clItemKinokoDrain.cpp - clItemKinokoDrain (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemKinokoDrain.h"
namespace mkdx {
// @lift 006E3F90
// @this esi  (this is [ebp+8], loaded into ESI by the prologue)
// @class clItemKinokoDrain
// @branches 0
// @indirect 0
// @extra 0x0, 0x10C  (0x0: vtable store has no +0xNN expression; 0x10C:
//        reached only by `lea` as the std::string this pointer)
//
// Constructor body with an SEH frame (not reproduced): base construction
// with item id 0x47, state 7, the three drain-mushroom vtables, effect id
// 0xB6 and one "center" string assignment.
clItemKinokoDrain *clItemKinokoDrain::Init(int itemParam)
{
    clItemBaseCtor(this, 0x47, itemParam, 0, 0); // 0x006D2B30
    item_state_58 = 7;
    vtable = reinterpret_cast<GuestVTable *>(0x009E55CC);
    vtable_secondary_1 = reinterpret_cast<void *>(0x009E5754);
    vtable_secondary_2 = reinterpret_cast<void *>(0x009E576C);
    item_array_108_type = 0xB6;
    StringAssign(reinterpret_cast<char *>(this) + 0x10C, "center", 6);
    return this;
}
// @lift 006E4020
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemKinokoDrain
// @branches 0
// @indirect 2
//
// Slot 17 (+0x44): owner virtual +0x108 with (0x30, 0), then the item state
// dispatcher +0xBC with (3, 1, 1).
void clItemKinokoDrain::Slot17()
{
    CallVirtual(owner, 0x108, 0x30, 0); // owner vtable +0x108
    CallVirtual(this, 0xBC, 3, 1, 1);   // clItemBase vtable +0xBC (slot 47)
}
}
