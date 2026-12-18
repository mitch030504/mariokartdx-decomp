// ---------------------------------------------------------------------------
// clHudNamcamBalloonGuts.h - "guts" speech balloon.
//
// RTTI clHudNamcamBalloonGuts, vtable 0x009DA5E4, 8 slots, base
// clHudNamcamBalloonBase. Layout from the type corpus (CONFIRMED): all state
// lives in the base; the class adds no storage.
// ---------------------------------------------------------------------------
#pragma once

#include "clHudNamcamBalloonBase.h"

namespace mkdx {

// Per-balloon texture/parameter ids indexed by balloon_index (0x0099230C).
extern u32 g_namcamGutsIds[];               // 0x0099230C

class clHudNamcamBalloonGuts : public clHudNamcamBalloonBase {
public:
    void Activate() override;               // slot 3 (0x006ABE00)
    void SetIndex(int index) override;      // slot 5 (0x006ABF10)
};

} // namespace mkdx
