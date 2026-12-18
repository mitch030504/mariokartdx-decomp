// ---------------------------------------------------------------------------
// RenderTargetBase.h - base of the render-target objects.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class RenderTargetBase {
public:
    RenderTargetBase();                 // 0x005E5D60

    void *vtable;                       // +0x00
    void *field04;                      // +0x04
    void *field08;                      // +0x08
};

} // namespace mkdx
