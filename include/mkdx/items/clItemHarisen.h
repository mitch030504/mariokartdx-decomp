// ---------------------------------------------------------------------------
// clItemHarisen.h - clItemHarisen (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_harisen - base clItemSwing, own dword at +0x1C8.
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
// 0x006D6F10 (group clItemFront): front-item helper.
void clItemFrontHelper_6D6F10(void *self);
// 0x0068C680 (group clItemBananaTrain): effect state update.
void BananaTrainEffectState(void *effect, int a1, int a2, float a3);
// Effect timer constant (float at 0x00992668).
extern float g_itemFloat_992668; // 0x00992668

class clItemHarisen : public clItemSwing {
public:
    // 0x006E1C10 - constructor body (this in ESI, item parameter in EAX).
    clItemHarisen *Init(int itemParam);

    // 0x006E4230 - slot: front helper then virtual +0x124(1).
    void SlotUpdate();

    // 0x006E1C60 - slot: swing dispatch then effect state update.
    void SlotEffect();

    // 0x006E1C90 - guest vtable +0x128 (slot 74).
    void Slot74();

    uint32_t swing_state; // +0x01C8
};

} // namespace mkdx
