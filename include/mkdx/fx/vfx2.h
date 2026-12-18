// vfx2.h - B14-fx continuation 2, group `vfx` (remaining vfx functions).
//
// Second continuation slice: the vfx functions the previous slices did not
// reach. Struct shapes come from types.h (full-1141 corpus) or vfx_cont.h
// (LIKELY shapes proven by the earlier slice); this header only adds the
// shapes and declarations this slice needs.
#pragma once

#include "common.h"
#include "types.h"
#include "vfx_cont.h"
#include "guest/vfx.h"

namespace mkdx::fx {

// ---------------------------------------------------------------------------
// LIKELY helper shapes (proven by the lifts of this slice only)
// ---------------------------------------------------------------------------

// LIKELY: the parameter block 008A87B0 fills. Only +0x1FC/+0x200 are proven.
struct VfxParamBlock {
    uint8_t _reserved_0000[0x1FC];  // +0x00
    uint8_t flag_1FC;              // +0x1FC set to 1 before the final helper
    uint8_t _reserved_01FD[0x3];    // +0x1FD
    uint32_t field_200;           // +0x200 result of the final helper
};

// LIKELY: the allocator-side source block read by 004D6270/004D6330 through
// the +0x04 pointer of VfxParallelArray. Fields +0xD0..+0xDC are the four
// values copied into the pushed record at +0x40.
struct VfxArraySrc {
    uint8_t _reserved_0000[0xD0];  // +0x00
    uint32_t field_D0;           // +0xD0
    uint32_t field_D4;           // +0xD4
    uint32_t field_D8;           // +0xD8
    uint32_t field_DC;           // +0xDC
};

// LIKELY: parallel push state shared by 004D6270 (+0x2C) and 004D6330 (+0x2D).
// +0x1C and +0x20 are the two indices scaled by 0x50 and 0x80.
struct VfxParallelArray {
    VfxArraySrc *src_04;         // +0x04 source block
    uint8_t _reserved_08[0x14];   // +0x08
    uint32_t index_1C;           // +0x1C
    uint32_t index_20;           // +0x20
    uint8_t _reserved_24[0x8];    // +0x24
    uint8_t flag_2C;             // +0x2C gate of 004D6270
    uint8_t flag_2D;             // +0x2D gate of 004D6330
};

// LIKELY: the object argument of 004D6270/004D6330. The record array is at
// +0xDC, indexed by the caller's own array base at +0xB4.
struct VfxArrayTarget {
    void **vtable_00;           // +0x00
    uint32_t field_08;           // +0x08 pushed to the vtable slot 0x24 call
    uint8_t _reserved_0C[0xA8];   // +0x0C
    uint32_t base_B4;           // +0xB4
    uint8_t _reserved_B8[0x24];   // +0xB8
    void *array_entries_DC;     // +0xDC
};

// LIKELY: the object 004D37A0 dispatches from. +0x04 points at an entry table
// (+0x10 count, +0x14 array); +0x18 is a 16-bit index list; +0xCC is the index
// bias added to every entry.
struct VfxDispatchOwner {
    uint8_t _reserved_00[0x4];  // +0x00
    void *field_04;           // +0x04
    uint8_t _reserved_08[0x10];  // +0x08
    uint8_t _reserved_18[0xB4];  // +0x18 index list starts here
    uint32_t field_CC;        // +0xCC
};

// LIKELY: the output record filled by 005DA940.
struct VfxTypeSetupOutput {
    uint32_t field_00;        // +0x00
    uint32_t field_04;        // +0x04
    uint32_t field_08;        // +0x08
    uint32_t field_0C;        // +0x0C
    uint32_t field_10;        // +0x10
    uint32_t field_14;        // +0x14
    uint32_t field_18;        // +0x18
    uint32_t field_1C;        // +0x1C
    uint32_t field_20;        // +0x20
    uint32_t field_24;        // +0x24
    uint32_t field_28;        // +0x28
    uint32_t field_2C;        // +0x2C
    uint32_t field_30;        // +0x30
    uint32_t field_34;        // +0x34
};

// LIKELY: the source object read by 005DA940. Its selectors overlap the float
// blocks the curve helpers read, so only a byte blob is claimed: selectors at
// +0x40/+0x54/+0x64, floats at +0x44/+0x58, blocks at +0x48/+0x5C/+0x78.
struct VfxTypeSetupSource {
    uint8_t bytes[0x80];       // +0x00..+0x80
};

// LIKELY: the output record filled by 004DB320. Only +0x20..+0x54 are proven.
struct VfxCurveOutput {
    uint8_t _reserved_00[0x20];  // +0x00
    uint32_t field_20;         // +0x20
    uint32_t field_24;         // +0x24
    uint32_t field_28;         // +0x28
    uint32_t field_2C;         // +0x2C
    uint32_t field_30;         // +0x30
    uint32_t field_34;         // +0x34
    uint32_t field_38;         // +0x38
    uint32_t field_3C;         // +0x3C
    uint32_t field_40;         // +0x40
    uint32_t field_44;         // +0x44
    uint32_t field_48;         // +0x48
    uint32_t field_4C;         // +0x4C
    float field_50;           // +0x50
    float field_54;           // +0x54
};

// LIKELY: the source object read by 004DB320 (EBX). Its selectors and float
// blocks overlap (selector +0x5C sits inside block +0x54, +0x70 inside +0x68),
// so it is kept as a byte blob: selectors at +0x40/+0x5C/+0x70/+0x8C, float
// blocks at +0x54/+0x68/+0x84/+0xB0.
struct VfxCurveSource {
    uint8_t bytes[0xC0];       // +0x00..+0xC0
};

// LIKELY: the 0x80-byte particle element walked by 004F5F70. Only the fields
// the body touches are named.
struct VfxParticleElement {
    uint8_t _reserved_00[0x10];  // +0x00
    int32_t field_10;          // +0x10 previous counter
    int32_t field_14;          // +0x14 counter
    float field_18;            // +0x18 position
    float field_1C;            // +0x1C decay factor
    uint8_t flag_20;           // +0x20 clamp flag
    uint8_t _reserved_21[0x3];    // +0x21
    uint32_t field_24;         // +0x24 owner value copied on emit
    uint8_t _reserved_28[0x4C];   // +0x28
    uint8_t flag_74;           // +0x74 set on emit
    uint8_t _reserved_75[0x7];    // +0x75
    float field_7C;            // +0x7C owner value copied on emit
};

// LIKELY: the owner passed to 004F5F70 (ESI). Its vtable slots 1 and 2 are
// notified around the walk; +0x18/+0x1C drive the element decay and +0xE4 is
// copied into every emitted element.
struct VfxParticleUpdater {
    void **vtable_0;           // +0x00
    uint8_t _reserved_04[0x14];  // +0x04
    float field_18;            // +0x18
    uint32_t field_1C;         // +0x1C
    uint8_t _reserved_20[0xC4];  // +0x20
    float field_E4;            // +0xE4
};

// LIKELY: the 4x4 float matrix the 005D6DA0/005D7CF0 quad builders read.
struct VfxMatrix4 {
    float m[0x10];             // +0x00..+0x3C
};

// LIKELY: hash bucket entry walked by 008A3F60. +0x10 accumulates the +0x14
// values of entries with the same +0x20 key; +0x1C counts the merged entries.
struct VfxHashBucketEntry {
    uint8_t _reserved_00[0x4];    // +0x00
    uint32_t field_04;          // +0x04
    int32_t count_08;           // +0x08
    uint8_t _reserved_0C[0x4];    // +0x0C
    uint32_t field_10;          // +0x10 accumulator
    uint32_t field_14;          // +0x14 folded value
    uint8_t _reserved_18[0x4];    // +0x18
    uint32_t field_1C;          // +0x1C merge counter
    uint32_t key_20;            // +0x20
};

// LIKELY: the one-argument owner of 008A3F60.
struct VfxBucketOwner {
    void *bucket_04;           // +0x04
};

// ---------------------------------------------------------------------------
// Reconstructed functions
// ---------------------------------------------------------------------------

// 004C53E0
void vfx_billboard_from_screen_004C53E0(VfxParticleSlot *self, VfxLayer *layer);

// 004C0B60
clVfxInstance *clVfx__ctor(clVfxInstance *self, void *asset);

// 005D6DA0 / 005D7CF0
void vfx_billboard_quad_build_005D6DA0(VfxMatrix4 *object, VfxMatrix4 *matrix,
                                       const float *position, float *out, uint32_t extra);
void vfx_billboard_quad_build_005D7CF0(VfxMatrix4 *object, VfxMatrix4 *matrix,
                                       const float *position, float *out, uint32_t extra);
void vfx_billboard_quad_build_005D90E0(VfxMatrix4 *object, VfxMatrix4 *matrix,
                                       const float *position, float *out, uint32_t extra);
void vfx_billboard_quad_build_005D9D50(VfxMatrix4 *object, VfxMatrix4 *matrix,
                                       const float *position, float *out, uint32_t extra);

// 004C67B0 / 004D9140
void vfx_billboard_from_camera_004C67B0(VfxMatrix4 *object, VfxMatrix4 *matrix,
                                        const float *position, float *out, uint32_t extra);
void vfx_billboard_from_camera_004D9140(VfxMatrix4 *object, VfxMatrix4 *matrix,
                                        const float *position, float *out, uint32_t extra);

// 004D6270 / 004D6330
void parallel_array_push_0x80_004D6270(VfxParallelArray *self, VfxArrayTarget *target);
void parallel_array_push_0x80_004D6330(VfxParallelArray *self, VfxArrayTarget *target);

// 005E5180 / 005E5620 / 005E5B70
void clVfxManager__ctor(clVfxManager *self);
void clVfxManager__destroy(clVfxManager *self);
uint32_t clVfx__ctor_b(clVfxPool *pool, void *owner);

// 004DB320
void vfx_curve_object_004DB320(VfxCurveSource *source, const float *time,
                               VfxCurveOutput *out);

// 005DA940
void vfx_type_setup_005DA940(VfxTypeSetupSource *source, VfxTypeSetupOutput *out);

// 004F5F70
uint32_t vfx_particle_position_update_004F5F70(VfxParticleUpdater *self, void *ctx,
                                               VfxParticleElement *begin,
                                               VfxParticleElement *end,
                                               uint32_t value, uint32_t *out);

// 004D37A0
void vfx_type_update_004D37A0(VfxDispatchOwner *self, uint32_t arg);

// 00899210
uint32_t vfx_mode_dispatch(uint32_t eax_in, float a8, float aC, float a10);

// 008A3F60 / 008A87B0
void vfx__helper_008A3F60(VfxBucketOwner *owner);
void vfx_param_block_reset(VfxParamBlock *self);

} // namespace mkdx::fx
