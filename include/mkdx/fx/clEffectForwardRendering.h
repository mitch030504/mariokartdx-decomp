// clEffectForwardRendering.h - fx batch B14-fx continuation (cont-particles),
// group `clEffectForwardRendering`.
#pragma once

#include "types.h"

namespace mkdx::fx {

// LIKELY view of the parameter source block consumed by 0x0041E9C0 and
// 0x0041EBA0: pointers at +0x00/+0x34/+0x58/+0x6C, vectors at +0x04/+0x14,
// a dword at +0x24 and a flag byte at +0x08.
struct ForwardParamSource {
    void *object_00;            // +0x0  float block with fields at +0x20/+0x30/+0x34/+0x38/+0x40
    float vec_04[4];           // +0x4
    uint8_t flag_08;           // +0x8  tested with 0x80
    uint8_t _reserved_09[0xB];   // +0x9..0x14
    float vec_14[4];           // +0x14
    uint32_t value_24;         // +0x24
    uint8_t _reserved_28[0xC];   // +0x28..0x34
    void *object_34;           // +0x34
    uint8_t _reserved_38[0x20];  // +0x38..0x58
    void *object_58;           // +0x58
    uint8_t _reserved_5C[0x10];  // +0x5C..0x6C
    void *object_6C;           // +0x6C
};

void clEffectForwardRendering__ctor(clEffectForwardRendering *self);  // 0041E2F0
void clEffectForwardRendering__vslot2(clEffectForwardRendering *self, void *argBlock);  // 0041E990
void clEffectForwardRendering__set_param_10640(clEffectForwardRendering *self, void **arg);  // 00426F20
void clEffectForwardRendering__set_params_0041E9C0(
    clEffectForwardRendering *self, ForwardParamSource *source);  // 0041E9C0
void clEffectForwardRendering__set_param_0041EBA0(
    clEffectForwardRendering *self, uint8_t arg0, uint8_t arg1);  // 0041EBA0

} // namespace mkdx::fx
