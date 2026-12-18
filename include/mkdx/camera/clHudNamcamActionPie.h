// ---------------------------------------------------------------------------
// clHudNamcamActionPie.h - pie-in-the-face HUD namcam action.
//
// RTTI clHudNamcamActionPie, vtable 0x009DA458, 6 slots, base
// clHudNamcamActionBase. No own storage (type corpus, CONFIRMED).
// ---------------------------------------------------------------------------
#pragma once

#include "clHudNamcamActionBase.h"

namespace mkdx {

extern u32 g_piePlayerIdsA[];                // 0x00A9AA58 (record[player].idA)
extern u32 g_piePlayerIdsB[];                // 0x00A9AA5C (record[player].idB)

class clHudNamcamActionPie : public clHudNamcamActionBase {
public:
    void Start(NamCamHudHost *manager, int playerNo) override; // slot 2 (0x006AAF00)
    void Step() override;                   // slot 3 (0x006AAF50)
    void Finish() override;                 // slot 4 (0x006AAF80)
    bool IsDone() override;                 // slot 5 (0x006AAFB0)
};

} // namespace mkdx
