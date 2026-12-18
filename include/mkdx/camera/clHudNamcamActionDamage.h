// ---------------------------------------------------------------------------
// clHudNamcamActionDamage.h - damage HUD namcam action.
//
// RTTI clHudNamcamActionDamage, vtable 0x009DA3B0, 6 slots, base
// clHudNamcamActionBase. No own storage (type corpus, CONFIRMED).
// ---------------------------------------------------------------------------
#pragma once

#include "clHudNamcamActionBase.h"

namespace mkdx {

extern u32 g_damagePlayerIdsA[];             // 0x00A9A904 (record[player].idA)
extern u32 g_damagePlayerIdsB[];             // 0x00A9A908 (record[player].idB)

// Duration after which the damage action advances to state 2 (0x0099239C).
extern f32 g_namcamDamageTime;              // 0x0099239C

class clHudNamcamActionDamage : public clHudNamcamActionBase {
public:
    void Start(NamCamHudHost *manager, int playerNo) override; // slot 2 (0x006AA7D0)
    void Finish() override;                 // slot 4 (0x006AA820)
    ~clHudNamcamActionDamage();             // 0x006AA860 (dtor body)
    bool IsDone() override;                 // slot 5 (0x006AA8A0)
};

} // namespace mkdx
