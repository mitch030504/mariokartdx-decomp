// ---------------------------------------------------------------------------
// clFrameItemHit.cpp - clFrameItemHit (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clFrameItemHit.h"
namespace mkdx {
// @lift 006B28F0
// @this esi  (the object arrives in ESI)
// @class clFrameItemHit
// @branches 1
// @indirect 0
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Constructor body with an SEH frame (not reproduced): installs vtable
// 0x009DAAAC, clears +0x04/+0x08/+0x10, sets +0x34 to -1, allocates and
// constructs the 0x78-byte child object and registers it through 0x00402F90.
clFrameItemHit *clFrameItemHit::Init()
{
    vtable = reinterpret_cast<GuestVTable *>(0x009DAAAC);
    object = nullptr;   // +0x04
    field_08 = 0;       // +0x08
    field_10 = 0;       // +0x10
    field_34 = -1;      // +0x34

    void *child = GuestNew(0x78); // 0x00830CA0
    if (child != nullptr)
        GuestCtor_402A20(child); // 0x00402A20
    else
        child = nullptr;

    object = child;
    GuestRegister_402F90(reinterpret_cast<void *>(0x009DAA74), child); // 0x00402F90
    return this;
}
// @lift 006B2980
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clFrameItemHit
// @branches 2
// @indirect 2
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Deleting destructor (ret 4): installs vtable 0x009DAAAC; when the child
// object at +0x04 exists destroys it, decrements the counter, frees it and
// clears the field; then when the flag byte is set decrements the counter and
// frees `this`.
clFrameItemHit *clFrameItemHit::Release(bool deleting)
{
    vtable = reinterpret_cast<GuestVTable *>(0x009DAAAC);
    void *child = object;
    if (child != nullptr) {
        GuestDtor_402CD0(child); // 0x00402CD0
        --g_liveBlockCount;
        g_operatorDelete(child); // [0x00943480]
        object = nullptr;
    }
    if (deleting & 1) {
        --g_liveBlockCount;
        g_operatorDelete(this); // [0x00943480]
    }
    return this;
}
}
