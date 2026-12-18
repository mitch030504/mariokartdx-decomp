// ---------------------------------------------------------------------------
// scene_graph_lines.cpp - line-sampling family of the scene-graph group.
//
// Structure-first reconstructions: the arithmetic is kept in the lift's order
// and every field offset is the lift's. Where the x87 flag sequence does not
// decide the source predicate, the source says so.
// ---------------------------------------------------------------------------
#include "mkdx/render/scene_graph_lines.h"
namespace render {
// Constants the lifts read from the read-only data band.
static const f32 kMaxDistance = *reinterpret_cast<const f32 *>(0x00992668); // FLT_MAX (LIKELY)
// Out-of-group helpers (see tools/externals-fragment.tsv).
f32 *SampleLineEntryAt(LinePointList *out, LineEntry *entry, f32 distance, LineTable *table); // 0x004324F0
void VectorSubtract(const f32 *src, f32 *out, const f32 *value);                               // 0x00410140
// ---------------------------------------------------------------------------
// 0x00431950 - clamp the entry index to count-1 and forward the entry, the
// sample distance and the table to 0x004324F0. The return value is whatever
// the callee leaves in EAX.
// @lift 00431950
// @this esi
// @class LineContainer
// @branches 1
// @indirect 0
// ---------------------------------------------------------------------------
f32 *SampleLineEntry(LineContainer *container, LinePointList *out, f32 distance)
{
    LineTable *table = container->table;          // +0x04
    s32 count = table->count;                      // +0x2A8
    s32 index = 0;
    if (count > 0)                                // lift: test edx,edx / jg
        index = count - 1;
    LineEntry *entry = &table->entries[index];     // table + index*0x44
    return SampleLineEntryAt(out, entry, distance, table); // 0x004324F0
}
// ---------------------------------------------------------------------------
// 0x00432DD0 - nearest-sample search. For every 0x28-byte sample of the list
// whose |z - filter->radius| equals the tolerance, the squared distance to
// `target` is computed with 0x00410140 and the minimum kept; the winning
// index is written through `outIndex` when it is non-null.
//
// The exact x87 predicate of the keep test is INFERRED: the lift compares
// best with 0 (fcom + fnstsw + test ah,5) and then dist with best
// (fcom + fnstsw + test ah,5); the source keeps the lift's two-step shape.
// @lift 00432DD0
// @this ecx
// @class LineFilter
// @branches 10
// @indirect 0
// @delegatedGlobals 0x992668
// ---------------------------------------------------------------------------
s32 FindNearestPoint(LineFilter *filter, LinePointList *list, const f32 *target,
                     f32 tolerance, s32 *outIndex)
{
    if (filter->radius == 0.0f)                    // cmp dword ptr [ecx+4], 0
        return 0;
    if (list == nullptr)                          // test eax,eax
        return 0;
    f32 best = kMaxDistance;                      // [ebp-4] = [0x992668]
    s32 count = list->count;                      // +0x04
    s32 bestIndex = 0;                            // esi
    if (count <= 0)                               // jle
        return 0;
    LinePoint *point = list->points;              // +0x00
    do {
        f32 dz = point->z - filter->radius;       // [edi+8] - [ecx+4]
        if (dz < 0.0f)                            // fchs
            dz = -dz;
        if (!(dz == tolerance)) {                  // fcompp; test ah,0x41; jne
            // skip this sample
        } else {
            f32 delta[3];
            delta[0] = point->x;                  // [ebp-0x14]
            delta[1] = point->z;                  // [ebp-0x10]
            delta[2] = point->y;                  // [ebp-0x0C]
            f32 diff[3];
            VectorSubtract(target, diff, delta);  // 0x00410140 (ECX=target, EAX=diff)
            f32 dist = diff[0] * diff[0] + diff[2] * diff[2]; // [ebp-0x20]^2 + [ebp-0x18]^2
            // The two-step x87 keep test: best against 0, then dist against best.
            bool keep;
            if (best != best)                    // unordered -> second fcom
                keep = !(dist > best);           // test ah,0x41 path (inferred)
            else
                keep = true;                     // first path assigns whenever ordered
            if (keep) {
                best = dist;                     // [ebp-4] = dist
                if (outIndex != nullptr)         // [ebp+0x10]
                    *outIndex = bestIndex;
            }
        }
        ++bestIndex;                             // inc esi
        point = reinterpret_cast<LinePoint *>(reinterpret_cast<u8 *>(point) + 0x28);
    } while (bestIndex < count);                  // cmp esi,ebx / jl
    return bestIndex;
}
}
