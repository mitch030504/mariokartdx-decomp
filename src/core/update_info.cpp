// update_info.cpp - see include/mkdx/core/update_info.h.
#include "mkdx/core/update_info.h"
namespace mkdx {
// 0x004BF2D0 - vtable init: stores the 0x009B41E8 vtable and frees the
// draw-node list at +0x04.
// @lift 004BF2D0
// @this ecx
// @class UpdateInfoObject
// @branches 0
// @indirect 0
// @extra 0x00 (the vtable store is `[ecx] = ...`, with no explicit +0 offset)
void UpdateInfoObject::InitVtable()
{
    vtable = (void *)0x009B41E8;           // +0x00
    ClVfxFreeDrawNodes((u8 *)this + 4);    // 0x004C1F70
}
// 0x004BF410 - deleting destructor: vtable init for the draw-node list, then
// frees the object when the deleting flag is set. Returns the object.
// @lift 004BF410
// @this ecx
// @class UpdateInfoObject
// @branches 1
// @indirect 1
// @extra 0x00 (the vtable store is `[esi] = ...`, with no explicit +0 offset)
void *UpdateInfoObject::Release(bool deleting)
{
    vtable = (void *)0x009B41E8;           // +0x00
    ClVfxFreeDrawNodes((u8 *)this + 4);    // 0x004C1F70
    if ((deleting & 1) != 0) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
}
