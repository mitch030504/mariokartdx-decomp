// ---------------------------------------------------------------------------
// clHudNamcamBalloonManager.h - owns the HUD namcam balloon factory state.
//
// RTTI clHudNamcamBalloonManager, vtable 0x009DAAE8, 1 slot.
// Layout: type corpus (CONFIRMED) for +0x04 (nested clImpl, vtable 0x009DAAF0);
// +0x08..+0x1C are zeroed by the constructor and have no observed reader.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace mkdx {

class clHudNamcamBalloonManagerImpl {
public:
    virtual void Release(bool deleting);    // slot 0 (vtable 0x009DAAF0)
    void *field04;                          // +0x04
    f32 field08;                            // +0x08
};

class clHudNamcamBalloonManager {
public:
    clHudNamcamBalloonManager();            // 0x006B4420
    virtual ~clHudNamcamBalloonManager();   // slot 0 (0x006B4470)

    clHudNamcamBalloonManager *Release(bool deleteThis); // 0x006B4470 (slot 0 body)

    void *p_impl;                           // +0x04 (clHudNamcamBalloonManagerImpl*)
    u32 reserved08;                         // +0x08 (zeroed by the ctor)
    u32 reserved0C;                         // +0x0C (zeroed by the ctor)
    u32 reserved10;                         // +0x10 (zeroed by the ctor)
    u32 reserved14;                         // +0x14 (zeroed by the ctor)
    u32 reserved18;                         // +0x18 (zeroed by the ctor)
    u32 reserved1C;                         // +0x1C (zeroed by the ctor)
};

} // namespace mkdx
