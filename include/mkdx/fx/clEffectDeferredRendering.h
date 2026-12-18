// clEffectDeferredRendering.h - fx batch B14-fx continuation (cont-particles),
// group `clEffectDeferredRendering`.
#pragma once
#include "types.h"
namespace mkdx::fx {
void clEffectDeferredRendering__vslot2(clEffectDeferredRendering *self, void *passBlock);  // 0041D020
uint32_t clEffectDeferredRendering__current_technique_index(clEffectDeferredRendering *self);  // 0041D040
void clEffectDeferredRendering__deleting_dtor(clEffectDeferredRendering *self);  // 0040F810
void clEffectDeferredRendering__ctor(clEffectDeferredRendering *self);  // 00419740
void clEffectDeferredRendering__apply_params(clEffectDeferredRendering *self, const uint32_t *param);  // 0041CFD0
// LIKELY: the dwords at 0x11158/0x111FC/0x11200 are used as individual
// parameters by 0x0041CFD0; the corpus groups them into zero-init blocks.
struct clEffectDeferredRenderingParams : clEffectDeferredRendering {
    uint8_t _reserved_10678[0xAE0];  // +0x10678..0x11158
    uint32_t param_11158;           // +0x11158
    uint8_t _reserved_1115C[0xA0];   // +0x1115C..0x111FC
    uint32_t param_111FC;           // +0x111FC
    uint32_t param_11200;           // +0x11200
};
void clEffectDeferredRendering__ctor_0040F810(clEffectDeferredRendering *self);  // 0040F810
void clEffectDeferredRendering__ctor_00419740(clEffectDeferredRendering *self);  // 00419740
void clEffectDeferredRendering__set_params_0041CFD0(
    clEffectDeferredRenderingParams *self, const uint8_t *arg);  // 0041CFD0
// LIKELY view of the parameter block passed to update (0041D050). Only the
// offsets the lift reads are modelled; the class is not established.
struct DeferredUpdateParams {
    void *object_00;            // +0x00
    float vector_04[4];         // +0x04
    float vector_14[4];         // +0x14
    int32_t mode_24;            // +0x24
    uint8_t _reserved_28[0xC];   // +0x28..0x34
    void *resource_34;          // +0x34
    void *resource_38;          // +0x38
    void *resource_3C;          // +0x3C
    void *resource_40;          // +0x40
    void *resource_44;          // +0x44
    void *resource_48;          // +0x48
    uint8_t _reserved_4C[0xC];   // +0x4C..0x58
    void *resource_58;          // +0x58
    uint8_t _reserved_5C[0x8];   // +0x5C..0x64
    int32_t mode_64;            // +0x64
    uint8_t _reserved_68[0x4];   // +0x68..0x6C
    uint32_t value_6C;          // +0x6C
    uint32_t value_70;          // +0x70
    uint8_t _reserved_74[0xC];   // +0x74..0x80
    uint32_t value_80;          // +0x80
    uint32_t value_84;          // +0x84
    uint8_t _reserved_88[0x4];   // +0x88..0x8C
    uint32_t value_8C;          // +0x8C
    uint8_t _reserved_90[0x24];  // +0x90..0xB4
    uint32_t value_B4;          // +0xB4
    uint32_t value_B8;          // +0xB8
    uint8_t _reserved_BC[0x38];  // +0xBC..0xF4
    float value_F4;             // +0xF4
};
void clEffectDeferredRendering__update_0041D050(
    clEffectDeferredRenderingParams *self, DeferredUpdateParams *source);  // 0041D050
}
