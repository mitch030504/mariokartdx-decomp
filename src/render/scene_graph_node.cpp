// ---------------------------------------------------------------------------
// scene_graph_node.cpp - 0x00431BC0.
//
// Structure-first reconstruction of the segment builder: it validates the
// current sample index, chooses the previous/next samples, builds the
// difference vectors through 0x00410140 / 0x00412300 and the normal through
// 0x00849C90, then writes the packed result into the 0x240-byte context.
// The jump table at 0x431F00 (bytes at 0x431F08) is only partially decoded:
// the two lifted targets are 0x431CC4 and 0x431CF3.
// ---------------------------------------------------------------------------
#include "mkdx/render/scene_graph_manager.h"
#include "mkdx/render/scene_graph_lines.h"
namespace render {
// Out-of-group helpers (see tools/externals-fragment.tsv).
void MsgVector3NanDetect(const f32 *vector, s32 line, const char *module); // 0x00838840
void VectorSubtract(const f32 *src, f32 *out, const f32 *value);           // 0x00410140
void BlendVector3(f32 *out, const f32 *a, const f32 *b);                   // 0x0040F9C0
void *VectorTransform3(const f32 *a, f32 *out, const f32 *b);              // 0x00412300
void CrossProduct(f32 *out, const f32 *a, const f32 *b);                   // 0x00849C90
void SingleCall00837BC0(f32 *out, const f32 *value);                       // 0x00849D50
s32 GetEntryType(void *set);                                               // 0x004321B0
bool FindPointInRange(LineTableHolder *source, const f32 *context, f32 key,
                      s32 *outSample, s32 *inOutEntry);                     // 0x00431F10
// Read-only constants.
static const f32 kInitialKey = *reinterpret_cast<const f32 *>(0x00990F70);
static const f32 kSecondKey = *reinterpret_cast<const f32 *>(0x00992668);
// The per-segment set object ([ebp+8]).
struct SegmentSet {
    LineTable *table;                         // +0x00 (points base of the entry)
    u8 pad004[4];                             // +0x04
    s32 sampleIndex;                          // +0x08
    s32 pointIndex;                           // +0x0C (-1 when unset)
    u8 pad010[0x10];                          // +0x10
    f32 packed20[3];                          // +0x20
    u8 pad02C[0x0C];                          // +0x2C
    f32 packed2C[3];                          // +0x2C..+0x34 (written at the end)
    u8 pad038[0x18];                          // +0x38
    f32 packed50[3];                          // +0x50..+0x58 (written at the end)
};
// ---------------------------------------------------------------------------
// 0x00431BC0 - build one segment of the line manager.
// [ebp+8] set, [ebp+0xC] float3 position, [ebp+0x10] signed selector.
// @lift 00431BC0
// @this stack
// @branches 14
// @indirect 0
// @delegatedGlobals 0x431CC4 0x431CF3 0x431F00 0x431F08 0x990F70 0x992668 0x9A0140
// ---------------------------------------------------------------------------
void BuildSegment(SegmentSet *set, const f32 *position, s32 selector)
{
    MsgVector3NanDetect(position, 0x201, reinterpret_cast<const char *>(0x009A0140));

    // Validate the point index; two range queries fill or clear it.
    if (set->pointIndex == -1) {               // cmp dword ptr [edi], -1
        if (selector < 0)
            selector = set->sampleIndex;       // [ebx+8]
        s32 sample = selector;
        s32 entry = set->pointIndex;           // [ebx+0xC]
        if (FindPointInRange(reinterpret_cast<LineTableHolder *>(set), position,
                             kInitialKey, &sample, &entry)) { // 0x00431F10
            entry = -1;
        }
        set->pointIndex = entry;              // [edi] = eax
        if (entry < 0) {                      // cmp [edi],0 / jge
            s32 sample2 = selector;
            FindPointInRange(reinterpret_cast<LineTableHolder *>(set), position,
                             kSecondKey, &sample2, &entry); // 0x00431F10
        }
    }

    // Clamp the sample index against the entry count.
    s32 count = set->table->count;             // [[ebx+4]+0x2A8]
    if (count <= set->sampleIndex)            // jg
        set->sampleIndex = count - 1;

    s32 sampleIndex = set->sampleIndex;        // [ebx+8]
    s32 pointIndex = set->pointIndex;          // [edi]
    LineEntry *entry = &set->table->entries[sampleIndex]; // esi*0x44

    // Current sample.
    LinePoint *points = entry->points;
    f32 current[3];
    current[0] = points[pointIndex].x;         // [ebp-0x28]
    current[1] = points[pointIndex].y;         // [ebp-0x24]
    current[2] = points[pointIndex].z;         // [ebp-0x20]
    f32 previous[3] = {0.0f, 0.0f, 0.0f};       // [ebp-0x1C..-0x14]
    f32 next[3] = {0.0f, 0.0f, 0.0f};           // [ebp-0x34..-0x2C]

    if (pointIndex > 0) {                      // jle skip
        s32 kind = GetEntryType(set);           // 0x004321B0
        switch (kind) {
        case 0:                                // 0x431CC4
            previous[0] = points[pointIndex - 1].x;
            previous[1] = points[pointIndex - 1].y;
            previous[2] = points[pointIndex - 1].z;
            break;
        case 1:                                // 0x431CF3
            break;
        default:
            // Tail jump through the table at 0x431F00; not modelled.
            break;
        }
    }
    if (pointIndex < entry->count - 1) {        // cmp edi,ecx / jge
        next[0] = points[pointIndex + 1].x;      // [eax+edx+0x28]
        next[1] = points[pointIndex + 1].y;
        next[2] = points[pointIndex + 1].z;
    }

    // Difference vectors and blend: the lift builds (0,1,0) anchors and runs
    // two subtractions, a blend and the normal.
    f32 d0[3];
    f32 d1[3];
    VectorSubtract(previous, d0, current);      // 0x00410140 (ECX=prev, EAX=d0)
    VectorSubtract(current, d1, next);          // 0x00410140 (ECX=cur, EAX=d1)
    f32 t0[3];
    f32 t1[3];
    VectorTransform3(d0, t0, current);          // 0x00412300
    VectorTransform3(d1, t1, current);          // 0x00412300
    f32 blended[3];
    BlendVector3(blended, t0, t1);              // 0x0040F9C0
    f32 normal[3];
    CrossProduct(normal, blended, current);     // 0x00849C90
    f32 finalValue[3];
    SingleCall00837BC0(finalValue, normal);     // 0x00849D50

    MsgVector3NanDetect(finalValue, 0x240,
                        reinterpret_cast<const char *>(0x009A0140));
    CrossProduct(finalValue, d0, d1);           // 0x00849C90 (second use)
    VectorTransform3(previous, finalValue, next); // 0x00412300 (third use)

    // Final packing: the enabled block copies the source block into
    // +0x2C..+0x34 and the +0x50..+0x58 slots.
    if (g_sceneGraphEnabled != 0) {             // cmp [0xEAEE84],0
        set->packed2C[0] = previous[0];         // [esi] = [ebp-0x34]
        set->packed2C[1] = previous[1];
        set->packed2C[2] = previous[2];
        set->packed50[0] = next[0];
        set->packed50[1] = next[1];
        set->packed50[2] = next[2];
    }
}
}
