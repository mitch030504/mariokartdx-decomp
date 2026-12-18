// ---------------------------------------------------------------------------
// clHudNamcamBalloonByeBye.h - "bye bye" speech balloon.
//
// RTTI clHudNamcamBalloonByeBye, vtable 0x009DA578, 8 slots, base
// clHudNamcamBalloonBase. All state lives in the base (type corpus).
// ---------------------------------------------------------------------------
#pragma once

#include "clHudNamcamBalloonBase.h"

namespace mkdx {

// Per-balloon texture/parameter ids indexed by balloon_index (0x00992348).
extern u32 g_namcamByeByeIds[];              // 0x00992348

class clHudNamcamBalloonByeBye : public clHudNamcamBalloonBase {
public:
    void Init(NamCamHudHost *owner, void *targetA, void *targetB); // 0x006ABB50
    void Activate() override;               // slot 3 (0x006ABB90)
    void SetIndex(int index) override;      // slot 5 (0x006ABBF0)
    void SetState2();                       // 0x006ABE60
    bool IsNotDone();                       // slot 6 (0x006ABE80)
    void PollNode();                        // 0x006ABEB0
    void UpdateTransformPair(f32 a, f32 b, f32 c); // 0x006ABCD0

    GuestPtr field_14;                      // +0x0014 draw-node host
};

// 0x006AB980 - update helper: projects the balloon onto the view and stores
// its screen position. Not reconstructed in this pass.
bool UpdateByeByeTransform(clHudNamcamBalloonByeBye *balloon, void *outPos,
                           f32 *outScale, void *node);

} // namespace mkdx
