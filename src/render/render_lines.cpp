// B12-render continuation, render group: line/point ring flush.
#include <cstdint>
#include <cstring>
#include "mkdx/render/RenderLines.h"
namespace render {
// Reconstructed by the cont-backend pass (0x008982D0): copy a 3-dword range.
void RangeCopy(uint32_t* out, const void* src);
// Out-of-batch edge (tools/externals.tsv).
void DrawLineEntry(LineItem* item, void* a, void* b, void* c); // 0x00848400
void DrawLineStrip(LineStripRing* ring, float width, void* sub); // 0x008487A0
// @lift 00848DE0
// @this edi   (the object is copied from EAX at entry)
// @class render::LineRing
// @extra 0xAC (the range source is reached through LEA only)
// @branches 7
// @indirect 0
// @cc thiscall 0
//
// Drain the line/point ring: while countBC is non-zero, copy the range
// descriptor (data, 0, readIndex) out of +0xAC, take its first entry, clamp the
// read index against entry+8, fetch the item from entry->base4[index] and draw
// it. Then advance the read index modulo capacity and decrement the count.
void FlushLineRing(LineRing* self)
{
    while (self->countBC != 0) {                          // 0x00848DED
        uint32_t range[3];
        RangeCopy(range, &self->dataAC);                  // 0x00848E09
        LineRingEntry* entry = range[0]
            ? *reinterpret_cast<LineRingEntry**>(range[0]) : nullptr; // 0x00848E0E..18
        uint32_t index = range[2];                         // 0x00848E1A
        if (entry->field8 <= index)                        // 0x00848E20
            index -= entry->field8;                        // 0x00848E24
        LineItem* item = reinterpret_cast<LineItem**>(entry->base4)[index]; // 0x00848E29
        DrawLineEntry(item, &item->field0C, &item->field18, &item->field28); // 0x00848E39
        uint32_t remaining = self->countBC;                // 0x00848E3E
        if (remaining != 0) {
            ++self->readIndexB8;                          // 0x00848E48
            if (self->readIndexB8 >= self->capacityB4)     // 0x00848E5A
                self->readIndexB8 = 0;                    // 0x00848E5C
            --remaining;                                  // 0x00848E62
            self->countBC = remaining;                    // 0x00848E63
            if (remaining == 0)                           // 0x00848E6B
                self->readIndexB8 = 0;                    // 0x00848E6D
        }
    }
}
// @lift 00848E90
// @this ebx
// @class render::LineStripRing
// @extra 0xC4 (the range source is reached through LEA only)
// @branches 7
// @indirect 0
// @cc cdecl 1 (ring at [ebp+8], ret 4)
//
// Same ring drain as FlushLineRing, for strip entries: copy the range
// descriptor from +0xC4, locate the item, copy its first 0x40 bytes to the
// stack, then draw it with the width at item+0x40 and the sub-object at
// item+0x44. Advance the read index modulo capacity and decrement the count.
void FlushLineStripRing(LineStripRing* self)
{
    while (self->countD4 != 0) {                          // 0x00848E9A
        uint32_t range[3];
        RangeCopy(range, &self->rangeC4);                  // 0x00848EB2
        LineRingEntry* entry = range[0]
            ? *reinterpret_cast<LineRingEntry**>(range[0]) : nullptr; // 0x00848EB7..BD
        uint32_t index = range[2];                         // 0x00848EBF
        if (entry->field8 <= index)                        // 0x00848EC7
            index -= entry->field8;                        // 0x00848EC9
        LineItem* item = reinterpret_cast<LineItem**>(entry->base4)[index]; // 0x00848ECE
        uint32_t copy[0x10];
        memcpy(copy, item, sizeof(copy));                  // 0x00848EDD rep movsd
        DrawLineStrip(self, item->field40, &item->field44); // 0x00848EED
        uint32_t remaining = self->countD4;                // 0x00848EF2
        if (remaining != 0) {
            ++self->readIndexD0;                          // 0x00848EFE
            if (self->readIndexD0 >= self->capacityCC)     // 0x00848F10
                self->readIndexD0 = 0;                    // 0x00848F12
            --remaining;                                  // 0x00848F18
            self->countD4 = remaining;                    // 0x00848F19
            if (remaining == 0)                           // 0x00848F21
                self->readIndexD0 = 0;                    // 0x00848F23
        }
    }
}
}
