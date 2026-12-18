// ---------------------------------------------------------------------------
// clActionBase.h - base of the action objects (vtable 0x009BCB94).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class clActionBase {
public:
    clActionBase();                         // 0x00628160
    static void SetVtable(clActionBase *self); // 0x00628BC0
    virtual void *Release(bool deleteThis); // 0x00628130 (vtable slot 0)
    virtual ~clActionBase();

    void *vtable;                           // +0x00
};

} // namespace mkdx
