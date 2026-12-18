// TextureResource.cpp - see include/mkdx/core/TextureResource.h.
#include "mkdx/core/TextureResource.h"
namespace mkdx {
// 0x00606C10 - MSVC scalar deleting destructor (vtable slot 0).
// @lift 00606C10
// @this esi   (esi = ecx at entry)
// @class TextureResource
// @branches 1
// @indirect 1
void *TextureResource::Release(bool deleteThis)
{
    TextureResourceLocal::~TextureResourceLocal();   // 0x00889A90
    if (deleteThis & 1) {
        --g_liveBlockCount;                     // 0x00EAF02C
        g_free(this);                           // [0x00943480]
    }
    return this;
}
// 0x008552D0 - binds a texture data block: publishes the element array
// sub-views and dispatches each element through vtable slot 6.
// @lift 008552D0
// @this esi   (esi = ecx at entry; ecx is then reused for the data pointer)
// @class TextureResourceView
// @branches 4
// @indirect 1
bool TextureResourceView::Attach(TextureData *data, void *arg)
{
    if (data == nullptr)
        return false;
    field2C = data;                             // +0x2C
    field30 = (u8 *)data + 0x14;                // +0x30
    u32 count = data->field04;                  // +0x04
    u32 stride = data->field0C;                 // +0x0C
    u32 span = count * 0x10;                    // div operands in the lift
    u32 offset = ((u8 *)data + 0x14 - (u8 *)data) + span;
    u32 rest = (span + 0x14) % stride;
    offset += (stride - rest) % stride;
    field34 = offset;                          // +0x34
    field38 = data->field08 + offset;           // +0x38, +0x08
    for (u32 i = 0; i < data->field04; ++i) {
        int flag = *(u8 *)field2C == 0x50 ? 1 : 0;
        u32 *entry = (u32 *)((u8 *)field30 + i * 0x10);
        if (!AttachElement(i, entry[0], entry[1] + field38, entry[2] + field34,
                           flag, arg))
            return false;
    }
    return true;
}
// 0x00889B40 - allocates the element array (count at data->field04, 0x14-byte
// elements), constructs it and stores it at +0x40.
// @lift 00889B40
// @this ecx
// @class TextureResourceView
// @branches 7
// @indirect 1
// @extra 0x40 (stored through ebx, which still holds the same object)
void *TextureResourceView::BuildArray(TextureData *data)
{
    void *array = nullptr;
    if ((s32)(u32)data->field04 > 0 && field40 == nullptr) {   // +0x40
        u32 count = data->field04;
        array = OperatorNew(count * 0x14);      // 0x00830CA0
        if (array != nullptr) {
            TextureChildInit(array);           // 0x00836AD0 (this in ECX)
            ArrayConstruct((u8 *)array + 4, 0x14, count, ElementCtor, nullptr); // 0x008C6920
        }
        field40 = (u8 *)array + 4;
    }
    return array;
}
// 0x00889C50 - true when the view is bound and every element passes the
// negative-check at +0x130.
// @lift 00889C50
// @this eax   (eax = ecx at entry)
// @class TextureResourceView
// @branches 5
// @indirect 0
// @delegated 0x04 (read from the bound data object, not from this)
bool TextureResourceView::Check() const
{
    if (flag28 == 0)                       // +0x28
        return false;
    if (field40 == nullptr)                // +0x40
        return true;
    s32 count = *(s32 *)((u8 *)field2C + 4); // +0x2C
    if (count <= 0)
        return true;
    u8 *element = (u8 *)field40;
    for (s32 i = 0; i < count; ++i, element += 0x14) {
        if (*(s32 *)(*(u32 *)element + 0x130) < 0)
            return false;
    }
    return true;
}
}
