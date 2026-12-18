// clNBGameNetHandler.cpp - see include/mkdx/core/clNBGameNetHandler.h.
#include "mkdx/core/clNBGameNetHandler.h"
namespace mkdx {
// 0x00716690 - constructor: installs the vtable.
// @lift 00716690
// @this ecx
// @class clNBGameNetHandler
// @branches 0
// @indirect 0
// @extra 0x00 (the vtable store is `[ecx] = ...`, with no explicit +0 offset)
clNBGameNetHandler::clNBGameNetHandler()
{
    vtable = (void *)0x009EDE3C;
}
clNBGameNetHandler::~clNBGameNetHandler() = default;
// 0x007166A0 - MSVC scalar deleting destructor (vtable slot 0).
// @lift 007166A0
// @this esi   (esi = ecx at entry)
// @class clNBGameNetHandler
// @branches 1
// @indirect 1
void *clNBGameNetHandler::Release(bool deleteThis)
{
    this->~clNBGameNetHandler();
    if (deleteThis & 1) {
        --g_liveBlockCount;                 // 0x00EAF02C
        g_free(this);                       // [0x00943480]
    }
    return this;
}
}
