// clEffectNamCam.cpp - fx batch B14-fx, group `clEffectNamCam`.
// Reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md: every function
// carries its guest VA; reconstructed bodies are original-shaped C++,
// the rest are documented stubs so the whole group stays accounted for.
#include "mkdx/fx/clEffectNamCam.h"
#include "mkdx/fx/guest/clEffectNamCam.h"
namespace mkdx::fx {
using namespace guest;
// 0041F7A0 - clEffectNamCam constructor (vtable 0x0099E834).
// Original ABI: the base constructor 0x838B20 takes this in ECX; the field
// stores below address it through EDX.
// @lift 0041F7A0
// @this edx
// @class clEffectNamCam
// @branches 0
// @indirect 0
void clEffectNamCam__ctor(clEffectNamCam *self)
{
    clEffectBase__ctor(self);                     // 0x838B20 (this in ecx)
    self->texture_transform = nullptr;            // +0x10620
    self->texture_diffuse = nullptr;              // +0x10624
    self->frame_tex = nullptr;                    // +0x10628
    self->outline = nullptr;                      // +0x1062C
    self->draw_uv = nullptr;                      // +0x10630
    self->volume = nullptr;                       // +0x10634
    self->tex_size = nullptr;                     // +0x10638
    self->reserved_param_handle = nullptr;        // +0x1063C
    self->texture_count = 0;                      // +0x10640
    self->vtable = reinterpret_cast<void *>(kVtableClEffectNamCam);  // +0x00
}
// 0041FA00 - clEffectNamCam destructor body (vtable 0x0099E834 slot 0).
// The lifted body is empty (frame setup, `ret 4`): the vtable re-install and
// the base-class teardown are done by the compiler-generated pieces around
// this body, so nothing is reconstructed here.
// @lift 0041FA00
// @this ecx
// @class clEffectNamCam
// @branches 0
// @indirect 0
void clEffectNamCam__dtor(clEffectNamCam *)
{
}
}
