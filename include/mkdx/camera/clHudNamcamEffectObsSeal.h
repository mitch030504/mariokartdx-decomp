// ---------------------------------------------------------------------------
// clHudNamcamEffectObsSeal.h - "observation seal" HUD namcam effect.
//
// RTTI clHudNamcamEffectObsSeal, vtable 0x009DA6AC, 9 slots, base
// clHudNamcamEffectBase. Adds the selected-effect index at +0x10.
// ---------------------------------------------------------------------------
#pragma once

#include "clHudNamcamEffectBase.h"

namespace mkdx {

// Parameter ids indexed by the selected effect (0x00A9AC40).
extern u32 g_namcamEffectIds[];             // 0x00A9AC40

class clHudNamcamEffectObsSeal : public clHudNamcamEffectBase {
public:
    clHudNamcamEffectObsSeal *Release(bool deleteThis); // 0x006AC210
    void Setup(void *owner);               // 0x006AC2A0
    void Activate(void *node);             // slot 2 (0x006AC2C0)
    void Finish();                         // slot 4 (0x006AC3A0)
    bool QueryStatus();                    // slot 6 (0x006AC3D0)
    bool IsDone();                         // slot 7 (0x006AC400)

    u32 effectIndex;                       // +0x10
};

// Effect owner used by the factory 0x006B4650: its effect pointer lives at +4.
struct HudEffectOwner {
    void *field00;                         // +0x00
    clHudNamcamEffectBase *effect;         // +0x04
};

// 0x006B4650 - create the effect selected by `selector` (arrives in EDI),
// bind it to the owner and start it. Returns true.
bool CreateHudEffect(HudEffectOwner *owner, int selector, int arg1, int arg2);

} // namespace mkdx
