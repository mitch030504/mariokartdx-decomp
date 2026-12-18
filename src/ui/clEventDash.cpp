// ---------------------------------------------------------------------------
// clEventDash.cpp - dash star-panel switch (air) event object.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clEventDash.h"
namespace mkdx {
// 0x0065C4C0: applies the panel switch.
void ApplyPanelSwitch(void *panel);
// 0x0076A420: CHandle-style construction (object, a, b).
void ConstructCHandle(void *object, int a, int b);
// @lift 00692560
// @this esi
// @class clEventDashStarPanelSwitchAir
// @branches 0
// @indirect 1
// @extra 0x28
void clEventDashStarPanelSwitchAir::Slot21()
{
    sprintf_s(name_28, sizeof name_28,
              reinterpret_cast<const char *>(0x009D8AE8));
    field_48 = *reinterpret_cast<float *>(0x00996E80);
    field_4C = *reinterpret_cast<float *>(0x00A176E8);
    field_50 = *reinterpret_cast<float *>(0x00A8CFE4);
    field_3CC = 2;
    // Three identical bit-set operations: index = value / field_484,
    // bit = value % field_484, on the word array at field_480.
    auto setBit = [&](uint32_t value) {
        uint32_t index = value / field_484;
        uint32_t bit = value % field_484;
        static_cast<uint32_t *>(field_480)[index] |= 1u << bit;
    };
    setBit(0);
    setBit(1);
    setBit(2);
}
// @lift 00692600
// @branches 2
// @indirect 0
void clEventDashStarPanelSwitchAir::Slot10(void *event)
{
    // `event` is [ebp+8]; the object it points at owns the panel.
    uint8_t *owner = *reinterpret_cast<uint8_t **>(event);
    uint32_t flags = *reinterpret_cast<uint32_t *>(owner + 0x810);
    if ((flags & 0x600) == 0 || (flags & 0x400) != 0) {
        ApplyPanelSwitch(owner);
        ConstructCHandle(owner + 0xB08, 0xE, 4);
    }
}
}
