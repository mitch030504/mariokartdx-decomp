// ---------------------------------------------------------------------------
// scene_graph_lines_project.cpp - 0x00431990 (ProjectSampleRange).
//
// Structure-first: the lift's block order, offsets and call sequence are kept.
// The sample walk clamps an index into the entry array and keeps the smallest
// squared distance; the two variants (2- vs 3-component sum) are the lift's
// own branch on the sign of one argument.
// ---------------------------------------------------------------------------
#include "mkdx/render/scene_graph_lines.h"
namespace render {
// Out-of-group helpers (see tools/externals-fragment.tsv).
void VectorSubtract(const f32 *src, f32 *out, const f32 *value); // 0x00410140
void MsgVector3NanDetect(const f32 *vector, s32 line, const char *module); // 0x00838840
using AssertReportFn = void (*)(s32 line, const char *module, const char *format, void *buffer);
using AssertFailFn = void (*)(s32 line, const char *module, s32 flags, void *buffer);
static AssertReportFn const kAssertReport = reinterpret_cast<AssertReportFn>(0x009434CC);
static AssertFailFn const kAssertFail = reinterpret_cast<AssertFailFn>(0x00943658);
static const char *const kAssertModule = reinterpret_cast<const char *>(0x009A0140);
static const char *const kAssertFormat = reinterpret_cast<const char *>(0x00A102E0);
// Read-only constant used as the initial best distance.
static const f32 kBestInitial = *reinterpret_cast<const f32 *>(0x00A1794C);
// ---------------------------------------------------------------------------
// 0x00431990 - project a sample range onto the line and keep the nearest
// sample. ECX is the entry index, [ebp+8] the source, [ebp+0xC] a float3
// context, [ebp+0x10]/[ebp+0x14] a range and [ebp+0x18] the end override.
// Returns the best sample index (or -1).
// @lift 00431990
// @this stack
// @branches 15
// @indirect 2
// @delegatedGlobals 0x9434CC 0x943658 0x9A0140 0xA102E0 0xA1031C 0xA1794C 0xA57ABC
// ---------------------------------------------------------------------------
u32 ProjectSampleRange(LineRangeSource *source, const f32 *context, s32 rangeArg,
                       s32 rangeStart, s32 *rangeEnd, s32 entryIndex)
{
    MsgVector3NanDetect(context, 0x12F, kAssertModule); // 0x00838840, line 0x12F

    f32 best = kBestInitial;                      // [ebp-0x41C] = [0xA1794C]
    LineEntry *entry = &source->entries[entryIndex]; // source+4 + index*0x44
    s32 bestIndex = -1;                          // [ebp-0x420]
    u8 twoComponent = 0;                          // [ebp-0x406]
    u8 clampLow = 1;                              // [ebp-0x405]

    s32 begin;
    s32 end;
    if (rangeArg < 0) {                           // js after test edx,edx
        end = entry->count;                       // [ebx+4]
        begin = 0;
        *rangeEnd = end;                          // [ebp+0x18]
    } else {
        begin = rangeStart;                       // [ebp+0x14]
        twoComponent = 1;
        end = *rangeEnd;                          // [ebp+0x18]
    }
    s32 index = begin;                            // [ebp-0x418]
    if (index >= end)                             // jge
        return bestIndex;

    s32 walk = rangeArg + begin;                  // edi = edx + ecx
    do {
        s32 sample = index;
        if (rangeArg >= 0) {
            sample = walk;
            if (walk < 0) {
                sample = entry->count + walk;       // [ebx+4] + edi
                clampLow = 0;                     // [ebp-0x405] = 0
            } else if (walk >= entry->count) {      // cmp edi, [ebx+4] / jl
                clampLow = 0;
            } else {
                sample = walk - entry->count;
                clampLow = 0;
            }
        }

        LinePoint *point = &entry->points[sample]; // [ebx] + sample*0x28
        f32 samplePos[3];
        samplePos[0] = point->x;                   // [ebp-0x414]
        samplePos[1] = point->y;                   // [ebp-0x40C]
        samplePos[2] = point->z;                   // [ebp-0x410]

        // NaN assert of the three components (fucompp self-compare per
        // component, lines 0x15B of the module).
        if (samplePos[0] != samplePos[0] || samplePos[1] != samplePos[1] ||
            samplePos[2] != samplePos[2]) {
            kAssertReport(0x15B, kAssertModule, kAssertFormat, nullptr);
            kAssertFail(0x41000, reinterpret_cast<const char *>(0x00A1031C), 0, nullptr);
        }

        f32 diff[3];
        VectorSubtract(context, diff, samplePos); // 0x00410140 (ECX=context)
        f32 sum;
        if (twoComponent)
            sum = diff[2] * diff[2] + diff[0] * diff[0];     // lift branch A
        else
            sum = diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2]; // branch B

        // Keep the smaller distance (fcomp; test ah,1; the equal case stores).
        if (sum < best) {                         // INFERRED from fcomp/fnstsw
            best = sum;                           // [ebp-0x41C]
            bestIndex = sample;                   // [ebp-0x420]
        }
        ++index;                                  // [ebp-0x418]
        ++walk;                                   // edi
    } while (index < end);                        // cmp eax,[ebp+0x18] / jl

    // Final clamp: with a positive range argument, a still-set clamp flag and
    // the argument beyond the best index, use rangeArg-1.
    if (rangeArg > 0 && clampLow != 0 && rangeArg > bestIndex)
        bestIndex = rangeArg - 1;
    return static_cast<u32>(bestIndex);
}
}
