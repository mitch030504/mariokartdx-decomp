#pragma once
// Float getter bridge (B12-render continuation 4).
#include <stdint.h>
namespace render {
// The owner sampled through +0x14; only the fields the bridge reads.
struct FloatTrackOwner {
    uint8_t pad00[0x14]; // +0x00
    void*   field14;    // +0x14 sampled object (vtable slot +4 called)
    uint8_t pad18[0x28]; // +0x18
    uint8_t byte40;     // +0x40 nonzero: the owner may be sampled
};
// Partial view of the object passed to 0x0088A2B0 in EAX.
struct FloatTrack {
    void*   vtable;     // +0x00
    uint8_t pad04[0x14]; // +0x04
    void*   field18;    // +0x18 int record: +0xC low, +0x10 width
    uint8_t pad1C[0x08]; // +0x1C
    void*   field24;    // +0x24 owner sampled for the float
    uint8_t pad28[0x14]; // +0x28
    float   float3C;    // +0x3C value sent through vtable +0x7C
    uint8_t byte40;     // +0x40 cached validity
    uint8_t byte41;     // +0x41 previous validity
};
bool FloatTrackUpdate(FloatTrack* self, float arg); // 0x0088A2B0
// In-batch helpers not yet reconstructed (tools/externals.tsv).
void float_track_emit_0088A3C0(float value); // 0x0088A3C0
void float_track_set_0088A370(float value);  // 0x0088A370
}
