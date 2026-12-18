// clModeBase.cpp - see include/mkdx/core/clModeBase.h.
#include "mkdx/core/clModeBase.h"
namespace mkdx {
// 0x008010F0 - constructor: installs the vtable.
// @lift 008010F0
// @this ecx
// @class clModeBase
// @branches 0
// @indirect 0
// @extra 0x00 (the vtable store is `[ecx] = ...`, with no explicit +0 offset)
clModeBase::clModeBase()
{
    vtable = (void *)0x00A09F48;
}
clModeBase::~clModeBase() = default;
// 0x00801100 - MSVC scalar deleting destructor (vtable slot 0).
// @lift 00801100
// @this esi   (esi = ecx at entry)
// @class clModeBase
// @branches 1
// @indirect 1
void *clModeBase::Release(bool deleteThis)
{
    this->~clModeBase();
    if (deleteThis & 1) {
        --g_liveBlockCount;                 // 0x00EAF02C
        g_free(this);                       // [0x00943480]
    }
    return this;
}
}
