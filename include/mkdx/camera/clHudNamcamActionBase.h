// ---------------------------------------------------------------------------
// clHudNamcamActionBase.h - base of the HUD namcam "action" effects.
//
// RTTI clHudNamcamActionBase, vtable 0x009DA35C, 6 slots.
// Layout: type corpus (CONFIRMED) - see docs/validation/RE/types/full-1141.
// Derived actions are constructed by the factory 0x006B3A70 with 0x1C bytes.
// ---------------------------------------------------------------------------
#pragma once

#include "NamCamHud.h"

namespace mkdx {

class clHudNamcamActionBase {
public:
    virtual ~clHudNamcamActionBase();       // slot 0 (0x006AB6B0)
    virtual void Slot1();                   // slot 1
    virtual void Start(NamCamHudHost *manager, int playerNo); // slot 2
    virtual void Step();                    // slot 3
    virtual void Finish();                  // slot 4
    virtual bool IsDone();                  // slot 5

    clHudNamcamActionBase *Release(bool deleteThis); // 0x006AB6B0 (slot 0 body)

    f32 timer;                              // +0x04
    u8 is_active;                           // +0x08
    u8 pad09[3];                            // +0x09
    s32 action_id;                          // +0x0C
    NamCamHudHost *hud_manager;             // +0x10
    s32 player_no;                          // +0x14
    s32 state;                              // +0x18
};

} // namespace mkdx
