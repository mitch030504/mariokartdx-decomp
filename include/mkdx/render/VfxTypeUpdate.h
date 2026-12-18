#pragma once
// VFX type-update kernels (B12-render continuation 5).
// The per-type update kernels share one state object: three 2D orientation
// pairs rotated by the same angle. Only the fields each kernel touches are
// listed; offsets are from the lift.
#include <stdint.h>
namespace render {
struct TypeUpdateState {
    uint8_t pad00[0x04]; // +0x00
    float   x0;         // +0x04
    float   y0;         // +0x08
    uint8_t pad0C[0x08]; // +0x0C
    float   x1;         // +0x14
    float   y1;         // +0x18
    uint8_t pad1C[0x08]; // +0x1C
    float   x2;         // +0x24
    float   y2;         // +0x28
};
}
