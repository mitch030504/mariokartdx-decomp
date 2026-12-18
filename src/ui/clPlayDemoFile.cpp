// ---------------------------------------------------------------------------
// clPlayDemoFile.cpp - demo playback file object from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clPlayDemoFile.h"
#include <cstring>
namespace mkdx {
// 0x0061ACF0 - scalar deleting destructor (slot 0): install vtable
// 0x009BC4D8, release members (0x0061B040), free when the flag has bit 0.
// @lift 0061ACF0
// @this edi   (edi = ecx at entry)
// @class clPlayDemoFile
// @branches 1
// @indirect 1
clPlayDemoFile *clPlayDemoFile::Release(bool deleteThis)
{
    ReleaseMembers();                              // 0x0061B040
    if (deleteThis & 1) {
        --g_liveBlockCount;                        // 0x00EAF02C
        ::operator delete(this);                   // [0x00943480]
    }
    return this;
}
// 0x0061B040 - destructor body: releases +0x04 (through 0x008494D0 first),
// +0x08 and +0x0C, clearing each slot.
// @lift 0061B040
// @this edi
// @class clPlayDemoFile
// @branches 3
// @indirect 3
void clPlayDemoFile::ReleaseMembers()
{
    if (field04 != nullptr) {                      // +0x04
        ReleaseDemoBuffer(field04);                // 0x008494D0
        --g_liveBlockCount;                        // 0x00EAF02C
        ::operator delete(field04);                // [0x00943480]
        field04 = nullptr;
    }
    if (field08 != nullptr) {                      // +0x08
        --g_liveBlockCount;                        // 0x00EAF02C
        ::operator delete(field08);                // [0x00943480]
        field08 = nullptr;
    }
    if (field0C != nullptr) {                      // +0x0C
        --g_liveBlockCount;                        // 0x00EAF02C
        ::operator delete(field0C);                // [0x00943480]
        field0C = nullptr;
    }
}
// 0x0061B310 - releases the old +0x04 buffer, allocates a 0x98-byte object,
// constructs it (vtable 0x009BC4D8, 0x80-byte zeroed array at +0x14, word
// 0x698 at +0x94) and attaches it.
// @lift 0061B310
// @this ebx   (ebx = [ebp+8])
// @class clPlayDemoFile
// @branches 2
// @indirect 1
// @extra 0x14
void clPlayDemoFile::InitBuffer()
{
    if (field04 != nullptr) {                      // +0x04
        void *old = field04;
        void **vt = *reinterpret_cast<void ***>(old);
        reinterpret_cast<void (*)(void *, int)>(vt[0])(old, 1); // slot 0
        field04 = nullptr;
    }
    void *memory = AllocGuestBlock(0x98);           // 0x00830CA0
    if (memory != nullptr) {
        uint8_t *p = static_cast<uint8_t *>(memory);
        *reinterpret_cast<void **>(p) = reinterpret_cast<void *>(0x009BC4D8); // vtable
        *reinterpret_cast<void **>(p + 0x04) = nullptr;
        *reinterpret_cast<void **>(p + 0x08) = nullptr;
        *reinterpret_cast<void **>(p + 0x0C) = nullptr;
        *reinterpret_cast<void **>(p + 0x10) = nullptr;
        *reinterpret_cast<uint16_t *>(p + 0x94) = 0x698;
        std::memset(p + 0x14, 0, 0x80);              // 0x008C6F7E guest memset
        field04 = p;                               // +0x04
    } else {
        field04 = nullptr;
    }
    InitDemoFileBuffer(this);                      // 0x0061B630
}
}
