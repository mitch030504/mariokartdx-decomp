// ---------------------------------------------------------------------------
// clItemTire.cpp - clItemTire (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemTire.h"
namespace mkdx {
// @lift 006F1040
// @this esi  (this is [ebp+8], loaded into ESI by the prologue)
// @class clItemTire
// @branches 0
// @indirect 0
// @extra 0x0, 0x10C, 0x1D4  (0x0: vtable store has no +0xNN expression;
//        0x10C/0x1D4: reached only by `lea` as std::string this pointers)
//
// Constructor body with an SEH frame (not reproduced): clItemFront
// construction with (arg, 0), then speed from +0xC4, lifetime 5.0f, the
// three vtables, sub-object flag 1, effect ids and two "center" strings.
clItemTire *clItemTireInit(clItemTire *self, int arg)
{
    clItemFrontCtor(self, arg, 0); // 0x006D6940
    self->float_value = 0.0f;      // +0x1F4
    self->lifetime = g_itemHandleDefaultLimit; // +0x1FC, 0x0098BE38
    self->speed = self->item_vec_c4_x; // +0x1F8 = [esi+0xC4]

    self->vtable = reinterpret_cast<GuestVTable *>(0x009EB37C);
    self->vtable_secondary_1 = reinterpret_cast<void *>(0x009EB530);
    self->vtable_secondary_2 = reinterpret_cast<void *>(0x009EB548);
    self->item_state_60 = 1;

    self->item_array_108_type = 0xAF;
    StringAssign(reinterpret_cast<char *>(self) + 0x10C, "center", 6); // 0x009BD4B8
    self->effect_id = 0xBD; // +0x1D0
    StringAssign(reinterpret_cast<char *>(self) + 0x1D4, "center", 6); // 0x009BD4B8
    return self;
}
}
