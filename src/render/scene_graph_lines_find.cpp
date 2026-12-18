// ---------------------------------------------------------------------------
// scene_graph_lines_find.cpp - 0x00431F10.
//
// Structure-first: the lift's nested loops (entry 0x44 stride, sample 0x28
// stride), its clamps and its FPU comparisons are kept in order. The exact
// keep-test predicate is INFERRED from the fcom/fnstsw/test sequence.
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
static const f32 kBestInitial = *reinterpret_cast<const f32 *>(0x00A17D70);
// ---------------------------------------------------------------------------
// 0x00431F10 - find the sample closest to `context` for one entry index.
// Writes the sample index through outSample and the entry index back through
// inOutEntry (ECX). Returns whether anything was found (AL).
//
// The lift's outer "loop" compares the cursor with a stack copy of its own
// start value, so it runs at most once; it is kept as a do/while with the
// same comparison rather than folded to an if.
// @lift 00431F10
// @this stack
// @branches 20
// @indirect 2
// @delegatedGlobals 0x9434CC 0x943658 0x9A0140 0xA102E0 0xA1031C 0xA17D70 0xA57ABC
// ---------------------------------------------------------------------------
bool FindPointInRange(LineTableHolder *source, const f32 *context, f32 key,
                      s32 *outSample, s32 *inOutEntry)
{
    MsgVector3NanDetect(context, 0x262, kAssertModule); // 0x00838840

    u8 found = 0;                                // [ebp-0x405]
    s32 startEntry = (inOutEntry != nullptr) ? *inOutEntry : 0; // [ebp-0x410]
    f32 best = kBestInitial;                      // [ebp-0x418] = [0xA17D70]
    if (outSample != nullptr)                     // [ebp-0x42C]
        *outSample = 0;
    if (inOutEntry != nullptr)                    // [ebp-0x440]
        *inOutEntry = startEntry;

    s32 bound = startEntry;                      // [ebp-0x40C]
    if (bound > startEntry)                      // jg 0x43218F (never taken)
        return found != 0;
    do {
        LineTable *table = source->table;        // [[ebp-0x414]+4]
        s32 count = table->count;                // +0x2A8
        s32 clamped;
        if (bound < 0)                          // js
            clamped = 0;
        else if (bound < count)                 // jl
            clamped = bound;
        else
            clamped = count - 1;                // lea eax,[edx-1]
        LineEntry *entry = &table->entries[clamped]; // table + clamped*0x44
        if (entry != nullptr) {                 // test edi,edi
            s32 sampleCount = entry->count;     // [edi+4] -> [ebp-0x43C]
            s32 sampleIndex = 0;                // ebx
            if (sampleCount > 0) {              // jle
                LinePoint *point = entry->points;
                do {
                    // Radius-band test: |point->z - context[1]| must equal key.
                    f32 dz = point->z - context[1]; // fsub [ecx+4]
                    if (dz < 0.0f)              // fchs (INFERRED)
                        dz = -dz;
                    if (dz == key) {            // fcomp; test ah,0x41; je
                        // NaN assert of the sample (line 0x291).
                        if (point->x != point->x || point->y != point->y ||
                            point->z != point->z) {
                            kAssertReport(0x291, kAssertModule, kAssertFormat, nullptr);
                            kAssertFail(0x41000, reinterpret_cast<const char *>(0x00A1031C),
                                        0, nullptr);
                        }
                        f32 diff[3];
                        VectorSubtract(context, diff,
                                       reinterpret_cast<const f32 *>(point)); // 0x00410140
                        f32 sum = diff[0] * diff[0] + diff[1] * diff[1] +
                                  diff[2] * diff[2];
                        // Keep test: the lift compares 0 with the running
                        // best, then sum with best. INFERRED.
                        if (sum < best || best != best) {
                            best = sum;         // [ebp-0x418]
                            if (outSample != nullptr)
                                *outSample = sampleIndex;
                            if (inOutEntry != nullptr)
                                *inOutEntry = bound;
                            found = 1;          // [ebp-0x405]
                        }
                    }
                    ++sampleIndex;              // inc ebx
                    point = reinterpret_cast<LinePoint *>(
                        reinterpret_cast<u8 *>(point) + 0x28);
                } while (sampleIndex < sampleCount); // cmp ebx,[ebp-0x43C] / jl
            }
        }
        ++bound;                                // inc [ebp-0x40C]
    } while (bound <= startEntry);               // cmp esi,[ebp-0x410] / jle
    return found != 0;
}
}
