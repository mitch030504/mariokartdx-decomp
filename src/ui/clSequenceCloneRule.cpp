// ---------------------------------------------------------------------------
// clSequenceCloneRule.cpp - clone rule sequence (selector 29) from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBase.h"
#include "mkdx/ui/clSequenceManager.h"
namespace mkdx {
// 0x00760A60 - deleting destructor (slot 0).
// @lift 00760A60
// @this esi   (esi = ecx at entry)
// @class clSequenceCloneRule
// @branches 2
// @indirect 2
clSequenceCloneRule *clSequenceCloneRule::Release(bool deleteThis)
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
// 0x00760AE0 - builds the 0xD4-byte object at +0x28 (ctor 0x007DC9C0).
// @lift 00760AE0
// @this esi   (esi = ecx at entry)
// @class clSequenceCloneRule
// @branches 1
// @indirect 0
void clSequenceCloneRule::Init()
{
    void *memory = AllocGuestBlock(0xD4);                   // 0x00830CA0
    field28 = memory != nullptr                            // +0x28
        ? ConstructCloneRuleObject(memory)                 // 0x007DC9C0
        : nullptr;
}
// 0x00760B50 - when the +0x28 object's +0x3C scene reports phase 6, asks the
// scene manager for the successor selector and posts it to the sequence
// manager. NOTE: the +0x3C pointer is dereferenced without a null check.
// @lift 00760B50
// @this ecx
// @class clSequenceCloneRule
// @branches 2
// @indirect 0
// @delegated 0x40 (ECX is reloaded with clSequenceManager; +0x40 is its pendingSelector)
void clSequenceCloneRule::CheckAndRequestNext()
{
    if (field28 != nullptr) {                              // +0x28
        uint8_t *scene = *reinterpret_cast<uint8_t **>(
            static_cast<uint8_t *>(field28) + 0x3C);
        if (*reinterpret_cast<int32_t *>(scene + 0x10) == 6) {
            int32_t next = ComputeNextSelector(g_sceneManager); // 0x007BDD30
            g_sequenceManager->pendingSelector = next;      // [0x00EAEE58]+0x40
        }
    }
}
}
