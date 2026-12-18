// ---------------------------------------------------------------------------
// clSequenceCloneChallengeSelect.cpp - clone-challenge select sequence
// (vtable 0x009F5004). Owns one +0x28 object (the 0x174-byte
// clCloneChallengeSelectScene).
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBase.h"
namespace mkdx {
void *ConstructCloneChallengeSelectScene(void *storage); // 0x007DB6B0
// 0x0075FE20 - MSVC scalar deleting destructor (slot 0, `ret 4`): releases the
// +0x28 object through its vtable slot 0 (argument 1), restores the base
// vtable 0x009F4D2C, then frees when the flag's bit 0 is set.
// @lift 0075FE20
// @this esi   (esi = ecx at entry)
// @class clSequenceCloneChallengeSelect
// @branches 2
// @indirect 2
clSequenceCloneChallengeSelect *clSequenceCloneChallengeSelect::Release(bool deleteThis)
{
    if (field28 != nullptr) {                              // +0x28
        static_cast<Releasable *>(field28)->Release(true); // [vtable+0x00]
        field28 = nullptr;                                 // +0x28
    }
    if (deleteThis & 1) {
        --g_liveBlockCount;            // 0x00EAF02C
        ::operator delete(this);       // [0x00943480]
    }
    return this;
}
// 0x0075FEA0 - slot 1: allocates the 0x174-byte scene object and constructs it
// (0x007DB6B0) into +0x28; a failed allocation stores null.
// @lift 0075FEA0
// @this esi   (esi = ecx at entry)
// @class clSequenceCloneChallengeSelect
// @branches 1
// @indirect 0
void clSequenceCloneChallengeSelect::Init()
{
    void *memory = AllocGuestBlock(0x174);                 // 0x00830CA0
    field28 = memory != nullptr                            // +0x28
        ? ConstructCloneChallengeSelectScene(memory)       // 0x007DB6B0
        : nullptr;
}
}
