// ---------------------------------------------------------------------------
// clHudNamcamActionPaint.h - paint-splash HUD namcam action.
//
// RTTI clHudNamcamActionPaint, vtable 0x009DA420, 6 slots, base
// clHudNamcamActionBase. No own storage (type corpus, CONFIRMED).
// ---------------------------------------------------------------------------
#pragma once

#include "clHudNamcamActionBase.h"

namespace mkdx {

extern u32 g_paintPlayerIdsA[];              // 0x00A9A9C4 (record[player].idA)
extern u32 g_paintPlayerIdsB[];              // 0x00A9A9C8 (record[player].idB)

class clHudNamcamActionPaint : public clHudNamcamActionBase {
public:
    void Start(NamCamHudHost *manager, int playerNo) override; // slot 2 (0x006AAC90)
    void Step() override;                   // slot 3 (0x006AACE0)
    void Finish() override;                 // slot 4 (0x006AAD10)
    bool IsDone() override;                 // slot 5 (0x006AAD40)
};

} // namespace mkdx
