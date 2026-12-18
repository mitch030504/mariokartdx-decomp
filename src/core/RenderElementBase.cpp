// RenderElementBase.cpp - see include/mkdx/core/RenderElementBase.h.
#include "mkdx/core/RenderElementBase.h"
namespace mkdx {
RenderElementBase::~RenderElementBase() = default;
// 0x0089C5A0 - MSVC scalar deleting destructor (vtable slot 0).
// @lift 0089C5A0
// @this esi   (esi = ecx at entry)
// @class RenderElementBase
// @branches 1
// @indirect 1
void *RenderElementBase::Release(bool deleteThis)
{
    this->~RenderElementBase();
    if (deleteThis & 1) {
        --g_liveBlockCount;             // 0x00EAF02C
        g_free(this);                   // [0x00943480]
    }
    return this;
}
}
