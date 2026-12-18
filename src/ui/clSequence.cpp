// ---------------------------------------------------------------------------
// clSequence.cpp - from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequence.h"
namespace mkdx {
// 0x0060B390 - releases the slot object held by the shared sub-state
// ([0xEC3834]+4), then the sequence's own +0x24 object, then clears +0x1C.
// The sub-state's +0x90 index selects an object from the table at 0x00A9C6C8;
// the object at sub-state+0x64 is asked to drop it (vtable slot 5, arg 2).
// @lift 0060B390
// @this edi
// @class clSequence
// @branches 5
// @indirect 2
void clSequence::ReleaseOwnedObjects()
{
    uint8_t *context = static_cast<uint8_t *>(g_sequenceContext); // 0x00EC3834
    if (context != nullptr) {
        uint8_t *state = *reinterpret_cast<uint8_t **>(context + 0x04);
        if (state != nullptr && state[0x8C] != 0) {
            uint32_t index = *reinterpret_cast<uint32_t *>(state + 0x90);
            void *slotObject = g_sequenceSlotTable[index];       // 0x00A9C6C8
            Releasable *owner = reinterpret_cast<Releasable *>(state + 0x64);
            owner->CallSlot5(2, slotObject);                      // [vtable+0x14]
            *reinterpret_cast<uint32_t *>(state + 0x90) = 0xFFFFFFFF;
            state[0x8C] = 0;
        }
    }
    if (field24 != nullptr) {                                     // +0x24
        field24->Update();                                       // [vtable+0xC]
    }
    if (field1C != nullptr)                                       // +0x1C
        field1C = nullptr;
}
}
