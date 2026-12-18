// Particle.cpp - fx batch B14-fx, group `Particle`.
// Reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md: every function
// carries its guest VA; reconstructed bodies are original-shaped C++,
// the rest are documented stubs so the whole group stays accounted for.
#include "mkdx/fx/Particle.h"
#include "mkdx/fx/guest/Particle.h"
namespace mkdx::fx {
using namespace guest;
// 0089D940 - vtable 0x00A16644 slot 6: size and construct the particle
// element array. With a true flag the emitter's configured particle count is
// used, otherwise a single element. The callee (0x89EA70) receives this in
// EDI and the count as its only stack argument.
// @lift 0089D940
// @this ecx
// @class Bm3EmitterParticleBase
// @branches 1
// @indirect 0
void Particle__init_element_buffer(Bm3EmitterParticleBase *self, bool useConfiguredCount)
{
    if (useConfiguredCount)
        ParticleElement__ParticleElement(self->particle_count, self);  // 0x38
    else
        ParticleElement__ParticleElement(1, self);
}
}
