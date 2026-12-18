// ---------------------------------------------------------------------------
// abnml_effect.h - the effect state object of 0x00648220 (group
// clAbnmlScreenCumber / specific open functions).
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace render {

// Selector-driven effect state (this in ESI after the ECX move).
struct AbnmlEffectState {
    u8 pad000[4];                            // +0x00
    s32 field04;                             // +0x04  selector
    u8 pad008[0x34];                         // +0x08
    s32 field3C;                             // +0x3C  mode written from the selector
    s32 field40;                             // +0x40  state written by the table
};

// The screen object passed on the stack.
struct AbnmlScreenObject {
    u8 pad000[0x348];                        // +0x00
    u8 byte348;                              // +0x348 enable
    u8 pad349[0x413];                         // +0x349..+0x75C
    u8 matrix75C[16 * 4];                     // +0x75C
};

void UpdateAbnmlEffect(AbnmlEffectState *self, AbnmlScreenObject *screen); // 0x00648220

} // namespace render
