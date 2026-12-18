// ---------------------------------------------------------------------------
// clNamCamSelectAnimation.cpp
// ---------------------------------------------------------------------------
#include "mkdx/camera/clNamCamSelectAnimation.h"
namespace mkdx {
// 0x007A8AA0 - MSVC scalar deleting destructor (slot 0): run the dtor body
// (object pushed as argument), then release the block when the delete flag
// is 1.
// @lift 007A8AA0
// @this esi
// @class clNamCamSelectAnimation
// @branches 1
// @indirect 1
void *clNamCamSelectAnimation::Release(bool deleteThis)
{
    Sub_007A8AD0(this);                   // 0x007A8AD0 (dtor body)
    if (deleteThis & 1) {
        --g_liveBlockCount;               // 0x00EAF02C
        g_free(this);                     // 0x00943480
    }
    return this;
}
}
