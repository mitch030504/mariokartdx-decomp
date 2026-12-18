// ---------------------------------------------------------------------------
// clItemPumpShooter.cpp - clItemPumpShooter (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemPumpShooter.h"
namespace mkdx {
// @lift 006EC3B0
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemPumpShooter
// @branches 0
// @indirect 2
// @extra 0x148  (reached only by `lea ecx, [esi+0x148]` as a this pointer)
//
// Slot 17 (+0x44): owner virtual +0x108 with (0x39, 0), CHandle init at
// +0x148 with (0xB6, -1), then the item state dispatcher +0xBC(3, 1, 1).
void clItemPumpShooter::Slot17()
{
    CallVirtual(owner, 0x108, 0x39, 0); // owner vtable +0x108
    CHandleInit(reinterpret_cast<void *>(reinterpret_cast<char *>(this) + 0x148),
                0xB6, -1);
    CallVirtual(this, 0xBC, 3, 1, 1);   // clItemBase vtable +0xBC (slot 47)
}
}
