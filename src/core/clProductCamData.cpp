// clProductCamData.cpp - see include/mkdx/core/clProductCamData.h.
#include "mkdx/core/clProductCamData.h"
namespace mkdx {
// 0x00620170 - deleting destructor: installs the vtable, releases +0x0C,
// clears the tail fields and frees the object itself (no delete flag).
// @lift 00620170
// @this esi
// @class clProductCamData
// @branches 1
// @indirect 2
// @extra 0x00 (the vtable store is `[esi] = ...`, with no explicit +0 offset)
void clProductCamData::Destroy()
{
    vtable = (void *)0x009BC5B4;
    if (field0C != nullptr) {
        --g_liveBlockCount;             // 0x00EAF02C
        g_free(field0C);                // [0x00943480]
    }
    field0C = nullptr;
    field10 = nullptr;
    field14 = nullptr;
    --g_liveBlockCount;
    g_free(this);
}
}
