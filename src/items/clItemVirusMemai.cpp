// ---------------------------------------------------------------------------
// clItemVirusMemai.cpp - clItemVirusMemai (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemVirusMemai.h"
namespace mkdx {
// @lift 006F2F80
// @this esi  (this is [ebp+8], loaded into ESI by the prologue)
// @class clItemVirusMemai
// @branches 0
// @indirect 0
// @extra 0x0, 0x10C, 0x1D4  (0x0: vtable store has no +0xNN expression;
//        0x10C/0x1D4: reached only by `lea` as std::string this pointers)
//
// Constructor body with an SEH frame (not reproduced): obsess construction
// with type 0x31, sub-object flag 1, the three dizziness vtables, effect ids
// and two string assignments (the 3-character literal at 0x009DFC98).
clItemVirusMemai *clItemVirusMemai::Init(int arg)
{
    clItemObsessCtor(this, 0x31, arg, 0); // 0x006D9FA0 (EAX = id, CL = 0)
    item_state_60 = 1;
    vtable = reinterpret_cast<GuestVTable *>(0x009EC424);
    vtable_secondary_1 = reinterpret_cast<void *>(0x009EC614);
    vtable_secondary_2 = reinterpret_cast<void *>(0x009EC62C);
    item_array_108_type = 0xAE;
    StringAssign(reinterpret_cast<char *>(this) + 0x10C,
                 reinterpret_cast<const char *>(0x009DFC98), 3);
    effect_id = 0xBD; // +0x1D0
    StringAssign(reinterpret_cast<char *>(this) + 0x1D4,
                 reinterpret_cast<const char *>(0x009DFC98), 3);
    return this;
}
}
