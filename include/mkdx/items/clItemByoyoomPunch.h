// ---------------------------------------------------------------------------
// clItemByoyoomPunch.h - clItemByoyoomPunch (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_byoyoom_punch - base clItemSwing, own dword +0x1C8.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006D2B30 (group clTaskBase): clItemBase constructor.
void clItemBaseCtor(void *self, int itemId, int itemParam, int a3, int a4);
// Base swing angle read by the constructor (float at 0x00A17D18).
extern float g_itemSwingAngleBase; // 0x00A17D18
// 0x006D9200 (group clItemSwing): shared swing dispatch body.
void clItemSwingDispatch(void *self);

class clItemByoyoomPunch : public clItemSwing {
public:
    // 0x006DD410 - constructor body (this in ESI, item parameter in EAX).
    clItemByoyoomPunch *Init(int itemParam);

    // Guest vtable +0x44 (slot 17).
    void Slot17();

    // Guest vtable +0x128 (slot 74).
    void Slot74();

    uint32_t punch_state; // +0x01C8
};

} // namespace mkdx
