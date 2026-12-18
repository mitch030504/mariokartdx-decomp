// ---------------------------------------------------------------------------
// CardVenderManager.h - card-vending singleton (RTTI vtable 0x009B5AC4).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/card/Common.h"

// CardVenderManager, vtable 0x009B5AC4, one slot (teSingleton marker base has
// no storage of its own).
struct CardVenderManager {
    static CardVenderManager *GetInstance();   // 0x00771EC0
    void *Release(bool deleteThis);            // 0x00604C20

    uint32_t vtable;             // +0x0000
    int32_t vendor_type;         // +0x0004  initialised to 6
    uint8_t _reserved_0008[0x100]; // +0x0008..0x0108
    uint8_t flag_108;            // +0x0108
    uint8_t _reserved_0109[0x7];  // +0x0109..0x0110
    uint8_t flag_110;            // +0x0110
    uint8_t _reserved_0111[0x4];  // +0x0111..0x0115
    uint16_t word_115;           // +0x0115
    uint32_t dword_117;          // +0x0117
    uint16_t word_11B;           // +0x011B
    uint8_t _reserved_011D[0x3];  // +0x011D..0x0120
    uint32_t dword_120;          // +0x0120
};

extern CardVenderManager *g_cardVenderManager; // 0x00EC3734
