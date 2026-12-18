// ---------------------------------------------------------------------------
// clFrameRankingManager.cpp - reconstructed from the lift.
// ---------------------------------------------------------------------------
#include "clFrameRankingManager.h"
namespace mkdx {
// 0x006B3080 - install the vtable and release the six owned objects with the
// deleting flag, clearing each slot.
// @lift 006B3080
// @this ecx
// @class clFrameRankingManager
// @branches 2
// @indirect 1
// @extra 0x00,0x08 (the vtable store has no offset expression and the array is reached through ESI)
void clFrameRankingManager::Init()
{
    vtable = reinterpret_cast<void *>(0x009DAAC8);      // +0x00
    for (int32_t i = 0; i < 6; ++i) {
        Releasable *object = objects[i];                // +0x08
        if (object != nullptr) {                       // 006B3092
            object->Release(true);                     // vtable slot 0
            objects[i] = nullptr;
        }
    }
}
}
