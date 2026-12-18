// ---------------------------------------------------------------------------
// clSequenceCantBuyCard.h - "cannot buy card" sequence (vtable 0x009F4DD8,
// 8 slots, base clSequenceBase).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/card/Common.h"

struct clSequenceCantBuyCard : clSequenceBase {
    void *Release(bool deleteThis);   // 0x0075EBF0 (vtable slot 0)
    void CreateScene();               // 0x0075EC70

    uint32_t cant_buy_card_scene;     // +0x0028  owned clCantBuyCardScene*
};
