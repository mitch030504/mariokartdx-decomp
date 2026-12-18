// ---------------------------------------------------------------------------
// clItemMarioCoinObj.cpp - see clItemMarioCoinObj.h.
// ---------------------------------------------------------------------------
#include "mkdx/card/clItemMarioCoinObj.h"
// 0x006E8320 - MSVC scalar deleting destructor (vtable slot 0): re-install the
// three vtables, destroy the item base, free when asked.
// @lift 006E8320
// @this esi   (esi = ecx at entry)
// @class clItemMarioCoinObj
// @branches 1
// @indirect 1
// @extra 0x00 (the vtable store is `[esi] = ...`, no explicit +0 offset)
void *clItemMarioCoinObj::Release(bool deleteThis)
{
    vtable = 0x009E764C;
    vtable_secondary_1 = 0x009E77D4;
    vtable_secondary_2 = 0x009E77EC;
    this->clItemBase::~clItemBase();   // 0x006D3300
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
