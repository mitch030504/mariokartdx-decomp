// ---------------------------------------------------------------------------
// clHudNamcamActionRecovery.h - recovery HUD namcam action.
//
// RTTI clHudNamcamActionRecovery, vtable 0x009DA4AC, 6 slots, base
// clHudNamcamActionBase. No own storage (type corpus, CONFIRMED).
// ---------------------------------------------------------------------------
#pragma once

#include "clHudNamcamActionBase.h"

namespace mkdx {

extern u32 g_recoveryPlayerIdsA[];           // 0x00A9AB18 (record[player].idA)
extern u32 g_recoveryPlayerIdsB[];           // 0x00A9AB1C (record[player].idB)

// Double constant the recovery timer is compared against (0x00A17738).
extern double g_recoveryTime;               // 0x00A17738

class clHudNamcamActionRecovery : public clHudNamcamActionBase {
public:
    void Start(NamCamHudHost *manager, int playerNo) override; // slot 2 (0x006AB260)
    void Finish() override;                 // slot 4 (0x006AB2B0)
    ~clHudNamcamActionRecovery();           // 0x006AB2F0 (dtor body)
    bool IsDone() override;                 // slot 5 (0x006AB330)
};

} // namespace mkdx
