// ---------------------------------------------------------------------------
// clHudNamcamActionMissileMustache.h - missile moustache HUD action.
//
// RTTI clHudNamcamActionMissileMustache, vtable 0x009DA404, 6 slots, base
// clHudNamcamActionBase. No own storage (type corpus, CONFIRMED).
// ---------------------------------------------------------------------------
#pragma once

#include "clHudNamcamActionBase.h"

namespace mkdx {

extern u32 g_missilePlayerIdsA[];            // 0x00A9A994 (record[player].idA)
extern u32 g_missilePlayerIdsB[];            // 0x00A9A998 (record[player].idB)

class clHudNamcamActionMissileMustache : public clHudNamcamActionBase {
public:
    void Start(NamCamHudHost *manager, int playerNo) override; // slot 2 (0x006AAB30)
    void Step() override;                   // slot 3 (0x006AABA0)
    void Finish() override;                 // slot 4 (0x006AAC00)
    bool IsDone() override;                 // slot 5 (0x006AAC50)
};

} // namespace mkdx
