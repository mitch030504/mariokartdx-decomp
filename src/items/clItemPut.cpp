// ---------------------------------------------------------------------------
// clItemPut.cpp - clItemPut (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemPut.h"
namespace mkdx {
// @lift 006D82E0
// @this esi  (the object arrives in ESI; ECX and EAX carry arguments)
// @class clItemPut
// @branches 0
// @indirect 0
// @extra 0x0  (vtable stores at [this] have no +0xNN expression)
// @delegated 0x1C8, 0x1CC, 0x1D4, 0x1D8, 0x1E0, 0x1E4, 0x1EC, 0x1F0  (elements of the cur_pos/spawn_pos/vec2/vec3 arrays)
//
// Constructor body (ret 4): clItemBase construction with ([ebp+8], ecx, eax,
// 0), put state -1, twelve position floats zeroed, the flag byte cleared,
// state 2, and two floats from 0x00992264 and the item parameter object
// (+0xF0 -> +0x48) into +0x1F4/+0x1F8.
clItemPut *clItemPutConstruct(clItemPut *self, int itemId, int param1,
                              int param2)
{
    clItemBaseCtor(self, itemId, param1, param2, 0); // 0x006D2B30
    self->vtable = reinterpret_cast<GuestVTable *>(0x009DEFFC);
    self->vtable_secondary_1 = reinterpret_cast<void *>(0x009DF1AC);
    self->vtable_secondary_2 = reinterpret_cast<void *>(0x009DF1C4);
    self->put_state = -1; // +0x1C0

    self->cur_pos[0] = 0.0f; // +0x1C4
    self->cur_pos[1] = 0.0f; // +0x1C8
    self->cur_pos[2] = 0.0f; // +0x1CC
    self->spawn_pos[0] = 0.0f; // +0x1D0
    self->spawn_pos[1] = 0.0f; // +0x1D4
    self->spawn_pos[2] = 0.0f; // +0x1D8
    self->vec2[0] = 0.0f; // +0x1DC
    self->vec2[1] = 0.0f; // +0x1E0
    self->vec2[2] = 0.0f; // +0x1E4
    self->vec3[0] = 0.0f; // +0x1E8
    self->vec3[1] = 0.0f; // +0x1EC
    self->vec3[2] = 0.0f; // +0x1F0
    self->placed_flag = 0; // +0x1FC
    self->init_value = g_itemFloat_992264; // +0x1F4, 0x00992264
    self->item_state_58 = 2;
    self->owner_value = 0.0f; // +0x1F8
    self->item_vec_c4_x = 0.0f; // +0xC4
    self->owner_value = *reinterpret_cast<float *>(
        reinterpret_cast<char *>(self->item_param_ptr) + 0x48); // +0x1F8
    return self;
}
// @lift 006D83A0
// @this ecx
// @class clItemPut
// @branches 0
// @indirect 0
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Installs the put vtables and jumps into the clItemBase initialiser.
void clItemPutInit(clItemPut *self)
{
    self->vtable = reinterpret_cast<GuestVTable *>(0x009DEFFC);
    self->vtable_secondary_1 = reinterpret_cast<void *>(0x009DF1AC);
    self->vtable_secondary_2 = reinterpret_cast<void *>(0x009DF1C4);
    clItemBaseInit(self); // 0x006D3300 (tail)
}
// @lift 006DD3B0
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemPut
// @branches 1
// @indirect 1
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Deleting destructor: installs the vtables, runs the clItemBase initialiser,
// then when the flag byte is set decrements the live block counter and frees
// `this`.
clItemPut *clItemPutRelease(clItemPut *self, bool deleting)
{
    self->vtable = reinterpret_cast<GuestVTable *>(0x009DEFFC);
    self->vtable_secondary_1 = reinterpret_cast<void *>(0x009DF1AC);
    self->vtable_secondary_2 = reinterpret_cast<void *>(0x009DF1C4);
    clItemBaseInit(self); // 0x006D3300
    if (deleting & 1) {
        --g_liveBlockCount;
        g_operatorDelete(self); // [0x00943480]
    }
    return self;
}
}
