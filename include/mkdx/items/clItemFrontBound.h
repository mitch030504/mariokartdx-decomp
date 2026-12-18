// ---------------------------------------------------------------------------
// clItemFrontBound.h - clItemFrontBound (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : mkdx_cl_item_front_bound - base clItemFront, five own fields.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

// 0x006D6940 (group clItemFront): clItemFront constructor.
void clItemFrontCtor(void *self, int arg, int mode);
// 0x006D6A30 (group clItemFront): clItemFront destructor body.
void clItemFrontDtor(void *self);

// Limits read by the constructor (5.0f at 0x0098BE38, offset at 0x00A17D5C).
extern float g_itemHandleDefaultLimit; // 0x0098BE38
extern float g_itemFrontBoundOffset; // 0x00A17D5C

class clItemFrontBound : public clItemFront {
public:
    // 0x006D7C60 - constructor body (this in ESI, no stack cleanup).
    clItemFrontBound *Init();

    // 0x006D7CB0 - deleting destructor (ret 4).
    clItemFrontBound *Release(bool deleting);

    float bound_timer; // +0x01F4
    float bound_limit; // +0x01F8
    float bound_offset; // +0x01FC
    float bound_limit_alt; // +0x0200
    uint8_t bound_flag; // +0x0204
    uint8_t _reserved_0205[0x3]; // +0x0205..0x0208
};

} // namespace mkdx
