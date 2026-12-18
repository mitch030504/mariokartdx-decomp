// ---------------------------------------------------------------------------
// SerialSettingBase.h - serial (JVS/COM) setting object (vtable 0x009B4EB4).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class SerialSettingBase {
public:
    SerialSettingBase();                    // 0x005F5BF0
    virtual void *Release(bool deleteThis); // 0x005F5C00 (vtable slot 0)
    virtual ~SerialSettingBase();

    void *vtable;                           // +0x00
};

extern SerialSettingBase *g_serialSettingBase;   // 0x00EC51E0
void SerialSettingStaticInit();             // 0x00942D00

} // namespace mkdx
