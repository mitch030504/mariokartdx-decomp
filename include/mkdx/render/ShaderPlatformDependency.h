// ---------------------------------------------------------------------------
// ShaderPlatformDependency.h - platform shader dependency block.
//
// RTTI  : ShaderPlatformDependency, vtable 0x00A16E64.
// Layout: from the lift of ctor 0x008A9790 (this in EDX): vtable, nine zero
// dwords at +0x04, two single zero dwords at +0x6C/+0xB4, a 0x33-dword table of
// -1 at +0xB8 and seventeen -1 dwords at +0x184..+0x1C4.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace render {

class ShaderPlatformDependency {
public:
    ShaderPlatformDependency();               // 0x008A9790 (this in EDX)
    ~ShaderPlatformDependency();              // 0x008A9840
    void *Release(bool deleteThis);            // 0x008A9850 (slot 0)

    void *vtable;                             // +0x00 (0x00A16E64)
    u32 field04[9];                           // +0x04..+0x28 (zeroed)
    u32 field6C;                              // +0x6C
    u32 fieldB4;                              // +0xB4
    s32 tableB8[0x33];                        // +0xB8..+0x184 (-1 filled)
    s32 table184[17];                         // +0x184..+0x1C8 (-1 filled)
};

} // namespace render
