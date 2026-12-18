// ---------------------------------------------------------------------------
// clHudNamcamActionCake.h - cake-in-the-face HUD namcam action.
//
// RTTI clHudNamcamActionCake, vtable 0x009DA394, 6 slots, base
// clHudNamcamActionBase. Layout from the type corpus (CONFIRMED): no own
// storage. The two id tables are interleaved 8-byte player records (only the
// first dword of each record is read).
// ---------------------------------------------------------------------------
#pragma once

#include "clHudNamcamActionBase.h"

namespace mkdx {

extern u32 g_cakePlayerIdsA[];               // 0x00A9A8D4 (record[player].idA)
extern u32 g_cakePlayerIdsB[];               // 0x00A9A8D8 (record[player].idB)

class clHudNamcamActionCake : public clHudNamcamActionBase {
public:
    void Start(NamCamHudHost *manager, int playerNo) override; // slot 2 (0x006AA6E0)
    void Step() override;                   // slot 3 (0x006AA730)
    void Finish() override;                 // slot 4 (0x006AA760)
    bool IsDone() override;                 // slot 5 (0x006AA790)
};

} // namespace mkdx
