// ---------------------------------------------------------------------------
// clItemVirus.cpp - clItemVirus (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemVirus.h"
namespace mkdx {
// @lift 006F2900
// @this ecx
// @class clItemVirus
// @branches 0
// @indirect 0
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Destructor body: installs the three virus vtables and jumps into the
// clItemObsess destructor (tail call, 0x006DA100).
void clItemVirusDestroy(clItemVirus *self)
{
    self->vtable = reinterpret_cast<GuestVTable *>(0x009EC004);
    self->vtable_secondary_1 = reinterpret_cast<void *>(0x009EC1F4);
    self->vtable_secondary_2 = reinterpret_cast<void *>(0x009EC20C);
    clItemObsessDtor(self); // 0x006DA100 (tail)
}
// @lift 006F3030
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemVirus
// @branches 1
// @indirect 1
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Deleting destructor: installs the vtables, runs the obsess teardown, then
// when the flag byte is set decrements the live block counter and frees
// `this`.
clItemVirus *clItemVirusRelease(clItemVirus *self, bool deleting)
{
    self->vtable = reinterpret_cast<GuestVTable *>(0x009EC004);
    self->vtable_secondary_1 = reinterpret_cast<void *>(0x009EC1F4);
    self->vtable_secondary_2 = reinterpret_cast<void *>(0x009EC20C);
    clItemObsessDtor(self); // 0x006DA100
    if (deleting & 1) {
        --g_liveBlockCount;
        g_operatorDelete(self); // [0x00943480]
    }
    return self;
}
}
