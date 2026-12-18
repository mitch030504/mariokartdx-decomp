// clMakeLineManager.cpp - see include/mkdx/core/clMakeLineManager.h.
#include "mkdx/core/clMakeLineManager.h"
namespace mkdx {
// 0x00432EB0 - constructor: base init, vtable 0x9A0194, default field set
// (three floats from image constants), then compacts the 0x28-byte and
// 0xC-byte element ranges.
// @lift 00432EB0
// @this eax
// @class clMakeLineManager
// @branches 6
// @indirect 0
// @extra 0x00 (vtable store `[eax] = ...`),0x98,0x9C,0xA0,0xA4 (float stores; the checker counts integer accesses only)
clMakeLineManager::clMakeLineManager()
{
    LineManagerInitBase();              // 0x004315E0
    vtable = (void *)0x009A0194;
    field70 = 0;                        // +0x70
    field74 = 1;                        // +0x74
    field78 = 0;                        // +0x78
    field7C = 0;                        // +0x7C
    m98 = 0.0f;                         // +0x98
    m9C = 0.0f;                         // +0x9C
    mA0 = 0.0f;                         // +0xA0
    fieldA8 = 0;                        // +0xA8
    mA4 = *(float *)0x00990F78;          // +0xA4
    fieldAC = 0;                        // +0xAC
    fieldB0 = 0;                        // +0xB0
    fieldB4 = 0;                        // +0xB4
    fieldBC = 0;                        // +0xBC
    fieldC0 = 0;                        // +0xC0
    fieldC4 = 0;                        // +0xC4
    field68 = 0;                        // +0x68
    field60 = 0;                        // +0x60
    field6C = 0xA;                      // +0x6C
    field64 = 0;                        // +0x64
    field80 = 0;                        // +0x80
    field84 = 0;                        // +0x84
    field88 = 0;                        // +0x88
    field8C = 0;                        // +0x8C
    field90 = 0;                        // +0x90
    field94 = 0;                        // +0x94
    m98 = *(float *)0x00A18278;          // +0x98
    m9C = *(float *)0x0099239C;          // +0x9C
    mA0 = 0.0f;                         // +0xA0

    // compact the +0xAC..+0xB0 vector (0x28-byte elements)
    if (fieldAC != fieldB0) {
        u32 dst = fieldAC;
        for (u32 src = fieldB0; src != fieldB0; ) {
            u32 next = src + 0x28;
            for (int i = 0; i < 10; ++i)
                ((u32 *)dst)[i] = ((u32 *)src)[i];
            dst += 0x28;
            src = next;
        }
        fieldB0 = dst;
    }
    // compact the +0xBC..+0xC0 vector (0xC-byte elements)
    if (fieldBC != fieldC0) {
        u32 dst = fieldBC;
        for (u32 src = fieldC0; src != fieldC0; src += 0xC) {
            ((u32 *)dst)[0] = ((u32 *)src)[0];
            ((u32 *)dst)[1] = ((u32 *)src)[1];
            ((u32 *)dst)[2] = ((u32 *)src)[2];
            dst += 0xC;
        }
        fieldC0 = dst;
    }
}
// 0x00432FF0 - MSVC scalar deleting destructor.
// @lift 00432FF0
// @this esi   (esi = ecx at entry)
// @class clMakeLineManager
// @branches 1
// @indirect 1
void *clMakeLineManager::Release(bool deleteThis)
{
    Destroy();                          // 0x00433020
    if (deleteThis & 1) {
        --g_liveBlockCount;             // 0x00EAF02C
        g_free(this);                   // [0x00943480]
    }
    return this;
}
// 0x00433020 - destructor: vtable 0x9A0194, release the +0xBC block, clear
// the tail, then the base finalizer.
// @lift 00433020
// @this esi
// @class clMakeLineManager
// @branches 2
// @indirect 2
// @extra 0x00 (vtable store `[esi] = ...`)
void clMakeLineManager::Destroy()
{
    vtable = (void *)0x009A0194;
    if (fieldBC != 0) {                 // +0xBC
        --g_liveBlockCount;
        g_free((void *)fieldBC);        // [0x00943480]
    }
    fieldBC = 0;                        // +0xBC
    fieldC0 = 0;                        // +0xC0
    fieldC4 = 0;                        // +0xC4
    fieldB4 = 0;                        // +0xB4
    fieldB0 = 0;                        // +0xB0
    fieldAC = 0;                        // +0xAC
    LineManagerFinalize();              // 0x004316A0 (tail call)
}
// 0x00433090 - calls the base predicate; on success records the next id.
// @lift 00433090
// @this esi   (esi = ecx at entry)
// @class clMakeLineManager
// @branches 2
// @indirect 0
bool clMakeLineManager::TryBegin(u32 arg)
{
    if (!LineManagerCanBegin(this, arg)) // 0x00431710
        return false;
    if (field04 != nullptr)             // +0x04
        field74 = *((u32 *)field04 + 0x2A8 / 4) + 1; // +0x74
    return true;
}
}
