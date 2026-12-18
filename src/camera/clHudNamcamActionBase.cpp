// ---------------------------------------------------------------------------
// clHudNamcamActionBase.cpp - scalar deleting destructor of the action base.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamActionBase.h"
namespace mkdx {
// 0x006AB6B0 - MSVC scalar deleting destructor (vtable slot 0).
// Original ABI: this in ECX, delete flag on the stack (`ret 4`).
// @lift 006AB6B0
// @this esi   (esi = ecx at entry)
// @class clHudNamcamActionBase
// @branches 1
// @indirect 1   (free through the [0x943480] slot)
// @delegatedGlobals 0x943480
clHudNamcamActionBase *clHudNamcamActionBase::Release(bool deleteThis)
{
    if (deleteThis & 1) {
        --g_liveBlockCount;                 // 0x00EAF02C
        g_free(this);                       // [0x00943480]
    }
    return this;
}
}
