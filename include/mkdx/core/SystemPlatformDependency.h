// ---------------------------------------------------------------------------
// SystemPlatformDependency.h - platform services object.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class SystemPlatformDependency {
public:
    virtual void *Release(bool deleteThis);   // 0x005F4330 (vtable slot 0)
    virtual ~SystemPlatformDependency();

    void *vtable;                       // +0x00
};

} // namespace mkdx
