// TextureCropResource.cpp - see include/mkdx/core/TextureCropResource.h.
#include "mkdx/core/TextureCropResource.h"
namespace mkdx {
// 0x00882DE0 - MSVC scalar deleting destructor (vtable slot 0).
// @lift 00882DE0
// @this esi   (esi = ecx at entry)
// @class TextureCropResource
// @branches 1
// @indirect 1
void *TextureCropResource::Release(bool deleteThis)
{
    TextureCropResourceDtor();          // 0x00882E10
    if (deleteThis & 1) {
        --g_liveBlockCount;             // 0x00EAF02C
        g_free(this);                   // [0x00943480]
    }
    return this;
}
// 0x0088DB60 - vtable slot 5: publishes the sub-views of `data` at +0x34..+0x40
// and fills the index helper at +0x44 with one entry per data element.
// @lift 0088DB60
// @this esi
// @class TextureCropResource
// @branches 9
// @indirect 0
// @extra 0x44 (the helper is only passed by address, never read/written as a field)
bool TextureCropResource::BuildIndex(TextureCropData *data, u8 flag)
{
    field34 = data;                            // +0x34
    u32 count = data->field08;                  // +0x08
    u32 elements = data->field04;               // +0x04
    u32 stride = count * 4 + 0x10;
    u32 span = stride + elements * 3 * 8;
    u32 tail = data->field0C + span;            // +0x0C
    if (count != 0)
        field3C = (u8 *)data + stride;          // +0x3C
    if (elements != 0)
        field40 = (u8 *)data + tail;            // +0x40
    field38 = (u8 *)data + stride;              // +0x38

    // The original duplicates this loop for flag == 0 and flag != 0; both
    // copies do the same work.
    u32 local = 0;
    for (u32 i = 0; i < data->field04; ++i) {
        u32 value = *(u32 *)(field38 + i * 0x18 + 4) + (u32)field40;
        if (value != 0)
            local = value;
        u32 *slot = SpriteAnimeTextureProducerHelper(&field44, &local); // 0x0088D750
        *slot = i;
    }
    (void)flag;
    return true;
}
}
