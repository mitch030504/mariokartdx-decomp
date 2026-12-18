// ---------------------------------------------------------------------------
// psh5.h - psh group (continuation pass cont-backend5-res): the projected
// quad setup 0x005EE6A0.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace psh {

// The source quad (arrives in EAX): four floats.
struct QuadSource
{
    f32 field00;                             // +0x00
    f32 field04;                             // +0x04
    f32 field08;                             // +0x08
    f32 field0C;                             // +0x0C
};

// The destination (arrives in ECX): eight dwords filled at +0x1E0..+0x1FC.
struct QuadDestination
{
    u8 pad000[0x1E0];                         // +0x000..+0x1E0
    u32 field1E0;                            // +0x1E0 copied from the EDX source
    u32 field1E4;                            // +0x1E4
    u32 field1E8;                            // +0x1E8
    u32 field1EC;                            // +0x1EC
    f32 field1F0;                            // +0x1F0 computed value
    f32 field1F4;                            // +0x1F4 its negation (0xA17868)
    f32 field1F8;                            // +0x1F8 zero
    f32 field1FC;                            // +0x1FC zero
};

extern double g_doubleNegOne;                  // 0x00A17868 -1.0

// 0x005EE6A0 - project one quad: the four source floats (EAX), the factor at
// [esp+0xC] and the four dwords of the EDX source are combined through a
// 19-instruction x87 chain; the result is stored at +0x1F0 (and negated at
// +0x1F4), the EDX dwords are copied to +0x1E0..+0x1EC, and +0x1F8/+0x1FC are
// zeroed. Original ABI: source in EAX, destination in ECX, factor at
// [esp+0xC] (ret 8).
void ProjectQuad(QuadSource *source, QuadDestination *dest, u32 quadWord0,
                 u32 quadWord1, u32 quadWord2, u32 quadWord3, f32 factor);

} // namespace psh
