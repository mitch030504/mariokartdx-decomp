// TextureResourceLocal.cpp - see include/mkdx/core/TextureResourceLocal.h.
#include "mkdx/core/TextureResourceLocal.h"
namespace mkdx {
// 0x00889A60 - MSVC scalar deleting destructor (vtable slot 0).
// @lift 00889A60
// @this esi   (esi = ecx at entry)
// @class TextureResourceLocal
// @branches 1
// @indirect 1
void *TextureResourceLocal::Release(bool deleteThis)
{
    this->~TextureResourceLocal();
    if (deleteThis & 1) {
        --g_liveBlockCount;             // 0x00EAF02C
        g_free(this);                   // [0x00943480]
    }
    return this;
}
// 0x00889A90 - destructor: installs the derived vtable, destroys the counted
// 0x14-byte element array at +0x40, releases +0x3C and runs the FileResource
// base destructor. The SEH frame in the lift is compiler scaffolding and is
// not reconstructed.
// @lift 00889A90
// @this esi
// @class TextureResourceLocal
// @branches 2
// @indirect 2
// @extra 0x00 (both vtable stores are `[esi] = ...`, with no explicit +0 offset)
TextureResourceLocal::~TextureResourceLocal()
{
    vtable = (void *)0x00A1476C;
    if (field40 != nullptr) {
        u32 count = ((u32 *)field40)[-1];       // count prefix at [array - 4]
        ArrayUnwind(field40, 0x14, count, TextureElementDtor);  // 0x008C69E3
        --g_liveBlockCount;
        g_free((u32 *)field40 - 1);
        field40 = nullptr;
    }
    vtable = (void *)0x00A11820;
    if (field3C != nullptr) {
        --g_liveBlockCount;
        g_free(field3C);
        field3C = nullptr;
    }
    FileResourceInit();                        // 0x00830F00
}
}
