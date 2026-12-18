// ---------------------------------------------------------------------------
// clGameDemoObjLoader.cpp - demo object loader from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clGameDemoObjLoader.h"
namespace mkdx {
// 0x0060CB60 - builds the 0x14-byte holder at +0x08 and the 0x54-byte object
// at +0x0C, marks both initialised and sets the +0x00 ready flag.
// @lift 0060CB60
// @this edi   (edi = ecx at entry)
// @class clGameDemoObjLoader
// @branches 2
// @indirect 0
void clGameDemoObjLoader::Construct()
{
    void *holder = AllocGuestBlock(0x14);           // 0x00830CA0
    if (holder != nullptr) {
        *static_cast<void **>(holder) = reinterpret_cast<void *>(0x009BB118); // vtable
        *reinterpret_cast<void **>(static_cast<uint8_t *>(holder) + 0x04) = nullptr;
        *reinterpret_cast<void **>(static_cast<uint8_t *>(holder) + 0x08) = nullptr;
        *reinterpret_cast<void **>(static_cast<uint8_t *>(holder) + 0x0C) = nullptr;
        *reinterpret_cast<void **>(static_cast<uint8_t *>(holder) + 0x10) = nullptr;
    } else {
        holder = nullptr;
    }
    field08 = holder;                              // +0x08
    void *object = AllocGuestBlock(0x54);           // 0x00830CA0
    *reinterpret_cast<int32_t *>(
        static_cast<uint8_t *>(holder) + 0x04) = 1; // holder +0x04
    if (object != nullptr) {
        *static_cast<void **>(object) = reinterpret_cast<void *>(0x009BAE80); // vtable
        uint8_t *p = static_cast<uint8_t *>(object);
        *reinterpret_cast<void **>(p + 0x04) = nullptr;
        *reinterpret_cast<void **>(p + 0x08) = nullptr;
        p[0x0C] = 0;
        for (uint32_t off = 0x10; off <= 0x50; off += 4)
            *reinterpret_cast<void **>(p + off) = nullptr;
        object = p;
    } else {
        object = nullptr;
    }
    field0C = object;                              // +0x0C
    ConstructDemoObject();                         // 0x0060C660
    *reinterpret_cast<int32_t *>(
        static_cast<uint8_t *>(object) + 0x04) = 1; // object +0x04
    *reinterpret_cast<int32_t *>(this) = 1;         // +0x00
}
// 0x00611760 - releases and clears the three owned pointers at +0x08..+0x10.
// @lift 00611760
// @this ecx
// @class clGameDemoObjLoader
// @branches 2
// @indirect 1
// @extra 0x8
void clGameDemoObjLoader::ReleaseMembers()
{
    void **slot = &field08;                        // +0x08
    for (int i = 0; i < 3; ++i, ++slot) {
        if (*slot != nullptr) {
            void *object = *slot;
            void **vt = *reinterpret_cast<void ***>(object);
            reinterpret_cast<void (*)(void *, int)>(vt[0])(object, 1); // slot 0
            *slot = nullptr;
        }
    }
}
}
