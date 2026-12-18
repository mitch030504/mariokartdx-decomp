// ---------------------------------------------------------------------------
// clItemRabbitEar.cpp - clItemRabbitEar (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemRabbitEar.h"
namespace mkdx {
// @lift 006EC400
// @this esi  (this is [ebp+8], loaded into ESI by the prologue)
// @class clItemRabbitEar
// @branches 0
// @indirect 0
// @extra 0x0, 0x1D4  (0x0: vtable store has no +0xNN expression; 0x1D4:
//        reached only by `lea` as the std::string this pointer)
//
// Constructor body with an SEH frame (not reproduced): clItemFront
// construction with (0x1E, 0), the three vtables, sub-object flag 1, effect
// id 0xC0 and the "center" name.
clItemRabbitEar *clItemRabbitEar::Init()
{
    clItemFrontCtor(this, 0x1E, 0); // 0x006D6940
    vtable = reinterpret_cast<GuestVTable *>(0x009E93FC);
    vtable_secondary_1 = reinterpret_cast<void *>(0x009E95B0);
    vtable_secondary_2 = reinterpret_cast<void *>(0x009E95C8);
    item_state_60 = 1;
    effect_id = 0xC0; // +0x1D0
    StringAssign(reinterpret_cast<char *>(this) + 0x1D4, "center", 6); // 0x009BD4B8
    return this;
}
// @lift 006EC490
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemRabbitEar
// @branches 1
// @indirect 1
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Deleting destructor: installs the vtables, runs the clItemFront teardown,
// then when the flag byte is set decrements the live block counter and frees
// `this`.
clItemRabbitEar *clItemRabbitEar::Release(bool deleting)
{
    vtable = reinterpret_cast<GuestVTable *>(0x009E93FC);
    vtable_secondary_1 = reinterpret_cast<void *>(0x009E95B0);
    vtable_secondary_2 = reinterpret_cast<void *>(0x009E95C8);
    clItemFrontDtor(this); // 0x006D6A30
    if (deleting & 1) {
        --g_liveBlockCount;
        g_operatorDelete(this); // [0x00943480]
    }
    return this;
}
// @lift 006EC4D0
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemRabbitEar
// @branches 0
// @indirect 1
// @extra 0x148  (reached only by `lea ecx, [esi+0x148]` as a this pointer)
//
// Initialises the CHandle at +0x148 with (0x1FB, -1), then runs the item
// state dispatcher +0xBC with (3, 1, 1). Two incoming stack args are unused
// (ret 8).
void clItemRabbitEar::SlotHandle()
{
    CHandleInit(reinterpret_cast<char *>(this) + 0x148, 0x1FB, -1);
    CallVirtual(this, 0xBC, 3, 1, 1);
}
}
