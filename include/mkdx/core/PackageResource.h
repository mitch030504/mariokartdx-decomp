// ---------------------------------------------------------------------------
// PackageResource.h - package file resource (vtable 0x00A11820).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class PackageResource {
public:
    ~PackageResource();                     // 0x00855250
    void *Release(bool deleteThis);         // 0x00855280
    void *ReleaseFull(bool deleteThis);     // 0x00883F10

    void *vtable;                           // +0x00
    u8 pad04[0x38];
    void *field3C;                          // +0x3C
    void *field40;                          // +0x40  counted array, 0x20-byte elements
};

void PackageElementDtor(void *element);      // 0x00625D90

} // namespace mkdx
