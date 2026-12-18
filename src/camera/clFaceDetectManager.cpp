// ---------------------------------------------------------------------------
// clFaceDetectManager.cpp
// ---------------------------------------------------------------------------
#include "mkdx/camera/clFaceDetectManager.h"
namespace mkdx {
// 0x0042D580 - MSVC scalar deleting destructor (slot 0): run the body at
// 0x0042D6B0 and release the block when the delete flag is 1.
// @lift 0042D580
// @this esi
// @class clFaceDetectManager
// @branches 1
// @indirect 1
void *clFaceDetectManager::Release(bool deleteThis)
{
    Sub_0042D6B0();                       // 0x0042D6B0 (in-batch body)
    if (deleteThis & 1) {
        --g_liveBlockCount;               // 0x00EAF02C
        g_free(this);                     // 0x00943480
    }
    return this;
}
}
