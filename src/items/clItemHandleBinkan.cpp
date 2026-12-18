// ---------------------------------------------------------------------------
// clItemHandleBinkan.cpp - clItemHandleBinkan (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemHandleBinkan.h"
namespace mkdx {
// @lift 006E1A40
// @this esi  (this is [ebp+8], loaded into ESI by the prologue)
// @class clItemHandleBinkan
// @branches 0
// @indirect 0
// @extra 0x0, 0x10C, 0x1D4  (0x0: vtable store has no +0xNN expression; 0x10C/0x1D4: reached only by `lea` as std::string this pointers)
//
// Constructor body with an SEH frame (fs:[0] chain; not reproduced). Base
// construction (0x006D6940, mode 0), timer/limit/source setup, the three
// class vtables, then effect ids and two "center" string assignments.
clItemHandleBinkan *clItemHandleBinkan::Init()
{
    clItemFrontCtor(this, 4, 0);         // 0x006D6940(this, 4, 0)
    timer = 0.0f;                        // +0x1F4
    default_limit = g_itemHandleDefaultLimit; // +0x1FC, 0x0098BE38
    source_value = field_0C4;            // +0x1F8 = [esi+0xC4]

    vtable = reinterpret_cast<void *>(0x009E380C); // main vtable
    field_01C = 0x009E39C0;              // secondary vtable +0x1C
    field_020 = 0x009E39D8;              // secondary vtable +0x20
    field_060 = 1;

    field_108 = 0xAF;
    StringAssign(reinterpret_cast<char *>(this) + 0x10C, "center", 6); // 0x009BD4B8
    field_1D0 = 0xBD;
    StringAssign(reinterpret_cast<char *>(this) + 0x1D4, "center", 6); // 0x009BD4B8
    return this;
}
}
