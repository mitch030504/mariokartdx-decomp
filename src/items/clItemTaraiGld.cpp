// ---------------------------------------------------------------------------
// clItemTaraiGld.cpp - clItemTaraiGld (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemTaraiGld.h"
namespace mkdx {
// @lift 006EE8E0
// @this esi  (this is [ebp+8], loaded into ESI by the prologue)
// @class clItemTaraiGld
// @branches 0
// @indirect 0
// @extra 0x0, 0x1D4  (0x0: vtable store has no +0xNN expression; 0x1D4:
//        reached only by `lea` as the std::string this pointer)
//
// Constructor body with an SEH frame (not reproduced): clItemTarai
// construction, the three gold-basin vtables, sub-object flag 1, state
// counter 3, effect id 0xBF and the "center" name.
clItemTaraiGld *clItemTaraiGld::Init()
{
    clItemTaraiCtor(this); // 0x006ED630
    vtable = reinterpret_cast<GuestVTable *>(0x009EAA14);
    vtable_secondary_1 = reinterpret_cast<void *>(0x009EABE0);
    vtable_secondary_2 = reinterpret_cast<void *>(0x009EABF8);
    item_state_60 = 1;
    m_state_counter = 3; // +0x224
    effect_id = 0xBF; // +0x1D0
    StringAssign(reinterpret_cast<char *>(this) + 0x1D4, "center", 6); // 0x009BD4B8
    return this;
}
}
