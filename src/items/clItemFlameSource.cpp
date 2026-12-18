// ---------------------------------------------------------------------------
// clItemFlameSource.cpp - clItemFlameSource (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemFlameSource.h"
namespace mkdx {
// @lift 006E0830
// @this esi  (this is [ebp+8], loaded into ESI by the prologue)
// @class clItemFlameSource
// @branches 0
// @indirect 0
// @extra 0x0, 0x10C  (0x0: vtable store has no +0xNN expression; 0x10C:
//        reached only by `lea` as the std::string this pointer)
//
// Constructor body with an SEH frame (not reproduced): base construction
// with item id 0x5C, state 0xA, the three class vtables, effect slot -1,
// effect id 0xE5 and a 5-character name (literal 0x009D7B7C).
clItemFlameSource *clItemFlameSource::Init(int arg)
{
    clItemBaseCtor(this, 0x5C, arg, 0, 0); // 0x006D2B30
    item_state_58 = 7;
    vtable = reinterpret_cast<GuestVTable *>(0x009E2964);
    vtable_secondary_1 = reinterpret_cast<void *>(0x009E2AEC);
    vtable_secondary_2 = reinterpret_cast<void *>(0x009E2B04);
    effect_slot_index = -1; // +0x1C0
    item_array_108_type = 0xE5;
    StringAssign(reinterpret_cast<char *>(this) + 0x10C,
                 reinterpret_cast<const char *>(0x009D7B7C), 5);
    return this;
}
// @lift 006E0900
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemFlameSource
// @branches 0
// @indirect 0
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Destructor body with an SEH frame (not reproduced): releases the effect
// slot through EffectSlotUpdate(0.0f), resets the index to -1, installs the
// power-up vtables and runs the clItemBase initialiser.
void clItemFlameSourceDestroy(clItemFlameSource *self)
{
    self->vtable = reinterpret_cast<GuestVTable *>(0x009E2964);
    self->vtable_secondary_1 = reinterpret_cast<void *>(0x009E2AEC);
    self->vtable_secondary_2 = reinterpret_cast<void *>(0x009E2B04);

    self->effect_slot_index = EffectSlotUpdate(self, g_effectManager,
                                               self->effect_slot_index, 0.0f); // 0x00410E40
    self->effect_slot_index = -1;

    self->vtable = reinterpret_cast<GuestVTable *>(0x009DF37C);
    self->vtable_secondary_1 = reinterpret_cast<void *>(0x009DF504);
    self->vtable_secondary_2 = reinterpret_cast<void *>(0x009DF51C);
    clItemBaseInit(self); // 0x006D3300
}
// @lift 006E08D0
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemFlameSource
// @branches 1
// @indirect 1
//
// Deleting destructor: runs the destructor body (0x006E0900), then when the
// flag byte is set decrements the live block counter and frees `this`.
clItemFlameSource *clItemFlameSource::Release(bool deleting)
{
    clItemFlameSourceDestroy(this); // 0x006E0900
    if (deleting & 1) {
        --g_liveBlockCount;
        g_operatorDelete(this); // [0x00943480]
    }
    return this;
}
// @lift 006E09A0
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemFlameSource
// @branches 1
// @indirect 2
//
// Slot 17 (+0x44): releases the effect pointer at +0xFC when present, calls
// the owner virtual +0xF4, updates the effect slot with 0.0f, resets the
// index to -1 and runs the item state dispatcher +0xBC(3, 1, 1).
void clItemFlameSource::Slot17()
{
    if (item_effect_ptr != nullptr) {
        EffectObjectRelease(*reinterpret_cast<void **>(item_effect_ptr)); // 0x005E3940
    }
    CallVirtual(owner, 0xF4);
    EffectSlotUpdate(this, g_effectManager, effect_slot_index, 0.0f); // 0x00410E40
    effect_slot_index = -1;
    CallVirtual(this, 0xBC, 3, 1, 1); // clItemBase vtable +0xBC (slot 47)
}
}
