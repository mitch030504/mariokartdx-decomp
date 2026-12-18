// ---------------------------------------------------------------------------
// clItemBossGalaga.cpp - clItemBossGalaga (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemBossGalaga.h"
namespace mkdx {
// @lift 006DD2B0
// @this esi  (this is [ebp+8], loaded into ESI by the prologue)
// @class clItemBossGalaga
// @branches 0
// @indirect 0
// @extra 0x0, 0x1D4  (0x0: vtable store has no +0xNN expression; 0x1D4:
//        reached only by `lea` as the std::string this pointer)
//
// Constructor body with an SEH frame (not reproduced): clItemFront
// construction with (0x5A, 0), the three vtables, sub-object flag 1, effect
// id 0xBD and the "center" name.
clItemBossGalaga *clItemBossGalaga::Init()
{
    clItemFrontCtor(this, 0x5A, 0); // 0x006D6940
    vtable = reinterpret_cast<GuestVTable *>(0x009E0E9C);
    vtable_secondary_1 = reinterpret_cast<void *>(0x009E1050);
    vtable_secondary_2 = reinterpret_cast<void *>(0x009E1068);
    item_state_60 = 1;
    effect_id = 0xBD; // +0x1D0
    StringAssign(reinterpret_cast<char *>(this) + 0x1D4, "center", 6); // 0x009BD4B8
    return this;
}
// @lift 006DD340
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemBossGalaga
// @branches 1
// @indirect 1
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Deleting destructor: installs the vtables, runs the clItemFront teardown,
// then when the flag byte is set decrements the live block counter and frees
// `this`.
clItemBossGalaga *clItemBossGalaga::Release(bool deleting)
{
    vtable = reinterpret_cast<GuestVTable *>(0x009E0E9C);
    vtable_secondary_1 = reinterpret_cast<void *>(0x009E1050);
    vtable_secondary_2 = reinterpret_cast<void *>(0x009E1068);
    clItemFrontDtor(this); // 0x006D6A30
    if (deleting & 1) {
        --g_liveBlockCount;
        g_operatorDelete(this); // [0x00943480]
    }
    return this;
}
// @lift 006DD380
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemBossGalaga
// @branches 0
// @indirect 1
//
// Runs the front helper, then virtual +0x124 with (0xD).
void clItemBossGalaga::SlotUpdate()
{
    clItemFrontHelper_6D6F10(this); // 0x006D6F10
    CallVirtual(this, 0x124, 0xD);
}
// @lift 006EC500
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemBossGalaga
// @branches 2
// @indirect 2
//
// Hit handler: runs the collision setup, then when the other object's type
// word is 0x15 or the info flags have bit 0x100, dispatches virtual +0x12C
// with (1); otherwise the item state dispatcher +0xBC with (3, 1, 1).
void clItemBossGalaga::Hit(void *other, void *info)
{
    clItemCollisionSetup(this, other, info); // 0x006D7AD0
    if (*reinterpret_cast<uint32_t *>(reinterpret_cast<char *>(other) + 0x30) == 0x15 ||
        (*reinterpret_cast<uint32_t *>(reinterpret_cast<char *>(info) + 0x9E4) & 0x100) != 0) {
        CallVirtual(this, 0x12C, 1);
    } else {
        CallVirtual(this, 0xBC, 3, 1, 1);
    }
}
}
