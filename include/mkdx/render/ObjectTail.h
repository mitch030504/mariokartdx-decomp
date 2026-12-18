#pragma once
// Object tail ring and the draw-entry consumer (B12-render continuation 4).
#include <stdint.h>
namespace render {
// One queued draw entry: the 0x40-byte block copied to the stack, plus the two
// bytes selecting the emit path.
struct RenderListEntry {
    uint8_t pad00[0x50]; // +0x00
    uint8_t byte50;     // +0x50 argument of the emit helper
    uint8_t byte51;     // +0x51 nonzero: owner-flagged emit path
};
// The 16-dword block passed by value to 0x008485E0 (a copy of the entry head).
struct DrawItemBlock {
    uint32_t words[0x10];
};
// Partial view of the ring owner consumed by 0x00848C50. The +0x94 range
// descriptor spans 0x94..0xA4 (RangeCopy reads its words 0 and 3), so
// capacity/read index double as descriptor words 2 and 3.
struct ObjectTailRing {
    uint8_t pad00[0x90]; // +0x00
    void*   field90;    // +0x90 owner whose +0x234 busy flag is toggled
    void*   field94;    // +0x94 range descriptor owner
    uint32_t field98;   // +0x98
    uint32_t capacity;  // +0x9C ring capacity
    uint32_t readIndex; // +0xA0 read index, wraps modulo capacity
    uint32_t count;     // +0xA4 pending entries
};
// Reconstructed by earlier passes (MAPPING.tsv).
void RangeCopy(uint32_t* out, const uint8_t* src); // 0x008982D0
// In-batch helper not yet reconstructed (tools/externals.tsv).
void render_helper_008485E0(void* self, void* owner, uint32_t arg,
                            DrawItemBlock block); // 0x008485E0
void ObjectTailConsumer(ObjectTailRing* ring); // 0x00848C50
}
