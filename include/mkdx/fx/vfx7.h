// vfx7.h - B14-fx continuation 7, group `vfx`.
// Layouts of the guest classes reached by this slice's reconstructions.
// Field offsets are the ones the lifted bodies prove; names are by role and
// marked LIKELY where no corpus class exists.
#pragma once

#include "types.h"
#include "vfx6.h"

namespace mkdx::fx {

// LIKELY: shared prefix of the particle instance records walked by the
// 005C5D90 / 005C5AE0 families. The four instances use strides 0x154, 0x134,
// 0x160 and 0xCC; only this prefix and the per-variant orientation tail are
// proven by the lifts.
struct VfxParticleCommon {
    VfxMatrix4 *object_00;     // +0x00 quad-builder object matrix (pushed to every writer)
    Vec3Fields *vector_04;     // +0x04 direction scaled by the per-axis scales
    uint8_t _reserved_08[0x20]; // +0x08
    float scale_28;           // +0x28 first axis scale
    float scale_2C;           // +0x2C second axis scale (three-scale variants only)
    float scale_30;           // +0x30 third axis scale (three-scale variants only)
};

// The orientation tail is a 4-float block initialised to the identity
// quaternion (0, 0, 0, 1) at the start of every instance and handed to each
// record writer as a pointer. One struct per proven tail offset.

struct VfxParticle154 : VfxParticleCommon {
    uint8_t _reserved_34[0x108]; // +0x34
    float quat_x;             // +0x13C
    float quat_y;             // +0x140
    float quat_z;             // +0x144
    float quat_w;             // +0x148
};

struct VfxParticle134 : VfxParticleCommon {
    uint8_t _reserved_34[0xE8]; // +0x34
    float quat_x;             // +0x11C
    float quat_y;             // +0x120
    float quat_z;             // +0x124
    float quat_w;             // +0x128
};

struct VfxParticle160 : VfxParticleCommon {
    uint8_t _reserved_34[0x118]; // +0x34
    float quat_x;             // +0x14C
    float quat_y;             // +0x150
    float quat_z;             // +0x154
    float quat_w;             // +0x158
};

struct VfxParticleCC : VfxParticleCommon {
    uint8_t _reserved_34[0x80]; // +0x34
    float quat_x;             // +0xB4
    float quat_y;             // +0xB8
    float quat_z;             // +0xBC
    float quat_w;             // +0xC0
};

// LIKELY: one appended draw record (the variable-stride output cursor of the
// 005C5D90 family). Only the field written by the quad-builder case is proven.
struct VfxDrawRecord {
    uint8_t _reserved_00[0x50]; // +0x00
    float field_50;           // +0x50 extent selected by the x87 chain
};

// LIKELY: owner walked by the 004C20E0 / 004C2300 size accumulator. The
// per-element 16-bit entry is added to record_base_CC to form the descriptor
// pointer; record_base_CC is also null-checked to skip the walk.
struct VfxSizeAccumOwner {
    VfxDrawListSource *source_04;  // +0x04
    uint8_t _reserved_08[0x10];     // +0x08
    int16_t entries_18;           // +0x18 per-element descriptor delta (walked +2)
    uint8_t _reserved_1A[0x7E];     // +0x1A
    uint8_t flag_98;              // +0x98 gate: zero returns 0
    uint8_t _reserved_99[0x33];     // +0x99
    uint32_t record_base_CC;      // +0xCC descriptor base
};

// LIKELY: per-element descriptor reached through record_base_CC + entry.
struct VfxElementSize {
    uint8_t _reserved_00[0xC];  // +0x00
    int32_t field_0C;          // +0x0C
    uint8_t _reserved_10[0x14]; // +0x10
    int32_t field_24;          // +0x24
    int32_t field_28;          // +0x28
    uint8_t _reserved_2C[0x90]; // +0x2C
    int32_t field_BC;          // +0xBC
};

// 004C20E0 / 004C2300: accumulate the byte size of every draw element.
int32_t vfx_particle_state_merge_004C20E0(VfxSizeAccumOwner *owner);
int32_t vfx_particle_state_merge(VfxSizeAccumOwner *self);
int32_t offset_from_fields_004C2470(VfxElementSize *descriptor);
int32_t vfx_particle_state_merge_004C24B0(VfxElementSize *descriptor);

// 005C5D90 family: per-instance particle update, three-scale element type.
void vfx_particle_update_005C5D90(VfxParticle154 *particles, int32_t instance_count,
                                  const int32_t *indices, uintptr_t out_base,
                                  int32_t out_stride, float param_1C,
                                  VfxDrawListSource *source,
                                  VfxElementContext *context);
void vfx_particle_update_005CC9F0(VfxParticle134 *particles, int32_t instance_count,
                                  const int32_t *indices, uintptr_t out_base,
                                  int32_t out_stride, float param_1C,
                                  VfxDrawListSource *source,
                                  VfxElementContext *context);
void vfx_particle_update_005D2E10(VfxParticle160 *particles, int32_t instance_count,
                                  const int32_t *indices, uintptr_t out_base,
                                  int32_t out_stride, float param_1C,
                                  VfxDrawListSource *source,
                                  VfxElementContext *context);
void vfx_particle_update_billboard_e_005C6D70(VfxParticleCC *particles,
                                              int32_t instance_count,
                                              const int32_t *indices,
                                              uintptr_t out_base,
                                              int32_t out_stride, float param_1C,
                                              VfxDrawListSource *source,
                                              VfxElementContext *context);

// 005C5AE0 family: the same skeleton, second x87 schedule and writer set.
void vfx_particle_update_005C5AE0(VfxParticle154 *particles, int32_t instance_count,
                                  const int32_t *indices, uintptr_t out_base,
                                  int32_t out_stride, float param_1C,
                                  VfxDrawListSource *source,
                                  VfxElementContext *context);
void vfx_particle_update_005CC740(VfxParticle134 *particles, int32_t instance_count,
                                  const int32_t *indices, uintptr_t out_base,
                                  int32_t out_stride, float param_1C,
                                  VfxDrawListSource *source,
                                  VfxElementContext *context);
void vfx_particle_update_005D2B60(VfxParticle160 *particles, int32_t instance_count,
                                  const int32_t *indices, uintptr_t out_base,
                                  int32_t out_stride, float param_1C,
                                  VfxDrawListSource *source,
                                  VfxElementContext *context);
void vfx_particle_update_billboard_f_005C6AB0(VfxParticleCC *particles,
                                              int32_t instance_count,
                                              const int32_t *indices,
                                              uintptr_t out_base,
                                              int32_t out_stride, float param_1C,
                                              VfxDrawListSource *source,
                                              VfxElementContext *context);

} // namespace mkdx::fx
