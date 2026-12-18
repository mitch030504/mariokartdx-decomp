// ---------------------------------------------------------------------------
// clItemBack.cpp - clItemBack (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemBack.h"
namespace mkdx {
// @lift 006D8290
// @this ecx
// @class clItemBack
// @branches 0
// @indirect 0
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Destructor body: installs the vtables and jumps into the clItemFront
// destructor (tail call).
void clItemBackDestroy(clItemBack *self)
{
    self->vtable = reinterpret_cast<GuestVTable *>(0x009DEE24);
    self->vtable_secondary_1 = reinterpret_cast<void *>(0x009DEFD8);
    self->vtable_secondary_2 = reinterpret_cast<void *>(0x009DEFF0);
    clItemFrontDtor(self); // 0x006D6A30 (tail)
}
// @lift 006E67D0
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemBack
// @branches 1
// @indirect 1
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Deleting destructor: installs the vtables, runs the front teardown, then
// when the flag byte is set decrements the live block counter and frees
// `this`.
clItemBack *clItemBackRelease(clItemBack *self, bool deleting)
{
    self->vtable = reinterpret_cast<GuestVTable *>(0x009DEE24);
    self->vtable_secondary_1 = reinterpret_cast<void *>(0x009DEFD8);
    self->vtable_secondary_2 = reinterpret_cast<void *>(0x009DEFF0);
    clItemFrontDtor(self); // 0x006D6A30
    if (deleting & 1) {
        --g_liveBlockCount;
        g_operatorDelete(self); // [0x00943480]
    }
    return self;
}
}
