// SerialSettingBase.cpp - see include/mkdx/core/SerialSettingBase.h.
#include "mkdx/core/SerialSettingBase.h"
namespace mkdx {
SerialSettingBase *g_serialSettingBase = nullptr;
// 0x005F5BF0 - constructor: installs the vtable (this in EAX).
// @lift 005F5BF0
// @this eax
// @class SerialSettingBase
// @branches 0
// @indirect 0
// @extra 0x00 (the vtable store is `[eax] = ...`, with no explicit +0 offset)
SerialSettingBase::SerialSettingBase()
{
    vtable = (void *)0x009B4EB4;
}
SerialSettingBase::~SerialSettingBase() = default;
// 0x005F5C00 - MSVC scalar deleting destructor (vtable slot 0).
// @lift 005F5C00
// @this esi   (esi = ecx at entry)
// @class SerialSettingBase
// @branches 1
// @indirect 1
void *SerialSettingBase::Release(bool deleteThis)
{
    this->~SerialSettingBase();
    if (deleteThis & 1) {
        --g_liveBlockCount;                 // 0x00EAF02C
        g_free(this);                       // [0x00943480]
    }
    return this;
}
// 0x00942D00 - static initialisation: installs the vtable in the global
// instance at [0x00EC51E0].
// @lift 00942D00
// @this none
// @branches 0
// @indirect 0
void SerialSettingStaticInit()
{
    g_serialSettingBase->vtable = (void *)0x009B4EB4;
}
}
