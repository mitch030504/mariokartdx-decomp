// ---------------------------------------------------------------------------
// clItemBarrier.cpp - clItemBarrier (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemBarrier.h"
namespace mkdx {
// @lift 006D2890
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemBarrier
// @branches 1
// @indirect 1
//
// Deleting destructor: runs the destructor body (0x006D28C0), then when the
// flag byte is set decrements the live block counter and frees `this`.
clItemBarrier *clItemBarrier::Release(bool deleting)
{
    clItemBarrierDestroy(this); // 0x006D28C0
    if (deleting & 1) {
        --g_liveBlockCount;
        g_operatorDelete(this); // [0x00943480]
    }
    return this;
}
// @lift 006D28C0
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemBarrier
// @branches 1
// @indirect 1
// @extra 0x0  (vtable stores at [this] have no +0xNN expression)
//
// Destructor body with an SEH frame (not reproduced): installs the vtables,
// then when the effect instance at +0x7C exists releases its two sub-objects
// (+8, +0x28) through 0x0068B9F0, decrements the counter, frees it, clears
// the field, and finally runs the clItemBase initialiser.
void clItemBarrierDestroy(clItemBarrier *self)
{
    self->vtable = reinterpret_cast<GuestVTable *>(0x009DE51C);
    self->vtable_secondary_1 = reinterpret_cast<void *>(0x009DE6A4);
    self->vtable_secondary_2 = reinterpret_cast<void *>(0x009DE6BC);

    void *effect = self->effect_instance;
    if (effect != nullptr) {
        ItemManagerHelper_68B9F0(reinterpret_cast<char *>(effect) + 0x08);
        ItemManagerHelper_68B9F0(reinterpret_cast<char *>(effect) + 0x28);
        --g_liveBlockCount;
        g_operatorDelete(effect); // [0x00943480]
        self->effect_instance = nullptr;
    }
    clItemBaseInit(self); // 0x006D3300
}
// @lift 006D2960
// @this ecx
// @class clItemBarrier
// @branches 0
// @indirect 1
//
// Slot 40 (+0xA0): forwards to the item state dispatcher +0xBC with
// (1, 1, 1). The one incoming stack argument is not read (ret 4).
void clItemBarrier::Slot40(int arg)
{
    (void)arg;
    CallVirtual(this, 0xBC, 1, 1, 1);
}
}
