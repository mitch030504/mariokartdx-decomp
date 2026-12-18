// ---------------------------------------------------------------------------
// clHudNamcamActionManager.cpp - constructor and deleting destructor.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamActionManager.h"
namespace mkdx {
// 0x006B4090 - constructor. Installs the manager vtable, zeroes the fields
// (except +0x0C) and allocates the 0xC-byte clImpl through operator new.
// Original ABI: this in ESI.
// @lift 006B4090
// @this esi
// @class clHudNamcamActionManager
// @branches 1
// @indirect 0
clHudNamcamActionManager::clHudNamcamActionManager()
{
    float_18 = 0.0f;                        // +0x18
    float_1C = 0.0f;                        // +0x1C
    p_impl = nullptr;                       // +0x04
    action_context = nullptr;               // +0x08
    current_state = 0;                      // +0x10
    previous_state = 0;                     // +0x14

    clHudNamcamActionManagerImpl *impl =
        static_cast<clHudNamcamActionManagerImpl *>(OperatorNew(0xC));
    if (impl != nullptr) {
        impl->field04 = nullptr;            // +0x04
        impl->field08 = nullptr;            // +0x08
        // impl vtable 0x009DAAE0 installed here by the original
        p_impl = impl;                      // +0x04
    } else {
        p_impl = nullptr;                   // +0x04
    }
}
// 0x006B40E0 - MSVC scalar deleting destructor (vtable slot 0).
// Releases the owned clImpl through its vtable (delete flag 1), clears +4,
// then frees the object itself when the delete flag bit 0 is set.
// Original ABI: this in ECX, delete flag on the stack (`ret 4`).
// @lift 006B40E0
// @this esi   (esi = ecx at entry)
// @class clHudNamcamActionManager
// @branches 2
// @indirect 2   (impl slot 0, then free through [0x943480])
// @delegatedGlobals 0x943480
clHudNamcamActionManager *clHudNamcamActionManager::Release(bool deleteThis)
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
