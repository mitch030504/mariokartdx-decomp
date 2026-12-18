// clRecordRankManager.cpp - see include/mkdx/core/clRecordRankManager.h.
#include "mkdx/core/clRecordRankManager.h"
namespace mkdx {
// 0x0074BA20 - MSVC scalar deleting destructor: destroys the 10-element
// record array through __ArrayUnwind, then frees the object when the flag is
// set.
// @lift 0074BA20
// @this ecx
// @class clRecordRankManager
// @branches 1
// @indirect 1
// @extra 0x00,0x04 (vtable store `[esi] = ...` and the array base taken by lea)
void *clRecordRankManager::Release(bool deleteThis)
{
    vtable = (void *)0x009F4278;
    ArrayUnwind(records, 0x10, 0xA, RecordElementDtor);  // 0x008C69E3
    if (deleteThis & 1) {
        --g_liveBlockCount;             // 0x00EAF02C
        g_free(this);                   // [0x00943480]
    }
    return this;
}
}
