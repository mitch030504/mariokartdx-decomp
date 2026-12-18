// ---------------------------------------------------------------------------
// clProductCamData.h - camera data block (vtable 0x009BC5B4).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class clProductCamData {
public:
    void Destroy();                     // 0x00620170

    void *vtable;                       // +0x00
    u8 pad04[8];                        // +0x04
    void *field0C;                      // +0x0C
    void *field10;                      // +0x10
    void *field14;                      // +0x14
};

} // namespace mkdx
