// ---------------------------------------------------------------------------
// clItemIchigoCake.h - clItemIchigoCake (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_ichigo_cake - base clItemBack, seven own floats.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006D6940 (group clItemFront): clItemFront constructor.
void clItemFrontCtor(void *self, int arg, int mode);

// Float constants read by the constructor (roles from the corpus comments).
extern float g_itemFloat_99239C; // 0x0099239C
extern float g_itemFloat_992264; // 0x00992264
extern float g_itemFloat_98CF10; // 0x0098CF10
extern float g_itemFloat_9916A8; // 0x009916A8

class clItemIchigoCake : public clItemBack {
public:
    // 0x006E2F10 - constructor body (this in ESI, no stack cleanup).
    clItemIchigoCake *Init();

    float angle_offset; // +0x01F4
    float angle_velocity; // +0x01F8
    float scale_start; // +0x01FC
    float scale_end; // +0x0200
    float scale_speed; // +0x0204
    float timer_decay_rate; // +0x0208
    float angle_accum; // +0x020C
};

} // namespace mkdx
