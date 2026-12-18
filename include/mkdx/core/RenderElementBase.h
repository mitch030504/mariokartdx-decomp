// ---------------------------------------------------------------------------
// RenderElementBase.h - base of the drawable render elements.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class RenderElementBase {
public:
    virtual void *Release(bool deleteThis);   // 0x0089C5A0 (vtable slot 0)
    virtual ~RenderElementBase();

    void *vtable;                       // +0x00
};

} // namespace mkdx
