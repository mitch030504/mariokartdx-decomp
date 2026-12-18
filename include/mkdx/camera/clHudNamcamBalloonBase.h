// ---------------------------------------------------------------------------
// clHudNamcamBalloonBase.h - base of the HUD namcam speech balloons.
//
// RTTI clHudNamcamBalloonBase, vtable 0x009DA554, 8 slots.
// Layout: type corpus (CONFIRMED) - derived balloons are allocated with
// 0x28 bytes by the factory 0x006B41E0.
// ---------------------------------------------------------------------------
#pragma once

#include "NamCamHud.h"

namespace mkdx {

// Per-balloon timer value copied on activation (0x00992304).
extern f32 g_namcamBalloonTime;             // 0x00992304

class clHudNamcamBalloonBase {
public:
    virtual ~clHudNamcamBalloonBase();      // slot 0 (0x006ABD30)
    virtual void Slot1();                   // slot 1
    virtual void Slot2();                   // slot 2
    virtual void Activate();                // slot 3
    virtual void Slot4();                   // slot 4
    virtual void SetIndex(int index);       // slot 5
    virtual void Slot6();                   // slot 6
    virtual void Slot7();                   // slot 7

    clHudNamcamBalloonBase *Release(bool deleteThis); // 0x006ABD30 (slot 0 body)

    NamCamHudHost *p_target_a;              // +0x04
    NamCamHudHost *p_target_b;              // +0x08
    u32 state;                              // +0x0C (1 = activated)
    u32 balloon_index;                      // +0x10
    NamCamHudHost *p_owner;                 // +0x14
    f32 timer;                              // +0x18
    f32 vec3_x;                             // +0x1C
    f32 vec3_y;                             // +0x20
    f32 vec3_z;                             // +0x24
};

} // namespace mkdx
