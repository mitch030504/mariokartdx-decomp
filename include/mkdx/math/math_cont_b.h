// ---------------------------------------------------------------------------
// math_cont_b.h - continuation of the math group, part B
//
// The six billboard helper bodies (0x004C5B90 / 0x004C6690 / 0x004D8280 /
// 0x004D9010 / 0x005D87F0 / 0x005D8FC0). They share one shape: a source
// object with an enable byte at +0x2C, a target with an axis triple at
// +0x50/+0x74/+0x88, a position vector, a 4x4 matrix and a scale.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>
#include "mkdx/math/vec3.h"

namespace mkdx {

// The ECX object of the six helpers: only the enable byte at +0x2C is read.
struct VfxBillboardSource {
    uint8_t pad00[0x2C];
    uint8_t enabled2C;      // +0x2C
};

// The EAX object (the output record). Different helpers read different axis
// triples, so all three are modelled; each function only touches its own.
struct VfxBillboardTarget {
    float outX;             // +0x00
    float outY;             // +0x04
    float outZ;             // +0x08
    uint8_t pad0C[0x44];
    float axis50X;          // +0x50
    float axis50Y;          // +0x54
    float axis50Z;          // +0x58
    uint8_t pad5C[0x18];
    float axis74X;          // +0x74
    float axis74Y;          // +0x78
    float axis74Z;          // +0x7C
    uint8_t pad80[0x08];
    float axis88X;          // +0x88
    float axis88Y;          // +0x8C
    float axis88Z;          // +0x90
};

void VfxBillboardHelper004C5B90(VfxBillboardSource *owner, VfxBillboardTarget *out,
                                float *pos, const float *matrix, float scale);
void VfxBillboardHelper004C6690(VfxBillboardSource *owner, VfxBillboardTarget *out,
                                float *pos, const float *matrix, const float *scaleVec);
void VfxBillboardHelper004D8280(VfxBillboardSource *owner, VfxBillboardTarget *out,
                                float *pos, const float *matrix, float scale);
void VfxBillboardHelper004D9010(VfxBillboardSource *owner, VfxBillboardTarget *out,
                                float *pos, const float *matrix, const float *scaleVec);
void VfxBillboardHelper005D87F0(VfxBillboardSource *owner, VfxBillboardTarget *out,
                                float *pos, const float *matrix, float scale);
void VfxBillboardHelper005D8FC0(VfxBillboardSource *owner, VfxBillboardTarget *out,
                                float *pos, const float *matrix, const float *scaleVec);

} // namespace mkdx
