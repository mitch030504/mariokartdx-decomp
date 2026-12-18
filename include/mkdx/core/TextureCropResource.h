// ---------------------------------------------------------------------------
// TextureCropResource.h - cropped texture resource (vtable 0x00A14380).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

// The data block passed to BuildIndex; offsets as read by the function.
class TextureCropData {
public:
    u8 pad00[4];
    u32 field04;                        // +0x04
    u32 field08;                        // +0x08
    u32 field0C;                        // +0x0C
};

class TextureCropResource {
public:
    virtual void *Release(bool deleteThis);        // 0x00882DE0 (vtable slot 0)
    virtual ~TextureCropResource();
    virtual bool BuildIndex(TextureCropData *data, u8 flag);  // 0x0088DB60 (slot 5)

    void *vtable;                       // +0x00
    u8 pad04[0x30];                     // +0x04
    TextureCropData *field34;           // +0x34
    u8 *field38;                        // +0x38
    u8 *field3C;                        // +0x3C
    u8 *field40;                        // +0x40
    u8 field44;                         // +0x44  index helper state (passed by address)
    u8 pad45[3];
};

void TextureCropResourceDtor();                // 0x00882E10
u32 *SpriteAnimeTextureProducerHelper(void *owner, u32 *value); // 0x0088D750

} // namespace mkdx
