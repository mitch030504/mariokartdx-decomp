// ---------------------------------------------------------------------------
// clHudNamcamBalloonToTheFuture.h - "to the future" speech balloon.
//
// RTTI clHudNamcamBalloonToTheFuture, vtable 0x009DA5C0, 8 slots, base
// clHudNamcamBalloonBase. All state lives in the base (type corpus).
// ---------------------------------------------------------------------------
#pragma once

#include "clHudNamcamBalloonBase.h"

namespace mkdx {

// Per-balloon texture/parameter ids indexed by balloon_index (0x00992320).
extern u32 g_namcamFutureIds[];              // 0x00992320

class clHudNamcamBalloonToTheFuture : public clHudNamcamBalloonBase {
public:
    void Activate() override;               // slot 3 (0x006ABD60)
    void SetIndex(int index) override;      // slot 5 (0x006ABDC0)
};

} // namespace mkdx
