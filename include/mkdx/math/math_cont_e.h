// ---------------------------------------------------------------------------
// math_cont_e.h - continuation of the math group, part E
//
// Two owner-class members: an event-base transform update (0x0069BAF0) and a
// race-map object update (0x00732550). Only the offsets the bodies touch are
// declared; both classes are LIKELY identities from the partition.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

namespace mkdx {

// Owner of 0x0069BAF0 (EBX): a sprite/event record with a flip value at
// +0x5C, three angles at +0x3C..+0x44, a scale triple at +0x30..+0x38 and
// transform slots at +0x3D8..+0x3F0.
struct EventSpriteObject {
    uint8_t pad00[0x30];
    float scale30;          // +0x30
    float scale34;          // +0x34
    float scale38;          // +0x38
    float angle3C;          // +0x3C
    float angle40;          // +0x40
    float angle44;          // +0x44
    uint8_t pad48[0x14];
    float value5C;          // +0x5C
    uint8_t pad60[0x378];
    void *ptr3D8;           // +0x3D8
    void *ptr3E0;           // +0x3E0
    void *table3E4;         // +0x3E4
    int32_t field3EC;       // +0x3EC
    uint8_t flag3F0;        // +0x3F0
};

// Owner of 0x00732550 (EBX): a race-map object with a transform triple at
// +0x3B8, an accumulated angle at +0x3D4 and a flag at +0x3D0.
struct RaceMapObject {
    uint8_t pad00[0x3B8];
    float posX;             // +0x3B8
    float posY;             // +0x3BC
    float posZ;             // +0x3C0
    uint8_t pad3C4[0x0C];
    uint8_t flag3D0;        // +0x3D0
    uint8_t pad3D1[0x03];
    float angle3D4;         // +0x3D4
};

void EventSpriteUpdate0069BAF0(EventSpriteObject *self); // 0x0069BAF0
void RaceMapObjectUpdate00732550(RaceMapObject *self);   // 0x00732550

} // namespace mkdx
