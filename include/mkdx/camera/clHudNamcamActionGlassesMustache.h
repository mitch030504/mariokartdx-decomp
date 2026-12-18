// ---------------------------------------------------------------------------
// clHudNamcamActionGlassesMustache.h - glasses + moustache HUD action.
//
// RTTI clHudNamcamActionGlassesMustache, vtable 0x009DA3E8, 6 slots, base
// clHudNamcamActionBase. No own storage (type corpus, CONFIRMED).
// ---------------------------------------------------------------------------
#pragma once

#include "clHudNamcamActionBase.h"

namespace mkdx {

extern u32 g_glassesPlayerIdsA[];            // 0x00A9A964 (record[player].idA)
extern u32 g_glassesPlayerIdsB[];            // 0x00A9A968 (record[player].idB)

class clHudNamcamActionGlassesMustache : public clHudNamcamActionBase {
public:
    void Start(NamCamHudHost *manager, int playerNo) override; // slot 2 (0x006AA9D0)
    void Step() override;                   // slot 3 (0x006AAA40)
    void Finish() override;                 // slot 4 (0x006AAAA0)
    bool IsDone() override;                 // slot 5 (0x006AAAF0)
};

} // namespace mkdx
