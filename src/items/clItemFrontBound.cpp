// ---------------------------------------------------------------------------
// clItemFrontBound.cpp - clItemFrontBound (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemFrontBound.h"
namespace mkdx {
// @lift 006D7C60
// @this esi  (the object arrives in ESI)
// @class clItemFrontBound
// @branches 0
// @indirect 0
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Constructor body: clItemFront construction with (0x4F, 0), then the bound
// fields (timer 0, limit 5.0f twice, offset from 0xA17D5C, flag 0) and the
// three class vtables.
clItemFrontBound *clItemFrontBound::Init()
{
    clItemFrontCtor(this, 0x4F, 0); // 0x006D6940

    bound_timer = 0.0f;
    vtable = reinterpret_cast<GuestVTable *>(0x009DEC4C);
    vtable_secondary_1 = reinterpret_cast<void *>(0x009DEE04);
    bound_limit_alt = g_itemHandleDefaultLimit; // +0x200, 0x0098BE38
    vtable_secondary_2 = reinterpret_cast<void *>(0x009DEE1C);
    bound_limit = g_itemHandleDefaultLimit; // +0x1F8, 0x0098BE38
    bound_flag = 0;
    bound_offset = g_itemFrontBoundOffset; // +0x1FC, 0x00A17D5C
    return this;
}
// @lift 006D7CB0
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemFrontBound
// @branches 1
// @indirect 1
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Deleting destructor: installs the vtables, runs the clItemFront teardown,
// then when the flag byte is set decrements the live block counter and frees
// `this`.
clItemFrontBound *clItemFrontBound::Release(bool deleting)
{
    vtable = reinterpret_cast<GuestVTable *>(0x009DEC4C);
    vtable_secondary_1 = reinterpret_cast<void *>(0x009DEE04);
    vtable_secondary_2 = reinterpret_cast<void *>(0x009DEE1C);
    clItemFrontDtor(this); // 0x006D6A30
    if (deleting & 1) {
        --g_liveBlockCount;
        g_operatorDelete(this); // [0x00943480]
    }
    return this;
}
}
