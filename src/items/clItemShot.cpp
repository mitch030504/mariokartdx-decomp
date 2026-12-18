// ---------------------------------------------------------------------------
// clItemShot.cpp - clItemShot (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemShot.h"
namespace mkdx {
// @lift 006D9DA0
// @this ecx
// @class clItemShot
// @branches 0
// @indirect 0
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Installs the three shot vtables and jumps into clItemBase's initialiser.
void clItemShotInit(clItemShot *self)
{
    self->vtable = reinterpret_cast<GuestVTable *>(0x009DF6D4);
    self->vtable_secondary_1 = reinterpret_cast<void *>(0x009DF85C);
    self->vtable_secondary_2 = reinterpret_cast<void *>(0x009DF874);
    clItemBaseInit(self); // 0x006D3300
}
// @lift 006D9D60
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemShot
// @branches 1
// @indirect 1  (the free call goes through the import pointer at 0x943480)
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Deleting destructor: installs the vtables, runs the base teardown, then when
// the flag byte is set decrements the live block counter and frees `this`.
clItemShot *clItemShotRelease(clItemShot *self, bool deleting)
{
    self->vtable = reinterpret_cast<GuestVTable *>(0x009DF6D4);
    self->vtable_secondary_1 = reinterpret_cast<void *>(0x009DF85C);
    self->vtable_secondary_2 = reinterpret_cast<void *>(0x009DF874);
    clItemBaseInit(self); // 0x006D3300
    if (deleting & 1) {
        --g_liveBlockCount;
        g_operatorDelete(self); // [0x00943480]
    }
    return self;
}
}
