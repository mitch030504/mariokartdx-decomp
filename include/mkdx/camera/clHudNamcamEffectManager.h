// ---------------------------------------------------------------------------
// clHudNamcamEffectManager.h - HUD namcam effect manager.
//
// RTTI clHudNamcamEffectManager, vtable 0x009DAAF8, 1 slot.
// Layout: type corpus (CONFIRMED) - 0x18-byte object owning a clImpl at +4
// and aliasing a clHudNamcamEffectBase* at +8.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace mkdx {

class clHudNamcamEffectManager {
public:
    virtual ~clHudNamcamEffectManager();    // slot 0 (0x006B47C0)

    clHudNamcamEffectManager *Release(bool deleteThis); // 0x006B47C0 (slot 0 body)

    void *p_impl;                           // +0x04
    void *p_effect;                         // +0x08
    s32 prev_frame;                         // +0x0C
    s32 prev_value;                         // +0x10
    u8 flag;                                // +0x14
    u8 pad15[3];                            // +0x15
};

} // namespace mkdx
