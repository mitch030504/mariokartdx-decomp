// ---------------------------------------------------------------------------
// clSequenceTeamSelect.cpp - from the lift: deleting destructor, destructor body, Init.
// The destructor releases +0x30, the menu-net helper at +0x2C and the state
// object at +0x28 (clearing [0xEAEE74]), consistent with an RTTI
// clSequenceMenuNetBase base; the class is modelled flat.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBase.h"
namespace mkdx {
// 0x00767E90 - MSVC scalar deleting destructor (slot 0, `ret 4`).
// @lift 00767E90
// @this esi   (esi = ecx at entry)
// @class clSequenceTeamSelect
// @branches 1
// @indirect 1
clSequenceTeamSelect *clSequenceTeamSelect::Release(bool deleteThis)
{
    this->~clSequenceTeamSelect();                                        // 0x00767EC0
    if (deleteThis & 1) {
        --g_liveBlockCount;                                // 0x00EAF02C
        ::operator delete(this);                           // [0x00943480]
    }
    return this;
}
// 0x00767EC0 - destructor body.
// @lift 00767EC0
// @this esi   (esi = ecx at entry)
// @class clSequenceTeamSelect
// @branches 3
// @indirect 2
clSequenceTeamSelect::~clSequenceTeamSelect()
{
    if (field30 != nullptr) {                              // +0x30
        static_cast<Releasable *>(field30)->Release(true); // vtable slot 0
        field30 = nullptr;
    }
    if (field2C != nullptr) {                              // +0x2C
        ReleaseSequenceNetSlots(field2C);                   // 0x00765BA0
        field2C = nullptr;
    }
    if (field28 != nullptr) {                              // +0x28
        --g_liveBlockCount;
        g_sequenceNetState = nullptr;                      // 0x00EAEE74
        ::operator delete(field28);
        field28 = nullptr;
    }
}
// 0x00767F60 - builds the 0x2C8-byte object at +0x30 (ctor 0x007F6B30).
// @lift 00767F60
// @this esi   (esi = ecx at entry)
// @class clSequenceTeamSelect
// @branches 1
// @indirect 0
void clSequenceTeamSelect::Init()
{
    void *memory = AllocGuestBlock(0x2C8);                  // 0x00830CA0
    field30 = memory != nullptr                            // +0x30
        ? ConstructTeamSelectObject(memory)                                    // 0x007F6B30
        : nullptr;
}
}
