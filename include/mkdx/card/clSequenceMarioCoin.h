// ---------------------------------------------------------------------------
// clSequenceMarioCoin.h - post-race Mario Coin sequence (vtable 0x009F5780,
// 8 slots, base clSequenceBase).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/card/Common.h"

struct clSequenceMarioCoin : clSequenceBase {
    void *Release(bool deleteThis);   // 0x007641D0 (vtable slot 0)
    void CreateScene();               // 0x00764250
    void Leave();                     // 0x00764300 (vtable slot 2)
    void Update();                    // 0x00764330 (vtable slot 3)

    uint32_t child_sequence;          // +0x0028  owned clMarioCoinScene*
    uint8_t flag_2c;                 // +0x002C  one-shot latch
    uint8_t _reserved_002D[0x3];       // +0x002D..0x0030
};
