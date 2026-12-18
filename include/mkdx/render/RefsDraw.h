#pragma once
// Shared-reference assignment and draw-batch flush (B12-render continuation).
#include <stdint.h>
namespace render {
// Reference-count block behind a shared pointer. +0 is the virtual release
// slot, +4 the strong count compared with 0 and -1 by the assignment.
struct RefCountBlock {
    void*    vtable; // +0x00
    uint32_t uses;   // +0x04
    uint32_t weaks;  // +0x08
};
// Owner object initialised by InitSharedRef (0x0074D110): a raw count at +4,
// a shared reference at +8 and a slot cleared at +0x4C.
struct SharedOwner {
    void*         field4;   // +0x04
    void*         field8;   // +0x08
    uint8_t       pad0C[0x40]; // +0x0C
    void*         field4C;  // +0x4C
};
// One queued draw entry walked by FlushDrawBatch (0x00847950).
struct DrawBatchEntry {
    uint8_t  pad00[0x0C]; // +0x00
    DrawBatchEntry* next; // +0x0C
    void*    field10;    // +0x10 owner whose +0x18 byte gates the draw
    void (*draw)(void);  // +0x14 callback
    uint32_t flags18;    // +0x18 low two bits are the filter flags
};
// The first argument of FlushDrawBatch (the object at 0x00EAF4B4).
struct DrawBatchList {
    void*            field0;  // +0x00
    DrawBatchEntry** entries; // +0x04 0x20-slot array, type*0x80 + slot*8
    uint8_t          busy;    // +0x08 when non-zero the flush is skipped
};
// Defined in render_refs_draw.cpp.
void FlushDrawBatch(DrawBatchList* list, uint32_t type);
// Global draw flag byte; bit 0 selects the alternate object pointer in the
// sprite players, bits 0/1 filter the draw-batch entries.
extern uint8_t g_spriteFlagByte; // 0x00EAF4C8
}
