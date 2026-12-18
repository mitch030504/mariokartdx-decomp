// ---------------------------------------------------------------------------
// clHudNamcamEffectBase.cpp - vtable install and deleting destructor.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamEffectBase.h"
namespace mkdx {
// 0x006ABF50 - install the clHudNamcamEffectBase vtable 0x009DA624.
// This is the constructor's whole body (the class is abstract, so it has no
// allocation site of its own; derived constructors call it inlined).
// @lift 006ABF50
// @this ecx
// @class clHudNamcamEffectBase
// @branches 0
// @indirect 0
clHudNamcamEffectBase::clHudNamcamEffectBase()
{
    // vtable = 0x009DA624 (implicit in C++)
}
// 0x006ABF60 - MSVC scalar deleting destructor (vtable slot 0).
// Original ABI: this in ECX, delete flag on the stack (`ret 4`).
// @lift 006ABF60
// @this esi   (esi = ecx at entry)
// @class clHudNamcamEffectBase
// @branches 1
// @indirect 1   (free through the [0x943480] slot)
// @delegatedGlobals 0x943480
clHudNamcamEffectBase *clHudNamcamEffectBase::Release(bool deleteThis)
{
    if (deleteThis & 1) {
        --g_liveBlockCount;                 // 0x00EAF02C
        g_free(this);                       // [0x00943480]
    }
    return this;
}
}
