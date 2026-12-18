// ---------------------------------------------------------------------------
// clResource.h - base resource object (vtable 0x0099CFBC).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class clResource {
public:
    clResource();                          // 0x00415560
    virtual void *Release(bool deleteThis); // 0x004154F0 (vtable slot 0)
    virtual void Dispatch1(int arg);       // 0x00415520 (vtable +0x0C, ret 8)
    virtual void Dispatch2(int a, int b, int c); // 0x00415540 (vtable +0x14, ret 0x10)
    virtual ~clResource();

    void *vtable;                          // +0x00
};

// Trivial predicate bodies in the same bucket.
bool ResourceAlwaysTrue(int arg);          // 0x0060D6C0 (ret 4)
bool ResourceAlwaysFalse(int arg);         // 0x00611990 (ret 4)
bool ResourceAlwaysFalse3(int, int, int);  // 0x0085CEC0 (ret 0xC)

} // namespace mkdx
