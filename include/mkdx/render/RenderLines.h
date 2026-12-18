#pragma once
// Line/point ring flush (B12-render continuation, render group).
#include <stdint.h>
namespace render {
// Ring object flushed by FlushLineRing (0x00848DE0): a range descriptor at
// +0xAC (data, 0, read index), capacity at +0xB4, read index at +0xB8 and the
// queued count at +0xBC.
struct LineRing {
    uint8_t  pad00[0xAC];  // +0x00
    void*    dataAC;     // +0xAC range source
    uint32_t fieldB0;    // +0xB0
    uint32_t capacityB4; // +0xB4
    uint32_t readIndexB8; // +0xB8
    uint32_t countBC;    // +0xBC
};
// The entry located through the range descriptor.
struct LineRingEntry {
    uint32_t field0; // +0x00
    void*    base4;  // +0x04 array of item pointers
    uint32_t field8; // +0x08 subtracted from the read index when smaller
};
// The 0x2C-byte item passed to DrawLineEntry (0x00848400): three sub-vectors
// at +0xC / +0x18 / +0x28.
struct LineItem {
    uint8_t pad00[0x0C]; // +0x00
    uint8_t field0C;    // +0x0C
    uint8_t pad0D[0x0B]; // +0x0D
    uint8_t field18;    // +0x18
    uint8_t pad19[0x0F]; // +0x19
    uint8_t field28;    // +0x28
    uint8_t pad29[0x17]; // +0x29
    float   field40;    // +0x40 strip width
    uint8_t field44;    // +0x44
};
// Ring object flushed by FlushLineStripRing (0x00848E90): same shape as
// LineRing with the range at +0xC4 and the indices at +0xCC..+0xD4.
struct LineStripRing {
    uint8_t  pad00[0xC4];  // +0x00
    void*    rangeC4;    // +0xC4 range source
    uint32_t fieldC8;    // +0xC8
    uint32_t capacityCC; // +0xCC
    uint32_t readIndexD0; // +0xD0
    uint32_t countD4;    // +0xD4
};
}
