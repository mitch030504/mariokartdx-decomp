// ---------------------------------------------------------------------------
// clSequenceCloneAvatarEntry.cpp - clone avatar entry sequence (selector 30)
// from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBase.h"
#include "mkdx/ui/clSequenceManager.h"
namespace mkdx {
// 0x0075F230 - deleting destructor (slot 0).
// @lift 0075F230
// @this esi   (esi = ecx at entry)
// @class clSequenceCloneAvatarEntry
// @branches 2
// @indirect 2
clSequenceCloneAvatarEntry *clSequenceCloneAvatarEntry::Release(bool deleteThis)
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
// 0x0075F2B0 - builds the 0x104-byte object at +0x28 (ctor 0x007D87C0).
// @lift 0075F2B0
// @this esi   (esi = ecx at entry)
// @class clSequenceCloneAvatarEntry
// @branches 1
// @indirect 0
void clSequenceCloneAvatarEntry::Init()
{
    void *memory = AllocGuestBlock(0x104);                  // 0x00830CA0
    field28 = memory != nullptr                            // +0x28
        ? ConstructCloneAvatarEntryObject(memory)          // 0x007D87C0
        : nullptr;
}
// 0x0075F340 - when the +0x28 object exists and its +0x3C scene reports
// phase 6 at +0x10, requests selector 60 (0x3C) from the manager.
// NOTE: the original dereferences the +0x3C pointer without a null check
// (0x0075F347); that is preserved.
// @lift 0075F340
// @this ecx
// @class clSequenceCloneAvatarEntry
// @branches 2
// @indirect 0
// @delegated 0x40 (ECX is reloaded with clSequenceManager; +0x40 is its pendingSelector)
void clSequenceCloneAvatarEntry::PollSceneState()
{
    if (field28 != nullptr) {                              // +0x28
        uint8_t *owner = *reinterpret_cast<uint8_t **>(
            static_cast<uint8_t *>(field28) + 0x3C);
        if (*reinterpret_cast<int32_t *>(owner + 0x10) == 6) // +0x10, no null check
            g_sequenceManager->pendingSelector = 0x3C;      // [0x00EAEE58]+0x40
    }
}
}
