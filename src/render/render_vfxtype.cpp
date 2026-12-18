// B12-render continuation 5: per-type VFX update kernels (small variants).
#include <cstdint>
#include "mkdx/render/VfxTypeUpdate.h"
namespace render {
// Out-of-batch math wrappers (tools/externals.tsv).
float sin_wrapper(float x); // 0x00415590
float cos_wrapper(float x); // 0x00415570
// @lift 00898F90
// @this esi
// @class render::TypeUpdateState
// @branches 0
// @indirect 0
// @cc custom 1 (angle on the stack, this in ESI)
//
// Rotates the three 2D orientation pairs (+0x04/+0x08, +0x14/+0x18,
// +0x24/+0x28) by one angle: x' = x*cos - y*sin, y' = x*sin + y*cos. sin and
// cos are the MSVCR100 wrappers. Every store rounds to float; the products
// accumulate in x87 extended precision, which portable C cannot reproduce.
void RotateOrientationPairs(TypeUpdateState* state, float angle)
{
    float s = sin_wrapper(angle);              // 00898F9D, stored [ebp-4]
    float c = cos_wrapper(angle);              // 00898FAB, stored [ebp+8]
    float x = state->x0;                      // 00898FB6
    float y = state->y0;
    state->x0 = x * c - y * s;                 // 00898FC0-CE, stored [ebp+8]
    state->y0 = x * s + c * y;                 // 00898FD4-DD
    x = state->x1;                            // 00898FE2
    y = state->y1;
    state->x1 = x * c - y * s;                 // 00898FE8-EC
    state->y1 = y * c + x * s;                 // 00898FF2-FB
    x = state->x2;                            // 00899000
    y = state->y2;
    state->x2 = x * c - y * s;                 // 00899006-A
    state->y2 = y * c + x * s;                 // 00899010-17
}
}
