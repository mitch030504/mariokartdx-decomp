// ---------------------------------------------------------------------------
// ArcadeCreditBasicBasePv.h - polymorphic base of the credit UI objects.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class ArcadeCreditBasicBasePv {
public:
    virtual void *Release(bool deleteThis);   // 0x006002E0 (vtable slot 0)
    virtual ~ArcadeCreditBasicBasePv();

    void *vtable;                       // +0x00
};

} // namespace mkdx
