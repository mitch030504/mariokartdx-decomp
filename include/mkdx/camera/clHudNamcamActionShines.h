// ---------------------------------------------------------------------------
// clHudNamcamActionShines.h - sparkle HUD namcam action.
//
// RTTI clHudNamcamActionShines, vtable 0x009DA4E4, 6 slots, base
// clHudNamcamActionBase. No own storage (type corpus, CONFIRMED).
// ---------------------------------------------------------------------------
#pragma once

#include "clHudNamcamActionBase.h"

namespace mkdx {

extern u32 g_shinesPlayerIdsA[];             // 0x00A9AB78 (record[player].idA)
extern u32 g_shinesPlayerIdsB[];             // 0x00A9AB7C (record[player].idB)

class clHudNamcamActionShines : public clHudNamcamActionBase {
public:
    void Start(NamCamHudHost *manager, int playerNo) override; // slot 2 (0x006AB4D0)
    void Step() override;                   // slot 3 (0x006AB520)
    void Finish() override;                 // slot 4 (0x006AB550)
    bool IsDone() override;                 // slot 5 (0x006AB580)
};

} // namespace mkdx
