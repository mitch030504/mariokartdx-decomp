// ---------------------------------------------------------------------------
// clHudNamcamActionRabbitEar.h - rabbit-ear HUD namcam action.
//
// RTTI clHudNamcamActionRabbitEar, vtable 0x009DA490, 6 slots, base
// clHudNamcamActionBase. No own storage (type corpus, CONFIRMED).
// ---------------------------------------------------------------------------
#pragma once

#include "clHudNamcamActionBase.h"

namespace mkdx {

extern u32 g_rabbitEarPlayerIdsA[];          // 0x00A9AAE8 (record[player].idA)
extern u32 g_rabbitEarPlayerIdsB[];          // 0x00A9AAEC (record[player].idB)

class clHudNamcamActionRabbitEar : public clHudNamcamActionBase {
public:
    void Start(NamCamHudHost *manager, int playerNo) override; // slot 2 (0x006AB170)
    void Step() override;                   // slot 3 (0x006AB1C0)
    void Finish() override;                 // slot 4 (0x006AB1F0)
    bool IsDone() override;                 // slot 5 (0x006AB220)
};

} // namespace mkdx
