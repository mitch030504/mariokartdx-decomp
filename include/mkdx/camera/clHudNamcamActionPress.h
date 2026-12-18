// ---------------------------------------------------------------------------
// clHudNamcamActionPress.h - press HUD namcam action.
//
// RTTI clHudNamcamActionPress, vtable 0x009DA474, 6 slots, base
// clHudNamcamActionBase. No own storage (type corpus, CONFIRMED); the ids
// come from a 0x10-byte per-player record table.
// ---------------------------------------------------------------------------
#pragma once

#include "clHudNamcamActionBase.h"
#include "clHudNamcamActionPaper.h"          // NamcamActionParam

namespace mkdx {

extern NamcamActionParam g_pressParams[];   // 0x00A9AA88

class clHudNamcamActionPress : public clHudNamcamActionBase {
public:
    void Start(NamCamHudHost *manager, int playerNo) override; // slot 2 (0x006AAFF0)
    void Step() override;                   // slot 3 (0x006AB070)
    void Finish() override;                 // slot 4 (0x006AB0C0)
    bool IsDone() override;                 // slot 5 (0x006AB110)
};

} // namespace mkdx
