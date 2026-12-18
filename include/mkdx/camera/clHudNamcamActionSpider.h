// ---------------------------------------------------------------------------
// clHudNamcamActionSpider.h - spider HUD namcam action.
//
// RTTI clHudNamcamActionSpider, vtable 0x009DA500, 6 slots, base
// clHudNamcamActionBase. No own storage (type corpus, CONFIRMED).
// ---------------------------------------------------------------------------
#pragma once

#include "clHudNamcamActionBase.h"

namespace mkdx {

extern u32 g_spiderPlayerIdsA[];             // 0x00A9ABA8 (record[player].idA)
extern u32 g_spiderPlayerIdsB[];             // 0x00A9ABAC (record[player].idB)

class clHudNamcamActionSpider : public clHudNamcamActionBase {
public:
    void Start(NamCamHudHost *manager, int playerNo) override; // slot 2 (0x006AB5C0)
    void Step() override;                   // slot 3 (0x006AB610)
    void Finish() override;                 // slot 4 (0x006AB640)
    bool IsDone() override;                 // slot 5 (0x006AB670)
};

} // namespace mkdx
