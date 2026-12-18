// ---------------------------------------------------------------------------
// camera_helpers.h - small free helpers of the camera group.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace mkdx {

// Five-dword value compared lexicographically by 0x0074D020 (e.g. a rect or
// a 4-component key + id). Field names are by access shape only.
struct Align5 {
    s32 f0;                              // +0x00
    s32 f4;                              // +0x04
    s32 f8;                              // +0x08
    s32 fc;                              // +0x0C
    s32 f10;                             // +0x10
};

// 0x0074D020 - lexicographic compare: returns the sign of the first
// differing component, 0 when all five are equal.
int Compare5(const Align5 *a, const Align5 *b);

} // namespace mkdx
