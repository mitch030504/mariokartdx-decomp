// ---------------------------------------------------------------------------
// clItemCloudSnow.cpp - clItemCloudSnow (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemCloudSnow.h"
namespace mkdx {
// @lift 006DDF80
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemCloudSnow
// @branches 0
// @indirect 0
// @extra 0x148  (reached only by `lea ecx, [esi+0x148]` as a this pointer)
//
// Slot 115 (+0x1CC): fills the actor data, spawns effect id 0xB7 (name at
// 0x009BD4B8), then initialises the CHandle at +0x148 with (0x1E4, -1).
void clItemCloudSnow::Slot115()
{
    CloudActorDataFill(this); // 0x006DA510
    ItemEffectSpawn(0xB7, this, reinterpret_cast<const char *>(0x009BD4B8), 0);
    CHandleInit(reinterpret_cast<void *>(reinterpret_cast<char *>(this) + 0x148),
                0x1E4, -1);
}
}
