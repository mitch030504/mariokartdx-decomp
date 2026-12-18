// ---------------------------------------------------------------------------
// clEventDashStarPanelSwitch.cpp - dash-panel star switch slots from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clEventDashStarPanelSwitch.h"
namespace mkdx {
// 0x00692640 - vtable slot 21: initialises the panel (name, three floats,
// mode 2) and marks bitmap bits 0..2.
// @lift 00692640
// @this esi   (esi = ecx at entry)
// @class clEventDashStarPanelSwitch
// @branches 0
// @indirect 1
// @extra 0x28
void clEventDashStarPanelSwitch::DashStarPanelSlot21()
{
    sprintf_s(displayName, sizeof(displayName), "DSS SW"); // literal 0x009D8AE0
    field48 = 180.0f;                                     // 0x00996E80
    field4C = 100.0f;                                     // 0x00A176E8
    field50 = 10.0f;                                      // 0x00A8CFE4
    mode3CC = 2;                                          // +0x3CC
    // The lift is unrolled for i = 0, 1, 2.
    for (uint32_t i = 0; i < 3; ++i)
        bitArray[i / bitModulus] |= 1u << (i % bitModulus); // +0x480 / +0x484
}
// 0x006926E0 - vtable slot 10 (stdcall, one argument in [ebp+8]): when the
// controller state allows it and the count is positive, applies the switch
// and submits the CHandle parameters.
// @lift 006926E0
// @this ecx   (ecx = [[ebp+8]])
// @class clEventDashStarPanelSwitch
// @branches 3
// @indirect 0
// @extra 0xB08
void clEventDashStarPanelSwitch::DashStarPanelSlot10(void *arg)
{
    clEventDashStarPanelSwitch *self =
        *static_cast<clEventDashStarPanelSwitch **>(arg);   // [ebp+8] -> [esi]
    if ((self->flags810 & 0x600) == 0 || (self->flags810 & 0x400) == 0) {
        if (self->count9C > 0) {                            // +0x9C, signed
            ApplyEventDashPanelSwitch(self);               // 0x0065C4C0
            ConstructCHandle(&self->handleB08, 0xE, 4);     // 0x0076A420; +0xB08
        }
    }
}
}
