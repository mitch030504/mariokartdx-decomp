// vfx8.h - B14-fx continuation 8, group `vfx`.
// Layouts of the guest classes reached by this slice's reconstructions.
// Field offsets are the ones the lifted bodies prove; names are by role and
// marked LIKELY where no corpus class exists.
#pragma once

#include "types.h"
#include "vfx6.h"
#include "vfx7.h"

namespace mkdx::fx {

// LIKELY: output record stream of the 005D5730 family. The original writes
// overlapping 4-float blocks of (0, 0, 0, 1) at case-specific offsets before
// the type-specific writer fills the record; fields are named by byte offset
// and the block grouping is documented in the case bodies of
// vfx8_particle_update.cpp.
struct VfxUpdateRecord {
    float w00;        // +0x00
    float w04;        // +0x04
    float w08;        // +0x08
    float w0C;        // +0x0C
    float w10;        // +0x10
    float w14;        // +0x14
    float w18;        // +0x18
    float w1C;        // +0x1C
    float w20;        // +0x20
    float w24;        // +0x24
    float w28;        // +0x28
    float w2C;        // +0x2C
    float w30;        // +0x30
    float w34;        // +0x34
    float w38;        // +0x38
    float w3C;        // +0x3C
    float w40;        // +0x40
    float w44;        // +0x44
    float w48;        // +0x48
    float w4C;        // +0x4C
    float extent_50;  // +0x50 selected by the x87 sign/select chain
    uint32_t tail_54; // +0x54 copied from the source
    uint32_t tail_58; // +0x58
    uint32_t tail_5C; // +0x5C
    uint32_t tail_60; // +0x60
};

// LIKELY: the 0x1D4-byte instance array walked by the 005D5730 family, seen
// from the ECX pointer (the function compares it with the end pointer and
// advances it by 0x1D4). Only the fields the family reads are named.
struct VfxUpdateSource {
    uint8_t _reserved_00[0x28]; // +0x00
    float extent_28;           // +0x28 first extent component
    float extent_2C;           // +0x2C second extent component
    float extent_30;           // +0x30 third extent component
    uint8_t _reserved_34[0x54]; // +0x34
    uint32_t tail_88;          // +0x88 copied to the record tail
    uint32_t tail_8C;          // +0x8C
    uint32_t tail_90;          // +0x90
    uint32_t tail_94;          // +0x94
    uint8_t _reserved_98[0x1D4 - 0x98]; // +0x98
};

// LIKELY: configuration record of the 004C6360 family (ESI). The same guest
// record as VfxBillboardQuadConfig (vfx3.h, the 004C54F0 family); this slice
// proves further fields, modelled here so the earlier header is not rewritten.
struct VfxBillboardQuadConfig {
    uint8_t _reserved_00[0x2D]; // +0x00
    uint8_t gate_2D;           // +0x2D nonzero enables the quad builder
    uint8_t _reserved_2E[0x22]; // +0x2E
    float field_50;            // +0x50 scale of the range fade
    uint32_t field_54;         // +0x54 nonzero enables the length gate
    uint8_t _reserved_58[0x28]; // +0x58
    uint32_t mode_80;          // +0x80 0 / 1 select the accumulation target
    uint8_t _reserved_84[0x0C]; // +0x84
    float range_90;            // +0x90 lower range bound
    float range_94;            // +0x94 upper range bound (0 disables)
};

// LIKELY: accumulator record of the 004C6360 family (EDI).
struct VfxBillboardAccumulator {
    float pos_00;              // +0x00
    float pos_04;              // +0x04
    float pos_08;              // +0x08
    uint8_t _reserved_0C[0x04]; // +0x0C
    float offset_10;           // +0x10
    float offset_14;           // +0x14
    float offset_18;           // +0x18
    uint8_t _reserved_1C[0x04]; // +0x1C
    float range_20;            // +0x20 range-fade divisor
    float dir_24;              // +0x24
    float dir_28;              // +0x28
    float dir_2C;              // +0x2C
    float dir_30;              // +0x30
    float limit_34;            // +0x34 length gate
    uint8_t _reserved_38[0x18]; // +0x38
    float field_50;            // +0x50
};

// LIKELY: vector source of the 004C6360 family (EAX).
struct VfxViewVector {
    uint8_t _reserved_00[0x64]; // +0x00
    float v64;                 // +0x64
    float v68;                 // +0x68
    float v6C;                 // +0x6C
    float v70;                 // +0x70
};

// LIKELY: projection matrix source of the 004C6360 family (EDX): a 4x4
// matrix at +0x40.
struct VfxViewMatrix {
    uint8_t _reserved_00[0x40]; // +0x00
    VfxMatrix4 matrix_40;      // +0x40
};

// LIKELY: the projection matrix source of 004C6880 (EDX): a 4x4 matrix at
// +0x90.
struct VfxViewMatrix2 {
    uint8_t _reserved_00[0x90]; // +0x00
    VfxMatrix4 matrix_90;      // +0x90
};

// LIKELY: 4-float argument of 004C6880 (EDI).
struct VfxFloat4 {
    float x;                   // +0x00
    float y;                   // +0x04
    float z;                   // +0x08
    float w;                   // +0x0C
};

// 004C6880: billboard quad builder without the length/fade step.
void fpu_leaf_004C6880(Vec3Fields *position, VfxBillboardQuadConfig *config,
                       VfxMatrix4 *matrix, VfxViewVector *view,
                       VfxViewMatrix2 *proj, VfxFloat4 *vec);

// LIKELY: doubly-linked list link with the sentinel idiom (an empty list
// points to itself).
struct VfxListNode {
    VfxListNode *next;        // +0x00
    VfxListNode *prev;        // +0x04
};

// LIKELY: owner of the buffer records torn down by 005E6ED0.
struct VfxBufferOwner {
    uint8_t _reserved_00[0x4]; // +0x00
    VfxListNode *list_04;     // +0x04 record list sentinel
    uint8_t _reserved_08[0x24]; // +0x08
    uint8_t byte_2C;          // +0x2C passed to the subobject teardown
};

// LIKELY: one buffer record: four embedded lists with their sizes, plus two
// subobject heads torn down first.
struct VfxBufferRecord {
    VfxListNode node_00;      // +0x00 record list link
    uint8_t _reserved_08[0x20]; // +0x08
    VfxListNode *list_28;     // +0x28
    uint32_t size_2C;         // +0x2C
    VfxListNode *list_34;     // +0x34
    uint32_t size_38;         // +0x38
    VfxListNode *list_40;     // +0x40
    uint32_t size_44;         // +0x44
    VfxListNode *list_4C;     // +0x4C
    uint32_t size_50;         // +0x50
};

// 005E6ED0: tear down the buffer records of a list owner.
void vfx_particle_buffer_helper_005E6ED0(VfxBufferOwner *owner);

// 004C6360 family: billboard quad builder.
void vfx_billboard_quad_from_view(VfxBillboardAccumulator *accum,
                                  Vec3Fields *position,
                                  VfxBillboardQuadConfig *config,
                                  VfxMatrix4 *matrix, VfxViewVector *view,
                                  VfxViewMatrix *proj);
void vfx_billboard_quad_from_camera(VfxBillboardAccumulator *accum,
                                    Vec3Fields *position,
                                    VfxBillboardQuadConfig *config,
                                    VfxMatrix4 *matrix, VfxViewVector *view,
                                    VfxViewMatrix *proj);
void vfx_billboard_quad_from_view_b(VfxBillboardAccumulator *accum,
                                    Vec3Fields *position,
                                    VfxBillboardQuadConfig *config,
                                    VfxMatrix4 *matrix, VfxViewVector *view,
                                    VfxViewMatrix *proj);

// 005D5730 family: draw-record builder for four particle element tables.
void vfx_particle_update_variant_a_005D5730(VfxUpdateSource *src_end,
                                            uint8_t *out_base,
                                            VfxDrawListSource *source,
                                            VfxElementContext *context,
                                            VfxUpdateSource *src_begin);
void vfx_particle_update_variant_b_005D5AF0(VfxUpdateSource *src_end,
                                            uint8_t *out_base,
                                            VfxDrawListSource *source,
                                            VfxElementContext *context,
                                            VfxUpdateSource *src_begin);
void vfx_particle_update_variant_d_005D61C0(VfxUpdateSource *src_end,
                                            uint8_t *out_base,
                                            VfxDrawListSource *source,
                                            VfxElementContext *context,
                                            VfxUpdateSource *src_begin);
void vfx_particle_update_variant_e_005D6580(VfxUpdateSource *src_end,
                                            uint8_t *out_base,
                                            VfxDrawListSource *source,
                                            VfxElementContext *context,
                                            VfxUpdateSource *src_begin);

} // namespace mkdx::fx
