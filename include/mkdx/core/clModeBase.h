// ---------------------------------------------------------------------------
// clModeBase.h - base of the game modes (vtable 0x00A09F48).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class clModeBase {
public:
    clModeBase();                           // 0x008010F0
    virtual void *Release(bool deleteThis); // 0x00801100 (vtable slot 0)
    virtual ~clModeBase();

    void *vtable;                           // +0x00
};

} // namespace mkdx
