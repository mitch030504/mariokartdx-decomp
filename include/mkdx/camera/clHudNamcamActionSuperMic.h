// ---------------------------------------------------------------------------
// clHudNamcamActionSuperMic.h - microphone HUD namcam action.
//
// RTTI clHudNamcamActionSuperMic, vtable 0x009DA51C, 6 slots, base
// clHudNamcamActionBase. No own storage (type corpus, CONFIRMED).
// ---------------------------------------------------------------------------
#pragma once

#include "clHudNamcamActionBase.h"

namespace mkdx {

extern u32 g_superMicPlayerIdsA[];           // 0x00A9ABD8 (record[player].idA)
extern u32 g_superMicPlayerIdsB[];           // 0x00A9ABDC (record[player].idB)

class clHudNamcamActionSuperMic : public clHudNamcamActionBase {
public:
    void Start(NamCamHudHost *manager, int playerNo) override; // slot 2 (0x006AB6E0)
    void Step() override;                   // slot 3 (0x006AB730)
    void Finish() override;                 // slot 4 (0x006AB760)
    bool IsDone() override;                 // slot 5 (0x006AB790)
};

} // namespace mkdx
