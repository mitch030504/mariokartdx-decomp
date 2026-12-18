// ---------------------------------------------------------------------------
// clHudNamcamEffectObsFrame.h - "observation frame" HUD namcam effect.
//
// RTTI clHudNamcamEffectObsFrame, vtable 0x009DA684, 9 slots, base
// clHudNamcamEffectBase. Adds the selected-effect index at +0x10 (type
// corpus: the class has no own fields beyond the base; the lift proves +0x10
// is written by the factory).
// ---------------------------------------------------------------------------
#pragma once

#include "clHudNamcamEffectBase.h"

namespace mkdx {

// Parameter id used by the frame effect (0x00A9AC3C).
extern u32 g_namcamEffectId;                // 0x00A9AC3C

class clHudNamcamEffectObsFrame : public clHudNamcamEffectBase {
public:
    clHudNamcamEffectObsFrame *Release(bool deleteThis); // 0x006ABFD0
    void Setup(void *owner);               // 0x006AC060
    void Activate(void *node);             // slot 2 (0x006AC080)
    void Finish();                         // slot 4 (0x006AC130)
    bool QueryStatus();                    // slot 6 (0x006AC160)
    bool IsDone();                         // slot 7 (0x006AC1C0)

    u32 effectIndex;                       // +0x10
};

} // namespace mkdx
