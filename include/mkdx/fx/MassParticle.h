// MassParticle.h - fx batch B14-fx, group `MassParticle`
// Layout of the group's guest classes: see types.h (generated from the
// full-1141 corpus). Reconstructed functions are declared here.
#pragma once

#include "types.h"

namespace mkdx::fx {


// LIKELY view of the object passed to vtable slot 8 (0x0089DA80). Only +0x58
// is proven by the body (compared against 2); the real class is not
// established. Declared here rather than invented as a corpus class.
struct MassParticleTypeArg {
    uint8_t _reserved_00[0x58];  // +0x00..0x58
    uint32_t type_58;            // +0x58 LIKELY selector compared against 2
};

// LIKELY: the global resource allocator singleton at [0xEC2B68]. Only the
// vtable dispatch is proven: slots 0x3C/0x48/0x58/0x60 receive resource
// pointers (one or two) and release them. The allocator's own class is
// outside this batch.
inline void massReleaseViaAllocator(uint32_t resource, uint32_t vtableSlot)
{
    using ReleaseFn = void (*)(void *, uint32_t);
    void **vtable = *reinterpret_cast<void ***>(&g_EC2B68);
    auto release = reinterpret_cast<ReleaseFn>(vtable[vtableSlot / 4]);
    release(reinterpret_cast<void *>(g_EC2B68), resource);
}

// Two-argument form (handle + resource), proven at 0x0089C8E0.
inline void massReleaseViaAllocator(uint32_t arg1, uint32_t arg2, uint32_t vtableSlot)
{
    using ReleaseFn = void (*)(void *, uint32_t, uint32_t);
    void **vtable = *reinterpret_cast<void ***>(&g_EC2B68);
    auto release = reinterpret_cast<ReleaseFn>(vtable[vtableSlot / 4]);
    release(reinterpret_cast<void *>(g_EC2B68), arg1, arg2);
}
// LIKELY: vtable interface of the global resource registries reached through
// [0xEC2B34] and [0xEC2B68] by the MassParticle helpers. Only the slots the
// lifts prove are modelled; the interface's real class is outside this batch.
struct ParticleResourceVTable {
    uint8_t _reserved_00[0x4];   // +0x00
    void *slot_04;              // +0x04 register request (005E9680)
    uint8_t _reserved_08[0x4];   // +0x08
    void *slot_0C;              // +0x0C begin/return buffer (005E9680)
    void *slot_10;              // +0x10 end/release buffer (005E9680)
    void *slot_14;              // +0x14 lookup descriptor (005E5DF0)
    uint8_t _reserved_18[0xC];   // +0x18..0x24
    void *slot_24;              // +0x24 register request, no flag (005E5DF0/005E9680)
    uint8_t _reserved_28[0x4];   // +0x28
    void *slot_2C;              // +0x2C release resource (005E5DF0/005E9680)
    void *slot_30;              // +0x30 release resource (005E5DF0/005E9680)
    void *slot_34;              // +0x34 register request (005E9680)
    uint8_t _reserved_38[0xC];   // +0x38..0x44
    void *slot_44;              // +0x44 register request (005E9680)
    uint8_t _reserved_48[0xC];   // +0x48..0x54
    void *slot_54;              // +0x54 register request (005E5DF0/005E9680)
    uint8_t _reserved_58[0x4];   // +0x58
    void *slot_5C;              // +0x5C register request (005E9680)
};

// LIKELY view of the emitter/draw-state object shared by the MassParticle
// helpers 005E5DF0 / 005E6080 / 005E9680. No RTTI reaches these bodies, so the
// class identity is not established; only the offsets the lifts prove are
// modelled. +0x28..+0x70 are resource slots registered with [0xEC2B68];
// +0x7C..+0x98 are float parameters computed by 005E5DF0.
struct MassParticleState {
    uint8_t _reserved_00[0x10];   // +0x00..0x10
    uint32_t element_capacity;    // +0x10 inner/table capacity
    uint32_t _unknown_14[2];      // +0x14..0x1C
    int32_t element_count;       // +0x1C element count
    uint8_t _reserved_20[0x8];    // +0x20..0x28
    void *resource_28;           // +0x28
    void *resource_2C;           // +0x2C
    void *resource_30;           // +0x30
    void *resource_34;           // +0x34
    void *resource_38;           // +0x38
    void *resource_3C;           // +0x3C
    void *resource_40;           // +0x40
    void *resource_44;           // +0x44
    void *resource_48;           // +0x48
    void *resource_4C;           // +0x4C
    void *resource_50;           // +0x50
    void *resource_54;           // +0x54
    void *resource_58;           // +0x58
    void *resource_5C;           // +0x5C
    void *resource_60;           // +0x60
    void *resource_64;           // +0x64
    void *resource_68;           // +0x68
    void *resource_6C;           // +0x6C
    void *resource_70;           // +0x70
    uint8_t _reserved_74[0x8];    // +0x74..0x7C
    float param_7C;              // +0x7C
    float param_80;              // +0x80
    float param_84;              // +0x84
    float param_88;              // +0x88
    float param_8C;              // +0x8C
    float param_90;              // +0x90
    float param_94;              // +0x94
    float param_98;              // +0x98
};

// LIKELY view of the curve-track struct filled by vfx_hash_table_register_008A7170
// and consumed by the curve samplers. Only the offsets 005E5DF0 reads are modelled.
struct VfxCurveTrackView {
    int32_t sample_index;        // +0x00 converted to float for the curve weight
    uint8_t _reserved_04[0x14];   // +0x04..0x18
    float key_scale;             // +0x18 copied to the particle parameter block
    uint8_t _reserved_1C[0x8];    // +0x1C..0x24
    uint32_t block_24[4];        // +0x24 16-byte block overwritten from a bm3 resource
};

// LIKELY: request descriptor passed to the registry's register slots. Each
// caller fills only the leading fields it uses; the field semantics are not
// established (the registry's implementation is outside this batch).
struct ResourceRequest {
    uint32_t param0;   // +0x00
    uint32_t param1;   // +0x04
    uint32_t param2;   // +0x08
    uint32_t param3;   // +0x0C
    uint32_t param4;   // +0x10
    uint32_t param5;   // +0x14
};

// LIKELY view of the particle-source object passed to 005E9680 as its second
// argument. Only the offsets the lift reads are modelled.
struct MassParticleSourceView {
    uint8_t _reserved_00[0x80];   // +0x00..0x80
    int32_t slot_count_80;       // +0x80 count driving the first stream
    uint8_t _reserved_84[0x8];    // +0x84..0x8C
    void *resource_8C;           // +0x8C
    uint8_t _reserved_90[0x14];   // +0x90..0xA4
    void *resource_A4;           // +0xA4
    uint8_t _reserved_A8[0x104];  // +0xA8..0x1AC
    int32_t slot_count_1AC;      // +0x1AC count driving the second stream
    uint8_t _reserved_1B0[0x4];   // +0x1B0..0x1B4
    void *resource_1B4;          // +0x1B4
    uint8_t _reserved_1B8[0x14];  // +0x1B8..0x1CC
    void *resource_1CC;          // +0x1CC
};

// LIKELY view of the scene-root singleton [0xEAD0B0] (g_PSCENEROOT) lives in
// common.h (SceneRootView); the offsets below are the ones the fx lifts read.

// Cross-batch externals called by the MassParticle helpers.
void vfx_hash_table_register_008A7170(VfxCurveTrackView *track);
void fn_3_component_vector_arithmetic_00410120(float value);
int32_t KEEP_ftol2();
void Bm3RequestResource__helper_004BE130(uint32_t *out, void *resource);
void vfx_curve_track_sample_005E6120(MassParticleState *self,
                                     VfxCurveTrackView *track, void *sample);
void vfx_curve_vertex_build_005E6290(void *owner, uint32_t value, uint32_t a,
                                     uint32_t b, VfxCurveTrackView *track);
void vfx_curve_vertex_build_b_005E6420(VfxCurveTrackView *track, uint32_t a, uint32_t b);
void clTaskBase__member_005E9BB0(void *self);
void UpdateInfo__vtable_init_005E9E10(uint32_t value);

void massPrimitiveRelease(Bm3MassPrimitive9c *self);  // 0089C8E0
void massPrimitiveReleaseAll(Bm3MassPrimitive9c *self);  // 0089C930
uint32_t Bm3EmitterMassParticle__element_address(
    Bm3EmitterMassParticle *self, uint32_t, uint32_t, uint32_t index, uint32_t);  // 0089DAC0
uint32_t Bm3EmitterMassParticle__get_type(Bm3EmitterMassParticle *);  // 0089DA40
void Bm3EmitterMassParticle__destroy_primitive(Bm3EmitterMassParticle *self);  // 0089DA50
void Bm3EmitterMassParticle__primitive_query(Bm3EmitterMassParticle *self);  // 0089DA60
void Bm3EmitterMassParticle__update_primitive(Bm3EmitterMassParticle *self);  // 0089DA70
bool Bm3EmitterMassParticle__is_selector_2(MassParticleTypeArg *arg);  // 0089DA80
void Bm3EmitterMassParticle__allocate_elements(Bm3EmitterMassParticle *self);  // 0089DAA0
bool massPrimitiveAllocateElements(Bm3EmitterMassParticle *self);  // 0089EF70
void MassParticle__helper(MassParticleState *self, void *curve_owner,
                          void *resource_slot, void *source_a, void *source_b,
                          void *source_c, uint8_t quad_select,
                          uint8_t bind_select);  // 005E5DF0 (resource_slot in EAX)
void MassParticle__helper_005E6080(MassParticleState *self, float *out);  // 005E6080 (out in EAX)
// Argument list flattened: call sites pass raw guest words (lift 0x89DA70
// pushes [ecx+8] and ecx+0xC), so both pointers stay untyped here.
void MassParticle__helper_005E9680(void *self, void *source,
                                   uint8_t bind_select);  // 005E9680

} // namespace mkdx::fx
