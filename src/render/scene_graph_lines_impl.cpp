// ---------------------------------------------------------------------------
// scene_graph_lines_impl.cpp - the larger line-sampling bodies.
//
// Structure-first: the lift's block order, field offsets and call sequence are
// kept; the assert machinery is folded into named helpers. Where the x87 flag
// sequence does not decide the source predicate the comment says INFERRED.
// ---------------------------------------------------------------------------
#include "mkdx/render/scene_graph_lines.h"
namespace render {
// Debug-assert machinery reached indirectly by the lifts (not modelled as
// globals: the import slots are shared with functions outside this slice).
using AssertReportFn = void (*)(s32 line, const char *module, const char *format, void *buffer);
using AssertFailFn = void (*)(s32 line, const char *module, s32 flags, void *buffer);
static AssertReportFn const kAssertReport = reinterpret_cast<AssertReportFn>(0x009434CC);
static AssertFailFn const kAssertFail = reinterpret_cast<AssertFailFn>(0x00943658);
static const char *const kAssertModule = reinterpret_cast<const char *>(0x009A0140);
static const char *const kAssertFormat = reinterpret_cast<const char *>(0x00A102E0);
// Out-of-group helpers (see tools/externals-fragment.tsv).
void MsgVector3NanDetect(const f32 *vector, s32 line, const char *module); // 0x00838840
void MsgFloatNanDetect(f32 value, s32 line, const char *module);          // 0x008388D0
// ---------------------------------------------------------------------------
// 0x004324F0 - position at a distance along a polyline entry.
//
// Walks the entry's 0x28-byte samples accumulating their +0x20 weights until
// the accumulated length reaches distance*entryLength, then linearly
// interpolates between the previous and the current sample. A zero table
// entry count or a null entry writes the origin and returns it.
//
// Every `check...` block below mirrors an x87 self-compare + assert pair of
// the lift; their exact predicate is INFERRED (the lift only shows
// fucompp/fnstsw/test ah,0x44).
// @lift 004324F0
// @this esi
// @class LineEntry
// @branches 22
// @indirect 20
// @extra 0x0
// @delegatedGlobals 0x9434CC 0x943658 0x9A0140 0xA102E0 0xA10334 0xA10348 0xA10374 0xA18060 0xA57ABC
// ---------------------------------------------------------------------------
f32 *SampleLineEntryAt(LinePointList *out, LineEntry *entry, f32 distance,
                       LineTable *table)
{
    if (table->count == 0) {                       // cmp dword ptr [eax+4], 0
        out->points->x = 0.0f;                     // [edi]
        out->points->y = 0.0f;                     // [edi+4]
        out->points->z = 0.0f;                     // [edi+8]
        return &out->points->x;
    }
    if (entry == nullptr) {                       // test esi,esi
        out->points->x = 0.0f;
        out->points->y = 0.0f;
        out->points->z = 0.0f;
        return &out->points->x;
    }

    // Divisor normalisation: distance 0 becomes 1 (the unordered branch keeps
    // the original value). INFERRED from fcom/fld1/fstp and the store back.
    f32 divisor = distance;
    if (divisor == 0.0f)
        divisor = 1.0f;

    MsgFloatNanDetect(entry->length, 0x416, kAssertModule); // +0x08, 0x008388D0
    f32 target = divisor * entry->length;          // [ebp-0x424]

    LinePoint *point = entry->points;              // +0x00
    s32 index = 0;                                // [ebp-0x418]
    f32 accumulated = 0.0f;                        // [ebp-0x410]
    if (entry->count > 0) {                        // +0x04, jle
        do {
            // assert point->w is a number (0x9434CC pair, line 0x422)
            f32 weight = point->w;                // +0x20
            if (weight != weight) {
                kAssertReport(0x422, kAssertModule, kAssertFormat, nullptr);
                kAssertFail(0x41000, reinterpret_cast<const char *>(0x00A10334), 0, nullptr);
            }
            accumulated += point->w;              // fadd [ecx-0x28] after the step
            if (!(accumulated < target))          // fcomp; test ah,1; je found
                break;
            ++index;                              // [ebp-0x418]
            ++point;
        } while (index < entry->count);           // cmp eax,ebx / jl
    }

    if (index >= entry->count) {                   // fell out of the loop
        // Copy the last sample (index count-1) after its NaN assert.
        LinePoint *last = &entry->points[entry->count - 1];
        MsgVector3NanDetect(&last->x, 0x441, kAssertModule); // 0x00838840
        out->points->x = last->x;
        out->points->y = last->y;
        out->points->z = last->z;
        return &out->points->x;
    }

    // --- interpolation block (asserts kept as checks) -----------------------
    f32 fraction = 0.0f;                          // [ebp-0x414]
    f32 segmentLength = entry->length;             // [ebx+8]
    if (segmentLength != segmentLength)           // fucompp self / test ah,0x44
        kAssertReport(0x426, kAssertModule, kAssertFormat, nullptr),
        kAssertFail(0x41000, reinterpret_cast<const char *>(0x00A10334), 0, nullptr);
    if (segmentLength == 0.0f)                     // fcomp [ebx+8]; test ah,1
        kAssertReport(0x427, kAssertModule, kAssertFormat, nullptr),
        kAssertFail(0x41000, reinterpret_cast<const char *>(0x00A10374), 0, nullptr);
    if (accumulated != accumulated)               // NaN accumulated
        kAssertReport(0x428, kAssertModule, kAssertFormat, nullptr),
        kAssertFail(0x41000, reinterpret_cast<const char *>(0x00A10334), 0, nullptr);
    if (point->w != point->w)                      // [ecx+0x20] NaN
        kAssertReport(0x429, kAssertModule, kAssertFormat, nullptr),
        kAssertFail(0x41000, reinterpret_cast<const char *>(0x00A10334), 0, nullptr);
    if (target != target)                          // [ebp-0x424] NaN
        kAssertReport(0x42A, kAssertModule, kAssertFormat, nullptr),
        kAssertFail(0x41000, reinterpret_cast<const char *>(0x00A10334), 0, nullptr);

    // fraction = accumulated / segmentLength (with the 1.0 fallback the lift
    // builds when segmentLength is NaN). INFERRED.
    f32 inverseLength = (segmentLength == segmentLength) ? segmentLength : 1.0f;
    fraction = accumulated / inverseLength;       // [ebp-0x418]

    // The lift's clamp: compare fraction with 1, then with 0, and keep the
    // in-range value. INFERRED from fcom/fchs/fdivrp.
    if (fraction > 1.0f)
        fraction = 1.0f;
    if (fraction < 0.0f)
        fraction = 0.0f;

    // Linear interpolation prev -> current, component by component:
    //   out = prev + (cur - prev) * fraction
    LinePoint *cur = point;
    LinePoint *prev = &entry->points[index - 1];
    f32 x = (cur->x - prev->x) * fraction + prev->x; // [ebp-0x420]
    f32 y = (cur->y - prev->y) * fraction + prev->y; // [ebp-0x418]
    f32 z = (cur->z - prev->z) * fraction + prev->z; // [ebp-0x41C]
    out->points->x = x;                           // [eax]
    out->points->y = y;                           // [eax+4]
    out->points->z = z;                           // [eax+8]
    return &out->points->x;
}
}
