// RenderTargetBase.cpp - see include/mkdx/core/RenderTargetBase.h.
#include "mkdx/core/RenderTargetBase.h"
namespace mkdx {
// 0x005E5D60 - constructor; the object arrives in EAX (not ECX).
// @lift 005E5D60
// @this eax
// @class RenderTargetBase
// @branches 0
// @indirect 0
// @extra 0x00 (the vtable store is `[eax] = ...`, with no explicit +0 offset)
RenderTargetBase::RenderTargetBase()
{
    vtable = (void *)0x009B4348;
    field04 = nullptr;
    field08 = nullptr;
}
}
