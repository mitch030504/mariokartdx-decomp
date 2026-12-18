// ---------------------------------------------------------------------------
// TextureResourceLocal.h - local texture resource (vtable 0x00A1476C).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class TextureResourceLocal {
public:
    virtual void *Release(bool deleteThis);   // 0x00889A60 (vtable slot 0)
    virtual ~TextureResourceLocal();          // 0x00889A90

    void *vtable;                       // +0x00
    u8 pad04[0x38];                     // +0x04
    void *field3C;                      // +0x3C
    void *field40;                      // +0x40  array with a 4-byte count prefix
};

void TextureElementDtor(void *element);  // 0x00889C90

} // namespace mkdx
