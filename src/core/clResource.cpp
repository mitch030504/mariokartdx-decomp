// clResource.cpp - see include/mkdx/core/clResource.h.
#include "mkdx/core/clResource.h"
namespace mkdx {
// 0x00415560 - constructor (this in ECX).
// @lift 00415560
// @this ecx
// @class clResource
// @branches 0
// @indirect 0
// @extra 0x00 (the vtable store is `[ecx] = ...`)
clResource::clResource()
{
    vtable = (void *)0x0099CFBC;
}
clResource::~clResource() = default;
// 0x004154F0 - MSVC scalar deleting destructor.
// @lift 004154F0
// @this esi   (esi = ecx at entry)
// @class clResource
// @branches 1
// @indirect 1
void *clResource::Release(bool deleteThis)
{
    this->~clResource();
    if (deleteThis & 1) {
        --g_liveBlockCount;                // 0x00EAF02C
        g_free(this);                      // [0x00943480]
    }
    return this;
}
// 0x00415520 - forwards one argument to vtable slot at +0x0C.
// @lift 00415520
// @this ecx
// @class clResource
// @branches 0
// @indirect 1
// @extra 0x00 (the vtable is read as [ecx], with no explicit +0 offset)
void clResource::Dispatch1(int arg)
{
    ((void (*)(clResource *, int))(*((void ***)vtable))[0x0C / 4])(this, arg);
}
// 0x00415540 - forwards three arguments to vtable slot at +0x14.
// @lift 00415540
// @this ecx
// @class clResource
// @branches 0
// @indirect 1
// @extra 0x00 (the vtable is read as [ecx], with no explicit +0 offset)
void clResource::Dispatch2(int a, int b, int c)
{
    ((void (*)(clResource *, int, int, int))(*((void ***)vtable))[0x14 / 4])(this, a, b, c);
}
// 0x0060D6C0 - always true (ret 4).
// @lift 0060D6C0
// @this none
// @branches 0
// @indirect 0
bool ResourceAlwaysTrue(int)
{
    return true;
}
// 0x00611990 - always false (ret 4).
// @lift 00611990
// @this none
// @branches 0
// @indirect 0
bool ResourceAlwaysFalse(int)
{
    return false;
}
// 0x0085CEC0 - always false (ret 0xC).
// @lift 0085CEC0
// @this none
// @branches 0
// @indirect 0
bool ResourceAlwaysFalse3(int, int, int)
{
    return false;
}
}
