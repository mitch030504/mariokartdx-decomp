// vfx3.h - B14-fx continuation 3, group `vfx` (remaining vfx functions).
//
// Third continuation slice: the 144 functions the previous slices did not
// reach plus the 12 that resisted. Struct shapes come from types.h (the
// full-1141 corpus) or from vfx_cont.h / vfx2.h (LIKELY shapes proven by the
// earlier slices); this header adds only what this slice proves.
#pragma once

#include "common.h"
#include "types.h"
#include "vfx_cont.h"
#include "vfx2.h"
#include "guest/vfx.h"

namespace mkdx::fx {

// ---------------------------------------------------------------------------
// LIKELY helper shapes (proven by the lifts of this slice only)
// ---------------------------------------------------------------------------

// LIKELY: owner object of the ten per-type geometry dispatchers
// (004C48E0 family). Each dispatcher reads three selector dwords; the offsets
// differ per owner type, so the union is named here and each function's
// comment says which three it reads. The corpus has no class for it.
struct VfxGeometryOwner {
    uint8_t _reserved_0000[0xF0];  // +0x00
    uint32_t field_F0;            // +0xF0 selector 3 of 004C48E0/004C4A40
    uint8_t _reserved_F4[0x14];    // +0xF4
    uint32_t field_108;          // +0x108 selector 3 of 004DB830..004DBD70
    uint8_t _reserved_10C[0x14];   // +0x10C
    uint32_t field_120;          // +0x120 selector 3 of 004DBC00/004DBD70
    uint8_t _reserved_124[0x40];   // +0x124
    uint32_t field_164;          // +0x164 selector 2 of 004C48E0/004C4A40
    uint8_t _reserved_168[0x8];    // +0x168
    uint32_t field_170;          // +0x170 selector 3 of 004DBFD0/004DC140
    uint8_t _reserved_174[0x8];    // +0x174
    uint32_t field_17C;          // +0x17C selector 2 of 004DB830..004DBD70
    uint8_t _reserved_180[0x14];   // +0x180
    uint32_t field_194;          // +0x194 selector 2 of 004DBC00/004DBD70
    uint8_t _reserved_198[0x40];   // +0x198
    uint32_t field_1D8;          // +0x1D8 selector 1 of 004C48E0/004C4A40
    uint8_t _reserved_1DC[0x8];    // +0x1DC
    uint32_t field_1E4;          // +0x1E4 selector 2 of 004DBFD0/004DC140
    uint8_t _reserved_1E8[0x8];    // +0x1E8
    uint32_t field_1F0;          // +0x1F0 selector 1 of 004DB830..004DBD70
    uint8_t _reserved_1F4[0x14];   // +0x1F4
    uint32_t field_208;          // +0x208 selector 1 of 004DBC00/004DBD70
    uint8_t _reserved_20C[0x4C];   // +0x20C
    uint32_t field_258;          // +0x258 selector 1 of 004DBFD0/004DC140
};

// LIKELY: source record of the geometry dispatchers (ESI in every lift).
// Each instance reads one triplet for the scale matrix, one for the
// three-float helper, one for the mode dispatch and one for the translation
// matrix; the union of all triplets is named here because every dispatcher
// uses a different four triplets.
struct VfxGeometrySource {
    float f04;                  // +0x04
    float f08;                  // +0x08
    float f0C;                  // +0x0C
    uint8_t _reserved_10[0x8];    // +0x10
    float f18;                  // +0x18
    float f1C;                  // +0x1C
    float f20;                  // +0x20
    uint8_t _reserved_24[0x10];   // +0x24
    float f34;                  // +0x34
    float f38;                  // +0x38
    float f3C;                  // +0x3C
    uint8_t _reserved_40[0x8];    // +0x40
    float f48;                  // +0x48
    float f4C;                  // +0x4C
    float f50;                  // +0x50
    uint8_t _reserved_54[0x10];   // +0x54
    float f64;                  // +0x64
    float f68;                  // +0x68
    float f6C;                  // +0x6C
    uint8_t _reserved_70[0x8];    // +0x70
    float f78;                  // +0x78
    float f7C;                  // +0x7C
    float f80;                  // +0x80
};

// LIKELY: owner of the five curve-billboard element walks
// (004CCD80/004CD850/004CE370/004CFB20/004D0690). Every instance uses six of
// these dwords in the same roles (entry list, entry count, row limit, row
// selector array, element array, vertex base) but assigns the roles to
// different offsets, so the members stay neutral and each function names its
// own role mapping.
struct VfxCurveWalkOwner {
    uint8_t _reserved_00[0x8];   // +0x00
    void *entry_08;            // +0x08 entry list (entry+0x10 count, +0x14 array)
    uint8_t _reserved_0C[0x8];   // +0x0C
    uint32_t field_14;         // +0x14 (entry count in 004CE370)
    uint32_t field_18;         // +0x18 (entry count in four instances)
    uintptr_t field_1C;        // +0x1C (element array in 004CE370)
    uintptr_t field_20;        // +0x20 (element array or row selector array)
    uintptr_t field_24;        // +0x24 (row selector array or entry count)
    uint32_t field_28;         // +0x28 (row limit in four instances)
    uintptr_t field_2C;        // +0x2C (element array in 004D0690)
    uintptr_t field_30;        // +0x30 (row selector array in 004D0690)
    uint32_t field_34;         // +0x34 (row limit in 004D0690)
    uint8_t _reserved_38[0x14];  // +0x38
    uintptr_t field_4C;        // +0x4C (vertex base in 004CE370)
    uintptr_t field_50;        // +0x50 (vertex base in four instances)
    uint8_t _reserved_54[0x8];   // +0x54
    uintptr_t field_5C;        // +0x5C (vertex base in 004D0690)
};

// LIKELY: owner of the ten instance-record initializers (004D5130 and
// 004D52A0 families). Each instance uses field_08 plus three of the other
// dwords as (record array base, matrix block base, flat dword array base).
struct VfxRecordInitOwner {
    uint8_t _reserved_00[0x8];   // +0x00
    uint32_t field_08;         // +0x08 argument of the vtable dispatches
    uint8_t _reserved_0C[0x10];  // +0x0C
    uint32_t field_1C;         // +0x1C record array base (004D5B20)
    uint32_t field_20;         // +0x20 record array base (four instances)
    uint8_t _reserved_24[0x8];   // +0x24
    uint32_t field_2C;         // +0x2C record array base (004D6980)
    uint8_t _reserved_30[0x14];  // +0x30
    uint32_t field_44;         // +0x44 matrix base (004D5B20)
    uint32_t field_48;         // +0x48 matrix base (four instances)
    uint32_t field_4C;         // +0x4C flat array base (four instances)
    uint8_t _reserved_50[0x4];   // +0x50
    uint32_t field_54;         // +0x54 matrix base (004D6980)
    uint8_t _reserved_58[0x4];   // +0x58
    uint32_t field_58;         // +0x58 flat array base (004D6980)
};

// LIKELY: source pointer of the record initializers; *source is the element
// whose +0x90 block and +0xD0..+0xDC dwords are distributed over the records.
struct VfxRecordInitSource {
    uint8_t *element;          // +0x00
};

// LIKELY: flag byte pair written by the record initializers.
struct VfxRecordInitFlags {
    uint8_t _reserved_00[0x5C];  // +0x00
    uint8_t flag_5C;           // +0x5C set on the vtable-slot-8-true path
    uint8_t flag_5D;           // +0x5D set on the vtable-slot-8-false path
};

// 004D5130 family: instance-record initializers.
void vfx_instance_record_init_004D5130(VfxRecordInitOwner *self, int32_t index_a,
                                       int32_t index_b, VfxRecordInitSource *source,
                                       VfxRecordInitFlags *flags);
void vfx_instance_record_init_004D5630(VfxRecordInitOwner *self, int32_t index_a,
                                       int32_t index_b, VfxRecordInitSource *source,
                                       VfxRecordInitFlags *flags);
void vfx_instance_record_init_004D5B20(VfxRecordInitOwner *self, int32_t index_a,
                                       int32_t index_b, VfxRecordInitSource *source,
                                       VfxRecordInitFlags *flags);
void vfx_instance_record_init_004D6480(VfxRecordInitOwner *self, int32_t index_a,
                                       int32_t index_b, VfxRecordInitSource *source,
                                       VfxRecordInitFlags *flags);
void vfx_instance_record_init_004D6980(VfxRecordInitOwner *self, int32_t index_a,
                                       int32_t index_b, VfxRecordInitSource *source,
                                       VfxRecordInitFlags *flags);

// LIKELY: the 4x4 source matrix of a sort record (record[0] points here).
struct VfxSortSource {
    float m[16];               // +0x00..+0x3C row-major 4x4
};

// LIKELY: camera-side depth object of the sort-record kernels (incoming EDX):
// +0x38..+0x44 are saved to the stack before the loop, +0x50/+0x60/+0x70/+0x80
// weight the four transformed components.
struct VfxSortCamera {
    uint8_t _reserved_00[0x38];  // +0x00
    float axis_38;             // +0x38
    float axis_3C;             // +0x3C
    float axis_40;             // +0x40
    float axis_44;             // +0x44
    uint8_t _reserved_48[0x8];   // +0x48
    float proj_50;             // +0x50
    uint8_t _reserved_54[0xC];   // +0x54
    float proj_60;             // +0x60
    uint8_t _reserved_64[0xC];   // +0x64
    float proj_70;             // +0x70
    uint8_t _reserved_74[0xC];   // +0x74
    float proj_80;             // +0x80
};

// LIKELY: 0x1D4-stride sort record of 005BB300 (the other two instances are
// the same layout with stride 0x154 / 0x134; tail = stride-0x18, key =
// stride-4 in every instance).
struct VfxSortRecord_468 {
    VfxSortSource *source_00;  // +0x00
    uint8_t _reserved_04[0x84];  // +0x04
    float matrix_88;          // +0x88 basis
    float matrix_8C;          // +0x8C
    float matrix_90;          // +0x90
    float matrix_94;          // +0x94
    uint8_t _reserved_98[0x124]; // +0x98
    float tail_1BC;           // +0x1BC
    float tail_1C0;           // +0x1C0
    float tail_1C4;           // +0x1C4
    uint8_t _reserved_1C8[0x8];  // +0x1C8
    float key_1D0;            // +0x1D0 depth key
};

// LIKELY: 0x154-stride sort record of 005C5610.
struct VfxSortRecord_340 {
    VfxSortSource *source_00;  // +0x00
    uint8_t _reserved_04[0x84];  // +0x04
    float matrix_88;          // +0x88
    float matrix_8C;          // +0x8C
    float matrix_90;          // +0x90
    float matrix_94;          // +0x94
    uint8_t _reserved_98[0xA4];  // +0x98
    float tail_13C;           // +0x13C
    float tail_140;           // +0x140
    float tail_144;           // +0x144
    uint8_t _reserved_148[0x8];  // +0x148
    float key_150;            // +0x150
};

// LIKELY: 0x134-stride sort record of 005CC290.
struct VfxSortRecord_308 {
    VfxSortSource *source_00;  // +0x00
    uint8_t _reserved_04[0x84];  // +0x04
    float matrix_88;          // +0x88
    float matrix_8C;          // +0x8C
    float matrix_90;          // +0x90
    float matrix_94;          // +0x94
    uint8_t _reserved_98[0x84];  // +0x98
    float tail_11C;           // +0x11C
    float tail_120;           // +0x120
    float tail_124;           // +0x124
    uint8_t _reserved_128[0x8];  // +0x128
    float key_130;            // +0x130
};

// 005BB300 / 005C5610 / 005CC290: depth-key + sort kernels.
void sort_records_468_005BB300(VfxSortRecord_468 *records, int32_t count,
                               const uint32_t *indices, VfxSortCamera *camera);
void sort_records_340_005C5610(VfxSortRecord_340 *records, int32_t count,
                               const uint32_t *indices, VfxSortCamera *camera);
void sort_records_308_005CC290(VfxSortRecord_308 *records, int32_t count,
                               const uint32_t *indices, VfxSortCamera *camera);

// LIKELY: emitter-side owner of 004E21E0 ([ebp+8]).
struct VfxSpawnOwner {
    uint8_t _reserved_00[0x68];  // +0x00
    uint32_t field_68;        // +0x68
    uint8_t _reserved_6C[0x8];   // +0x6C
    uint32_t divisor_74;      // +0x74 modulus of the step counter
    uint8_t _reserved_78[0x4];   // +0x78
    uint8_t flag_7C;          // +0x7C
};

// LIKELY: config object of 004E21E0 ([ebp+0xC]).
struct VfxSpawnConfig {
    uint8_t _reserved_00[0x18];  // +0x00
    float dt_18;              // +0x18
    uint8_t _reserved_1C[0xE4];  // +0x1C
    uint8_t flag_100;         // +0x100
    uint8_t _reserved_101[0x2F]; // +0x101
    uint8_t flag_130;         // +0x130
};

// LIKELY: per-emitter spawn state of 004E21E0 (ESI).
struct VfxSpawnState {
    float accumulator_00;     // +0x00
    uint32_t field_04;       // +0x04
    uint32_t field_08;       // +0x08
    uint32_t count_0C;       // +0x0C
    float scale_10;          // +0x10
};

// 004E21E0
int32_t vfx_particle_spawn_timer_004E21E0(VfxSpawnOwner *owner, VfxSpawnConfig *config,
                                          VfxSpawnState *state, VfxHashState *rng);

// LIKELY: basis matrix of the billboard update family (EBX). Each instance
// uses one divisor dword and one axis quadruple; the union is named here.
struct VfxBasisMatrix {
    uint32_t divisor_04;      // +0x04
    uint32_t field_08;        // +0x08 (cont-vfx6: 004D83A0 family)
    uint8_t _reserved_0C[0xC]; // +0x0C
    uint32_t divisor_18;      // +0x18
    uint8_t _reserved_1C[0xC]; // +0x1C
    uint32_t divisor_28;      // +0x28
    uint8_t _reserved_2C[0x14]; // +0x2C
    float axis_40;            // +0x40
    float axis_44;            // +0x44
    float axis_48;            // +0x48
    float axis_4C;            // +0x4C
    uint8_t _reserved_50[0x14]; // +0x50
    float axis_64;            // +0x64
    float axis_68;            // +0x68
    float axis_6C;            // +0x6C
    float axis_70;            // +0x70
    float axis_78;            // +0x78
    float axis_7C;            // +0x7C
    float axis_80;            // +0x80
    float axis_84;            // +0x84
    float axis_88;            // +0x88
    float axis_8C;            // +0x8C
    float axis_90;            // +0x90
    float axis_94;            // +0x94
};

// LIKELY: config object of the billboard update family ([ebp+0xC]).
struct VfxBillboardConfig {
    uint8_t _reserved_00[0x2D]; // +0x00
    uint8_t flag_2D;          // +0x2D gate
    uint8_t _reserved_2E[0x32]; // +0x2E
    uint8_t flag_60;          // +0x60
    uint8_t _reserved_61[0xF];  // +0x61
    uint32_t field_70;        // +0x70
    uint8_t _reserved_74[0x1C]; // +0x74
    float range_90;          // +0x90 (cont-vfx6: 004D83A0 family lower bound)
    float range_94;          // +0x94 (cont-vfx6: 004D83A0 family upper bound)
};

// LIKELY: the 4x4 float matrix read as VfxQuadMatrix (EAX): 0x80 bytes.
struct VfxQuadMatrix {
    float m[0x20];            // +0x00..+0x7C
};

// LIKELY: particle position record of the billboard update family (EDI).
struct VfxParticle {
    float field_00;           // +0x00
    float field_04;           // +0x04
    float field_08;           // +0x08
    uint8_t _reserved_0C[0x4];  // +0x0C
    float field_10;           // +0x10
    float field_14;           // +0x14
    float field_18;           // +0x18
    uint8_t _reserved_1C[0x4];  // +0x1C
    float field_20;           // +0x20
    float field_24;           // +0x24
    float field_28;           // +0x28
    float field_2C;           // +0x2C
    float field_30;           // +0x30 center of the range test
    uint8_t _reserved_34[0xC];  // +0x34
    float field_40;           // +0x40
    float field_44;           // +0x44
    float field_48;           // +0x48
    float field_4C;           // +0x4C
    float scale_50;           // +0x50
};

// LIKELY: delta argument of the 004C5CB0 billboard-update family; only
// +0x18 is read.
struct VfxDelta {
    uint8_t _reserved_00[0x18];  // +0x00
    float field_18;           // +0x18
};

// 004C54F0 family: billboard position updates.
void vfx_billboard_helper_004C54F0(float *out, VfxBillboardConfig *cfg, float delta,
                                   const VfxMatrix4 *object, const VfxQuadMatrix *quad,
                                   VfxParticle *part, VfxBasisMatrix *basis);
void vfx_billboard_helper_004D7BB0(float *out, VfxBillboardConfig *cfg, float delta,
                                   const VfxMatrix4 *object, const VfxQuadMatrix *quad,
                                   VfxParticle *part, VfxBasisMatrix *basis);
void network__helper_005D7290(float *out, VfxBillboardConfig *cfg, float delta,
                              const VfxMatrix4 *object, const VfxQuadMatrix *quad,
                              VfxParticle *part, VfxBasisMatrix *basis);
void vfx_billboard_helper_005D7E10(float *out, VfxBillboardConfig *cfg, float delta,
                                   const VfxMatrix4 *object, const VfxQuadMatrix *quad,
                                   VfxParticle *part, VfxBasisMatrix *basis);
void vfx_billboard_helper_004C5CB0(float *out, VfxBillboardConfig *cfg, VfxDelta *delta,
                                   const VfxMatrix4 *object, const VfxQuadMatrix *quad,
                                   VfxParticle *part, VfxBasisMatrix *basis);
void vfx_billboard_helper_004D85F0(float *out, VfxBillboardConfig *cfg, VfxDelta *delta,
                                   const VfxMatrix4 *object, const VfxQuadMatrix *quad,
                                   VfxParticle *part, VfxBasisMatrix *basis);
void vfx_billboard_helper_005D8910(float *out, VfxBillboardConfig *cfg, VfxDelta *delta,
                                   const VfxMatrix4 *object, const VfxQuadMatrix *quad,
                                   VfxParticle *part, VfxBasisMatrix *basis);
void network__helper_005D9B00(float *out, VfxBillboardConfig *cfg, VfxDelta *delta,
                              const VfxMatrix4 *object, const VfxQuadMatrix *quad,
                              VfxParticle *part, VfxBasisMatrix *basis);

// LIKELY: owner of the curve-billboard quad builder 004C4BA0 (EAX/EDI).
struct VfxCurveQuadOwner {
    uint8_t _reserved_00[0x3C];  // +0x00
    uint32_t field_3C;        // +0x3C selector low
    float scale_40;          // +0x40
    uint8_t curve_44;        // +0x44 curve block start (curve_eval EDX)
    uint8_t _reserved_45[0x7];   // +0x45
    uint32_t field_4C;        // +0x4C selector high (times 4)
    float vec_50[4];         // +0x50 vec4 copied to out+8 by 005DBAE0 cases 0/1
    uint8_t block_60;        // +0x60 source block of 004D4490
};

// LIKELY: curve source record of 004C4BA0 (ECX).
struct VfxCurveQuadSrc {
    uint8_t _reserved_00[0x18];  // +0x00
    float field_18;          // +0x18 added to out[1]
};

// LIKELY: record whose first dword feeds the curve evaluation (EBX).
struct VfxCurveQuadRec {
    float field_00;          // +0x00
};

// 004C4BA0
void vfx_curve_billboard_quad(VfxCurveQuadOwner *owner, VfxCurveQuadSrc *src,
                              float *out, VfxCurveQuadRec *rec);

// ---------------------------------------------------------------------------
// Reconstructed functions
// ---------------------------------------------------------------------------

// 004CCD80 family: curve-billboard element walks.
void vfx_curve_billboard_004CCD80(VfxCurveWalkOwner *self, void *arg);
void vfx_curve_billboard_004CD850(VfxCurveWalkOwner *self, void *arg);
void vfx_curve_billboard_004CE370(VfxCurveWalkOwner *self, void *arg);
void vfx_curve_billboard_004CFB20(VfxCurveWalkOwner *self, void *arg);
void vfx_curve_billboard_004D0690(VfxCurveWalkOwner *self, void *arg);

// 004C48E0 family: per-type geometry dispatchers.
void vfx_type_update_kernel_004C48E0(VfxGeometryOwner *owner, VfxGeometrySource *src, void *arg);
void vfx_type_update_kernel_004C4A40(VfxGeometryOwner *owner, VfxGeometrySource *src, void *arg);
void vfx_type_update_kernel_004D4DD0(VfxGeometryOwner *owner, VfxGeometrySource *src, void *arg);
void vfx_type_update_kernel_004D4F40(VfxGeometryOwner *owner, VfxGeometrySource *src, void *arg);
void vfx_type_update_kernel_004DB830(VfxGeometryOwner *owner, VfxGeometrySource *src, void *arg);
void vfx_type_update_kernel_004DB9A0(VfxGeometryOwner *owner, VfxGeometrySource *src, void *arg);
void vfx_type_update_kernel_004DBC00(VfxGeometryOwner *owner, VfxGeometrySource *src, void *arg);
void vfx_type_update_kernel_004DBD70(VfxGeometryOwner *owner, VfxGeometrySource *src, void *arg);
void vfx_type_update_kernel_004DBFD0(VfxGeometryOwner *owner, VfxGeometrySource *src, void *arg);
void vfx_type_update_kernel_004DC140(VfxGeometryOwner *owner, VfxGeometrySource *src, void *arg);

} // namespace mkdx::fx
