// ---------------------------------------------------------------------------
// clItemHigeMissile.cpp - clItemHigeMissile (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemHigeMissile.h"
namespace mkdx {
// @lift 006E9DD0
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemHigeMissile
// @branches 0
// @indirect 1
//
// Runs the front helper, dispatches virtual +0x124 with (1), then spawns
// effect id 0x117 with the name literal at 0x009DFC98.
void clItemHigeMissile::SlotUpdate()
{
    clItemFrontHelper_6D6F10(this); // 0x006D6F10
    CallVirtual(this, 0x124, 1);
    ItemEffectSpawn(0x117, this, reinterpret_cast<const char *>(0x009DFC98), 0);
}
}
