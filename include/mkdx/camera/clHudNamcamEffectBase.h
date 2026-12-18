// ---------------------------------------------------------------------------
// clHudNamcamEffectBase.h - base of the HUD namcam screen effects.
//
// RTTI clHudNamcamEffectBase, vtable 0x009DA624, 9 slots (abstract).
// Layout: type corpus (CONFIRMED) - exact 0x10 size proven by the derived
// clHudNamcamEffectObsFrame allocation in factory 0x006B4650.
// Slot 5 (+0x14) writes a (parameter id, value) pair to the HUD sub-object and
// slot 8 (+0x20) polls its status; both are reached through `manager +0x58`.
// ---------------------------------------------------------------------------
#pragma once

#include "NamCamHud.h"

namespace mkdx {

class clHudNamcamEffectBase {
public:
    clHudNamcamEffectBase();               // 0x006ABF50 (vtable install only)
    virtual ~clHudNamcamEffectBase();       // slot 0 (0x006ABF60)
    virtual void Slot1();
    virtual void Slot2();
    virtual void UpdateState();            // slot 3 (0x006AC390 shared)
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();

    clHudNamcamEffectBase *Release(bool deleteThis); // 0x006ABF60 (slot 0 body)

    s32 state;                              // +0x04
    s32 sub_state;                          // +0x08
    NamCamHudHost *manager;                 // +0x0C
};

} // namespace mkdx
