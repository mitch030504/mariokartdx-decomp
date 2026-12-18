// ---------------------------------------------------------------------------
// scene_graph_cont.h - scene-graph continuation (group scene-graph, slice 2).
//
// The object here is a range-check helper reached from the centreline manager:
// a volume object at +0x04, a [start,end] pair and an enable byte. No corpus
// entry; fields are named from the lift of 0x00431560.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace render {

// The object at +0x04 exposes a +0x3A4 member whose first dword is the
// reference coordinate subtracted from the tested position.
struct RangeVolume {
    u8 pad000[0x3A4];                         // +0x000
    s32 *origin;                              // +0x3A4
};

struct SceneRangeCheck {
    void *vtable;                             // +0x00
    RangeVolume *volume;                      // +0x04
    s32 start;                                // +0x08
    s32 end;                                  // +0x0C
    u8 enabled;                               // +0x10
    u8 pad11[3];                              // +0x11

    bool AcceptsPosition(s32 position);       // 0x00431560
};

} // namespace render
