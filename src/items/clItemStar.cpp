// ---------------------------------------------------------------------------
// clItemStar.cpp - clItemStar (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemStar.h"
namespace mkdx {
// @lift 006ED340
// @this esi  (this is [ebp+8], loaded into ESI by the prologue)
// @class clItemStar
// @branches 0
// @indirect 0
// @extra 0x0, 0x10C  (0x0: vtable store has no +0xNN expression; 0x10C:
//        reached only by `lea` as the std::string this pointer)
//
// Constructor body with an SEH frame (not reproduced): base construction
// with item id 0x43, state 0xA, the three class vtables, effect index -1,
// effect id 0xD5 and the "center" name.
clItemStar *clItemStar::Init(int arg)
{
    clItemBaseCtor(this, 0x43, arg, 0, 0); // 0x006D2B30
    item_state_58 = 0xA;
    vtable = reinterpret_cast<GuestVTable *>(0x009EA21C);
    vtable_secondary_1 = reinterpret_cast<void *>(0x009EA3A4);
    vtable_secondary_2 = reinterpret_cast<void *>(0x009EA3BC);
    effect_index = -1; // +0x1C0
    item_array_108_type = 0xD5;
    StringAssign(reinterpret_cast<char *>(this) + 0x10C, "center", 6); // 0x009BD4B8
    return this;
}
// @lift 006ED410
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemStar
// @branches 0
// @indirect 0
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Destructor body with an SEH frame (not reproduced): releases the effect
// slot through EffectSlotUpdate(0.0f), resets the index to -1, installs the
// roll-up vtables and runs the clItemBase initialiser.
void clItemStarDestroy(clItemStar *self)
{
    self->vtable = reinterpret_cast<GuestVTable *>(0x009EA21C);
    self->vtable_secondary_1 = reinterpret_cast<void *>(0x009EA3A4);
    self->vtable_secondary_2 = reinterpret_cast<void *>(0x009EA3BC);

    self->effect_index = EffectSlotUpdate(self, g_effectManager,
                                          self->effect_index, 0.0f); // 0x00410E40
    self->effect_index = -1;

    self->vtable = reinterpret_cast<GuestVTable *>(0x009DF87C);
    self->vtable_secondary_1 = reinterpret_cast<void *>(0x009DFA04);
    self->vtable_secondary_2 = reinterpret_cast<void *>(0x009DFA1C);
    clItemBaseInit(self); // 0x006D3300
}
// @lift 006ED3E0
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemStar
// @branches 1
// @indirect 1
//
// Deleting destructor: runs the destructor body (0x006ED410), then when the
// flag byte is set decrements the live block counter and frees `this`.
clItemStar *clItemStar::Release(bool deleting)
{
    clItemStarDestroy(this); // 0x006ED410
    if (deleting & 1) {
        --g_liveBlockCount;
        g_operatorDelete(this); // [0x00943480]
    }
    return this;
}
// @lift 006ED4B0
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemStar
// @branches 0
// @indirect 1
//
// Slot 17 (+0x44): runs the roll-up slot 17, calls the owner virtual +0xF0,
// updates the effect slot with 0.0f and resets the index to -1.
void clItemStar::Slot17()
{
    ItemRollUpSlot17(this); // 0x006D9E20
    CallVirtual(owner, 0xF0);
    EffectSlotUpdate(this, g_effectManager, effect_index, 0.0f); // 0x00410E40
    effect_index = -1;
}
}
