// ---------------------------------------------------------------------------
// clCarActItemKinoko.cpp - clCarActItemKinoko (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clCarActItemKinoko.h"
namespace mkdx {
// @lift 00633FC0
// @this ecx
// @class clCarActItemKinoko
// @branches 0
// @indirect 0
//
// One tail jump into the clCarActItemReactions slot 6 body; the argument
// registers are passed through unchanged.
void clCarActItemKinokoSlot6(clCarActItemKinoko *self)
{
    clCarActItemReactionsSlot6(self); // 0x006367E0 (tail)
}
// @lift 00634180
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clCarActItemKinoko
// @branches 1
// @indirect 1  (the free call goes through the import pointer at 0x943480)
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Deleting destructor: installs vtable 0x009BD5E4, runs the reactions
// teardown, then when the flag byte is set decrements the live block counter
// and frees `this`.
clCarActItemKinoko *clCarActItemKinokoRelease(clCarActItemKinoko *self,
                                             bool deleting)
{
    self->vtable = reinterpret_cast<GuestVTable *>(0x009BD5E4);
    clCarActItemReactionsInit(self); // 0x00636300
    if (deleting & 1) {
        --g_liveBlockCount;
        g_operatorDelete(self); // [0x00943480]
    }
    return self;
}
}
