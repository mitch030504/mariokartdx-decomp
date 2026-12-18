// PackageResource.cpp - see include/mkdx/core/PackageResource.h.
#include "mkdx/core/PackageResource.h"
namespace mkdx {
// 0x00855250 - destructor: installs the vtable, releases +0x3C and tail-calls
// the FileResource base destructor.
// @lift 00855250
// @this esi
// @class PackageResource
// @branches 1
// @indirect 1
// @extra 0x00 (the vtable store is `[esi] = ...`, with no explicit +0 offset)
PackageResource::~PackageResource()
{
    vtable = (void *)0x00A11820;
    if (field3C != nullptr) {
        --g_liveBlockCount;                 // 0x00EAF02C
        g_free(field3C);                    // [0x00943480]
        field3C = nullptr;
    }
    FileResourceInit();                     // 0x00830F00 (tail call)
}
// 0x00855280 - MSVC scalar deleting destructor (vtable slot 0).
// @lift 00855280
// @this esi
// @class PackageResource
// @branches 2
// @indirect 2
// @extra 0x00 (the vtable store is `[esi] = ...`, with no explicit +0 offset)
void *PackageResource::Release(bool deleteThis)
{
    vtable = (void *)0x00A11820;
    if (field3C != nullptr) {
        --g_liveBlockCount;
        g_free(field3C);
        field3C = nullptr;
    }
    FileResourceInit();                     // 0x00830F00
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// 0x00883F10 - extended deleting destructor: also unwinds the counted
// 0x20-byte element array at +0x40. The SEH frame is not reconstructed.
// @lift 00883F10
// @this esi
// @class PackageResource
// @branches 2
// @indirect 2
// @extra 0x00 (the vtable store is `[esi] = ...`, with no explicit +0 offset)
void *PackageResource::ReleaseFull(bool deleteThis)
{
    if (field40 != nullptr) {
        u32 count = ((u32 *)field40)[-1];
        ArrayUnwind(field40, 0x20, count, PackageElementDtor);  // 0x008C69E3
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
    FileResourceInit();                     // 0x00830F00
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
}
