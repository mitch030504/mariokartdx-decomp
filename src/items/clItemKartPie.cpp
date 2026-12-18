// ---------------------------------------------------------------------------
// clItemKartPie.cpp - clItemKartPie (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemKartPie.h"
namespace mkdx {
// @lift 006E3BB0
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemKartPie
// @branches 1
// @indirect 1
//
// Deleting destructor: runs the destructor body (0x006E3BE0), then when the
// flag byte is set decrements the live block counter and frees `this`.
clItemKartPie *clItemKartPie::Release(bool deleting)
{
    this->Destroy(); // 0x006E3BE0
    if (deleting & 1) {
        --g_liveBlockCount;
        g_operatorDelete(this); // [0x00943480]
    }
    return this;
}
// @lift 006E3BE0
// @this esi  (this arrives in ECX, moved to ESI by the prologue)  (moved to ESI by the prologue)
// @class clItemKartPie
// @branches 1
// @indirect 1
// @extra 0x0  (vtable stores at [this] have no +0xNN expression)
// @extra 0x0  (vtable stores at [this] have no +0xNN expression)
//
// Destructor body with an SEH frame (not reproduced): installs the vtables,
// releases the effect instance at +0x7C (two sub-objects, counter--, free),
// clears it, installs the power-up vtables and runs the clItemBase
// initialiser.
void clItemKartPie::Destroy()
{
    vtable = reinterpret_cast<GuestVTable *>(0x009E4D54);
    vtable_secondary_1 = reinterpret_cast<void *>(0x009E4EDC);
    vtable_secondary_2 = reinterpret_cast<void *>(0x009E4EF4);

    void *effect = effect_instance;
    if (effect != nullptr) {
        ItemManagerHelper_68B9F0(reinterpret_cast<char *>(effect) + 0x08);
        ItemManagerHelper_68B9F0(reinterpret_cast<char *>(effect) + 0x28);
        --g_liveBlockCount;
        g_operatorDelete(effect); // [0x00943480]
        effect_instance = nullptr;
    }
    vtable = reinterpret_cast<GuestVTable *>(0x009DF37C);
    vtable_secondary_1 = reinterpret_cast<void *>(0x009DF504);
    vtable_secondary_2 = reinterpret_cast<void *>(0x009DF51C);
    clItemBaseInit(this); // 0x006D3300
}
// @lift 006E3C90
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemKartPie
// @branches 0
// @indirect 2
//
// Calls the owner virtual +0xE4, then the item state dispatcher +0xBC with
// (3, 1, 1).
void clItemKartPie::SlotUpdate()
{
    CallVirtual(owner, 0xE4);         // owner vtable +0xE4
    CallVirtual(this, 0xBC, 3, 1, 1); // clItemBase vtable +0xBC (slot 47)
}
}
