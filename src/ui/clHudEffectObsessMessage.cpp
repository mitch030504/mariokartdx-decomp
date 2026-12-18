// ---------------------------------------------------------------------------
// clHudEffectObsessMessage.cpp - HUD effect message (vtable 0x009DA0A4).
// Only slot 2 is reconstructed in this chunk; the destructor (0x006A2150) is
// a six-way switch over +0x8C recorded as deferred in REPORT.md.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clHudEffect.h"
namespace mkdx {
// 0x006A2110 - slot 2: commits one range of the pool held at +0x1C, then
// clears the byte at +0x10.
// @lift 006A2110
// @this edi   (edi = ecx at entry)
// @class clHudEffectObsessMessage
// @branches 0
// @indirect 0
void clHudEffectObsessMessage::Slot2()
{
    void *pool = field1C;              // +0x1C
    PoolCommitRange(pool, 1);          // 0x00885CC0 (object in ESI, count in ECX)
    field10 = 0;                       // +0x10
}
}
