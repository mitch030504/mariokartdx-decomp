// ---------------------------------------------------------------------------
// clEventResource.cpp - reconstructed from the lift.
// ---------------------------------------------------------------------------
#include "clEventResource.h"
extern "C" void free(void *block);      // [0x00943480]
namespace mkdx {
extern void WorkerThreadTeardown(void *object); // 0x008494D0 (argument in ESI)
// 0x0069C730 - constructor body: install the vtable and clear every member.
// this arrives in EAX.
// @lift 0069C730
// @this eax
// @class clEventResource
// @branches 0
// @indirect 0
void clEventResource::Init()
{
    *reinterpret_cast<void **>(this) = reinterpret_cast<void *>(0x009D9564); // object header +0x00
    field_20 = nullptr;                 // +0x20
    field_24 = nullptr;                 // +0x24
    field_04 = nullptr;                 // +0x04
    field_08 = nullptr;                 // +0x08
    field_0C = nullptr;                 // +0x0C
    field_14 = 0;                       // +0x14 (byte)
    field_18 = nullptr;                 // +0x18
    field_1C = nullptr;                 // +0x1C
    field_2C = nullptr;                 // +0x2C
    field_30 = nullptr;                 // +0x30
    field_34 = nullptr;                 // +0x34
    field_38 = 0;                       // +0x38 (byte)
}
// 0x0069C760 - deleting destructor (slot 0): free the owned block at +0x30,
// tear the embedded object at +0x04 down twice, and free this when the flag
// bit 0 is set (ret 4).
// @lift 0069C760
// @this edi   (edi = ecx at entry)
// @class clEventResource
// @branches 2
// @indirect 2
clEventResource *clEventResource::Destroy(bool deleteThis)
{
    *reinterpret_cast<void **>(this) = reinterpret_cast<void *>(0x009D9564); // object header +0x00
    if (field_30 != nullptr) {                       // +0x30
        --g_liveBlockCount;                         // 0x00EAF02C
        ::free(field_30);                           // [0x00943480]
        field_30 = nullptr;
    }
    field_34 = nullptr;                             // +0x34
    WorkerThreadTeardown(reinterpret_cast<char *>(this) + 4); // 0x008494D0, argument in ESI
    field_38 = 0;                                   // +0x38
    WorkerThreadTeardown(reinterpret_cast<char *>(this) + 4); // 0x008494D0 again
    if (deleteThis & 1) {
        --g_liveBlockCount;                         // 0x00EAF02C
        ::free(this);                               // [0x00943480]
    }
    return this;
}
}
