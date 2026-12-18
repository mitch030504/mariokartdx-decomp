// ---------------------------------------------------------------------------
// clEventDashStarPanelSwitch.h - dash-panel star switch event object
//
// RTTI clEventDashStarPanelSwitch, vtable 0x009D9D24. Only the two vtable
// slots in this chunk are reconstructed; the layout below lists the fields
// those bodies touch.
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"

namespace mkdx {

struct CHandle {
    void *vtable;                     // +0x00
    uint8_t pad04[0x18];               // +0x04
};

class clEventDashStarPanelSwitch {
public:
    void DashStarPanelSlot21();                    // 0x00692640 (vtable slot 21)
    void DashStarPanelSlot10(void *arg);           // 0x006926E0 (vtable slot 10, stdcall)

    void *vtable;                     // +0x00
    uint8_t pad04[0x24];               // +0x04
    char displayName[8];              // +0x28  sprintf_s buffer (8 bytes)
    uint8_t pad30[0x18];               // +0x30
    float field48;                    // +0x48
    float field4C;                    // +0x4C
    float field50;                    // +0x50
    uint8_t pad54[0x48];               // +0x54
    int32_t count9C;                  // +0x9C
    uint8_t padA0[0x32C];              // +0xA0
    int32_t mode3CC;                  // +0x3CC
    uint8_t pad3D0[0xB0];              // +0x3D0
    uint32_t *bitArray;               // +0x480
    uint32_t bitModulus;             // +0x484
    uint8_t pad488[0x388];             // +0x488
    uint32_t flags810;                // +0x810
    uint8_t pad814[0x2F4];            // +0x814
    CHandle handleB08;                // +0xB08
};

// 0x0065C4C0 - apply the dash-panel switch (this in ECX).
void ApplyEventDashPanelSwitch(clEventDashStarPanelSwitch *self);

// 0x0076A420 - CHandle vtable init; (this = &handle, stack args 0xE, 4).
void ConstructCHandle(CHandle *handle, int32_t arg1, int32_t arg2);

} // namespace mkdx
