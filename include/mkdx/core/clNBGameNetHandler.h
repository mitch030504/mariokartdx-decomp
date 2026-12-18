// ---------------------------------------------------------------------------
// clNBGameNetHandler.h - network game handler (vtable 0x009EDE3C).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class clNBGameNetHandler {
public:
    clNBGameNetHandler();                   // 0x00716690
    virtual void *Release(bool deleteThis); // 0x007166A0 (vtable slot 0)
    virtual ~clNBGameNetHandler();

    void *vtable;                           // +0x00
};

} // namespace mkdx
