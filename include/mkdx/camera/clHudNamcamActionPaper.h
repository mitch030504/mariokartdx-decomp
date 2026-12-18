// ---------------------------------------------------------------------------
// clHudNamcamActionPaper.h - paper HUD namcam action.
//
// RTTI clHudNamcamActionPaper, vtable 0x009DA43C, 6 slots, base
// clHudNamcamActionBase. No own storage (type corpus, CONFIRMED); the ids
// come from a 0x10-byte per-player record table.
// ---------------------------------------------------------------------------
#pragma once

#include "clHudNamcamActionBase.h"

namespace mkdx {

// One 0x10-byte per-player record: four parameter ids written into the HUD.
struct NamcamActionParam {
    u32 id0;                                // +0x00
    u32 id1;                                // +0x04
    u32 id2;                                // +0x08
    u32 id3;                                // +0x0C
};

extern NamcamActionParam g_paperParams[];   // 0x00A9A9F8

class clHudNamcamActionPaper : public clHudNamcamActionBase {
public:
    void Start(NamCamHudHost *manager, int playerNo) override; // slot 2 (0x006AAD80)
    void Step() override;                   // slot 3 (0x006AAE00)
    void Finish() override;                 // slot 4 (0x006AAE50)
    bool IsDone() override;                 // slot 5 (0x006AAEA0)
};

} // namespace mkdx
