// ---------------------------------------------------------------------------
// clItemHighBeam.cpp - clItemHighBeam (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemHighBeam.h"
namespace mkdx {
// @lift 006E2300
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemHighBeam
// @branches 0
// @indirect 2
// @extra 0x148  (reached only by `lea ecx, [esi+0x148]` as a this pointer)
//
// Slot 17 of the item vtable (+0x44). Unlike the other power-up items this
// one runs the +0xBC state dispatcher first, then the owner's virtual at
// +0xF8, then initialises the CHandle at +0x148 with (0x379, -1).
void clItemHighBeam::Slot17()
{
    CallVirtual(this, 0xBC, 3, 1, 1); // clItemBase vtable +0xBC (slot 47)
    CallVirtual(owner, 0xF8);         // owner vtable +0xF8
    CHandleInit(reinterpret_cast<void *>(reinterpret_cast<char *>(this) + 0x148),
                0x379, -1);
}
}
