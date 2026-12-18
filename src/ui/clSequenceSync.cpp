// ---------------------------------------------------------------------------
// clSequenceSync.cpp - from the lift: deleting destructor, destructor body, Init.
// The destructor releases +0x30, the menu-net helper at +0x2C and the state
// object at +0x28 (clearing [0xEAEE74]), consistent with an RTTI
// clSequenceMenuNetBase base; the class is modelled flat.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBase.h"
namespace mkdx {
// 0x00767D20 - MSVC scalar deleting destructor (slot 0, `ret 4`).
// @lift 00767D20
// @this esi   (esi = ecx at entry)
// @class clSequenceSync
// @branches 1
// @indirect 1
clSequenceSync *clSequenceSync::Release(bool deleteThis)
{
    this->~clSequenceSync();                                        // 0x00767D50
    if (deleteThis & 1) {
        --g_liveBlockCount;                                // 0x00EAF02C
        ::operator delete(this);                           // [0x00943480]
    }
    return this;
}
// 0x00767D50 - destructor body.
// @lift 00767D50
// @this esi   (esi = ecx at entry)
// @class clSequenceSync
// @branches 3
// @indirect 2
clSequenceSync::~clSequenceSync()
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
// 0x00767DF0 - builds the 0xD0-byte object at +0x30 (ctor 0x007F5FE0).
// @lift 00767DF0
// @this esi   (esi = ecx at entry)
// @class clSequenceSync
// @branches 1
// @indirect 0
void clSequenceSync::Init()
{
    void *memory = AllocGuestBlock(0xD0);                  // 0x00830CA0
    field30 = memory != nullptr                            // +0x30
        ? ConstructSyncObject(memory)                                    // 0x007F5FE0
        : nullptr;
}
}
