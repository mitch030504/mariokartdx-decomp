// ---------------------------------------------------------------------------
// clItemVirusHandle.cpp - clItemVirusHandle (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemVirusHandle.h"
namespace mkdx {
// @lift 006F2ED0
// @this esi  (this is [ebp+8], loaded into ESI by the prologue)
// @class clItemVirusHandle
// @branches 0
// @indirect 0
// @extra 0x0, 0x10C, 0x1D4  (0x0: vtable store has no +0xNN expression;
//        0x10C/0x1D4: reached only by `lea` as std::string this pointers)
//
// Constructor body with an SEH frame (not reproduced): obsess construction
// with type 0x30, sub-object flag 1, the three virus vtables, effect ids and
// two "center" string assignments.
clItemVirusHandle *clItemVirusHandle::Init(int arg)
{
    clItemObsessCtor(this, 0x30, arg, 0); // 0x006D9FA0 (EAX = id, CL = 0)
    item_state_60 = 1;
    vtable = reinterpret_cast<GuestVTable *>(0x009EC214);
    vtable_secondary_1 = reinterpret_cast<void *>(0x009EC404);
    vtable_secondary_2 = reinterpret_cast<void *>(0x009EC41C);
    item_array_108_type = 0xAE;
    StringAssign(reinterpret_cast<char *>(this) + 0x10C, "center", 6); // 0x009BD4B8
    effect_id = 0xBD; // +0x1D0
    StringAssign(reinterpret_cast<char *>(this) + 0x1D4, "center", 6); // 0x009BD4B8
    return this;
}
}
