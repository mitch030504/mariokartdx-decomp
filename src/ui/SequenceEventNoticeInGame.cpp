// ---------------------------------------------------------------------------
// SequenceEventNoticeInGame.cpp - in-game event notice sequence (selector 59)
// from the lift: deleting destructor + Init.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBase.h"
namespace mkdx {
// 0x00762930 - deleting destructor (slot 0).
// @lift 00762930
// @this esi   (esi = ecx at entry)
// @class SequenceEventNoticeInGame
// @branches 2
// @indirect 2
SequenceEventNoticeInGame *SequenceEventNoticeInGame::Release(bool deleteThis)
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
// 0x007629B0 - builds the 0xDC-byte object at +0x28 (ctor 0x007E21C0).
// @lift 007629B0
// @this esi   (esi = ecx at entry)
// @class SequenceEventNoticeInGame
// @branches 1
// @indirect 0
void SequenceEventNoticeInGame::Init()
{
    void *memory = AllocGuestBlock(0xDC);                   // 0x00830CA0
    field28 = memory != nullptr                            // +0x28
        ? ConstructEventNoticeObject(memory)               // 0x007E21C0
        : nullptr;
}
}
