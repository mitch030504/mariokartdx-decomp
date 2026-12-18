// MassParticleElement.cpp - fx batch B14-fx, group `MassParticleElement`.
// Reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md: every function
// carries its guest VA; reconstructed bodies are original-shaped C++,
// the rest are documented stubs so the whole group stays accounted for.
#include "mkdx/fx/MassParticleElement.h"
#include "mkdx/fx/guest/MassParticleElement.h"
namespace mkdx::fx {
using namespace guest;
// 0089C5F0 - Bm3MassParticleElement constructor. Original ABI: the object is
// in EAX and the owning resource in EDX (no stack argument), written here as
// a normal constructor with an explicit owner parameter.
// @lift 0089C5F0
// @this eax
// @class Bm3MassParticleElement
// @branches 0
// @indirect 0
void Bm3MassParticleElement__ctor(Bm3MassParticleElement *self, void *resource)
{
    self->vtable = reinterpret_cast<void *>(kVtableBm3MassParticleElement);  // +0x00
    self->element_kind = 3;                 // +0x18
    self->scale = 0.0f;                     // +0x24
    self->resource = resource;              // +0x28
    self->field_04 = 0;                     // +0x04..+0x14
    self->field_08 = 0;
    self->field_0c = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_1c = 0;                     // +0x1C, +0x20
    self->field_20 = 0;
    self->reserved_7c = 0;                  // +0x7C, +0x80
    self->reserved_80 = 0;

    for (int i = 0; i < 0x10; ++i)          // +0x88: 4x4 identity
        self->transform[i] = (i % 5 == 0) ? 1.0f : 0.0f;
    for (int q = 0; q < 4; ++q) {           // (0,0,0,1) quaternions + zero vec4
        self->rotation[q] = (q == 3) ? 1.0f : 0.0f;    // +0xC8
        self->position[q] = 0.0f;                      // +0xD8
        self->quat_114[q] = (q == 3) ? 1.0f : 0.0f;    // +0x114
        self->quat_128[q] = (q == 3) ? 1.0f : 0.0f;    // +0x128
        self->quat_16c[q] = (q == 3) ? 1.0f : 0.0f;    // +0x16C
        self->quat_17c[q] = (q == 3) ? 1.0f : 0.0f;    // +0x17C
    }
}
// 0089C730 - vtable 0x00A1656C slot 2: read one float from the owning
// resource (+0x4C).
// @lift 0089C730
// @this ecx
// @class Bm3MassParticleElement
// @branches 0
// @indirect 0
// @extra 0x4C (field of the resource object, not of this class)
float Bm3MassParticleElement__get_resource_float(Bm3MassParticleElement *self)
{
    // 0x89C730: eax = [ecx+0x28]; fld [eax+0x4C]
    const uint8_t *resource = reinterpret_cast<const uint8_t *>(self->resource);
    return *reinterpret_cast<const float *>(resource + 0x4C);
}
}
