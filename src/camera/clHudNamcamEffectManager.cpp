// ---------------------------------------------------------------------------
// clHudNamcamEffectManager.cpp - deleting destructor of the effect manager.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamEffectManager.h"
namespace mkdx {
// 0x006B47C0 - MSVC scalar deleting destructor (vtable slot 0).
// Releases the owned clImpl through its vtable (delete flag 1), clears +4,
// then frees the object itself when the delete flag bit 0 is set.
// Original ABI: this in ECX, delete flag on the stack (`ret 4`).
// @lift 006B47C0
// @this esi   (esi = ecx at entry)
// @class clHudNamcamEffectManager
// @branches 2
// @indirect 2   (impl slot 0, then free through [0x943480])
// @delegatedGlobals 0x943480
clHudNamcamEffectManager *clHudNamcamEffectManager::Release(bool deleteThis)
{
    if (p_impl != nullptr) {
        Releasable *impl = static_cast<Releasable *>(p_impl);
        impl->Release(true);                // vtable slot 0
        p_impl = nullptr;                   // +0x04
    }
    if (deleteThis & 1) {
        --g_liveBlockCount;                 // 0x00EAF02C
        g_free(this);                       // [0x00943480]
    }
    return this;
}
}
