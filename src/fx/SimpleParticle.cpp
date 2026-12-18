// SimpleParticle.cpp - fx batch B14-fx, group `SimpleParticle`.
// Reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md: every function
// carries its guest VA; reconstructed bodies are original-shaped C++,
// the rest are documented stubs so the whole group stays accounted for.
#include "mkdx/fx/SimpleParticle.h"
#include "mkdx/fx/guest/SimpleParticle.h"
namespace mkdx::fx {
using namespace guest;
// 0089D9D0 - vtable 0x00A166B4 slot 6: size and construct the simple-particle
// element array from the resource descriptor (+0x34), or a single element.
// The callee (0x89ECA0) receives this in EDI and the count as its only stack
// argument.
// @lift 0089D9D0
// @this ecx
// @class Bm3EmitterBaseSimpleparticle
// @branches 1
// @indirect 0
void SimpleParticle__init_element_buffer(Bm3EmitterBaseSimpleparticle *self, bool useResourceDesc)
{
    if (useResourceDesc)
        SimpleParticleElement__SimpleParticleElement(self->resource_desc, self);  // 0x34
    else
        SimpleParticleElement__SimpleParticleElement(1, self);
}
// 0089DA10 - element-table accessor: bounds-check one group index and return
// a pointer into the table. Element size here is 0x14 (5 dwords), unlike the
// mass-particle twin 0x89DAC0 (8 bytes).
// The table object at [ebp+8] is not identified further: only +0x10C (base),
// +0x110 (capacity) and +0x114 (stride) are proven by this body.
// @lift 0089DA10
// @this eax   (eax = [ebp+8]: the table object)
// @class SimpleParticleTable
// @branches 1
// @indirect 0
uint8_t *SimpleParticleTable__element(SimpleParticleTable *self, int32_t /*unused*/, int32_t index, int32_t /*unused2*/)
{
    const uint32_t offset = self->stride_114 + static_cast<uint32_t>(index) * 0x14;
    if (static_cast<int32_t>(offset) > static_cast<int32_t>(self->capacity_110))
        return nullptr;
    return reinterpret_cast<uint8_t *>(self->base_10C) + self->stride_114;
}
}
