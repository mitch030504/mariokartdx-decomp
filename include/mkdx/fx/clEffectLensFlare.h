// clEffectLensFlare.h - fx batch B14-fx continuation (cont-particles),
// group `clEffectLensFlare`.
#pragma once
#include "types.h"
namespace mkdx::fx {
void clEffectLensFlare__ctor(clEffectLensFlare *self);  // 0041F260
void clEffectLensFlare__set_param_1062C(clEffectLensFlare *self, const uint32_t *arg);  // 0041F5D0
void clEffectLensFlare__vslot2(clEffectLensFlare *self, void *arg);  // 0041F5F0
// LIKELY view of the argument block of 0x0041F600: only the offsets the body
// reads are modelled, the class is not established.
struct LensFlareSource {
    uint8_t _reserved_00[0x04];  // +0x0..0x4
    float vec_04[4];            // +0x4 fed to a slot 0x6C setter
    float vec_14[4];            // +0x14 fed to a slot 0x6C setter
    uint32_t selector_24;       // +0x24 compared against 1
    uint8_t _reserved_28[0xC];   // +0x28..0x34
    void *object_34;            // +0x34 object whose +0x10C is bound
    uint8_t _reserved_38[0x20];  // +0x38..0x58
    uintptr_t value_58;          // +0x58 opaque dword bound as-is
};
void clEffectLensFlare__helper_0041F600(clEffectLensFlare *self, LensFlareSource *source);  // 0041F600
}
