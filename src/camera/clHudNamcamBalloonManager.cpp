// ---------------------------------------------------------------------------
// clHudNamcamBalloonManager.cpp - constructor and deleting destructor.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamBalloonManager.h"
namespace mkdx {
// 0x006B4420 - constructor. Installs the manager vtable, zeroes +0x04..+0x1C
// and allocates the 0xC-byte clImpl through operator new.
// Original ABI: this in ESI.
// @lift 006B4420
// @this esi
// @class clHudNamcamBalloonManager
// @branches 1
// @indirect 0
clHudNamcamBalloonManager::clHudNamcamBalloonManager()
{
    p_impl = nullptr;                       // +0x04
    reserved08 = 0;                         // +0x08
    reserved0C = 0;                         // +0x0C
    reserved10 = 0;                         // +0x10
    reserved14 = 0;                         // +0x14
    reserved18 = 0;                         // +0x18
    reserved1C = 0;                         // +0x1C

    clHudNamcamBalloonManagerImpl *impl =
        static_cast<clHudNamcamBalloonManagerImpl *>(OperatorNew(0xC));
    if (impl != nullptr) {
        impl->field04 = nullptr;            // +0x04
        impl->field08 = 0.0f;                // +0x08
        // impl vtable 0x009DAAF0 installed here by the original
        p_impl = impl;                      // +0x04
    } else {
        p_impl = nullptr;                   // +0x04
    }
}
// 0x006B4470 - MSVC scalar deleting destructor (vtable slot 0).
// Releases the owned clImpl through its vtable (delete flag 1), clears +4,
// then frees the object itself when the delete flag bit 0 is set.
// Original ABI: this in ECX, delete flag on the stack (`ret 4`).
// @lift 006B4470
// @this esi   (esi = ecx at entry)
// @class clHudNamcamBalloonManager
// @branches 2
// @indirect 2   (impl slot 0, then free through [0x943480])
// @delegatedGlobals 0x943480
clHudNamcamBalloonManager *clHudNamcamBalloonManager::Release(bool deleteThis)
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
