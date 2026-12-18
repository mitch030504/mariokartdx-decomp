// ---------------------------------------------------------------------------
// clHudNamcamActionManager.h - owns the HUD namcam action factory state.
//
// RTTI clHudNamcamActionManager, vtable 0x009DAAD8, 1 slot.
// Layout: type corpus (CONFIRMED) - 0x20-byte object owning a nested clImpl
// (vtable 0x009DAAE0) at +4.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace mkdx {

class clHudNamcamActionManagerImpl {
public:
    virtual void Release(bool deleting);    // slot 0 (vtable 0x009DAAE0)
    void *field04;                          // +0x04
    void *field08;                          // +0x08
};

class clHudNamcamActionManager {
public:
    clHudNamcamActionManager();             // 0x006B4090
    virtual ~clHudNamcamActionManager();    // slot 0 (0x006B40E0)

    clHudNamcamActionManager *Release(bool deleteThis); // 0x006B40E0 (slot 0 body)

    void *p_impl;                           // +0x04 (clHudNamcamActionManagerImpl*)
    void *action_context;                   // +0x08
    void *action_param;                     // +0x0C
    u32 current_state;                      // +0x10
    u32 previous_state;                     // +0x14
    f32 float_18;                           // +0x18
    f32 float_1C;                           // +0x1C
};

} // namespace mkdx
