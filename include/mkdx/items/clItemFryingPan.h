// ---------------------------------------------------------------------------
// clItemFryingPan.h - clItemFryingPan (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_frying_pan - base clItemSwing, own dword at +0x1C8.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// Base swing angle read by the constructor (float at 0x00A17D18).
extern float g_itemSwingAngleBase; // 0x00A17D18

// 0x006D2B30 (group clTaskBase): clItemBase constructor.
void clItemBaseCtor(void *self, int itemId, int itemParam, int a3, int a4);

class clItemFryingPan : public clItemSwing {
public:
    // 0x006E0A70 - constructor body (this in ESI, item parameter in EAX).
    clItemFryingPan *Init(int itemParam);

    uint32_t swing_state; // +0x01C8
};

} // namespace mkdx
