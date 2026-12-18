// vfx6.h - B14-fx continuation 6, group `vfx`.
// Layouts of the guest classes reached by this slice's reconstructions.
// Field offsets are the ones the lifted bodies prove; names are by role and
// marked LIKELY where no corpus class exists.
#pragma once

#include "types.h"
#include "vfx2.h"
#include "vfx3.h"

namespace mkdx::fx {

// LIKELY: source vertex array read by the curve-vertex builders
// 005E6420/005E6290. Proven fields only: the capacity bound at +0x00 and the
// two (base, stride) pairs used by the two instances (this+0x10/+0x14 in
// 005E6420, this+0x08/+0x0C in 005E6290).
struct VfxCurveVertexSource {
    int32_t capacity;      // +0x00  bound-checked before every vertex write
    uint8_t _reserved_04[0xC];
    uint8_t *source;       // +0x10  vertex array base (bytes)
    uint32_t stride;       // +0x14  bytes per source vertex index
};

// LIKELY: the same object seen by 005E6290, which uses the +0x08/+0x0C pair.
struct VfxCurveVertexSourceAlt {
    int32_t capacity;      // +0x00
    uint32_t _reserved_04;
    uint8_t *source;       // +0x08
    uint32_t stride;       // +0x0C
};

// LIKELY: owner of the per-element draw-list builders (004D4860 family).
// Only the fields the lifts prove: the draw-list source, the output stride
// and buffer, the particle record array and the writer context.
struct VfxDrawListSource;
struct VfxDrawElement;

struct VfxDrawListOwner {
    uint32_t field_00;              // +0x00
    VfxDrawListSource *source_04;   // +0x04
    uint8_t _reserved_08[0xC];      // +0x08
    uint32_t stride_14;            // +0x14 output bytes per begin index
    uint8_t _reserved_18[0xAC];     // +0x18
    uint8_t *records_C4;           // +0xC4 0xF8-stride particle record array
    uint8_t _reserved_C8[0x8];      // +0xC8
    uint8_t *buffer_D0;            // +0xD0 output buffer base
    uint8_t _reserved_D4[0x10];     // +0xD4
    uint32_t context_E4;           // +0xE4 argument of every record writer
};

// LIKELY: draw-list source (owner+0x04).
struct VfxDrawListSource {
    uint32_t field_00;             // +0x00
    uint32_t field_04;             // +0x04
    uint8_t _reserved_08[0x8];      // +0x08
    int32_t count_10;             // +0x10 min'd with 0x40 by the walker
    VfxDrawElement **elements_14;  // +0x14
};

// LIKELY: one draw element. Only the fields the 004D4860 family reads.
struct VfxDrawElement {
    uint32_t type_00;              // +0x00 classifier id
    uint8_t _reserved_04[0x38];     // +0x04
    int32_t kind_3C;              // +0x3C 0 = constant, 1 = curve
    float value_40;               // +0x40
    uint8_t curve_44[0x20];        // +0x44 curve source passed to 004C3FD0
};

// LIKELY: one 0xF8-stride particle record (contents outside this template).
struct VfxParticleRecord {
    uint8_t bytes[0xF8];
};

// LIKELY: the plane matrix of the 004D83A0 family (EDX): the first sixteen
// floats of the matrix start at +0x90.
struct VfxPlaneMatrix {
    uint8_t _reserved_00[0x90]; // +0x00
    float m[0x10];         // +0x90..+0xCC row-major 4x4
};

// LIKELY: the vec4 argument of the 004D83A0 family (EDI).
struct VfxVec4 {
    float x;               // +0x00
    float y;               // +0x04
    float z;               // +0x08
    float w;               // +0x0C
};

// Sheared strip copy: for each of `rows` rows, copies `strip_length` vertices
// from `self->source[self->stride * index]` to `out`, with w = 1.0.
// 005E6420: out travels in EAX, self in ECX, [ebp+8] = strip length,
// [ebp+0xC] = rows.
float *vfx_curve_vertex_build_b_005E6420(VfxCurveVertexSource *self, float *out,
                                         int32_t strip_length, int32_t rows);

// 005E6290: self in EDX, scale in ECX, [ebp+8] = out, [ebp+0xC] = strip length,
// [ebp+0x10] = rows. Each copied vertex is scaled component-wise by *scale.
float *vfx_curve_vertex_build_005E6290(VfxCurveVertexSourceAlt *self,
                                       const float *scale, float *out,
                                       int32_t strip_length, int32_t rows);

// LIKELY: element of the type-table dispatcher (004D0D70 family). The type id
// is the classifier input; the other fields are the ones the case bodies reach
// (through the target base) and are named by offset only.
struct VfxTypeElement {
    uint32_t type_00;              // +0x00
    uint8_t _reserved_04[0x24];     // +0x04
    uint32_t field_28;              // +0x28
    uint8_t _reserved_2C[0x54];     // +0x2C
    uint32_t field_80;              // +0x80
    uint32_t field_84;              // +0x84
    uint8_t _reserved_88[0x8];      // +0x88
    uint32_t field_90;              // +0x90
    uint8_t _reserved_94[0x28];     // +0x94
    int32_t field_BC;              // +0xBC
    uint8_t _reserved_C0[0x54];     // +0xC0
    uint8_t field_114;             // +0x114
};

// LIKELY: element array reached through VfxTypeTable::field_94.
struct VfxTypeElementArray {
    uint32_t field_00;             // +0x00
    VfxTypeElement **items_04;     // +0x04
};

// LIKELY: context argument of the type dispatchers.
struct VfxElementContext {
    uint8_t _reserved_0000[0x11C];  // +0x00
    uint8_t flag_11C;              // +0x11C
};

// 004D0D70: selector-driven element dispatcher.
void vfx_element_dispatch_004D0D70(VfxTypeTable *self,
                                   VfxElementContext *context);

// 004DA700: fills 0x50-byte matrix records and the 0x80-stride entry array.
void vfx_fill_matrix_records_004DA700(uint8_t *matrix_base, int32_t count,
                                      const uint32_t *indices,
                                      uint8_t *entry_array);

// 005E4150: initializer of the 0x2EC-byte pool state block.
void vfx_pool_state_init_005E4150(VfxPoolState2ec *self);

// 004BF780: vec3 helper (normalize a difference and scale it).
int32_t vec3_basis_interpolate_004BF780(Vec3Fields *out_a, Vec3Fields *out_b,
                                        const Vec3Fields *a,
                                        const Vec3Fields *b,
                                        const float *radius, const float *k);

// 004BF540: ray/plane helper (see the source comment).
int32_t vec3_lerp_004BF540(const VfxVec4 *a, const Vec3Fields *b,
                          const Vec3Fields *c, Vec3Fields *out_point,
                          VfxVec4 *out_dir, float limit, float plane_x,
                          float plane_y, float plane_z);

// 004D83A0 family: billboard-to-plane position updates. Register ABI:
// ECX = basis, ESI = object matrix, EDX = plane matrix, EDI = vec4,
// EBX = out; [ebp+8] = out, [ebp+0xC] = config.
void vfx_billboard_helper_004D83A0(float *out, VfxBillboardConfig *cfg,
                                   const VfxMatrix4 *object,
                                   const VfxPlaneMatrix *plane,
                                   const VfxVec4 *vec, VfxBasisMatrix *basis);
void vfx_billboard_helper_005D91B0(float *out, VfxBillboardConfig *cfg,
                                   const VfxMatrix4 *object,
                                   const VfxPlaneMatrix *plane,
                                   const VfxVec4 *vec, VfxBasisMatrix *basis);
void network__helper_005D98A0(float *out, VfxBillboardConfig *cfg,
                              const VfxMatrix4 *object,
                              const VfxPlaneMatrix *plane,
                              const VfxVec4 *vec, VfxBasisMatrix *basis);

// 004D4860 family: register a record range, then append draw records.
void vfx_hash_table_register_range_004D4860(VfxDrawListOwner *owner,
                                            int32_t begin, int32_t end);
void vfx_hash_table_register_range_004D6EE0(VfxDrawListOwner *owner,
                                            int32_t begin, int32_t end);
void vfx_hash_table_register_range_004D7360(VfxDrawListOwner *owner,
                                            int32_t begin, int32_t end);
void vfx_hash_table_register_range_004D77E0(VfxDrawListOwner *owner,
                                            int32_t begin, int32_t end);

} // namespace mkdx::fx
