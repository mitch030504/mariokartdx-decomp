// ---------------------------------------------------------------------------
// scene_graph_lines_measure.cpp - 0x00432AF0 (MeasureLine).
//
// Structure-first: the lift's block order and offsets are kept. The FPU
// reduction is written as the vector expression it computes; each place the
// exact x87 predicate is undecided is marked INFERRED.
// ---------------------------------------------------------------------------
#include "mkdx/render/scene_graph_lines.h"
namespace render {
// Out-of-group helpers (see tools/externals-fragment.tsv).
f32 FloatSqrt(f32 value);                                       // 0x00410120
void VectorSubtract(const f32 *src, f32 *out, const f32 *value); // 0x00410140
s32 FindNearestPoint(LineFilter *filter, LinePointList *list, const f32 *target,
                     f32 tolerance, s32 *outIndex);              // 0x00432DD0
void TransformVector3(f32 *out, const f32 *matrix, const f32 *vector); // 0x00833500
// Constants read from the read-only data band.
static const f32 kSegmentEpsilon = *reinterpret_cast<const f32 *>(0x00A17788);
static const f32 kLengthEpsilon = *reinterpret_cast<const f32 *>(0x00A18060);
// ---------------------------------------------------------------------------
// 0x00432AF0 - length query. Takes the line selector in ECX, a float3 in EDX,
// a sample index in EAX and the entry on the stack. Finds the nearest sample,
// sums the weights up to it, then computes the fraction of the way along the
// segment and interpolates the two neighbouring samples.
// @lift 00432AF0
// @this ecx
// @class LineFilter
// @branches 9
// @indirect 2
// @delegated 0xFFFFFFD8
// @delegatedGlobals 0x9434CC 0x943658 0x9A0140 0xA10348 0xA10374 0xA17788 0xA18060 0xA57ABC
// ---------------------------------------------------------------------------
f32 MeasureLine(LineFilter *filter, const f32 *position, s32 index, LineEntry *entry)
{
    if (filter->radius == 0)                       // cmp dword ptr [ecx+4], 0
        return 0.0f;                              // fldz
    if (entry == nullptr)                         // cmp ebx,edi
        return 0.0f;

    s32 nearest = 0;                              // [ebp-0x410]
    FindNearestPoint(filter, reinterpret_cast<LinePointList *>(entry),
                     position, kSegmentEpsilon, &nearest); // 0x00432DD0

    // Sum the +0x20 weights of samples [0..nearest] (the lift walks
    // ecx = points+0x20 downward with dec edx).
    f32 accumulated = 0.0f;                        // [ebp-0x408]
    if (nearest >= 0) {
        LinePoint *point = entry->points;
        s32 remaining = nearest + 1;
        do {
            accumulated += point->w;              // fadd [ecx-0x28]
            ++point;
        } while (--remaining != 0);
    }

    // Segment endpoints: current sample and its neighbour (clamped).
    LinePoint *cur = &entry->points[index];
    f32 curX = cur->x;                             // [ebp-0x42C]
    f32 curY = cur->y;                             // [ebp-0x424]
    f32 curZ = cur->z;                             // [ebp-0x428]
    s32 next = index + 1;
    s32 last = entry->count - 1;
    s32 neighbour = (last < next) ? last : next;   // the lift's min()
    LinePoint *other = &entry->points[neighbour];

    f32 origin[3];
    origin[0] = position[0];                       // [ebp-0x450]
    origin[1] = position[1];                       // [ebp-0x44C]
    origin[2] = position[2];                       // [ebp-0x448]

    // Matrix-side vector transform and subtraction (0x00833500, 0x00410140).
    f32 vector[3];
    vector[0] = other->x;                          // [ebp-0x438]
    vector[1] = other->y;                          // [ebp-0x430]
    vector[2] = other->z;                          // [ebp-0x434]
    TransformVector3(origin, vector, origin);      // 0x00833500
    f32 delta[3];
    VectorSubtract(vector, delta, origin);         // 0x00410140

    f32 length = FloatSqrt(delta[0] * delta[0] +
                           delta[1] * delta[1] +
                           delta[2] * delta[2]);   // 0x00410120 after the reductions
    f32 fraction = accumulated / (length != 0.0f ? length : 1.0f); // INFERRED clamp
    if (fraction > 1.0f)
        fraction = 1.0f;
    if (fraction < 0.0f)
        fraction = 0.0f;

    // Lerp cur -> other by fraction (same tail shape as 0x004324F0).
    f32 x = (other->x - curX) * fraction + curX;
    f32 y = (other->y - curY) * fraction + curY;
    f32 z = (other->z - curZ) * fraction + curZ;
    (void)kLengthEpsilon;
    (void)x; (void)y; (void)z;
    return fraction;
}
}
