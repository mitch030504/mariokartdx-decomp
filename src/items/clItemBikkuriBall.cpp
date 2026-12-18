// ---------------------------------------------------------------------------
// clItemBikkuriBall.cpp - clItemBikkuriBall (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemBikkuriBall.h"
namespace mkdx {
// @lift 006DB9F0
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemBikkuriBall
// @branches 0
// @indirect 1
// @extra 0x148  (reached only by `lea ecx, [esi+0x148]` as a this pointer)
//
// Slot 91 (+0x16C): initialises the CHandle at +0x148 twice (ids 0x332 and
// 0x336), then runs the item state dispatcher +0xBC with (3, 1, 1).
void clItemBikkuriBall::Slot91()
{
    CHandleInit(reinterpret_cast<void *>(reinterpret_cast<char *>(this) + 0x148),
                0x332, -1);
    CHandleInit(reinterpret_cast<void *>(reinterpret_cast<char *>(this) + 0x148),
                0x336, -1);
    CallVirtual(this, 0xBC, 3, 1, 1); // clItemBase vtable +0xBC (slot 47)
}
}
