// ---------------------------------------------------------------------------
// clHudNamcamBalloonNote.h - "note" speech balloon.
//
// RTTI clHudNamcamBalloonNote, vtable 0x009DA59C, 8 slots, base
// clHudNamcamBalloonBase. Layout from the type corpus (CONFIRMED): all state
// lives in the base; the class adds no storage.
// ---------------------------------------------------------------------------
#pragma once

#include "clHudNamcamBalloonBase.h"

namespace mkdx {

// Per-balloon texture/parameter ids indexed by balloon_index (0x00992334).
extern u32 g_namcamNoteIds[];               // 0x00992334

class clHudNamcamBalloonNote : public clHudNamcamBalloonBase {
public:
    void Activate() override;               // slot 3 (0x006ABC30)
    void SetIndex(int index) override;      // slot 5 (0x006ABC90)
};

} // namespace mkdx
