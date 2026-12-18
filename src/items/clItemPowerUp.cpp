// ---------------------------------------------------------------------------
// clItemPowerUp.cpp - clItemPowerUp (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemPowerUp.h"
namespace mkdx {
// @lift 006D97C0
// @this ecx
// @class clItemPowerUp
// @branches 0
// @indirect 0
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Installs the three power-up vtables and jumps into the clItemBase
// initialiser (tail call: 0x006D3300).
void clItemPowerUpInit(clItemPowerUp *self)
{
    self->vtable = reinterpret_cast<GuestVTable *>(0x009DF37C);
    self->vtable_secondary_1 = reinterpret_cast<void *>(0x009DF504);
    self->vtable_secondary_2 = reinterpret_cast<void *>(0x009DF51C);
    clItemBaseInit(self); // 0x006D3300
}
// @lift 006EB780
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemPowerUp
// @branches 1
// @indirect 1  (the free call goes through the import pointer at 0x943480)
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Deleting destructor: installs the vtables, runs the base teardown, then when
// the flag byte is set decrements the live block counter and frees `this`.
clItemPowerUp *clItemPowerUpRelease(clItemPowerUp *self, bool deleting)
{
    self->vtable = reinterpret_cast<GuestVTable *>(0x009DF37C);
    self->vtable_secondary_1 = reinterpret_cast<void *>(0x009DF504);
    self->vtable_secondary_2 = reinterpret_cast<void *>(0x009DF51C);
    clItemBaseInit(self); // 0x006D3300
    if (deleting & 1) {
        --g_liveBlockCount;
        g_operatorDelete(self); // [0x00943480]
    }
    return self;
}
}
