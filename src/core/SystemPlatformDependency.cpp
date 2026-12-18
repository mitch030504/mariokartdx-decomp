// SystemPlatformDependency.cpp - see include/mkdx/core/SystemPlatformDependency.h.
#include "mkdx/core/SystemPlatformDependency.h"
namespace mkdx {
SystemPlatformDependency::~SystemPlatformDependency() = default;
// 0x005F4330 - MSVC scalar deleting destructor (vtable slot 0).
// @lift 005F4330
// @this esi   (esi = ecx at entry)
// @class SystemPlatformDependency
// @branches 1
// @indirect 1
void *SystemPlatformDependency::Release(bool deleteThis)
{
    this->~SystemPlatformDependency();
    if (deleteThis & 1) {
        --g_liveBlockCount;             // 0x00EAF02C
        g_free(this);                   // [0x00943480]
    }
    return this;
}
}
