// ---------------------------------------------------------------------------
// clSequenceNamCamSelect.cpp
// ---------------------------------------------------------------------------
#include "mkdx/camera/clSequenceNamCamSelect.h"
namespace mkdx {
// 0x007662C0 - MSVC scalar deleting destructor (slot 0): run the dtor body,
// then release the block through the CRT free slot when the delete flag is 1.
// @lift 007662C0
// @this esi
// @class clSequenceNamCamSelect
// @branches 1
// @indirect 1
void *clSequenceNamCamSelect::Release(bool deleteThis)
{
    Sub_007662F0();                       // 0x007662F0 (dtor body)
    if (deleteThis & 1) {
        --g_liveBlockCount;               // 0x00EAF02C
        g_free(this);                     // 0x00943480
    }
    return this;
}
}
