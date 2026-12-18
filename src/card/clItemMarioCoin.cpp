// ---------------------------------------------------------------------------
// clItemMarioCoin.cpp - see clItemMarioCoin.h.
// ---------------------------------------------------------------------------
#include "mkdx/card/clItemMarioCoin.h"
// 0x006E8770 - MSVC scalar deleting destructor.
// @lift 006E8770
// @this esi   (esi = ecx at entry)
// @class clItemMarioCoin
// @branches 1
// @indirect 1
void *clItemMarioCoin::Release(bool deleteThis)
{
    this->~clItemMarioCoin();          // 0x006E87A0
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// 0x006E86C0 - constructor: init the task base, set the item fields/vtables,
// then run the post-construction step. Both the object and its argument are
// passed on the stack (`ret 8`).
// @lift 006E86C0
// @this esi   (esi = [ebp+8]: the object is passed on the stack)
// @class clItemMarioCoin
// @branches 0
// @indirect 0
// @extra 0x00 (the vtable store is `[esi] = ...`, no explicit +0 offset), 0x1C0,0x1C4 (float stores)
// @delegated 0x1D4,0x1D8,0x1DC,0x1E0 (written by the slots_1D0 loop)
clItemMarioCoin::clItemMarioCoin(int arg)
{
    InitTaskBase(this, 0x68, arg, 0, 0); // 0x006D2B30
    field_58 = 0xA;
    field_1C0 = 0.0f;
    field_1C4 = 0.0f;
    vtable = 0x009E77F4;
    vtable_secondary_1 = 0x009E797C;
    vtable_secondary_2 = 0x009E7994;
    field_1C8 = 0;
    field_1CC = 0;
    for (int i = 0; i < 5; ++i)
        slots_1D0[i] = 0;
    InitExtra(this, 0, 1); // 0x006D3FF0
}
// 0x006E87A0 - destructor body: release the owned subobject and the 5-slot
// array, re-install the base vtables and run the item-base destructor.
// @lift 006E87A0
// @this edi   (edi = ecx at entry)
// @class clItemMarioCoin
// @branches 3
// @indirect 2   (the slot-0 call and the `call [0x943480]` free pointer)
// @extra 0x00,0x1C,0x20 (vtable stores), 0x1D0 (the slot array address is lea-only)
clItemMarioCoin::~clItemMarioCoin()
{
    vtable = 0x009E77F4;
    vtable_secondary_1 = 0x009E797C;
    vtable_secondary_2 = 0x009E7994;

    if (field_7C != 0) {
        DestroySubobject(reinterpret_cast<void *>(field_7C + 8));   // 0x0068B9F0
        DestroySubobject(reinterpret_cast<void *>(field_7C + 0x28)); // 0x0068B9F0
        --g_liveBlockCount;
        g_free(reinterpret_cast<void *>(field_7C));
        field_7C = 0;
    }

    for (int i = 0; i < 5; ++i) {
        if (slots_1D0[i] != 0) {
            void **slotVtable = *reinterpret_cast<void ***>(slots_1D0[i]);
            ((void (*)(uint32_t *, int)) slotVtable[0])(
                reinterpret_cast<uint32_t *>(slots_1D0[i]), 1);
            slots_1D0[i] = 0;
        }
    }

    vtable = 0x009DF87C;
    vtable_secondary_1 = 0x009DFA04;
    vtable_secondary_2 = 0x009DFA1C;
    this->clItemBase::~clItemBase(); // 0x006D3300
}
// 0x006E89D0 - run the roll-up slot 17, then spawn the "center" effect.
// @lift 006E89D0
// @this esi   (esi = ecx at entry)
// @class clItemMarioCoin
// @branches 0
// @indirect 0
void clItemMarioCoin::Init()
{
    RollUpInit();                       // 0x006D9E20 (clItemRollUp vslot 17)
    SpawnEffect(g_centerName, 0, this, 0x163); // 0x006D62E0, ECX = 0, EAX = 0x163
}
// 0x006E8C10 - update: run own vtable slot 0x13C, destroy the cached VFX, and
// when the item object is in the right state forward the 0x67BDD0 callback.
// @lift 006E8C10
// @this esi   (esi = ecx at entry)
// @class clItemMarioCoin
// @branches 6
// @indirect 2   (the two vtable calls; the `jmp 0x67bdd0` tail is not counted)
void clItemMarioCoin::Update()
{
    void **ownVtable = *reinterpret_cast<void ***>(this);
    ((void (*)(clItemMarioCoin *)) ownVtable[0x13C / 4])(this);

    if (field_104 != 0) {
        DestroyVfxInstance(reinterpret_cast<void *>(field_104)); // 0x004C1AE0
        field_104 = 0;
    }

    if (field_68 != 0) {
        uint8_t *itemObject = reinterpret_cast<uint8_t *>(field_68);
        if (itemObject[0x18] == 0) {
            void **itemVtable = *reinterpret_cast<void ***>(itemObject);
            if (((bool (*)(void *)) itemVtable[0x78 / 4])(itemObject)) {
                if (ItemStateQuery(itemObject) == -1) { // 0x006726A0
                    uint8_t *p = *reinterpret_cast<uint8_t **>(itemObject + 0xD0);
                    p = *reinterpret_cast<uint8_t **>(p + 4);
                    if (p != 0)
                        ItemCallback(*reinterpret_cast<uint32_t *>(p + 8)); // 0x0067BDD0
                }
            }
        }
    }
}
