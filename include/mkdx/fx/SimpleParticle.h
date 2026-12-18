// SimpleParticle.h - fx batch B14-fx, group `SimpleParticle`
// Layout of the group's guest classes: see types.h (generated from the
// full-1141 corpus). Reconstructed functions are declared here.
#pragma once

#include "types.h"

namespace mkdx::fx {


// LIKELY view of the element-table object used by 0x0089DA10. Only the three
// dwords at +0x10C/+0x110/+0x114 are proven (base, capacity, stride); the
// real class is not established.
struct SimpleParticleTable {
    uint8_t _reserved_00[0x10C];  // +0x00..0x10C
    void *base_10C;              // +0x10C LIKELY table base
    uint32_t capacity_110;       // +0x110 LIKELY capacity bound
    uint32_t stride_114;         // +0x114 LIKELY per-element stride
};
void SimpleParticle__init_element_buffer(Bm3EmitterBaseSimpleparticle *self, bool useResourceDesc);  // 0089D9D0
uint8_t *SimpleParticleTable__element(SimpleParticleTable *self, int32_t /*unused*/, int32_t index, int32_t /*unused2*/);  // 0089DA10

} // namespace mkdx::fx
