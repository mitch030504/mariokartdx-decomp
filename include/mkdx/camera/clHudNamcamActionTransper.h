// ---------------------------------------------------------------------------
// clHudNamcamActionTransper.h - transparency HUD namcam action.
//
// RTTI clHudNamcamActionTransper, vtable 0x009DA538, 6 slots, base
// clHudNamcamActionBase. No own storage (type corpus, CONFIRMED).
// ---------------------------------------------------------------------------
#pragma once

#include "clHudNamcamActionBase.h"

namespace mkdx {

extern u32 g_transperPlayerIdsA[];           // 0x00A9AC08 (record[player].idA)
extern u32 g_transperPlayerIdsB[];           // 0x00A9AC0C (record[player].idB)

class clHudNamcamActionTransper : public clHudNamcamActionBase {
public:
    void Start(NamCamHudHost *manager, int playerNo) override; // slot 2 (0x006AB7D0)
    void Step() override;                   // slot 3 (0x006AB820)
    void Finish() override;                 // slot 4 (0x006AB850)
    bool IsDone() override;                 // slot 5 (0x006AB8B0)
};

} // namespace mkdx
