// ---------------------------------------------------------------------------
// centerline_manager.h - 0x00430B90, the element-array rebuild of the masked
// line list (group scene-graph).
//
// The body is SEH-guarded and FPU-heavy: it walks a ring of 0x28-byte points
// from the masked list's descriptor, fills 0x14-byte elements, builds a
// temporary float array and smooths it with a five-tap pass. Class identities
// are LIKELY; offsets are from the lift.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"
#include "scene_graph_manager.h"

namespace render {

// Descriptor of the source points: array at +0x00, count at +0x04.
struct MaskedDescriptor {
    void *points;                            // +0x00
    s32 count;                               // +0x04
};

// 0x00430B90 - rebuild the element array from the masked list descriptor.
void RebuildElementArray(Registry *self);

} // namespace render
