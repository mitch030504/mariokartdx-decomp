// ---------------------------------------------------------------------------
// clHudNamcamActionEgg.h - egg-on-the-head HUD namcam action.
//
// RTTI clHudNamcamActionEgg, vtable 0x009DA3CC, 6 slots, base
// clHudNamcamActionBase. No own storage (type corpus, CONFIRMED).
// ---------------------------------------------------------------------------
#pragma once

#include "clHudNamcamActionBase.h"

namespace mkdx {

extern u32 g_eggPlayerIdsA[];                // 0x00A9A934 (record[player].idA)
extern u32 g_eggPlayerIdsB[];                // 0x00A9A938 (record[player].idB)

class clHudNamcamActionEgg : public clHudNamcamActionBase {
public:
    void Start(NamCamHudHost *manager, int playerNo) override; // slot 2 (0x006AA8E0)
    void Step() override;                   // slot 3 (0x006AA930)
    void Finish() override;                 // slot 4 (0x006AA960)
    bool IsDone() override;                 // slot 5 (0x006AA990)
};

} // namespace mkdx
