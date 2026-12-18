// SimpleParticleElement.h - fx batch B14-fx continuation (cont-particles),
// group `SimpleParticleElement`.
#pragma once

#include "types.h"

namespace mkdx::fx {

// LIKELY view of the owner object of 0x0089ECA0: only the offsets the lift
// proves are modelled.
struct SimpleParticleElementOwner {
    uint8_t _reserved_00[0x8];   // +0x0..0x8
    void *shared_08;           // +0x8  first dword copied into every element
    uint8_t _reserved_0C[0x60];  // +0xC..0x6C
    void *elements_6C;         // +0x6C element block
    uint32_t stride_70;       // +0x70 count * 0x2C
};

bool SimpleParticleElement__ctor(SimpleParticleElementOwner *self, uint32_t count);  // 0089ECA0

} // namespace mkdx::fx
