#pragma once
// B12-render continuation 8: the demo-control fade block at 0x00EAF4BC and
// its per-frame updater 0x00405D90.
//
// 0x00EAF4BC is documented in docs/plans/re/race-flow.md as the "demo cancel
// block" (+0x1A = cancel demo) and in docs/plans/re/boot-sequence.md as the
// object whose +0x1A gates the GameDemo sequence.  The remaining fields are
// named by the role the updater gives them (LIKELY, not proven):
// +0x14 accumulates a per-frame delta, +0x10 is the period it is compared
// against, +0x0C is the resulting alpha, +0x19 inverts the alpha and +0x18 is
// a byte the updater clears when the inverted alpha reaches 0.
#include <stdint.h>
namespace render {
// The per-frame time record behind 0x00EC29BC; +4 is the frame delta in
// seconds (boot-sequence.md: "[0xEC29BC+4]" accumulates toward a 1200 s
// timeout).  Only +4 is read by this batch's bodies.
struct FrameTimeRecord {
    uint8_t pad00[0x04]; // +0x00
    float   delta;      // +0x04 frame delta in seconds
};
extern FrameTimeRecord* g_frameTime; // 0x00EC29BC
extern float g_fpThree;              // 0x0094677C shared 3.0f constant
// The 0x00EAF4BC object ("demo cancel block").
struct GameDemoControl {
    uint8_t pad00[0x0C];  // +0x00
    float   alpha;       // +0x0C resulting fade alpha
    float   period;      // +0x10 period the elapsed time is compared against
    float   elapsed;     // +0x14 accumulated time
    uint8_t flag18;      // +0x18 cleared at the end of an inverted fade
    uint8_t invert;      // +0x19 alpha is inverted (1 - alpha)
    uint8_t cancel;      // +0x1A cancel-demo flag: nonzero stops the update

    void UpdateFade();   // 0x00405D90
};
}
