// ---------------------------------------------------------------------------
// clCarActDamageThunder.h - clCarActDamageThunder (B22-items)
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Corpus : no mkdx_ struct for this class; fields below come from the lift.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/items/ItemTypes.h"

namespace mkdx {

class clCarActDamageThunder : public GuestObject {
public:
    // 0x0062F220 - constructor body (this in EAX, no stack cleanup).
    void Init();

    uint32_t field_04; // +0x04
    float field_08; // +0x08
    float field_0C; // +0x0C
    uint32_t field_10; // +0x10
    uint8_t field_14; // +0x14
    uint8_t _reserved_15[0x3]; // +0x15..0x18
    float field_18; // +0x18
    float field_1C; // +0x1C
    float field_20; // +0x20
    float field_24; // +0x24
    float field_28; // +0x28
    float field_2C; // +0x2C
    uint8_t field_30; // +0x30
    uint8_t _reserved_31[0x3]; // +0x31..0x34
    float field_34; // +0x34
    uint32_t field_38; // +0x38
    int32_t field_3C; // +0x3C
    float field_40; // +0x40
    float field_44; // +0x44
    float field_48; // +0x48
};

} // namespace mkdx
