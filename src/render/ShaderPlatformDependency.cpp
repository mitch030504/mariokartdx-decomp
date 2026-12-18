// ---------------------------------------------------------------------------
// ShaderPlatformDependency.cpp - ctor, dtor body, deleting dtor.
// ---------------------------------------------------------------------------
#include "mkdx/render/ShaderPlatformDependency.h"
namespace render {
using mkdx::g_liveBlockCount;
using mkdx::g_free;
// 0x008A9790 - constructor. Original ABI: this in EDX.
// @lift 008A9790
// @this edx
// @class ShaderPlatformDependency
// @branches 0
// @indirect 0
// @delegated 0x08..0x24, 0xBC..0x184, 0x188..0x1C8 (array interiors)
// @extra 0xB8 (the -1 table is filled through lea edi, [edx+0xB8])
ShaderPlatformDependency::ShaderPlatformDependency()
{
    for (int i = 0; i < 9; ++i)               // +0x04..+0x28
        field04[i] = 0;
    field6C = 0;                             // +0x6C
    fieldB4 = 0;                             // +0xB4
    for (int i = 0; i < 0x33; ++i)            // +0xB8 rep stosd
        tableB8[i] = -1;
    for (int i = 0; i < 17; ++i)              // +0x184..+0x1C4
        table184[i] = -1;
}
// 0x008A9840 - destructor body: only reinstalls the vtable.
// @lift 008A9840
// @this ecx
// @class ShaderPlatformDependency
// @branches 0
// @indirect 0
ShaderPlatformDependency::~ShaderPlatformDependency()
{
}
// 0x008A9850 - MSVC scalar deleting destructor (slot 0): vtable, optional
// free, return this. Original ABI: this in ECX, delete flag on the stack.
// @lift 008A9850
// @this esi   (esi = ecx at entry)
// @class ShaderPlatformDependency
// @branches 1
// @indirect 1
void *ShaderPlatformDependency::Release(bool deleteThis)
{
    if (deleteThis & 1) {
        g_liveBlockCount -= 1;
        g_free(this);                        // [0x00943480]
    }
    return this;
}
}
