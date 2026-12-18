// ---------------------------------------------------------------------------
// clEventDash.h - dash star-panel switch (air) event object.
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"

namespace mkdx {

// RTTI clEventDashStarPanelSwitchAir, vtable 0x009D9CBC.
class clEventDashStarPanelSwitchAir {
public:
    virtual void Slot10(void *event);   // 0x00692600
    virtual void Slot21();             // 0x00692560
    char name_28[8];                   // +0x28 formatted name
    uint8_t pad_30[0x18];              // +0x30
    float field_48;                    // +0x48
    float field_4C;                    // +0x4C
    float field_50;                    // +0x50
    uint8_t pad_54[0x378];             // +0x54
    int32_t field_3CC;                 // +0x3CC
    uint8_t pad_3D0[0xB0];             // +0x3D0
    void *field_480;                  // +0x480 bit array
    uint32_t field_484;               // +0x484 bit array word count
};

} // namespace mkdx
