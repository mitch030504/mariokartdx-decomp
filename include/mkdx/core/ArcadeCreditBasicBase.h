// ---------------------------------------------------------------------------
// ArcadeCreditBasicBase.h - arcade credit state object (vtable 0x009B5488).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

// The 0x34-byte credit data block owned at +0x04.
struct ArcadeCreditData {
    u8 flag00;                          // +0x00
    u8 pad01[3];
    u32 field04;                        // +0x04
    u32 field08;                        // +0x08
    u32 field0C;                        // +0x0C
    u32 field10;                        // +0x10
    u8 flag14;                          // +0x14
    u8 pad15[7];
    u32 field1C;                        // +0x1C
};

class ArcadeCreditBasicBase {
public:
    ArcadeCreditBasicBase();            // 0x00600310 (this in ESI)
    void *Release(bool deleteThis);     // 0x006003A0
    void *vtable;                       // +0x00
    ArcadeCreditData *credits;          // +0x04
};

void InitCreditData(u32 *object);       // 0x00600AB0 (object in EDX)

} // namespace mkdx
