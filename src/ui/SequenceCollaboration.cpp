// ---------------------------------------------------------------------------
// SequenceCollaboration.cpp - collaboration notice sequence (selector 58)
// from the lift. The symbol-map names for the pair are inverted: the body at
// 0x00760BB0 is the deleting destructor, 0x00760C30 builds the +0x28 object.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBase.h"
namespace mkdx {
// 0x00760BB0 - deleting destructor (slot 0): release +0x28 through its vtable,
// restore the base vtable, free when the flag byte has bit 0.
// @lift 00760BB0
// @this esi   (esi = ecx at entry)
// @class SequenceCollaboration
// @branches 2
// @indirect 2
SequenceCollaboration *SequenceCollaboration::Release(bool deleteThis)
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
// 0x00760C30 - builds the 0x174-byte object at +0x28 (ctor 0x007DD0D0).
// @lift 00760C30
// @this esi   (esi = ecx at entry)
// @class SequenceCollaboration
// @branches 1
// @indirect 0
void SequenceCollaboration::Init()
{
    void *memory = AllocGuestBlock(0x174);                  // 0x00830CA0
    field28 = memory != nullptr                            // +0x28
        ? ConstructCollaborationObject(memory)             // 0x007DD0D0
        : nullptr;
}
}
