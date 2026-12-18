// ---------------------------------------------------------------------------
// clSequenceNotice.cpp - legal notice sequence (selector 2) from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBase.h"
namespace mkdx {
// 0x00766E60 - deleting destructor (slot 0).
// @lift 00766E60
// @this esi   (esi = ecx at entry)
// @class clSequenceNotice
// @branches 2
// @indirect 2
clSequenceNotice *clSequenceNotice::Release(bool deleteThis)
{
    if (field28 != nullptr) {                              // +0x28
        static_cast<Releasable *>(field28)->Release(true); // vtable slot 0
        field28 = nullptr;
    }
    if (deleteThis & 1) {
        --g_liveBlockCount;                                // 0x00EAF02C
        ::operator delete(this);                           // [0x00943480]
    }
    return this;
}
// 0x00766EE0 - clears menu state and, when the notice page has not been shown
// yet, builds the 0x240-byte object at +0x28 (ctor 0x007F1B20), asks its vtable
// slot 7 to start, and flags the scene at [0xEAEE6C]+0x20.
// NOTE: the slot-7 call dereferences +0x28 without a null check
// (0x00766F4A); the original does the same.
// @lift 00766EE0
// @this esi   (esi = ecx at entry)
// @class clSequenceNotice
// @branches 3
// @indirect 1
void clSequenceNotice::Init()
{
    uint8_t *menu = static_cast<uint8_t *>(g_menuRoot);      // 0x00EC2A08
    *reinterpret_cast<uint8_t *>(*reinterpret_cast<uint8_t **>(menu + 0x04) + 0x14) = 0;
    if (menu[0x198] != 0)
        return;
    void *memory = AllocGuestBlock(0x240);                   // 0x00830CA0
    field28 = memory != nullptr                             // +0x28
        ? ConstructNoticeObject(memory)                     // 0x007F1B20
        : nullptr;
    Releasable *notice = static_cast<Releasable *>(field28);
    notice->Slot7();                                        // [vtable+0x1C], no null check
    if (g_sceneManager != nullptr) {                          // 0x00EAEE6C
        uint8_t *scene = *reinterpret_cast<uint8_t **>(
            reinterpret_cast<uint8_t *>(g_sceneManager) + 0x20);
        scene[0xE9] = 1;
    }
}
}
