#pragma once
// Cubic curve basis helpers (B12-render continuation 3).
// The three doubles are the Hermite basis coefficients; their values were read
// from the target PE (tools/peek.py), not inferred.
#include <stdint.h>
namespace render {
struct Vec3 {
    float x; // +0x00
    float y; // +0x04
    float z; // +0x08
};
// Hermite coefficient 2.0
extern const double g_hermite2; // 0x00A176E0
// Hermite coefficient 3.0
extern const double g_hermite3; // 0x00A176D8
// Hermite coefficient 1.0
extern const double g_hermite1; // 0x00A176D0
// Shared 0.0f constant
extern const float g_floatZero; // 0x00946774
// Three vec3s at stride 0x10, read by the basis helper (0x008997A0).
struct Vec3Block {
    float ax; // +0x00
    float ay; // +0x04
    float az; // +0x08
    uint8_t pad0C[0x04]; // +0x0C
    float bx; // +0x10
    float by; // +0x14
    float bz; // +0x18
    uint8_t pad1C[0x04]; // +0x1C
    float cx; // +0x20
    float cy; // +0x24
    float cz; // +0x28
};
// Destination of the basis helper: three lengths and a trailing 1.0.
struct Vec4f {
    float x; // +0x00
    float y; // +0x04
    float z; // +0x08
    float w; // +0x0C
};
}
