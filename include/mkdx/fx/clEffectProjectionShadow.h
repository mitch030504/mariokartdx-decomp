// clEffectProjectionShadow.h - fx batch B14-fx continuation (cont-particles),
// group `clEffectProjectionShadow`.
#pragma once
#include "types.h"
namespace mkdx::fx {
void clEffectProjectionShadow__set_param_10630(clEffectProjectionShadow *self, const uint32_t *arg);  // 00421450
// LIKELY: the block initialised by 0x00406070. Its class is not established -
// it is not the clEffectProjectionShadow object itself (whose fields start at
// +0x10620); only the written offsets 0x00..0x11C are proven, so the block is
// modelled as raw storage and each store is written at its measured offset.
struct ProjectionShadowParamBlock {
    uint8_t raw[0x120];  // +0x0..0x120
};
// LIKELY: the block initialised by 0x0041FA80 (offsets 0x00..0x3BF written).
struct LensFlareParamBlock {
    uint8_t raw[0x3C0];  // +0x0..0x3C0
};
void ProjectionShadowParamBlock__init_00406070(ProjectionShadowParamBlock *self);  // 00406070
void LensFlareParamBlock__init_0041FA80(LensFlareParamBlock *self);  // 0041FA80
}
