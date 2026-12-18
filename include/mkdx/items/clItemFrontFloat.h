// ---------------------------------------------------------------------------
// clItemFrontFloat.h - clItemFrontFloat (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_front_float - base clItemFront, float payload +0x1F4.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006D6A30 (group clItemFront): clItemFront destructor body.
void clItemFrontDtor(void *self);

// Constants and helper of the angle update at 0x006D7BE0.
extern float g_itemFloat_A17850; // 0x00A17850
extern double g_itemDouble_A178F0; // 0x00A178F0
extern double g_itemDouble_A17908; // 0x00A17908
float Sin(float angle); // 0x008F1BFA (thunk around MSVCR100 _CIsin)

// The class layout is in ItemTypes.h; these are its reconstructed methods.
// 0x006D7BC0 - destructor body (installs vtables, tail-calls the front
// destructor). The symbol map calls it vtable_init.
void clItemFrontFloatDestroy(clItemFrontFloat *self);

// 0x006D7BE0 - angle update (guest vtable +0x1A8, slot 106).
void clItemFrontFloatUpdateAngle(clItemFrontFloat *self, float delta);

// 0x006F1180 - deleting destructor (ret 4).
clItemFrontFloat *clItemFrontFloatRelease(clItemFrontFloat *self,
                                          bool deleting);

} // namespace mkdx
