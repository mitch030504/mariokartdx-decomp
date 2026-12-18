// ---------------------------------------------------------------------------
// TextureResource.h - texture resource and its buffer view.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"
#include "mkdx/core/TextureResourceLocal.h"

namespace mkdx {

// Texture resource: a TextureResourceLocal with its own vtable.
class TextureResource : public TextureResourceLocal {
public:
    virtual void *Release(bool deleteThis);   // 0x00606C10 (vtable slot 0)
    virtual ~TextureResource();
};

// A view over packed texture data (the +0x28..+0x40 block).
class TextureData {
public:
    u8 pad00[4];
    u32 field04;                        // +0x04  element count
    u32 field08;                        // +0x08
    u32 field0C;                        // +0x0C  element stride
};

class TextureResourceView {
public:
    bool Attach(TextureData *data, void *arg);        // 0x008552D0
    void *BuildArray(TextureData *data);              // 0x00889B40
    bool Check() const;                             // 0x00889C50

    virtual bool AttachElement(u32 index, u32 a, u32 b, u32 c, int flag, void *arg); // vtable +0x18

    void *vtable;                       // +0x00
    u8 pad04[0x24];
    u8 flag28;                          // +0x28
    u8 pad29[3];
    TextureData *field2C;               // +0x2C
    void *field30;                      // +0x30
    u32 field34;                        // +0x34
    u32 field38;                        // +0x38
    u8 pad3C[4];
    void *field40;                      // +0x40
};

void ElementCtor(void *element);         // 0x00892D20
void ElementDtor(void *element);         // 0x00889C90
u32 TextureChildInit(void *object);      // 0x00836AD0 (aligned with core/Common.h)

} // namespace mkdx
