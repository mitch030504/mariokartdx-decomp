// ---------------------------------------------------------------------------
// clItemBiriStick.h - clItemBiriStick (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_biri_stick - base clItemSwing, own dword at +0x1C8.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006D2B30 (group clTaskBase): clItemBase constructor.
void clItemBaseCtor(void *self, int itemId, int itemParam, int a3, int a4);
// Base swing angle read by the constructor (float at 0x00A17D18).
extern float g_itemSwingAngleBase; // 0x00A17D18

class clItemBiriStick : public clItemSwing {
public:
    // 0x006DC0E0 - constructor body (this in ESI, item parameter in EAX).
    clItemBiriStick *Init(int itemParam);

    // Guest vtable +0x128 (slot 74).
    void Slot74();

    uint32_t stick_state; // +0x01C8
};

} // namespace mkdx
