// ---------------------------------------------------------------------------
// math_rest2_f.h - B01-math continuation (cont-rest2), part F
//
// 0x008328F0 - camera state update: keeps the distance between the two
// anchor vectors, normalises it, updates the pitch/yaw angles and their
// scaling fields. `this` is in EDI on entry (no stack arguments).
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>
#include "rest2_common.h"
#include "mkdx/math/math.h"

namespace mkdx {

// The camera object (EDI). Only the fields this function touches.
class CameraState {
public:
    uint8_t pad00[0x9F0];
    Vec3f position9F0;          // +0x9F0  (lea only)
    Vec3f target9FC;            // +0x9FC  (lea only)
    uint8_t padA08[0xC];
    float fieldA14;             // +0xA14
    uint8_t padA18[0x4EC];
    float angleF04;             // +0xF04
    float angleF08;             // +0xF08
    float valueF0C;             // +0xF0C
    float lengthF10;            // +0xF10
    uint8_t padF14[0x8];
    float scaledF1C;            // +0xF1C
};

void CameraUpdate008328F0(CameraState *self);   // 0x008328F0

extern uint32_t g_gsCookie;                      // 0x00A57ABC

// CRT:
float AcosX87(float x);                          // 0x008F1BD6
void SecurityCheckCookie(uint32_t cookie);       // 0x008C68A1

} // namespace mkdx
