// ---------------------------------------------------------------------------
// clHudNamcamBalloonBase.cpp - scalar deleting destructor of the balloon base.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamBalloonBase.h"
namespace mkdx {
// 0x006ABD30 - MSVC scalar deleting destructor (vtable slot 0).
// Original ABI: this in ECX, delete flag on the stack (`ret 4`).
// @lift 006ABD30
// @this esi   (esi = ecx at entry)
// @class clHudNamcamBalloonBase
// @branches 1
// @indirect 1   (free through the [0x943480] slot)
// @delegatedGlobals 0x943480
clHudNamcamBalloonBase *clHudNamcamBalloonBase::Release(bool deleteThis)
{
    if (deleteThis & 1) {
        --g_liveBlockCount;                 // 0x00EAF02C
        g_free(this);                       // [0x00943480]
    }
    return this;
}
}
