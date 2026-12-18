// clShadowCube.h - fx batch B14-fx, group `clShadowCube`
// Layout of the group's guest classes: see types.h (generated from the
// full-1141 corpus). Reconstructed functions are declared here.
#pragma once

#include "types.h"

namespace mkdx::fx {


// LIKELY: the object 0x007BD0A0 reads. Only +0x3D4 (active byte) and +0x3D8
// (row index) are proven; it owns an array of 0x2C-byte rows at +0.
struct ShadowCornerSource {
    uint8_t _reserved_00[0x3D4];  // +0x00..0x3D4 (0x2C-byte rows)
    uint8_t active_3D4;          // +0x3D4 LIKELY
    uint32_t index_3D8;          // +0x3D8 LIKELY row index
};
void clShadowCube__publish_params();  // 0068FF20
void clShadowCube__apply(clShadowCube *self, float blend);  // 0068FF90
void ShadowCornerSource__publish(ShadowCornerSource *self);  // 007BD0A0

} // namespace mkdx::fx
