// ---------------------------------------------------------------------------
// clItemKouraGrn.cpp - clItemKouraGrn (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemKouraGrn.h"
namespace mkdx {
// @lift 006E5810
// @this esi  (this is [ebp+8], loaded into ESI by the prologue)
// @class clItemKouraGrn
// @branches 0
// @indirect 0
// @extra 0x0, 0x10C, 0x1D4  (0x0: vtable store has no +0xNN expression; 0x10C/0x1D4: reached only by `lea` as std::string this pointers)
//
// Constructor body with an SEH frame (not reproduced). Koura base
// construction with variant 0x12, then the three vtables, variant id 5
// (green shell), effect ids and two "center" string assignments.
clItemKouraGrn *clItemKouraGrn::Init(int arg)
{
    clItemKouraCtor(this, 0x12, arg);   // 0x006E49D0, EAX = variant

    vtable = reinterpret_cast<GuestVTable *>(0x009E6784); // main vtable
    vtable_secondary_1 = reinterpret_cast<void *>(0x009E6938); // +0x1C
    vtable_secondary_2 = reinterpret_cast<void *>(0x009E6950); // +0x20
    variant_id = 5;                    // +0x1F4  green shell variant

    item_array_108_type = 0xCC; // +0x108
    StringAssign(reinterpret_cast<char *>(this) + 0x10C, "center", 6); // 0x009BD4B8
    effect_id = 0xC2;                  // +0x1D0
    StringAssign(reinterpret_cast<char *>(this) + 0x1D4, "center", 6); // 0x009BD4B8
    return this;
}
}
