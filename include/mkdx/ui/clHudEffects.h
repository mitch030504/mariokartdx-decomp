// ---------------------------------------------------------------------------
// clHudEffects.h - HUD manager prefix and the pun-mike message effect.
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"

namespace mkdx {

// RTTI clHudManager (prefix only; the full type is spread over batches).
class clHudManager {
public:
    void ReleaseSubObject();           // 0x006A5D60
    uint8_t pad_00[0x7C];              // +0x00
    int32_t mode_7C;                  // +0x7C
    uint8_t pad_80[0xDF0 - 0x80];      // +0x80
    void *subObject_DF0;             // +0xDF0
};

// RTTI clHudEffectPunMikeMessage, vtable 0x009DA0B8.
class clHudEffectPunMikeMessage {
public:
    virtual void Slot2();             // 0x006A2310
    virtual ~clHudEffectPunMikeMessage();   // 0x006A2360
    uint8_t pad_04[0x0C];              // +0x04
    uint8_t field_10;                 // +0x10
    uint8_t pad_11[0x0B];             // +0x11
    void *subObject_1C;              // +0x1C
    uint8_t pad_20[0x4C];             // +0x20
    void *handle_6C;                 // +0x6C
    uint8_t pad_70[0x18];             // +0x70
    uint8_t flag_88;                 // +0x88
    uint8_t pad_89[3];                // +0x89
    int32_t field_8C;                // +0x8C
};

} // namespace mkdx
