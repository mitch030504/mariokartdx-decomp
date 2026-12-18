// ParticleElement.h - fx batch B14-fx continuation (cont-particles), group `ParticleElement`.
#pragma once

#include "types.h"

namespace mkdx::fx {

// LIKELY view of the owner object of 0x0089EA70: only the offsets the lift
// proves are modelled (shared dword, element block, per-count stride).
struct ParticleElementOwner {
    uint8_t _reserved_00[0x8];   // +0x0..0x8
    void *shared_08;           // +0x8  first dword copied into every element
    uint8_t _reserved_0C[0x64];  // +0xC..0x70
    void *elements_70;         // +0x70 element block
    uint32_t stride_74;       // +0x74 count * 0x2C
};

bool ParticleElement__ctor(ParticleElementOwner *self, uint32_t count);  // 0089EA70

} // namespace mkdx::fx
