// clEffectGodRayRendering.cpp - fx batch B14-fx, group `clEffectGodRayRendering`.
// Reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md: every function
// carries its guest VA; reconstructed bodies are original-shaped C++,
// the rest are documented stubs so the whole group stays accounted for.
#include "mkdx/fx/clEffectGodRayRendering.h"
#include "mkdx/fx/guest/clEffectGodRayRendering.h"
namespace mkdx::fx {
using namespace guest;
// 0041EC20 - clEffectGodRayRendering constructor (vtable 0x0099E71C).
// Original ABI: the base constructor 0x838B20 takes this in ECX; the field
// stores address it through EDX.
// @lift 0041EC20
// @this edx
// @class clEffectGodRayRendering
// @branches 0
// @indirect 0
void clEffectGodRayRendering__ctor(clEffectGodRayRendering *self)
{
    clEffectBase__ctor(self);                     // 0x838B20 (this in ecx)

    self->current_technique_index = 0;            // +0x10620
    self->field_10624 = 0;                        // +0x10624
    self->texture_base = nullptr;                 // +0x10628
    self->resource_texture = nullptr;             // +0x1062C
    self->add_mask = nullptr;                     // +0x10630
    self->center_pos = nullptr;                   // +0x10634
    self->tu = nullptr;                          // +0x10638
    self->tv = nullptr;                          // +0x1063C
    self->blur_power = nullptr;                   // +0x10640
    self->translate = nullptr;                    // +0x10644
    self->pinpoint_blur_move = nullptr;           // +0x10648
    self->texture = nullptr;                      // +0x1064C
    self->field_10650 = 0;                        // +0x10650 (byte)
    self->field_10654 = 0;                        // +0x10654

    self->vtable = reinterpret_cast<void *>(kVtableClEffectGodRayRendering); // +0x00

    self->position_z = 0.0f;                      // +0x10678
    self->position_y = 0.0f;                      // +0x10674
    self->position_x = 0.0f;                      // +0x10670
    self->field_10684 = 0;                        // +0x10684
    self->blur_power_scale = 1.0f;                // +0x1067C
    self->blur_power_value = *reinterpret_cast<const float *>(&g_A17DB0); // +0x10680

    self->layer_textures = nullptr;               // +0x10658
    self->field_1065C = nullptr;                  // +0x1065C
    self->field_10660 = nullptr;                  // +0x10660
    self->field_10664 = nullptr;                  // +0x10664
    self->render_target = nullptr;                // +0x10668
    self->field_1066C = nullptr;                  // +0x1066C
}
}
