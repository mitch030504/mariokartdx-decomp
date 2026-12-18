// HandleBase.cpp - see include/mkdx/core/HandleBase.h.
#include "mkdx/core/HandleBase.h"
namespace mkdx {
// 0x005EA270 - constructor: installs both vtables, clears the state and
// copies `name` (EDI) into the embedded string at +0x30.
// @lift 005EA270
// @this esi   (esi = [ebp+8])
// @class HandleBase
// @branches 1
// @indirect 0
// @extra 0x00 (vtable store `[esi] = ...`),0x30 (the embedded string is reached with lea)
HandleBase::HandleBase(const char *name)
{
    vtable = (void *)0x00A16914;        // +0x00
    vtable = (void *)0x009B4360;        // +0x00
    field20 = nullptr;                 // +0x20
    field24 = nullptr;                 // +0x24
    field04 = nullptr;                 // +0x04
    field08 = nullptr;                 // +0x08
    field0C = nullptr;                 // +0x0C
    flag14 = 0;                        // +0x14
    field18 = nullptr;                 // +0x18
    field1C = nullptr;                 // +0x1C
    field2C = nullptr;                 // +0x2C
    name30.capacity = 7;               // +0x44
    name30.size = 0;                   // +0x40
    *(u16 *)name30.data.sso = 0;       // +0x30
    // inline strlen of the source name
    const char *end = name + 1;
    const char *p = name;
    while (*p)
        ++p;
    StringAssignEx(&name30, name, (u32)(p - end));  // 0x0040FFC0
    field4C = nullptr;                 // +0x4C
}
// 0x005F4C80 - constructor variant: same state block, string at +0x30 and a
// second counted block at +0x178.
// @lift 005F4C80
// @this esi   (esi = [ebp+8])
// @class HandleBase
// @branches 1
// @indirect 0
// @extra 0x00 (vtable store `[esi] = ...`),0x30 (first string reached with lea),0x178 (second embedded string is reached with lea)
HandleBase::HandleBase(const char *name, int)
{
    vtable = (void *)0x00A169A0;        // +0x00
    vtable = (void *)0x009B4E44;        // +0x00
    field20 = nullptr;
    field24 = nullptr;
    field04 = nullptr;
    field08 = nullptr;
    field0C = nullptr;
    flag14 = 0;
    field18 = nullptr;
    field1C = nullptr;
    field2C = nullptr;
    name30.capacity = 7;
    name30.size = 0;
    *(u16 *)name30.data.sso = 0;
    Sub836AD0(&name30);                 // 0x00836AD0
    field174 = nullptr;                // +0x174
    name178.capacity = 7;              // +0x18C
    name178.size = 0;                  // +0x188
    *(u16 *)name178.data.sso = 0;      // +0x178
    const char *end = name + 1;
    const char *p = name;
    while (*p)
        ++p;
    StringAssignEx(&name178, name, (u32)(p - end)); // 0x0040FFC0
    field1A8 = 0xF;                    // +0x1A8
    field1A4 = 0;                      // +0x1A4
    name194.capacity = 0xF;            // +0x1A8
    name194.size = 0;                  // +0x1A4
    name194.data.sso[0] = 0;           // +0x194
}
// 0x008A54F0 - MSVC scalar deleting destructor (vtable 0x00A16914).
// @lift 008A54F0
// @this esi   (esi = ecx at entry)
// @class HandleBase
// @branches 1
// @indirect 1
void *HandleBase::Release(bool deleteThis)
{
    this->~HandleBase();
    if (deleteThis & 1) {
        --g_liveBlockCount;            // 0x00EAF02C
        g_free(this);                  // [0x00943480]
    }
    return this;
}
// 0x008A7100 - MSVC scalar deleting destructor (vtable 0x00A169A0).
// @lift 008A7100
// @this esi   (esi = ecx at entry)
// @class HandleBase
// @branches 1
// @indirect 1
void *HandleBase::ReleaseAlt(bool deleteThis)
{
    this->~HandleBase();
    if (deleteThis & 1) {
        --g_liveBlockCount;            // 0x00EAF02C
        g_free(this);                  // [0x00943480]
    }
    return this;
}
// 0x008A7140 - MSVC scalar deleting destructor (vtable 0x00A169AC).
// @lift 008A7140
// @this esi   (esi = ecx at entry)
// @class HandleBase
// @branches 1
// @indirect 1
void *HandleBase::ReleaseVariant(bool deleteThis)
{
    this->~HandleBase();
    if (deleteThis & 1) {
        --g_liveBlockCount;            // 0x00EAF02C
        g_free(this);                  // [0x00943480]
    }
    return this;
}
}
