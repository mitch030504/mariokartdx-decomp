// ---------------------------------------------------------------------------
// clCamActionBase.h - base of camera action objects (vtable 0x009BC56C).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class clCamActionBase {
public:
    virtual bool Accept(int a, int b);       // 0x0061C780 (ret 8)
    virtual void *Release(bool deleteThis);  // 0x0061C970 (vtable slot 0)
    virtual ~clCamActionBase();

    void *vtable;                           // +0x00
};

} // namespace mkdx
