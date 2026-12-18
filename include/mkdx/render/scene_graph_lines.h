// ---------------------------------------------------------------------------
// scene_graph_lines.h - the line-sampling family of the scene-graph group.
//
// Bodies: 0x00431950, 0x00431990, 0x004324F0, 0x00432AF0, 0x00432DD0.
// The data is a polyline of 0x28-byte samples: a float3 position at +0x00 and
// a scalar (radius / weight) at +0x20. A point list adds a count at +0x04 and
// a running length at +0x08; a two-level table stores 0x44-byte entries from
// +0x00 and keeps its entry count at +0x2A8. There is no corpus entry for
// these types - the layouts come from the lifts and every class identity is
// LIKELY.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace render {

// One polyline sample (stride 0x28).
struct LinePoint {
    f32 x;                                    // +0x00
    f32 y;                                    // +0x04
    f32 z;                                    // +0x08
    f32 pad0C[5];                             // +0x0C
    f32 w;                                    // +0x20
    u8 flags24;                               // +0x24
    u8 pad25[3];                              // +0x25
};

// Array + count + running length (the object passed as EDX/ESI).
struct LinePointList {
    LinePoint *points;                        // +0x00
    s32 count;                                // +0x04
    f32 length;                               // +0x08
};

// One 0x44-byte entry of LineTable: its own sample array, count and length.
struct LineEntry {
    LinePoint *points;                        // +0x00
    s32 count;                                // +0x04
    f32 length;                               // +0x08
    f32 pad0C[14];                            // +0x0C..+0x43
};

// Two-level table: 0x44-byte entries from +0x00, entry count at +0x2A8.
struct LineTable {
    LineEntry entries[1];                     // +0x00 (variable length)
    u8 pad044[0x264];                         // +0x044..+0x2A7
    s32 count;                                // +0x2A8
};

// Holder of the table pointer (the object in ESI of 0x00431950).
struct LineContainer {
    u8 pad000[4];                             // +0x00
    LineTable *table;                         // +0x04
};

// Selector object of 0x00432DD0: only the radius float at +0x04 is read.
struct LineFilter {
    u8 pad000[4];                             // +0x00
    f32 radius;                               // +0x04
};

// Source of the sample-range projection (0x00431990): 0x44-byte entries at
// +0x04.
struct LineRangeSource {
    u8 pad000[4];                             // +0x00
    LineEntry *entries;                       // +0x04
};

// Holder passed on the stack to 0x00431F10: the LineTable at +0x04.
struct LineTableHolder {
    u8 pad000[4];                             // +0x00
    LineTable *table;                         // +0x04
};

// 0x00431950 - clamp the entry index and forward to 0x004324F0.
f32 *SampleLineEntry(LineContainer *container, LinePointList *out, f32 distance);

// 0x00432DD0 - nearest-sample search within a radius band.
s32 FindNearestPoint(LineFilter *filter, LinePointList *list, const f32 *target,
                     f32 tolerance, s32 *outIndex);

// 0x00432AF0 - length query: sum the segment limits and interpolate.
f32 MeasureLine(LineFilter *filter, const f32 *position, s32 index, LineEntry *entry);

// 0x004324F0 - interpolate the entry at a distance along the polyline.
f32 *SampleLineEntryAt(LinePointList *out, LineEntry *entry, f32 distance,
                       LineTable *table);

// 0x00431990 - project one sample range onto the line and keep the nearest.
u32 ProjectSampleRange(LineRangeSource *source, const f32 *context, s32 rangeArg,
                       s32 rangeStart, s32 *rangeEnd, s32 entryIndex);

} // namespace render
