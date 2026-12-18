// ---------------------------------------------------------------------------
// camera_helpers.cpp - small free helpers of the camera group.
// ---------------------------------------------------------------------------
#include "mkdx/camera/camera_helpers.h"
namespace mkdx {
// 0x0074D020 - five-dword lexicographic compare. `a` in ECX, `b` in EAX;
// returns the sign bit of the first difference (sets AL from SF), 0 if equal.
// @lift 0074D020
// @this ecx
// @class Align5
// @branches 5
// @indirect 0
// @extra 0x00 (the first component is a bare [ecx]/[eax] access)
int Compare5(const Align5 *a, const Align5 *b)
{
    s32 d = a->f0 - b->f0;                // +0x00
    if (d)
        return d < 0;
    d = a->f4 - b->f4;                    // +0x04
    if (d)
        return d < 0;
    d = a->f8 - b->f8;                    // +0x08
    if (d)
        return d < 0;
    d = a->fc - b->fc;                    // +0x0C
    if (d)
        return d < 0;
    d = a->f10 - b->f10;                  // +0x10
    if (d)
        return d < 0;
    return 0;
}
}
