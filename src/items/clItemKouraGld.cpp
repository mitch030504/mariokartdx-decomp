// ---------------------------------------------------------------------------
// clItemKouraGld.cpp - clItemKouraGld (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemKouraGld.h"
namespace mkdx {
// @lift 006E6810
// @this esi  (this is [ebp+8], loaded into ESI by the prologue)
// @class clItemKouraGld
// @branches 0
// @indirect 0
// @extra 0x0, 0x10C, 0x1D4  (0x0: vtable store has no +0xNN expression;
//        0x10C/0x1D4: reached only by `lea` as std::string this pointers)
//
// Constructor body with an SEH frame (not reproduced): shell construction
// with variant 0x13, bomb payload fields (state 0, scale 1.0, blast radius
// from 0xA18528, variant 0x8B), then vtables, effect ids and two "center"
// string assignments.
clItemKouraGld *clItemKouraGld::Init(int arg)
{
    clItemKouraCtor(this, 0x13, arg); // 0x006E49D0, EAX = variant

    scale = 1.0f; // +0x20C
    bomb_state = 0; // +0x208
    blast_radius = g_itemKouraGldBlastRadius; // +0x210, 0x00A18528
    variant_id = 4; // +0x1F4
    variant_id_214 = 0x8B; // +0x214

    vtable = reinterpret_cast<GuestVTable *>(0x009E6D14);
    vtable_secondary_1 = reinterpret_cast<void *>(0x009E6ED0);
    vtable_secondary_2 = reinterpret_cast<void *>(0x009E6EE8);
    item_state_60 = 1;

    item_array_108_type = 0xCF;
    StringAssign(reinterpret_cast<char *>(this) + 0x10C, "center", 6); // 0x009BD4B8
    effect_id = 0xC5; // +0x1D0
    StringAssign(reinterpret_cast<char *>(this) + 0x1D4, "center", 6); // 0x009BD4B8
    return this;
}
// @lift 006E68E0
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemKouraGld
// @branches 1
// @indirect 1
//
// Slot 43 (+0xAC): releases the effect object at +0xFC when present, runs the
// front-item helper, then dispatches the shell variant id (+0x1F4) through
// virtual +0x124.
void clItemKouraGld::Slot43()
{
    if (item_effect_ptr != nullptr) {
        EffectObjectRelease(*reinterpret_cast<void **>(item_effect_ptr)); // 0x005E3940
    }
    clItemFrontHelper_6D6F10(this); // 0x006D6F10
    CallVirtual(this, 0x124, variant_id);
}
}
