// ---------------------------------------------------------------------------
// clItemFlameSource.h - clItemFlameSource (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_flame_source - base clItemPowerUp, own dword +0x1C0.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006D2B30 (group clTaskBase): clItemBase constructor.
void clItemBaseCtor(void *self, int itemId, int itemParam, int a3, int a4);
// 0x006D3300 (group clItemBase): clItemBase initialiser.
void clItemBaseInit(clItemBase *self);
// 0x00404BA0 (group crt): std::string::assign(const char *, size_t).
void StringAssign(void *string, const char *text, unsigned length);
// 0x005E3940 (group crt): releases the object stored in the effect pointer.
void EffectObjectRelease(void *object);

// The global effect array (0x00EAD0BC) and its slot allocator.
extern void *g_effectManager; // 0x00EAD0BC
// 0x00410E40 (group clMultiCartManager): allocates/releases an effect slot.
// ABI: ECX = caller object, EAX = manager, EDX = slot index, stack = float.
int32_t EffectSlotUpdate(void *self, void *manager, int32_t slotIndex,
                        float value);

class clItemFlameSource : public clItemPowerUp {
public:
    // 0x006E0830 - constructor body (this on the stack, ret 8).
    clItemFlameSource *Init(int arg);

    // 0x006E0900 - destructor body.

    // 0x006E08D0 - deleting destructor (ret 4).
    clItemFlameSource *Release(bool deleting);

    // Guest vtable +0x44 (slot 17).
    void Slot17();

    int32_t effect_slot_index; // +0x01C0
};

// 0x006E0900 - destructor body.
void clItemFlameSourceDestroy(clItemFlameSource *self);

} // namespace mkdx
