// vfx.h - fx batch B14-fx, group `vfx`
// Layout of the group's guest classes: see types.h (generated from the
// full-1141 corpus). Reconstructed functions are declared here.
#pragma once

#include "types.h"

namespace mkdx::fx {


// LIKELY: the reference-counted asset object released by 0x004C1E70. Only the
// vtable at +0x00 and the count at +0x08 are proven by that body.
struct RefCountedAsset {
    void *vtable;       // +0x00
    uint32_t field_04;  // +0x04
    uint32_t count;     // +0x08
};
void clVfxInstanceState__set_flag_bit7(clVfxInstanceState *self);  // 004C1900
void clVfxInstance__release_asset(clVfxInstance *self);  // 004C1E70
const char *clVfxManager__get_name(clVfxManager *self);  // 005E4120
clVfxManager *clVfxManager__Release(clVfxManager *self, bool deleteThis);  // 005E5150
void clVfxManager__update(clVfxManager *self, float deltaTime);  // 005E5720
void clVfxManager__draw(clVfxManager *self, int32_t /*unused*/);  // 005E5760

} // namespace mkdx::fx
