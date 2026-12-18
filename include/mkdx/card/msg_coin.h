// ---------------------------------------------------------------------------
// msg_coin.h - coin message record helpers.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/card/Common.h"

// Copy the 13-dword (0x34-byte) message record. Original ABI: destination in
// EAX, source in ECX.
void CopyMessageEntry(uint32_t *dst, const uint32_t *src); // 0x0069C940

// Descriptor consumed by SpawnCoinEvent (fields are only named by offset).
struct CoinSpawnParam {
    uint8_t _reserved_00[0x8];  // +0x00..0x08
    float field_08;            // +0x08
    float field_0C;            // +0x0C
    float field_10;            // +0x10
    float field_14;            // +0x14
    float field_18;            // +0x18
    float field_1C;            // +0x1C
    float field_20[3];         // +0x20
    uint8_t _reserved_2C[0x0];  // (no gap: +0x2C follows)
    uint32_t field_2C;         // +0x2C
    uint32_t field_30;         // +0x30
};
