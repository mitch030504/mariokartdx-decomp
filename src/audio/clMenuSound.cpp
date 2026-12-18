// ---------------------------------------------------------------------------
// clMenuSound.cpp - reconstructed from the lift (B16-audio)
// ---------------------------------------------------------------------------
#include "mkdx/audio/audio.h"
namespace mkdx {
// 0x008007B0 - vtable slot 6: return the shared menu-sound resource at
// 0x00A09F18 (static object; content not established here).
// @lift 008007B0
// @this none
// @class clMenuSound
// @branches 0
// @indirect 0
void *clMenuSound::GetResource()
{
    return reinterpret_cast<void *>(0x00A09F18);
}
// 0x008008F0 - scalar deleting destructor (vtable slot 0).
// @lift 008008F0
// @this esi
// @class clMenuSound
// @branches 1
// @indirect 1
clMenuSound *clMenuSound::Release(bool deleteThis)
{
    this->~clMenuSound();                      // 0x00800920
    if (deleteThis & 1) {
        --g_liveBlockCount;
        operator_free(this);                   // [0x00943480]
    }
    return this;
}
}
