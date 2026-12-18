// ---------------------------------------------------------------------------
// clCarActItemTeresa.cpp - clCarActItemTeresa (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clCarActItemTeresa.h"
namespace mkdx {
// @lift 00637E80
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clCarActItemTeresa
// @branches 1
// @indirect 1
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Deleting destructor: installs vtable 0x009BD914, runs the reactions
// teardown, then when the flag byte is set decrements the live block counter
// and frees `this`.
clCarActItemTeresa *clCarActItemTeresaRelease(clCarActItemTeresa *self,
                                             bool deleting)
{
    self->vtable = reinterpret_cast<GuestVTable *>(0x009BD914);
    clCarActItemReactionsInit(self); // 0x00636300
    if (deleting & 1) {
        --g_liveBlockCount;
        g_operatorDelete(self); // [0x00943480]
    }
    return self;
}
}
