#pragma once
// Keyframe list and record (B12-render continuation 4).
#include <stdint.h>
namespace render {
// Partial view of the keyframe table walked by 0x008A7170: two byte offsets
// from the object base (node list and value base).
struct KeyframeTable {
    uint8_t pad00[0x0C]; // +0x00
    uint32_t field0C;   // +0x0C offset of the tagged node list
    uint8_t pad10[0x08]; // +0x10
    uint32_t field18;   // +0x18 offset added to the range words
};
// The 0x24-byte output record filled for node types 5 and 6.
struct KeyframeRecord {
    uint32_t w00; // +0x00
    uint32_t w04; // +0x04
    uint32_t w08; // +0x08
    uint32_t w0C; // +0x0C
    uint32_t w10; // +0x10
    uint32_t w14; // +0x14
    float    f18; // +0x18
    uint32_t w1C; // +0x1C
    uint32_t w20; // +0x20
};
void WalkKeyframes(KeyframeTable* self, KeyframeRecord* out); // 0x008A7170
}
