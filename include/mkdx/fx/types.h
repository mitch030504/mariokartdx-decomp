// Generated from docs/validation/RE/types/full-1141/mkdx_types.h
// (the 1,141-class corpus). Struct names are C++-style; the original
// corpus name is in the comment above each struct, field offsets in
// the trailing comments. Do not edit by hand.
#pragma once

#include "common.h"

namespace mkdx::fx {

// mkdx_camera_params_1a8 - from the full-1141 corpus
// lanes at +0x134 (copied as 24 dwords by 0x00405160), orthographic * flag at +0x194 and ortho bounds at +0x198.
struct CameraParams1a8 {
    float position[3];                              // +0x0 +0x0000 CONFIRMED block+0x00..0x08
    float target[3];                                // +0xC +0x000C CONFIRMED block+0x0C..0x14
    float up[3];                                    // +0x18 +0x0018 CONFIRMED block+0x18..0x20
    float fov;                                      // +0x24 +0x0024 CONFIRMED block+0x24 = [0xA17B3C]
    float aspect;                                   // +0x28 +0x0028 CONFIRMED block+0x28 = screen width/height
    float near_plane;                               // +0x2C +0x002C CONFIRMED block+0x2C = [0x98BE38]
    float far_plane;                                // +0x30 +0x0030 CONFIRMED block+0x30 = [0xA17B38]
    float matrix_world[0x10];                       // +0x34 +0x0034 CONFIRMED identity 4x4 written by 0x00831650
    float matrix_view[0x10];                        // +0x74 +0x0074 CONFIRMED identity 4x4 written by 0x00831650
    float matrix_projection[0x10];                  // +0xB4 +0x00B4 CONFIRMED identity 4x4 written by 0x00831650
    float matrix_view_projection[0x10];             // +0xF4 +0x00F4 CONFIRMED identity 4x4 written by 0x00831650
    float frustum_planes[0x18];                     // +0x134 +0x0134 CONFIRMED 24 floats copied by 0x00405160 from block+0x134
    uint8_t ortho_projection;                       // +0x194 +0x0194 CONFIRMED byte cleared by 0x00831650; branches perspective/ortho
    uint8_t _reserved_0195[0x3];                    // +0x195 +0x0195..0x0198
    float ortho_bounds[4];                          // +0x198 +0x0198 CONFIRMED four floats zeroed by 0x00831650
};

// mkdx_cl_vfx_instance - from the full-1141 corpus
// clVfxInstance - CONFIRMED * per-emitter instance; all mutable state is in the 0xDC block at +0
struct clVfxInstance {
    void *state;                                    // +0x0 +0x0000 CONFIRMED
    void *asset;                                    // +0x4 +0x0004 CONFIRMED
    uint8_t field_008;                              // +0x8 +0x0008 CONFIRMED
    uint8_t alive;                                  // +0x9 +0x0009 CONFIRMED
    uint8_t _reserved_000A[0x2];                    // +0xA +0x000A..0x000C
    float field_00C;                                // +0xC +0x000C CONFIRMED
    float field_010;                                // +0x10 +0x0010 CONFIRMED
    float field_014;                                // +0x14 +0x0014 CONFIRMED
    float field_018;                                // +0x18 +0x0018 CONFIRMED
    float field_01C;                                // +0x1C +0x001C CONFIRMED
    float field_020;                                // +0x20 +0x0020 CONFIRMED
    float field_024;                                // +0x24 +0x0024 CONFIRMED
    float field_028;                                // +0x28 +0x0028 CONFIRMED
    float field_02C;                                // +0x2C +0x002C CONFIRMED
    float field_030;                                // +0x30 +0x0030 CONFIRMED
    float field_034;                                // +0x34 +0x0034 CONFIRMED
    float field_038;                                // +0x38 +0x0038 CONFIRMED
    float field_03C;                                // +0x3C +0x003C CONFIRMED
    float field_040;                                // +0x40 +0x0040 CONFIRMED
    float field_044;                                // +0x44 +0x0044 CONFIRMED
    float field_048;                                // +0x48 +0x0048 CONFIRMED
    float field_04C;                                // +0x4C +0x004C CONFIRMED
    float field_050;                                // +0x50 +0x0050 CONFIRMED
    float field_054;                                // +0x54 +0x0054 CONFIRMED
    float field_058;                                // +0x58 +0x0058 CONFIRMED
    uint8_t _reserved_005C[0x4];                    // +0x5C +0x005C..0x0060
    float fade_distance;                            // +0x60 +0x0060 CONFIRMED
    float cull_distance_sq;                         // +0x64 +0x0064 CONFIRMED
    uint32_t aux_68;                                // +0x68 +0x0068 CONFIRMED
    uint8_t _reserved_006C[0x8];                    // +0x6C +0x006C..0x0074
    CameraParams1a8 subobj_074;                     // +0x74 +0x0074 CONFIRMED embedded camera parameter block (0x1A8 B) initialised by 0x008314E0 with ecx=esi+0x74 at 0x004C0BE9 in clVfxInstance ctor L_004C0B60
    uint8_t _reserved_021C[0x14];                   // +0x21C +0x021C..0x0230
    uint32_t field_230;                             // +0x230 +0x0230 CONFIRMED
    uint32_t field_234;                             // +0x234 +0x0234 CONFIRMED
    uint8_t _reserved_0238[0x4];                    // +0x238 +0x0238..0x023C
    uint8_t flag_23C;                               // +0x23C +0x023C CONFIRMED
    uint8_t _reserved_023D[0x3];                    // +0x23D +0x023D..0x0240
};

// mkdx_cl_vfx_instance_state - from the full-1141 corpus
// clVfxInstanceState - CONFIRMED * 0xDC state block pointed to by clVfxInstance+0
struct clVfxInstanceState {
    uint8_t _reserved_0000[0x48];                   // +0x0 +0x0000..0x0048
    uint32_t flags;                                 // +0x48 +0x0048 CONFIRMED
    uint32_t divisor;                               // +0x4C +0x004C CONFIRMED
    uint8_t _reserved_0050[0x4];                    // +0x50 +0x0050..0x0054
    float world_matrix[0x10];                       // +0x54 +0x0054 CONFIRMED
    float tint[4];                                  // +0x94 +0x0094 CONFIRMED
    float age;                                      // +0xA4 +0x00A4 CONFIRMED
    uint8_t _reserved_00A8[0x34];                   // +0xA8 +0x00A8..0x00DC
};

// mkdx_vfx_pool_state_2ec - from the full-1141 corpus
// x1AC..0x1B8, 0x1D8..0x1E0, 0x200..0x208 and 0x218..0x278 are not written * by this function and stay reserved.
struct VfxPoolState2ec {
    float values_000[0x6B];                         // +0x0 +0x0000..0x01AC CONFIRMED 107 float dwords written by L_005E4150
    uint8_t _reserved_01AC[0xC];                    // +0x1AC +0x01AC..0x01B8
    float values_1B8[8];                            // +0x1B8 +0x01B8..0x01D8 CONFIRMED 8 float dwords written by L_005E4150
    uint8_t _reserved_01D8[0x8];                    // +0x1D8 +0x01D8..0x01E0
    float values_1E0[8];                            // +0x1E0 +0x01E0..0x0200 CONFIRMED 8 float dwords written by L_005E4150
    uint8_t _reserved_0200[0x8];                    // +0x200 +0x0200..0x0208
    float values_208[4];                            // +0x208 +0x0208..0x0218 CONFIRMED 4 float dwords written by L_005E4150
    uint8_t _reserved_0218[0x60];                   // +0x218 +0x0218..0x0278
    float values_278[0x1D];                         // +0x278 +0x0278..0x02EC CONFIRMED 29 float dwords written by L_005E4150
};

// mkdx_vfx_pool_state_54 - from the full-1141 corpus
// x54-byte state block at clVfxPool+0x34C, initialised by 0x004C0870 (called from the clVfxPool ctor 0x005E44D0)
struct VfxPoolState54 {
    uint32_t field_00;                              // +0x0 +0x0000 CONFIRMED 0x004C0870 writes 0
    uint8_t field_04;                               // +0x4 +0x0004 CONFIRMED 0x004C0870 writes 0
    uint8_t _reserved_0005[0x3];                    // +0x5 +0x0005..0x0008
    float float_08;                                 // +0x8 +0x0008 CONFIRMED 0x004C0870 writes 0.0
    float float_0C;                                 // +0xC +0x000C CONFIRMED 0x004C0870 writes 0.0
    float float_10;                                 // +0x10 +0x0010 CONFIRMED 0x004C0870 writes 0.0
    float float_14;                                 // +0x14 +0x0014 CONFIRMED 0x004C0870 writes 0.0
    float float_18;                                 // +0x18 +0x0018 CONFIRMED 0x004C0870 writes 0.0
    float float_1C;                                 // +0x1C +0x001C CONFIRMED 0x004C0870 writes 0.0
    float float_20;                                 // +0x20 +0x0020 CONFIRMED 0x004C0870 writes 0.0
    float float_24;                                 // +0x24 +0x0024 CONFIRMED 0x004C0870 writes 0.0
    float float_28;                                 // +0x28 +0x0028 CONFIRMED 0x004C0870 writes 0.0
    float float_2C;                                 // +0x2C +0x002C CONFIRMED 0x004C0870 writes 0.0
    float float_30;                                 // +0x30 +0x0030 CONFIRMED 0x004C0870 writes 0.0
    float float_34;                                 // +0x34 +0x0034 CONFIRMED 0x004C0870 writes 1.0
    uint32_t field_38;                              // +0x38 +0x0038 CONFIRMED 0x004C0870 writes 0
    uint32_t field_3C;                              // +0x3C +0x003C CONFIRMED 0x004C0870 writes 0
    uint32_t field_40;                              // +0x40 +0x0040 CONFIRMED 0x004C0870 writes 0
    uint8_t _reserved_0044[0x10];                   // +0x44 +0x0044..0x0054
};

// mkdx_cl_vfx_pool - from the full-1141 corpus
// clVfxPool - CONFIRMED * effect pool owned by clVfxManager+0x38; subobjects at +0x38 and +0x34C are opaque
struct clVfxPool {
    uint8_t _reserved_0000[0x4];                    // +0x0 +0x0000..0x0004
    uint32_t field_004;                             // +0x4 +0x0004 CONFIRMED
    uint32_t field_008;                             // +0x8 +0x0008 CONFIRMED
    uint32_t field_00C;                             // +0xC +0x000C CONFIRMED
    uint32_t field_010;                             // +0x10 +0x0010 CONFIRMED
    uint32_t field_014;                             // +0x14 +0x0014 CONFIRMED
    void *lists_18[8];                              // +0x18 +0x0018 CONFIRMED
    VfxPoolState2ec matrix_block_038;               // +0x38 +0x0038 CONFIRMED embedded 0x2EC-byte state block initialised by L_005E4150 (call 0x005E4511 from ctor L_005E44D0)
    uint16_t word_324;                              // +0x324 +0x0324 CONFIRMED
    uint8_t _reserved_0326[0xE];                    // +0x326 +0x0326..0x0334
    uint32_t field_334;                             // +0x334 +0x0334 CONFIRMED
    uint32_t table_count;                           // +0x338 +0x0338 CONFIRMED
    uint8_t _reserved_033C[0x10];                   // +0x33C +0x033C..0x034C
    VfxPoolState54 subobject_34C;                   // +0x34C +0x034C CONFIRMED initialised by 0x004C0870 from ctor 0x005E44D0
    void *tables_3A0[6];                            // +0x3A0 +0x03A0 CONFIRMED
    uint32_t field_3B8;                             // +0x3B8 +0x03B8 CONFIRMED
    uint8_t _reserved_03BC[0x4];                    // +0x3BC +0x03BC..0x03C0
    void *emitter_list;                             // +0x3C0 +0x03C0 CONFIRMED
    uint32_t emitter_count;                         // +0x3C4 +0x03C4 CONFIRMED
    uint8_t _reserved_03C8[0x4];                    // +0x3C8 +0x03C8..0x03CC
    uint8_t flag_3CC;                               // +0x3CC +0x03CC CONFIRMED
    uint8_t _reserved_03CD[0x3];                    // +0x3CD +0x03CD..0x03D0
};

// mkdx_cl_effects - from the full-1141 corpus
// e at +0x00 and first member at +0x04, and their proven sizes (clFogCube 0x60, clShadowCube 0x60, clDirLightCub
struct clEffects {
    uint8_t _reserved_0000[0x1];                    // +0x0 +0x0000..0x0001
};

// mkdx_xelib_cl_effect_base - from the full-1141 corpus
// cal slots: the array is bounded at the first non-function dword (see the bounded-slot rule in type-headers.md)
struct XelibClEffectBase {
    void *vtable;                                   // +0x0 +0x0000 CONFIRMED
    uint32_t field_04;                              // +0x4 +0x0004 CONFIRMED
    uint32_t field_08;                              // +0x8 +0x0008 CONFIRMED
    int32_t current_layer;                          // +0xC +0x000C CONFIRMED init -1; <0 selects the flat tables
    uint32_t field_010;                             // +0x10 +0x0010 CONFIRMED
    uint32_t field_014;                             // +0x14 +0x0014 CONFIRMED
    void *flat_effects[0x80];                       // +0x18 +0x0018 CONFIRMED
    void *flat_layer;                               // +0x218 +0x0218 CONFIRMED
    uint32_t table_21C[0x80];                       // +0x21C +0x021C CONFIRMED 0x80 dwords zeroed by ctor loop 0x00838B74/0x00838B85 (esi-0x10200 = this+0x21C)
    void *layer_effects[0x4000];                    // +0x41C +0x041C CONFIRMED
    void *layers[0x80];                             // +0x1041C +0x1041C CONFIRMED
    uint32_t field_1061C;                           // +0x1061C +0x1061C CONFIRMED render-pass state; alpha rendering compares it to 2 at 0x6E66D1
};

// mkdx_cl_effect_retouch - from the full-1141 corpus
// DAC; L_00421470 fills 12 D3D10 effect-variable pointers at +0x10620..+0x1064C; L_0042A930 destroys the object.
struct clEffectRetouch : XelibClEffectBase {
    void *texture_diffuse;                          // +0x10620 +0x10620 CONFIRMED lookup key 0x0099DC78 'g_texture_diffuse'
    void *texture_sub;                              // +0x10624 +0x10624 CONFIRMED lookup key 0x0099ED28 'g_texture_sub'
    void *weight;                                   // +0x10628 +0x10628 CONFIRMED lookup key 0x0099ED38 'g_weight'
    void *width;                                    // +0x1062C +0x1062C CONFIRMED lookup key 0x0099ED44 'g_width'
    void *height;                                   // +0x10630 +0x10630 CONFIRMED lookup key 0x0099ED4C 'g_height'
    void *offset_x;                                 // +0x10634 +0x10634 CONFIRMED lookup key 0x0099ED58 'g_offsetX'
    void *offset_y;                                 // +0x10638 +0x10638 CONFIRMED lookup key 0x0099ED64 'g_offsetY'
    void *brightness;                               // +0x1063C +0x1063C CONFIRMED lookup key 0x0099ED70 'g_brightness'
    void *contrast;                                 // +0x10640 +0x10640 CONFIRMED lookup key 0x0099EA54 'g_contrast'
    void *pickup_uv;                                // +0x10644 +0x10644 CONFIRMED lookup key 0x0099ED80 'g_pickup_uv'
    void *pickup_dist;                              // +0x10648 +0x10648 CONFIRMED lookup key 0x0099ED8C 'g_pickup_dist'
    void *mixing;                                   // +0x1064C +0x1064C CONFIRMED lookup key 0x0099ED9C 'g_mixing'
};

// mkdx_bm3_mass_primitive_9c - from the full-1141 corpus
// BD0 at 0x008A0BD3): * word +0, dwords +4..+0x70, dwords +0x74/+0x78, floats +0x7C..+0x98 (1.0 at +0x88/+0x98).
struct Bm3MassPrimitive9c {
    uint16_t field_00;                              // +0x0 +0x0000 CONFIRMED word zeroed by sub-ctor 0x0089C844
    uint8_t _reserved_0002[0x2];                    // +0x2 +0x0002..0x0004
    uint32_t dwords_04[0x1C];                       // +0x4 +0x0004 CONFIRMED 28 dwords zeroed by sub-ctor 0x0089C847..0x0089C8CD (+0x04..+0x70)
    float floats_74[0xA];                           // +0x74 +0x0074 CONFIRMED 10 floats written by sub-ctor: dwords 0 at +0x74/+0x78, 0.0 at +0x7C/+0x80/+0x84/+0x8C/+0x90/+0x94, 1.0 at +0x88/+0x98
};

// mkdx_bm3_emitter_mass_particle_base - from the full-1141 corpus
// oat) in ctor L_008A0BD0; no literal push 0x11C allocation found. All fields verified against ctor/dtor bodies.
struct Bm3EmitterMassParticleBase {
    void *vtable;                                   // +0x0 +0x0000 CONFIRMED Base vtable installed by ctor
    uint32_t field_04;                              // +0x4 +0x0004 CONFIRMED
    uint32_t field_08;                              // +0x8 +0x0008 CONFIRMED
    Bm3MassPrimitive9c primitive_element;           // +0xC +0x000C CONFIRMED Embedded sub-object (0x9C B) initialised by sub-ctor L_0089C840 called with this+0x0C from emitter ctor L_008A0BD0; see mkdx_bm3_mass_primitive_9c
    uint32_t field_a8;                              // +0xA8 +0x00A8 CONFIRMED
    uint32_t field_ac;                              // +0xAC +0x00AC CONFIRMED
    uint8_t field_b0;                               // +0xB0 +0x00B0 CONFIRMED
    uint8_t _reserved_00B1[0x3];                    // +0xB1 +0x00B1..0x00B4
    uint32_t field_b4;                              // +0xB4 +0x00B4 CONFIRMED
    uint32_t field_b8;                              // +0xB8 +0x00B8 CONFIRMED
    uint32_t field_bc;                              // +0xBC +0x00BC CONFIRMED
    void *particle_buffer;                          // +0xC0 +0x00C0 CONFIRMED Released by dtor L_0089EE50
    uint32_t field_c4;                              // +0xC4 +0x00C4 CONFIRMED
    uint32_t field_c8;                              // +0xC8 +0x00C8 CONFIRMED
    uint32_t field_cc;                              // +0xCC +0x00CC CONFIRMED Returned by vtable slot 2 (L_0089DAB0)
    uint32_t field_d0;                              // +0xD0 +0x00D0 CONFIRMED
    uint32_t field_d4;                              // +0xD4 +0x00D4 CONFIRMED
    uint32_t max_particles;                         // +0xD8 +0x00D8 CONFIRMED Initialized to 10
    uint32_t field_dc;                              // +0xDC +0x00DC CONFIRMED
    uint32_t field_e0;                              // +0xE0 +0x00E0 CONFIRMED
    uint32_t field_e4;                              // +0xE4 +0x00E4 CONFIRMED
    float field_e8;                                 // +0xE8 +0x00E8 CONFIRMED
    uint32_t rng_seed0;                             // +0xEC +0x00EC CONFIRMED Xorshift32 constant 0x75BCD15
    uint32_t rng_seed1;                             // +0xF0 +0x00F0 CONFIRMED Xorshift32 constant 0x159A55E5
    uint32_t rng_seed2;                             // +0xF4 +0x00F4 CONFIRMED Xorshift32 constant 0x1F123BB5
    uint32_t rng_seed3;                             // +0xF8 +0x00F8 CONFIRMED Xorshift32 constant 0x5491333
    uint8_t enabled;                                // +0xFC +0x00FC CONFIRMED Initialized to 1
    uint8_t _reserved_00FD[0x7];                    // +0xFD +0x00FD..0x0104
    void *element_block;                            // +0x104 +0x0104 CONFIRMED Pointer to the 0x18C-byte elements constructed by L_0089C5F0.
    uint32_t element_group_stride;                  // +0x108 +0x0108 CONFIRMED 0x4A4 bytes per group of three 0x18C-byte elements.
    void *index_buffer;                             // +0x10C +0x010C CONFIRMED Released by dtor L_0089EE50
    float particle_capacity;                        // +0x110 +0x0110 CONFIRMED Used in vtable slot 12 (L_0089DAC0) for bounds checking
    uint32_t particle_stride;                       // +0x114 +0x0114 CONFIRMED Used in vtable slot 12 (L_0089DAC0) for pointer arithmetic
    float particle_lifetime;                        // +0x118 +0x0118 CONFIRMED
};

// mkdx_bm3_emitter_mass_particle - from the full-1141 corpus
// d path touches an offset >= 0x11C, and allocation size is resource-driven ([res+0x10]+0x10), so 0x11C is a pro
struct Bm3EmitterMassParticle : Bm3EmitterMassParticleBase {
};

// bm3_render_element_base - from the full-1141 corpus
// x00 is proven (installed by deleting dtor 0x0089C5A0); no operator-new/push site exists, so size 4 is a floor.
struct Bm3RenderElementBase {
    void *vtable;                                   // +0x0 +0x0000 CONFIRMED vtable 0x00A1650C installed at 0x0089C5AB; re-installed on the deleting path before the free call through [0x00943480]; ret 4
};

// mkdx_bm3_primitive_element - from the full-1141 corpus
// . L_0089DD40 allocates a SpriteElement of that size, and L_0089E840 constructs QuadElement at the same stride.
struct Bm3PrimitiveElement : Bm3RenderElementBase {
    int32_t field_04;                               // +0x4 +0x0004 CONFIRMED record+0x04 zero-initialized dword (esi=0) in ctor 0x0089F2D0
    int32_t field_08;                               // +0x8 +0x0008 CONFIRMED record+0x08 zero-initialized dword (esi=0)
    int32_t field_0c;                               // +0xC +0x000C CONFIRMED record+0x0c zero-initialized dword (esi=0)
    int32_t field_10;                               // +0x10 +0x0010 CONFIRMED record+0x10 zero-initialized dword (esi=0)
    int32_t field_14;                               // +0x14 +0x0014 CONFIRMED record+0x14 zero-initialized dword (esi=0)
    uint32_t element_kind;                          // +0x18 +0x0018 CONFIRMED set to 3 by MassParticleElement ctor; zeroed by the embedded subobject ctor L_0089C840
    int32_t field_1c;                               // +0x1C +0x001C CONFIRMED record+0x1c zero-initialized dword (esi=0)
    int32_t field_20;                               // +0x20 +0x0020 CONFIRMED record+0x20 zero-initialized dword (esi=0)
    float scale;                                    // +0x24 +0x0024 CONFIRMED float zeroed (0.0f) by the shared ctor; no reader observed, semantic role inferred
    void *resource;                                 // +0x28 +0x0028 CONFIRMED written from edx by ctor; dereferenced by L_0089C5D0 (+0x30), L_0089C5E0 (+0x50) and L_0089C730 (+0x4C)
};

// mkdx_bm3_mass_particle_element - from the full-1141 corpus
// 0089EF70 advances 0x18C per element and writes its buffer pointer and group stride into the enclosing emitter.
struct Bm3MassParticleElement : Bm3PrimitiveElement {
    uint8_t _reserved_002C[0x50];                   // +0x2C +0x002C..0x007C
    uint32_t reserved_7c;                           // +0x7C +0x007C CONFIRMED unused: only ctor zero-init; no reader/writer in 1.18.16; zeroed by ctor; no other reader/writer in the lift
    uint32_t reserved_80;                           // +0x80 +0x0080 CONFIRMED unused: only ctor zero-init; no reader/writer in 1.18.16; zeroed by ctor; no other reader/writer in the lift
    uint8_t _reserved_0084[0x4];                    // +0x84 +0x0084..0x0088
    float transform[0x10];                          // +0x88 +0x0088 CONFIRMED 4x4 identity matrix written by ctor (1.0f on diagonal at 0x88/0x9C/0xB0/0xC4, 0.0f elsewhere)
    float rotation[4];                              // +0xC8 +0x00C8 CONFIRMED quaternion initialized to (0,0,0,1) by ctor
    float position[4];                              // +0xD8 +0x00D8 CONFIRMED vec4 zeroed by ctor
    uint8_t _reserved_00E8[0x2C];                   // +0xE8 +0x00E8..0x0114
    float quat_114[4];                              // +0x114 +0x0114 CONFIRMED quaternion initialized to (0,0,0,1) by ctor
    uint8_t _reserved_0124[0x4];                    // +0x124 +0x0124..0x0128
    float quat_128[4];                              // +0x128 +0x0128 CONFIRMED quaternion initialized to (0,0,0,1) by ctor
    uint8_t _reserved_0138[0x34];                   // +0x138 +0x0138..0x016C
    float quat_16c[4];                              // +0x16C +0x016C CONFIRMED quaternion initialized to (0,0,0,1) by ctor
    float quat_17c[4];                              // +0x17C +0x017C CONFIRMED quaternion initialized to (0,0,0,1) by ctor; highest ctor write ends at +0x18C
};

// bm3_emitter_particle_base - from the full-1141 corpus
// ; no push 0x88 allocation exists (factory 0x0089E050 allocates a runtime size from [descriptor+0x10]), so 0x88
struct Bm3EmitterParticleBase {
    void *vtable;                                   // +0x0 +0x0000 CONFIRMED RTTI vtable 0x00A1667C (13 slots); re-installed by dtor 0x0089E9F0
    void *owner;                                    // +0x4 +0x0004 CONFIRMED guest pointer zeroed by ctor; sibling quad instantiation of this template base stores the owning emitter here (0x0089D410)
    uint32_t element_owner_id;                      // +0x8 +0x0008 CONFIRMED zeroed by ctor; sibling instantiation copies it into every generated element
    uint8_t _reserved_000C[0x8];                    // +0xC +0x000C..0x0014
    uint32_t field_14;                              // +0x14 +0x0014 CONFIRMED zeroed by ctor; no consumer observed on this class
    uint32_t field_18;                              // +0x18 +0x0018 CONFIRMED zeroed by ctor; no consumer observed on this class
    uint8_t flag_1C;                                // +0x1C +0x001C CONFIRMED byte flag cleared by ctor
    uint8_t _reserved_001D[0x3];                    // +0x1D +0x001D..0x0020
    void *buffer_20;                                // +0x20 +0x0020 CONFIRMED allocator-owned block, freed and nulled by cleanup 0x008A08C0
    void *buffer_24;                                // +0x24 +0x0024 CONFIRMED allocator-owned block, freed and nulled by cleanup 0x008A08C0
    uint32_t field_28;                              // +0x28 +0x0028 CONFIRMED zeroed by ctor
    void *buffer_2C;                                // +0x2C +0x002C CONFIRMED allocator-owned block, freed and nulled by dtor 0x0089E9F0
    uint32_t field_30;                              // +0x30 +0x0030 CONFIRMED zeroed by ctor
    uint32_t field_34;                              // +0x34 +0x0034 CONFIRMED zeroed by ctor
    uint32_t particle_count;                        // +0x38 +0x0038 CONFIRMED returned verbatim by vtable slot 2 (0x0088BE40); derived slot 6 (0x0089D940) passes it to 0x0089EA70
    uint32_t field_3C;                              // +0x3C +0x003C CONFIRMED zeroed by ctor
    uint32_t field_40;                              // +0x40 +0x0040 CONFIRMED zeroed by ctor
    uint32_t field_44;                              // +0x44 +0x0044 CONFIRMED initialized to 10 (0xA) by ctor; likely a default count/limit
    void *buffer_48;                                // +0x48 +0x0048 CONFIRMED allocator-owned block, freed and nulled by cleanup 0x008A08C0
    void *buffer_4C;                                // +0x4C +0x004C CONFIRMED allocator-owned block, freed and nulled by cleanup 0x008A08C0
    void *buffer_50;                                // +0x50 +0x0050 CONFIRMED allocator-owned block, freed and nulled by cleanup 0x008A08C0
    float field_54;                                 // +0x54 +0x0054 CONFIRMED float cleared with fldz
    uint32_t rng_state_x;                           // +0x58 +0x0058 CONFIRMED xorshift128 seed 123456789 (0x075BCD15)
    uint32_t rng_state_y;                           // +0x5C +0x005C CONFIRMED xorshift128 seed 362436069 (0x159A55E5)
    uint32_t rng_state_z;                           // +0x60 +0x0060 CONFIRMED xorshift128 seed 521288629 (0x1F123BB5)
    uint32_t rng_state_w;                           // +0x64 +0x0064 CONFIRMED xorshift128 seed 88675123 (0x05491333)
    uint8_t flag_68;                                // +0x68 +0x0068 CONFIRMED byte set to 1 by ctor, immediately after the xor128 state block
    uint8_t _reserved_0069[0x7];                    // +0x69 +0x0069..0x0070
    void *element_array;                            // +0x70 +0x0070 CONFIRMED heap block freed by dtor 0x0089E9F0; sibling quad instantiation allocates the 0x2C-byte render-element array here
    uint32_t element_bytes;                         // +0x74 +0x0074 CONFIRMED zeroed by ctor; sibling instantiation stores element_count*stride here alongside element_array
    void *buffer_78;                                // +0x78 +0x0078 CONFIRMED allocator-owned block, freed and nulled by dtor 0x0089E9F0
    float field_7C;                                 // +0x7C +0x007C CONFIRMED float cleared with fldz
    uint8_t flag_80;                                // +0x80 +0x0080 CONFIRMED byte flag cleared by ctor
    uint8_t _reserved_0081[0x3];                    // +0x81 +0x0081..0x0084
    float field_84;                                 // +0x84 +0x0084 CONFIRMED highest initialized field; float cleared with fstp
};

// mkdx_bm3_particle_element - from the full-1141 corpus
// table is L_0089EA70 (ParticleElement ctor, called from Particle__vslot6_00A16644 @0x0089D940); it installs 0x0
struct Bm3ParticleElement : Bm3PrimitiveElement {
};

// bm3_emitter_base_simpleparticle - from the full-1141 corpus
// ointers; no constant-size allocation exists (factory 0x0089E050 allocates [resource+0x10] bytes), so 0x84 is a
struct Bm3EmitterBaseSimpleparticle {
    void *vtable;                                   // +0x0 +0x0000 CONFIRMED RTTI vtable 0x00A166EC (13 slots); re-installed by dtor 0x0089EC20
    uint32_t field_04;                              // +0x4 +0x0004 CONFIRMED zeroed by ctor; no lifted reader for this instantiation
    uint32_t element_shared;                        // +0x8 +0x0008 CONFIRMED zeroed by ctor; 0x0089ECA0 copies [this+0x08] into every 0x2C-byte particle element at element+0x20
    uint8_t _reserved_000C[0x4];                    // +0xC +0x000C..0x0010
    uint32_t element_offset_cursor;                 // +0x10 +0x0010 CONFIRMED zeroed by ctor; 0x008A1390 resets it and advances it by per-element byte sizes while emitting 16-bit entries into the array at +0x18
    uint32_t element_bytes_total;                   // +0x14 +0x0014 CONFIRMED zeroed by ctor; 0x008A1390 accumulates per-element byte sizes here
    uint8_t flag_18;                                // +0x18 +0x0018 CONFIRMED byte store, cleared; 0x19..0x1B unmodelled padding
    uint8_t _reserved_0019[0x3];                    // +0x19 +0x0019..0x001C
    void *ptr_1C;                                   // +0x1C +0x001C CONFIRMED owning pointer: freed via allocator vtable [0xEC2B50]+8 then nulled by dtor body 0x008A0B10
    void *ptr_20;                                   // +0x20 +0x0020 CONFIRMED owning pointer: freed then nulled by dtor body 0x008A0B10
    uint32_t field_24;                              // +0x24 +0x0024 CONFIRMED zeroed by ctor
    void *ptr_28;                                   // +0x28 +0x0028 CONFIRMED owning pointer: freed by dtor 0x0089EC20 then nulled
    uint32_t field_2C;                              // +0x2C +0x002C CONFIRMED zeroed by ctor
    uint32_t field_30;                              // +0x30 +0x0030 CONFIRMED zeroed by ctor
    void *resource_desc;                            // +0x34 +0x0034 CONFIRMED vtable slot 2 getter 0x0089DA00 returns it; slot 6 (0x0089D9D0) forwards it to 0x0089ECA0 which reads the element count and sizes the particle array
    uint32_t field_38;                              // +0x38 +0x0038 CONFIRMED zeroed by ctor
    uint32_t field_3C;                              // +0x3C +0x003C CONFIRMED zeroed by ctor
    uint32_t capacity;                              // +0x40 +0x0040 CONFIRMED ctor default 10 (0xA), same default as every sibling instantiation
    void *ptr_44;                                   // +0x44 +0x0044 CONFIRMED owning pointer: freed then nulled by dtor body 0x008A0B10
    void *ptr_48;                                   // +0x48 +0x0048 CONFIRMED owning pointer: freed then nulled by dtor body 0x008A0B10
    void *ptr_4C;                                   // +0x4C +0x004C CONFIRMED owning pointer: freed then nulled by dtor body 0x008A0B10
    float float_50;                                 // +0x50 +0x0050 CONFIRMED x87 fldz store => 4-byte float
    uint32_t rng_x;                                 // +0x54 +0x0054 CONFIRMED xorshift128 state word x, canonical seed 123456789 (0x075BCD15)
    uint32_t rng_y;                                 // +0x58 +0x0058 CONFIRMED xorshift128 state word y, canonical seed 362436069 (0x159A55E5)
    uint32_t rng_z;                                 // +0x5C +0x005C CONFIRMED xorshift128 state word z, canonical seed 521288629 (0x1F123BB5)
    uint32_t rng_w;                                 // +0x60 +0x0060 CONFIRMED xorshift128 state word w, canonical seed 88675123 (0x05491333)
    uint8_t flag_64;                                // +0x64 +0x0064 CONFIRMED byte store, set to 1; 0x65..0x6B unmodelled (0x68 is an uninitialised hole)
    uint8_t _reserved_0065[0x7];                    // +0x65 +0x0065..0x006C
    void *particle_array;                           // +0x6C +0x006C CONFIRMED owning pointer: allocated by 0x0089ECA0 (count*0x2C bytes of 0x2C-byte elements), freed by dtor 0x0089EC20
    uint32_t particle_array_bytes;                  // +0x70 +0x0070 CONFIRMED zeroed by ctor; 0x0089ECA0 stores element_count*0x2C here
    void *ptr_74;                                   // +0x74 +0x0074 CONFIRMED owning pointer: freed by dtor 0x0089EC20
    float float_78;                                 // +0x78 +0x0078 CONFIRMED x87 fldz store => 4-byte float
    uint8_t flag_7C;                                // +0x7C +0x007C CONFIRMED byte store, cleared
    uint8_t _reserved_007D[0x3];                    // +0x7D +0x007D..0x0080
    float float_80;                                 // +0x80 +0x0080 CONFIRMED last ctor store; highest proven byte is 0x83 => floor size 0x84
};

// bm3_emitter_simple_particle_v0 - from the full-1141 corpus
// 008A2180/L_008A2960 call it and then overwrite [this+0] with 0x00A166B4 (sites 0x0089E156 / 0x008A2260 / 0x008
struct Bm3EmitterSimpleParticleV0 : Bm3EmitterBaseSimpleparticle {
};

// mkdx_bm3_simple_particle_element - from the full-1141 corpus
// fields at +0x80/+0x84 extend the object to 0x88. No push 0x88 allocation site exists in the lift, so 0x88 is a
struct Bm3SimpleParticleElement : Bm3PrimitiveElement {
};

// mkdx_cl_effect_alpha_rendering - from the full-1141 corpus
// or L_004155B0 at 0x00406783; ctor installs vtable 0x0099D8A4 and initialises every own field 0x10620..0x10814.
struct clEffectAlphaRendering : XelibClEffectBase {
    void *render_target;                            // +0x10620 +0x10620 CONFIRMED zeroed by ctor; null-checked then [ptr+0x10C] invoked during render
    uint32_t state_dword_10624;                     // +0x10624 +0x10624 CONFIRMED zeroed by ctor, no other observed use
    uint32_t state_dword_10628;                     // +0x10628 +0x10628 CONFIRMED zeroed by ctor, no other observed use
    uint8_t _reserved_1062C[0x4];                   // +0x1062C +0x1062C..0x10630
    void *pass_param_block_30;                      // +0x10630 +0x10630 CONFIRMED interface ptr; vtable[0x6C](obj, param+0x30) in set_pass_param; pointee ID3D10EffectVectorVariable*
    void *pass_param_block_00;                      // +0x10634 +0x10634 CONFIRMED interface ptr; vtable[0x6C](obj, param+0x00) in set_pass_param; pointee ID3D10EffectVectorVariable*
    void *pass_param_block_10;                      // +0x10638 +0x10638 CONFIRMED interface ptr; vtable[0x6C](obj, param+0x10) in set_pass_param; pointee ID3D10EffectVectorVariable*
    void *pass_param_float_20;                      // +0x1063C +0x1063C CONFIRMED interface ptr; vtable[0x64](obj, float param+0x20); pointee ID3D10EffectScalarVariable*
    void *pass_param_float_40;                      // +0x10640 +0x10640 CONFIRMED interface ptr; vtable[0x64](obj, float param+0x40); pointee ID3D10EffectScalarVariable*
    uint8_t _reserved_10644[0xC];                   // +0x10644 +0x10644..0x10650
    void *pass_param_vec4_58;                       // +0x10650 +0x10650 CONFIRMED interface ptr; vtable[0x6C](obj, param+0x58) or zero vec4; pointee ID3D10EffectVectorVariable*
    uint8_t _reserved_10654[0x8];                   // +0x10654 +0x10654..0x1065C
    void *blend_state_target;                       // +0x1065C +0x1065C CONFIRMED interface ptr; vtable[0x64](obj, param[0]) in set_blend_state
    void *world_matrix_target;                      // +0x10660 +0x10660 CONFIRMED interface ptr; vtable[0x64](obj, matrix built from render ctx +0x34)
    void *view_matrix_target;                       // +0x10664 +0x10664 CONFIRMED interface ptr; vtable[0x64](obj, matrix built from render ctx +0xF4)
    void *param_dword_10_target;                    // +0x10668 +0x10668 CONFIRMED interface ptr; vtable[0x64](obj, param+0x10)
    void *param_matrix_target;                      // +0x1066C +0x1066C CONFIRMED interface ptr; vtable[0x64](obj, 16 dwords copied from render ctx +0x34)
    void *param_ptr_f4_target;                      // +0x10670 +0x10670 CONFIRMED interface ptr; vtable[0x64](obj, render ctx +0xF4)
    void *texture_target;                           // +0x10674 +0x10674 CONFIRMED interface ptr; vtable[0x74](obj, 0/1) and vtable[0x74](obj, index) in set_texture; pointee ID3D10EffectScalarVariable*
    uint8_t _reserved_10678[0x4];                   // +0x10678 +0x10678..0x1067C
    void *texture_stage_1;                          // +0x1067C +0x1067C CONFIRMED interface ptr; vtable[0x64](obj, param+0x04) when stage count >= 1
    void *texture_stage_2;                          // +0x10680 +0x10680 CONFIRMED interface ptr; vtable[0x64](obj, param+0x08) when stage count >= 2; pointee ID3D10EffectMatrixVariable*
    void *texture_stage_3;                          // +0x10684 +0x10684 CONFIRMED interface ptr; vtable[0x64](obj, param+0x0C) when stage count >= 3; pointee ID3D10EffectMatrixVariable*
    void *texture_stage_4;                          // +0x10688 +0x10688 CONFIRMED interface ptr; vtable[0x64](obj, param+0x10) when stage count >= 4; newly recovered in this pass; pointee ID3D10EffectMatrixVariable*
    void *texture_stage_5;                          // +0x1068C +0x1068C CONFIRMED interface ptr; vtable[0x64](obj, param+0x14) when stage count >= 5; newly recovered in this pass; pointee ID3D10EffectMatrixVariable*
    void *texture_stage_6;                          // +0x10690 +0x10690 CONFIRMED interface ptr; vtable[0x64](obj, param+0x18) when stage count >= 6; newly recovered in this pass; pointee ID3D10EffectMatrixVariable*
    void *texture_bind_target;                      // +0x10694 +0x10694 CONFIRMED interface ptr; vtable[0x74](obj, param[0]) first call in set_texture; pointee ID3D10EffectScalarVariable*
    void *param_ptr_10c_target;                     // +0x10698 +0x10698 CONFIRMED interface ptr; vtable[0x64](obj, render_target->[0x10C])
    uint8_t _reserved_1069C[0x18];                  // +0x1069C +0x1069C..0x106B4
    void *default_state_target;                     // +0x106B4 +0x106B4 CONFIRMED interface ptr; vtable[0x64](obj, global[0xEAD0B0]->[0x1414]) fallback path; pointee ID3D10EffectShaderResourceVariable*
    uint8_t _reserved_106B8[0x1C];                  // +0x106B8 +0x106B8..0x106D4
    void *effect_state_target;                      // +0x106D4 +0x106D4 CONFIRMED interface ptr; vtable[0x64](obj, param+0x34 -> [0x10C]) when effect state present; pointee ID3D10EffectShaderResourceVariable*
    uint8_t _reserved_106D8[0x10];                  // +0x106D8 +0x106D8..0x106E8
    void *alpha_target;                             // +0x106E8 +0x106E8 CONFIRMED interface ptr; vtable[0x64](obj, float param+0x0C clamped to [0,1])
    uint32_t current_technique_index;               // +0x106EC +0x106EC CONFIRMED returned verbatim by vtable slot 10
    void *vec4_target_0;                            // +0x106F0 +0x106F0 CONFIRMED interface ptr; vtable[0x74](obj, vec4 from render ctx +0/+4/+8, w=0)
    void *index_target;                             // +0x106F4 +0x106F4 CONFIRMED interface ptr; vtable[0x74](obj, param[0]+1)
    uint8_t _reserved_106F8[0x34];                  // +0x106F8 +0x106F8..0x1072C
    void *float_target_4;                           // +0x1072C +0x1072C CONFIRMED interface ptr; vtable[0x64](obj, float param+0x04)
    uint8_t _reserved_10730[0x8];                   // +0x10730 +0x10730..0x10738
    void *byte_flag_target;                         // +0x10738 +0x10738 CONFIRMED interface ptr; vtable[0x84](obj, byte flag at 0x107C0)
    void *vec4_const_target;                        // +0x1073C +0x1073C CONFIRMED interface ptr; vtable[0x6C](obj, vec4 with w from 0x0099269C)
    void *vec4_ptr_target;                          // +0x10740 +0x10740 CONFIRMED interface ptr; vtable[0x6C](obj, &stack vec4)
    uint8_t _reserved_10744[0x24];                  // +0x10744 +0x10744..0x10768
    void *technique_state_table[0x16];              // +0x10768 +0x10768 CONFIRMED 22 pointers zeroed by ctor (0x10768..0x107BC); element 21 read by L_00418770
    uint8_t byte_flag;                              // +0x107C0 +0x107C0 CONFIRMED byte zeroed by ctor, movzx'd and passed to byte_flag_target vtable[0x84]
    uint8_t _reserved_107C1[0x3];                   // +0x107C1 +0x107C1..0x107C4
    uint32_t state_dword_107C4;                     // +0x107C4 +0x107C4 CONFIRMED zeroed by ctor, no other observed use
    uint32_t state_dword_107C8;                     // +0x107C8 +0x107C8 CONFIRMED zeroed by ctor, no other observed use
    uint32_t state_dword_107CC;                     // +0x107CC +0x107CC CONFIRMED zeroed by ctor, no other observed use
    uint32_t state_dword_107D0;                     // +0x107D0 +0x107D0 CONFIRMED zeroed by ctor, no other observed use
    uint32_t state_dword_107D4;                     // +0x107D4 +0x107D4 CONFIRMED zeroed by ctor, no other observed use
    uint32_t state_dword_107D8;                     // +0x107D8 +0x107D8 CONFIRMED zeroed by ctor, no other observed use
    float state_float_107DC;                        // +0x107DC +0x107DC CONFIRMED initialised to 1.0f by ctor
    float state_float_107E0;                        // +0x107E0 +0x107E0 CONFIRMED initialised to 1.0f by ctor
    float state_float_107E4;                        // +0x107E4 +0x107E4 CONFIRMED initialised to 0.0f by ctor
    float state_float_107E8;                        // +0x107E8 +0x107E8 CONFIRMED initialised to 0.0f by ctor
    float state_float_107EC;                        // +0x107EC +0x107EC CONFIRMED initialised to 0.0f by ctor
    float state_float_107F0;                        // +0x107F0 +0x107F0 CONFIRMED initialised to 0.0f by ctor
    uint32_t state_dword_107F4;                     // +0x107F4 +0x107F4 CONFIRMED zeroed by ctor, no other observed use
    uint32_t state_dword_107F8;                     // +0x107F8 +0x107F8 CONFIRMED zeroed by ctor, no other observed use
    uint8_t state_byte_107FC;                       // +0x107FC +0x107FC CONFIRMED byte zeroed by ctor, no other observed use
    uint8_t _reserved_107FD[0x3];                   // +0x107FD +0x107FD..0x10800
    uint32_t texture_index_base;                    // +0x10800 +0x10800 CONFIRMED compared against 0 and used as index base (base + param*2) in set_texture
    uint32_t state_dword_10804;                     // +0x10804 +0x10804 CONFIRMED zeroed by ctor, no other observed use
    uint8_t effect_state_applied;                   // +0x10808 +0x10808 CONFIRMED cleared at entry of set_pass_param, set to 1 when effect_state_target path taken
    uint8_t _reserved_10809[0x3];                   // +0x10809 +0x10809..0x1080C
    uint32_t blend_state_index;                     // +0x1080C +0x1080C CONFIRMED selected blend state; falls back to 0x10810 then 0x10814
    uint32_t blend_state_fallback_a;                // +0x10810 +0x10810 CONFIRMED cleared by reset_counters, read as first fallback by set_blend_state
    uint32_t blend_state_fallback_b;                // +0x10814 +0x10814 CONFIRMED cleared by reset_counters, read as second fallback by set_blend_state
};

// xelib_cl_resource - from the full-1141 corpus
// proven floor of 4; exactness is corroborated by all four modelled subclasses (clCSVObject 0x8, clTexture 0x144
struct XelibClResource {
    void *vtable;                                   // +0x0 +0x0000 CONFIRMED vtable 0x0099CFBC installed by dtor 0x004154F0; identical store in vtable-init thunk 0x00415560 (`mov dword ptr [ecx], 0x99cfbc`) and in every derived ctor tail (0x008338F0, 0x00836BB0, 0x0085A817, 0x
};

// xelib_cl_texture - from the full-1141 corpus
// ng dtor 0x00677620; layout fully covered by ctor 0x00836AD0, copy-ctor 0x00414B90, dtor body 0x00836BD0 and lo
struct XelibClTexture : XelibClResource {
    uint32_t texture_type;                          // +0x4 +0x0004 CONFIRMED ctor writes default 5; vslot7 0x004123A0 overwrites it when the incoming value is non-negative
    char name[0x104];                               // +0x8 +0x0008 CONFIRMED strcpy_s(&this->0x08, 0x104, src) at 0x00836C50, 0x00836D40, 0x00836CD0 and 0x00412340; copy-ctor 0x00414B90 rep-movsd 0x41 dwords from +0x08
    void *texture;                                  // +0x10C +0x010C CONFIRMED COM texture interface; out-param of loader [0x943770]/[0x943778] in 0x00836C50/0x00836E10/0x00836ED0; released via vtable[+8] in 0x00836BD0
    void *resource_ptr_110;                         // +0x110 +0x0110 CONFIRMED COM interface pointer zeroed by ctor and released via vtable[+8] in 0x00836BD0; no writer observed in the inspected member functions
    void *resource_ptr_114;                         // +0x114 +0x0114 CONFIRMED COM interface pointer zeroed by ctor and released via vtable[+8] in 0x00836BD0; no writer observed in the inspected member functions
    uint32_t desc_0;                                // +0x118 +0x0118 CONFIRMED start of the 24-byte descriptor block filled by virtual call [tex->vtable+0x20](tex, &this->0x118) at 0x00836C50, 0x00836ED0 and 0x00836F20
    uint32_t desc_1;                                // +0x11C +0x011C CONFIRMED descriptor dword 1; compared against 0 and 9 in 0x00836F20 (state/format selector)
    uint32_t desc_2;                                // +0x120 +0x0120 CONFIRMED descriptor dword 2
    uint32_t desc_3;                                // +0x124 +0x0124 CONFIRMED descriptor dword 3
    uint32_t desc_4;                                // +0x128 +0x0128 CONFIRMED descriptor dword 4
    uint32_t desc_5;                                // +0x12C +0x012C CONFIRMED descriptor dword 5 (block ends at 0x130)
    int32_t hresult;                                // +0x130 +0x0130 CONFIRMED HRESULT: E_NOTIMPL (0x80004001) in ctor, E_FAIL (0x80004005) in 0x00836BD0, result of loader calls in 0x00836C50/0x00836D80/0x00836E10/0x00836ED0; sign-tested with js
    uint8_t is_valid;                               // +0x134 +0x0134 CONFIRMED set to 1 after a successful load (0x00836E10, 0x00836CD0); tested and cleared in 0x00836B40
    uint8_t dirty_flag;                             // +0x135 +0x0135 CONFIRMED cleared whenever the name buffer is (re)assigned (0x00836C50, 0x00836D40, 0x00836CD0, 0x00412340)
    uint8_t _reserved_0136[0x2];                    // +0x136 +0x0136..0x0138
    void *resource_view;                            // +0x138 +0x0138 CONFIRMED COM interface pointer zeroed by ctor and released via vtable[+8] in 0x00836BD0
    uint32_t image_width;                           // +0x13C +0x013C CONFIRMED first dword of the 2-dword image-info struct returned by loader [0x943774]; stored at 0x00836DF5 and 0x00836EA1, cleared in 0x00836BD0
    uint32_t image_height;                          // +0x140 +0x0140 CONFIRMED second dword of the 2-dword image-info struct returned by loader [0x943774]; stored at 0x00836DEC and 0x00836EAD, cleared in 0x00836BD0
};

// mkdx_cl_effect_cascade_depth_buffer_shadow - from the full-1141 corpus
// uilds embedded xelib::clTexture at +0x10620 and a 3x0x1A8 cascade array at +0x1076C; dtor 0x00418C30 frees it.
struct clEffectCascadeDepthBufferShadow : XelibClEffectBase {
    XelibClTexture shadow_texture;                  // +0x10620 +0x10620 CONFIRMED Embedded xelib::clTexture (0x144 bytes): ctor does lea ecx,[esi+0x10620] then call 0x00836AD0 at 0x00418BA0 which stores vtable 0x0099CF98 (RTTI xelib::clTexture); 0x10620+0x144 = 0x10764 exactly where the next fie
    void *depth_target;                             // +0x10764 +0x10764 CONFIRMED Zeroed by ctor; read in vtable slot 1 (0x00419720) as an object pointer whose virtual method at vtable+0x64 is invoked with the incoming argument.
    void *cascade_target;                           // +0x10768 +0x10768 CONFIRMED Zeroed by ctor; read in 0x004196C0, which transforms a point with the cascade matrix via 0x004188E0 and then calls the object's virtual method at vtable+0x64.
    void *cascade_array;                            // +0x1076C +0x1076C CONFIRMED Ctor allocates 0x4FC bytes = 4 + 3*0x1A8 (count 3 at [ptr-4], elements built by 0x008314E0, dtor 0x00625D90) and stores the element pointer here; dtor 0x00418C30 frees it via 0x008C69E3 + operator del
    int32_t cascade_count;                          // +0x10770 +0x10770 CONFIRMED Ctor stores literal 3 (matches the 3-element cascade array at +0x1076C).
    int32_t shadow_map_size;                        // +0x10774 +0x10774 CONFIRMED Ctor stores literal 0x400 (1024), consistent with a cascade shadow-map resolution.
    int32_t cascade_index;                          // +0x10778 +0x10778 CONFIRMED Ctor stores 0; begin_pass (vtable slot 13, 0x00419550) uses it as the index into the global cascade cache at 0x00EAF4B0 (stride 0x1A8, current index +0xEEC, element pointer +0xEE8).
};

// cl_effect_deferred_rendering - from the full-1141 corpus
// rs at 0x10FC0/0x10FF4/0x110E4/0x111B4; size 0x1120C proven by push 0x1120C in clRenderManager__ctor 0x00406330
struct clEffectDeferredRendering : XelibClEffectBase {
    uint8_t _reserved_10620[0x4];                   // +0x10620 +0x10620..0x10624
    XelibClTexture pass_object_array[7];            // +0x10624 +0x10624 CONFIRMED 7 sub-objects of 0x144 built via push 0x144/push 7/call 0x008C6920 (ctor 0x00836AD0); destroyed in 0x0041AEC0 loop with stride 0x144  array of 7 x 0x144 xelib_cl_texture built by 0x008C6920 (element ctor 0x00836AD0) in L_00419740
    void *interface_ptr_10F00;                      // +0x10F00 +0x10F00 CONFIRMED object pointer, virtual method at vtable+0x74
    uint32_t field_10F04;                           // +0x10F04 +0x10F04 CONFIRMED lifted rd32 in L_0041D610
    uint32_t field_10F08;                           // +0x10F08 +0x10F08 CONFIRMED lifted rd32 in L_0041D610
    uint8_t _reserved_10F0C[0x24];                  // +0x10F0C +0x10F0C..0x10F30
    void *interface_ptr_10F30;                      // +0x10F30 +0x10F30 CONFIRMED object pointer, virtual method at vtable+0x74
    void *interface_ptr_10F34;                      // +0x10F34 +0x10F34 CONFIRMED object pointer, virtual method at vtable+0x64
    void *interface_ptr_10F38;                      // +0x10F38 +0x10F38 CONFIRMED object pointer dereferenced for vtable call (vtable+0x64) in L_0041CD30 at 0x0041CE7E
    void *interface_ptr_10F3C;                      // +0x10F3C +0x10F3C CONFIRMED object pointer dereferenced for vtable call (vtable+0x64) in L_0041CD30 at 0x0041CEA2
    void *interface_ptr_10F40;                      // +0x10F40 +0x10F40 CONFIRMED object pointer dereferenced for vtable call (vtable+0x64) in L_0041CD30 at 0x0041CEB8
    void *interface_ptr_10F44;                      // +0x10F44 +0x10F44 CONFIRMED object pointer dereferenced for vtable call (vtable+0x6C) in L_0041CD30 at 0x0041CEED
    void *interface_ptr_10F48;                      // +0x10F48 +0x10F48 CONFIRMED slot 1 of 7 interface pointers read by set_light_list
    void *interface_ptr_10F4C;                      // +0x10F4C +0x10F4C CONFIRMED slot 2 of 7 interface pointers read by set_light_list
    void *interface_ptr_10F50;                      // +0x10F50 +0x10F50 CONFIRMED slot 3 of 7 interface pointers read by set_light_list
    void *interface_ptr_10F54;                      // +0x10F54 +0x10F54 CONFIRMED slot 4 of 7 interface pointers read by set_light_list
    void *interface_ptr_10F58;                      // +0x10F58 +0x10F58 CONFIRMED slot 5 of 7 interface pointers read by set_light_list
    void *interface_ptr_10F5C;                      // +0x10F5C +0x10F5C CONFIRMED slot 6 of 7 interface pointers read by set_light_list
    void *interface_ptr_10F60;                      // +0x10F60 +0x10F60 CONFIRMED 7th interface pointer, virtual method at vtable+0x74
    uint8_t _reserved_10F64[0x30];                  // +0x10F64 +0x10F64..0x10F94
    void *interface_ptr_10F94;                      // +0x10F94 +0x10F94 CONFIRMED object pointer dereferenced for vtable call (vtable+0x64) in L_0041CD30 at 0x0041CF25
    void *interface_ptr_10F98;                      // +0x10F98 +0x10F98 CONFIRMED object pointer dereferenced for vtable call (vtable+0x64) in L_0041CD30 at 0x0041CF3A
    void *interface_ptr_10F9C;                      // +0x10F9C +0x10F9C CONFIRMED object pointer dereferenced for vtable call (vtable+0x64) in L_0041CD30 at 0x0041CF75
    void *interface_ptr_10FA0;                      // +0x10FA0 +0x10FA0 CONFIRMED object pointer dereferenced for vtable call (vtable+0x74) in L_0041CD30 at 0x0041CF91
    uint8_t _reserved_10FA4[0x10];                  // +0x10FA4 +0x10FA4..0x10FB4
    uint32_t field_10FB4;                           // +0x10FB4 +0x10FB4 CONFIRMED lifted rd32 in L_0041D610
    uint8_t _reserved_10FB8[0x8];                   // +0x10FB8 +0x10FB8..0x10FC0
    void *owned_ptr_10FC0;                          // +0x10FC0 +0x10FC0 CONFIRMED owned object released via virtual dtor in L_0041AEC0
    uint8_t _reserved_10FC4[0x30];                  // +0x10FC4 +0x10FC4..0x10FF4
    void *owned_ptr_10FF4;                          // +0x10FF4 +0x10FF4 CONFIRMED zeroed in ctor, released via virtual dtor in L_0041AEC0
    uint8_t _reserved_10FF8[0x38];                  // +0x10FF8 +0x10FF8..0x11030
    uint32_t zero_init_block_11030[0x1B];           // +0x11030 +0x11030 CONFIRMED 27 dwords zeroed by ctor (0x11030..0x11098)
    uint8_t _reserved_1109C[0x34];                  // +0x1109C +0x1109C..0x110D0
    uint32_t zero_init_block_110D0[6];              // +0x110D0 +0x110D0 CONFIRMED 6 dwords zeroed by ctor; last dword 0x110E4 is an owned pointer freed in L_0041AEC0
    void *sub_object_ptr_110E8;                     // +0x110E8 +0x110E8 CONFIRMED object pointer: read at 0x0041B2DB and 0x0041B33D, then used as a polymorphic object ([obj] is its vtable, [vtable+0x10] is called)
    uint8_t _reserved_110EC[0x4C];                  // +0x110EC +0x110EC..0x11138: rest of the 0x50-byte ctor-memset block; no other lifted access
    uint32_t zero_init_block_11138[0xC];            // +0x11138 +0x11138 CONFIRMED 12 dwords zeroed by ctor (0x11138..0x11164)
    uint32_t zero_init_block_11168[5];              // +0x11168 +0x11168 CONFIRMED 5 dwords zeroed by ctor (0x11168..0x11178)
    uint32_t zero_init_block_1117C[7];              // +0x1117C +0x1117C CONFIRMED 7 dwords zeroed by ctor (0x1117C..0x11194)
    float float_params_11198[6];                    // +0x11198 +0x11198 CONFIRMED 6 floats: 0.0, const 0x0099265C, 1.0, 0.0, 0.0, 0.0
    uint8_t _reserved_111B0[0x4];                   // +0x111B0 +0x111B0..0x111B4
    uint32_t owned_ptr_block_111B4[4];              // +0x111B4 +0x111B4 CONFIRMED 4 dwords zeroed by ctor; first dword 0x111B4 is an owned pointer freed in L_0041AEC0
    uint32_t zero_init_block_111C4[3];              // +0x111C4 +0x111C4 CONFIRMED 3 dwords zeroed by ctor (0x111C4..0x111CC)
    float unit_scale_111D0[2];                      // +0x111D0 +0x111D0 CONFIRMED 2 floats initialised to 1.0, 1.0
    float zero_floats_111D8[4];                     // +0x111D8 +0x111D8 CONFIRMED 4 floats initialised to 0.0
    uint32_t zero_init_block_111E8[6];              // +0x111E8 +0x111E8 CONFIRMED 6 dwords zeroed by ctor (0x111E8..0x111FC)
    uint32_t zero_init_block_11200[2];              // +0x11200 +0x11200 CONFIRMED 2 dwords zeroed by ctor; also cleared in L_0041B070
    uint32_t mrt_slot;                              // +0x11208 +0x11208 CONFIRMED current MRT handle read by set_mrt_slot (vtable slot 15)
};

// mkdx_cl_effect_depth_buffer_shadow - from the full-1141 corpus
// or L_0041DA00 installs vtable 0x0099E40C and zeroes 0x10624..0x10658 plus byte 0x1065C, writing -1 to 0x10620.
struct clEffectDepthBufferShadow : XelibClEffectBase {
    int32_t cascade_index;                          // +0x10620 +0x10620 CONFIRMED ctor writes -1; set_cascade L_0041E2E0 stores arg; get_pass L_0041E240 tests sign and decrements to select a cascade
    void *shadow_map;                               // +0x10624 +0x10624 CONFIRMED ctor zeroes it; set_shadow_params L_0041DA80 dereferences it and dispatches [obj+0x90]/[obj+0x60]
    void *cascade_shadows[8];                       // +0x10628 +0x10628 CONFIRMED 8 contiguous per-cascade shadow objects 0x10628..0x10644, all zeroed by ctor; L_0041E160 binds each via vtable+0x64
    void *depth_target;                             // +0x10648 +0x10648 CONFIRMED bound with arg->[0] through its vtable+0x64
    void *cascade_target;                           // +0x1064C +0x1064C CONFIRMED bound with arg->[0x10] through its vtable+0x64
    void *cascade_target_secondary;                 // +0x10650 +0x10650 CONFIRMED second target bound with the same arg->[0x10] through its vtable+0x64
    void *state_block;                              // +0x10654 +0x10654 CONFIRMED receives a boolean through its vtable+0x84 (flag_1065c && arg->[0x64]==1)
    void *shadow_texture;                           // +0x10658 +0x10658 CONFIRMED bound with arg->[0x34]->[0x10c] through its vtable+0x64
    uint8_t shadow_pass_enabled;                    // +0x1065C +0x1065C CONFIRMED byte flag tested in slot 2; ctor zeroes it
    uint8_t _reserved_1065D[0x3];                   // +0x1065D +0x1065D..0x10660
};

// mkdx_cl_effect_forward_rendering - from the full-1141 corpus
// _ctor (0x00406330) does `push 0x10678` -> operator new 0x00830CA0 -> call ctor 0x0041E2F0, proving sizeof == 0
struct clEffectForwardRendering : XelibClEffectBase {
    void *param_10620;                              // +0x10620 +0x10620 CONFIRMED zeroed in ctor; released in dtor 0x0041E790 via [vtable+8]; set through param object's [vtable+0x6C] in 0x0041E9C0
    void *param_10624;                              // +0x10624 +0x10624 CONFIRMED released in dtor via [vtable+8]; set through [vtable+0x6C] in 0x0041E9C0
    void *param_10628;                              // +0x10628 +0x10628 CONFIRMED released in dtor via [vtable+8]; set through [vtable+0x6C] in 0x0041E9C0
    void *param_1062C;                              // +0x1062C +0x1062C CONFIRMED released in dtor via [vtable+8]; set through [vtable+0x64] (float) in 0x0041E9C0
    void *param_10630;                              // +0x10630 +0x10630 CONFIRMED released in dtor via [vtable+8]; set through [vtable+0x64] (float) in 0x0041E9C0
    void *param_10634;                              // +0x10634 +0x10634 CONFIRMED released in dtor via [vtable+8]; set through [vtable+0x6C] in 0x0041E9C0
    void *param_10638;                              // +0x10638 +0x10638 CONFIRMED released in dtor via [vtable+8]; set through [vtable+0x6C] in 0x0041E9C0
    void *param_1063C;                              // +0x1063C +0x1063C CONFIRMED released in dtor via [vtable+8]; set through [vtable+0x6C] in 0x0041E9C0
    void *param_10640;                              // +0x10640 +0x10640 CONFIRMED zeroed in ctor; NOT released in dtor 0x0041E790 (non-owning handle); no setter observed in read bodies
    void *param_10644;                              // +0x10644 +0x10644 CONFIRMED released in dtor via [vtable+8]; set through [vtable+0x64] in 0x0041E790/0x0041E9C0
    void *param_10648;                              // +0x10648 +0x10648 CONFIRMED released in dtor via [vtable+8]; set through [vtable+0x64] in 0x0041E790/0x0041E9C0
    void *param_1064C;                              // +0x1064C +0x1064C CONFIRMED released in dtor via [vtable+8]; set through [vtable+0x64] in 0x0041E9C0
    uint32_t current_technique_index;               // +0x10650 +0x10650 CONFIRMED vtable slot 10 (0x0041E9B0) returns [ecx+0x10650]; written from effect+0x6C in 0x0041E9C0; not released in dtor -> scalar, not a pointer
    void *param_10654;                              // +0x10654 +0x10654 CONFIRMED released in dtor via [vtable+8]; dtor feeds byte [ebx+0x50C] through its [vtable+0x74] setter
    void *param_10658;                              // +0x10658 +0x10658 CONFIRMED released in dtor via [vtable+8]; set through [vtable+0x6C] from [ebx+0x488] in 0x0041E790
    void *param_1065C;                              // +0x1065C +0x1065C CONFIRMED released in dtor via [vtable+8]; set through [vtable+0x6C] from [ebx+0x498] in 0x0041E790
    void *param_10660;                              // +0x10660 +0x10660 CONFIRMED released in dtor via [vtable+8]; set through [vtable+0x6C] from [ebx+0x4A8] in 0x0041E790
    void *param_10664;                              // +0x10664 +0x10664 CONFIRMED released in dtor via [vtable+8]; set through [vtable+0x6C] in 0x0041E790/0x0041E9C0
    void *param_10668;                              // +0x10668 +0x10668 CONFIRMED released in dtor via [vtable+8]; set through [vtable+0x64] from float [ebx+0x4D8] in 0x0041E790
    void *param_1066C;                              // +0x1066C +0x1066C CONFIRMED released in dtor via [vtable+8]; dtor feeds byte [edi+0x10674] through its [vtable+0x84] setter
    void *param_block;                              // +0x10670 +0x10670 CONFIRMED vtable slot 15 set_param (0x0041EBA0) reads [ecx+0x10670] and forwards it to global 0x00EABAA8 via [vtable+0x68]; not released in dtor
    uint8_t param_flag;                             // +0x10674 +0x10674 CONFIRMED byte zeroed in ctor; read via movzx in 0x0041E790 (0x0041E955) and pushed as the flag argument of param_1066C's [vtable+0x84] setter
    uint8_t _reserved_10675[0x3];                   // +0x10675 +0x10675..0x10678
};

// cl_effect_god_ray_rendering - from the full-1141 corpus
// 9E71C (18 slots) installed by ctor 0x0041EC20; allocated via push 0x10688 in clRenderManager__ctor 0x00406330.
struct clEffectGodRayRendering : XelibClEffectBase {
    uint32_t current_technique_index;               // +0x10620 +0x10620 CONFIRMED zeroed by ctor; returned by vtable slot 10 getter 0x0041EE70
    uint32_t field_10624;                           // +0x10624 +0x10624 CONFIRMED zeroed by ctor; no other reference observed
    void *texture_base;                             // +0x10628 +0x10628 CONFIRMED zeroed by ctor
    void *resource_texture;                         // +0x1062C +0x1062C CONFIRMED zeroed by ctor
    void *add_mask;                                 // +0x10630 +0x10630 CONFIRMED zeroed by ctor
    void *center_pos;                               // +0x10634 +0x10634 CONFIRMED zeroed by ctor
    void *tu;                                       // +0x10638 +0x10638 CONFIRMED zeroed by ctor
    void *tv;                                       // +0x1063C +0x1063C CONFIRMED zeroed by ctor
    void *blur_power;                               // +0x10640 +0x10640 CONFIRMED zeroed by ctor
    void *translate;                                // +0x10644 +0x10644 CONFIRMED zeroed by ctor
    void *pinpoint_blur_move;                       // +0x10648 +0x10648 CONFIRMED zeroed by ctor
    void *texture;                                  // +0x1064C +0x1064C CONFIRMED zeroed by ctor; read by vtable slot 15 set_texture 0x0041EE80
    uint8_t field_10650;                            // +0x10650 +0x10650 CONFIRMED byte-zeroed by ctor (mov byte ptr [edx + 0x10650], al)
    uint8_t _reserved_10651[0x3];                   // +0x10651 +0x10651..0x10654
    uint32_t field_10654;                           // +0x10654 +0x10654 CONFIRMED zeroed by ctor
    void *layer_textures;                           // +0x10658 +0x10658 CONFIRMED zeroed by ctor
    void *field_1065C;                              // +0x1065C +0x1065C CONFIRMED zeroed by ctor
    void *field_10660;                              // +0x10660 +0x10660 CONFIRMED zeroed by ctor
    void *field_10664;                              // +0x10664 +0x10664 CONFIRMED zeroed by ctor
    void *render_target;                            // +0x10668 +0x10668 CONFIRMED zeroed by ctor
    void *field_1066C;                              // +0x1066C +0x1066C CONFIRMED zeroed by ctor
    float position_x;                               // +0x10670 +0x10670 CONFIRMED fstp 0.0 by ctor
    float position_y;                               // +0x10674 +0x10674 CONFIRMED fst 0.0 by ctor
    float position_z;                               // +0x10678 +0x10678 CONFIRMED fst 0.0 by ctor
    float blur_power_scale;                         // +0x1067C +0x1067C CONFIRMED fld1 -> 1.0 by ctor
    float blur_power_value;                         // +0x10680 +0x10680 CONFIRMED loaded from global 0x00A17DB0 by ctor
    uint32_t field_10684;                           // +0x10684 +0x10684 CONFIRMED zeroed by ctor; final dword, ends at allocation size 0x10688
};

// mkdx_cl_effect_lens_flare - from the full-1141 corpus
// `push 0x1064C` at 0x004067D0 then calls 0x0041F260, so size = 0x1064C = 67148 (base 0x10620 + 0x2C own bytes).
struct clEffectLensFlare : XelibClEffectBase {
    void *param_10620;                              // +0x10620 +0x10620 CONFIRMED Zeroed by ctor; L_0041F600 dereferences it as an object with a vtable and calls vtbl+0x6C with a float[4] argument.; pointee ID3D10EffectVectorVariable*
    void *param_10624;                              // +0x10624 +0x10624 CONFIRMED Zeroed by ctor; L_0041F600 calls vtbl+0x6C on it with the float[4] at [edi+4].; pointee ID3D10EffectVectorVariable*
    void *param_10628;                              // +0x10628 +0x10628 CONFIRMED Zeroed by ctor; L_0041F600 calls vtbl+0x6C on it with the float[4] at [edi+0x14].; pointee ID3D10EffectVectorVariable*
    void *param_1062C;                              // +0x1062C +0x1062C CONFIRMED Zeroed by ctor; L_0041F2C0 stores a virtual-call result here and later dereferences it as an object.; pointee ID3D10EffectMatrixVariable*
    void *param_10630;                              // +0x10630 +0x10630 CONFIRMED Zeroed by ctor; L_0041F4E0/L_0041F600 dereference it and call vtbl+0x64 with a float[4] argument.
    void *param_10634;                              // +0x10634 +0x10634 CONFIRMED Zeroed by ctor; L_0041F600 calls vtbl+0x64 on it with [edi+0x34]->+0x10C.; pointee ID3D10EffectShaderResourceVariable*
    void *param_10638;                              // +0x10638 +0x10638 CONFIRMED Zeroed by ctor; L_0041F600 calls vtbl+0x64 on it passing field_10648.; pointee ID3D10EffectShaderResourceVariable*
    void *param_1063C;                              // +0x1063C +0x1063C CONFIRMED Zeroed by ctor; L_0041F4E0 loads it and L_0041F600 calls vtbl+0x6C on it with a float[4] argument.
    void *texture;                                  // +0x10640 +0x10640 CONFIRMED Zeroed by ctor; vtable slot 15 clEffectLensFlare__set_texture (0x0041F720) reads it and forwards it as the texture argument of a scene-object virtual call.
    uint8_t flag_10644;                             // +0x10644 +0x10644 CONFIRMED Byte cleared by ctor (`mov byte ptr [edx+0x10644], al` with al=0); no reader observed in the lifted bodies.
    uint8_t _reserved_10645[0x3];                   // +0x10645 +0x10645..0x10648
    uint32_t param_10648;                           // +0x10648 +0x10648 CONFIRMED Dword cleared by ctor; L_0041F4E0/L_0041F600 read it and push it as an opaque argument to vtbl+0x64 on param_10638.
};

// mkdx_cl_effect_nam_cam - from the full-1141 corpus
// CA0, then runs ctor 0x0041F7A0 (base ctor 0x00838B20 + zeroes 9 dwords at +0x10620..+0x10640 + installs vtable
struct clEffectNamCam : XelibClEffectBase {
    void *texture_transform;                        // +0x10620 +0x10620 CONFIRMED bound from technique parameter name "g_texture_transform" (0x0099DB84) via get_parameter + accessor; also zeroed in ctor 0x0041F7A0
    void *texture_diffuse;                          // +0x10624 +0x10624 CONFIRMED zeroed by ctor; bound in 0x0041F7F0 from parameter name "g_texture_diffuse" (0x0099DC78)
    void *frame_tex;                                // +0x10628 +0x10628 CONFIRMED bound from parameter name "g_frame_tex" (0x0099E7F0) via accessor at vtbl+0x38
    void *outline;                                  // +0x1062C +0x1062C CONFIRMED bound from parameter name "g_outline" (0x0099E7FC); read by clRenderManager__set_render_target_uv_scale 0x004216D0
    void *draw_uv;                                  // +0x10630 +0x10630 CONFIRMED bound from parameter name "g_drawUV" (0x0099E808); read by 0x004216D0
    void *volume;                                   // +0x10634 +0x10634 CONFIRMED bound from parameter name "g_volume" (0x0099E814); read by 0x004216D0
    void *tex_size;                                 // +0x10638 +0x10638 CONFIRMED bound from parameter name "g_texSize" (0x0099E820); read by 0x004216D0
    void *reserved_param_handle;                    // +0x1063C +0x1063C CONFIRMED unused: only ctor zero-init; no reader/writer in 1.18.16; zeroed by ctor only; no reader/writer found in the lift (search for 0x1063c returns nothing) - slot kept so the 0x10640 count stays aligned
    uint32_t texture_count;                         // +0x10640 +0x10640 CONFIRMED written from the loop counter after enumerating the bound texture handles (0x0041F884)
};

// mkdx_cl_effect_projection_shadow - from the full-1141 corpus
// 066F2 -> six zeroed pointers at 0x10620..0x10634; released in L_004212D0 from clRenderManager dtor L_00407FF0.
struct clEffectProjectionShadow : XelibClEffectBase {
    void *camera;                                   // +0x10620 +0x10620 CONFIRMED zeroed by ctor at 0x004066F8; object exposes a 4x4 matrix at +0xF4 consumed by 0x004188E0 in vtable slot 0 0x004213F0; released in 0x004212D0 (0x004213D2)
    void *shadow_texture;                           // +0x10624 +0x10624 CONFIRMED zeroed by ctor at 0x004066FE; released via virtual +0x08 in 0x004212D0 (0x004213B5); concrete type unproven
    void *render_target;                            // +0x10628 +0x10628 CONFIRMED zeroed by ctor at 0x00406704; read in reset 0x00420E00 and forwarded to renderer virtual +0x8C; released in 0x004212D0 (0x0042137D)
    void *depth_target;                             // +0x1062C +0x1062C CONFIRMED zeroed by ctor at 0x0040670A; released via virtual +0x08 in 0x004212D0 (0x00421399); concrete type unproven
    void *value_parameter;                          // +0x10630 +0x10630 CONFIRMED zeroed by ctor at 0x00406710; vtable slot 1 0x00421450 forwards a scalar to its virtual +0x64; pointee ID3D10EffectMatrixVariable*
    void *matrix_parameter;                         // +0x10634 +0x10634 CONFIRMED zeroed by ctor at 0x00406716; vtable slot 0 0x004213F0 forwards the transformed matrix to its virtual +0x64
};

// mkdx_bloom_filter_4f4 - from the full-1141 corpus
// 0042758E), a dword at +0x428 (0x0042753A), a float at +0x4EC * (0x00427531) and a byte at +0x4F0 (0x00427544).
struct BloomFilter4f4 {
    uint8_t _reserved_0000[0x200];                  // +0x0 +0x0000..0x0200 memset 0x200 in 0x00427500 at 0x0042754B
    float params_200[0xA];                          // +0x200 +0x0200 CONFIRMED ten floats zeroed at 0x00427552..0x0042758E
    uint8_t _reserved_0228[0x200];                  // +0x228 +0x0228..0x0428 memset 0x200 in 0x00427500 at 0x00427512
    uint32_t field_428;                             // +0x428 +0x0428 CONFIRMED dword zeroed at 0x0042753A
    uint8_t _reserved_042C[0xC0];                   // +0x42C +0x042C..0x04EC memset 0xC0 in 0x00427500 at 0x00427525
    float param_4EC;                                // +0x4EC +0x04EC CONFIRMED float zeroed at 0x00427531
    uint8_t flag_4F0;                               // +0x4F0 +0x04F0 CONFIRMED byte zeroed at 0x00427544
    uint8_t _reserved_04F1[0x3];                    // +0x4F1 +0x04F1..0x04F4 not written by 0x00427500
};

// mkdx_cl_effect_tone_bloom - from the full-1141 corpus
// ctor 0x004217D0 (vtable 0x0099F078); sub-object at 0x5044 built by 0x00427500 spans 0x4F4 bytes up to 0x5538.
struct clEffectToneBloom {
    void *vtable;                                   // +0x0 +0x0000 CONFIRMED RTTI vtable 0x0099F078, 2 slots
    void *owned_child;                              // +0x4 +0x0004 CONFIRMED zeroed in ctor; released via [[+4]]+8 virtual call in 0x00421A90
    uint32_t param_block_08[0x19];                  // +0x8 +0x0008 CONFIRMED memset(esi+8,0,0x64) via 0x008C6F7E at 0x00421A46; runtime-census: all 100 bytes accessed as dwords only: every 4-byte offset 0..0x60, 759,798 reads / 26 writes plus one bulk ctor zero; no byte or word access
    uint32_t state_6C;                              // +0x6C +0x006C CONFIRMED zeroed in ctor
    uint32_t state_70;                              // +0x70 +0x0070 CONFIRMED zeroed in ctor
    XelibClTexture pass_74;                         // +0x74 +0x0074 CONFIRMED xelib::clTexture, ctor 0x00836AD0 with ecx = this+0x74 at 0x0042180B (vtable 0x0099CF98)
    XelibClTexture pass_1B8;                        // +0x1B8 +0x01B8 CONFIRMED xelib::clTexture, ctor 0x00836AD0 with ecx = this+0x1B8 at 0x00421819
    XelibClTexture pass_array_2FC[5];               // +0x2FC +0x02FC CONFIRMED 5 x xelib::clTexture via 0x008C6920(elem ctor 0x836AD0, 0x144, 5) at 0x0042183A, this = esi+0x2FC
    XelibClTexture pass_array_950[6];               // +0x950 +0x0950 CONFIRMED 6 x xelib::clTexture via 0x008C6920(elem ctor 0x836AD0, 0x144, 6) at 0x0042185B, this = esi+0x950
    XelibClTexture pass_array_10E8[0x12];           // +0x10E8 +0x10E8 CONFIRMED 18 x xelib::clTexture via 0x008C6920(elem ctor 0x836AD0, 0x144, 18) at 0x0042187C, this = esi+0x10E8
    XelibClTexture pass_27B0;                       // +0x27B0 +0x27B0 CONFIRMED xelib::clTexture, ctor 0x00836AD0 with ecx = this+0x27B0 at 0x00421887
    XelibClTexture pass_28F4;                       // +0x28F4 +0x28F4 CONFIRMED xelib::clTexture, ctor 0x00836AD0 with ecx = this+0x28F4 at 0x00421892
    XelibClTexture pass_array_2A38[4];              // +0x2A38 +0x2A38 CONFIRMED 4 x xelib::clTexture via 0x008C6920(elem ctor 0x836AD0, 0x144, 4) at 0x004218B3, this = esi+0x2A38
    XelibClTexture pass_array_2F48[4];              // +0x2F48 +0x2F48 CONFIRMED 4 x xelib::clTexture via 0x008C6920(elem ctor 0x836AD0, 0x144, 4) at 0x004218D4, this = esi+0x2F48
    XelibClTexture pass_array_3458[2];              // +0x3458 +0x3458 CONFIRMED 2 x xelib::clTexture via 0x008C6920(elem ctor 0x836AD0, 0x144, 2) at 0x004218F5, this = esi+0x3458
    XelibClTexture pass_array_36E0[2];              // +0x36E0 +0x36E0 CONFIRMED 2 x xelib::clTexture via 0x008C6920(elem ctor 0x836AD0, 0x144, 2) at 0x00421916, this = esi+0x36E0
    XelibClTexture pass_array_3968[0xC];            // +0x3968 +0x3968 CONFIRMED 12 x xelib::clTexture via 0x008C6920(elem ctor 0x836AD0, 0x144, 12) at 0x00421937, this = esi+0x3968
    XelibClTexture pass_4898;                       // +0x4898 +0x4898 CONFIRMED xelib::clTexture, ctor 0x00836AD0 with ecx = this+0x4898 at 0x00421942
    XelibClTexture pass_array_49DC[5];              // +0x49DC +0x49DC CONFIRMED 5 x xelib::clTexture via 0x008C6920(elem ctor 0x836AD0, 0x144, 5) at 0x00421963, this = esi+0x49DC
    uint32_t state_5030;                            // +0x5030 +0x5030 CONFIRMED zeroed in ctor
    uint32_t width_div4_5034;                       // +0x5034 +0x5034 CONFIRMED ctor writes 0; 0x004236F0 stores arg0>>2 here
    uint32_t height_div4_5038;                      // +0x5038 +0x5038 CONFIRMED ctor writes 0; 0x004236F0 stores arg1>>2 here
    uint32_t state_503C;                            // +0x503C +0x503C CONFIRMED zeroed in ctor
    uint32_t state_5040;                            // +0x5040 +0x5040 CONFIRMED zeroed in ctor
    BloomFilter4f4 bloom_filter_5044;               // +0x5044 +0x5044 CONFIRMED embedded 0x4F4-byte sub-object built by 0x00427500; spans 0x5044..0x5538
    uint32_t param_5538;                            // +0x5538 +0x5538 CONFIRMED zeroed in ctor; role unresolved
    uint32_t param_553C;                            // +0x553C +0x553C CONFIRMED zeroed in ctor; role unresolved
    uint32_t param_5540;                            // +0x5540 +0x5540 CONFIRMED zeroed in ctor; role unresolved
    uint32_t param_5544;                            // +0x5544 +0x5544 CONFIRMED zeroed in ctor; role unresolved
    uint32_t param_5548;                            // +0x5548 +0x5548 CONFIRMED zeroed in ctor; role unresolved
    uint32_t param_554C;                            // +0x554C +0x554C CONFIRMED zeroed in ctor; role unresolved
    uint32_t param_5550;                            // +0x5550 +0x5550 CONFIRMED zeroed in ctor; role unresolved
    uint32_t param_5554;                            // +0x5554 +0x5554 CONFIRMED zeroed in ctor; role unresolved
    uint32_t param_5558;                            // +0x5558 +0x5558 CONFIRMED zeroed in ctor; role unresolved
    uint32_t param_555C;                            // +0x555C +0x555C CONFIRMED zeroed in ctor; role unresolved
    uint32_t param_5560;                            // +0x5560 +0x5560 CONFIRMED zeroed in ctor; role unresolved
    uint32_t param_5564;                            // +0x5564 +0x5564 CONFIRMED zeroed in ctor; role unresolved
    uint32_t param_5568;                            // +0x5568 +0x5568 CONFIRMED zeroed in ctor; role unresolved
    uint32_t param_556C;                            // +0x556C +0x556C CONFIRMED zeroed in ctor; role unresolved
    uint32_t param_5570;                            // +0x5570 +0x5570 CONFIRMED zeroed in ctor; role unresolved
    uint32_t param_5574;                            // +0x5574 +0x5574 CONFIRMED zeroed in ctor; role unresolved
    uint32_t param_5578;                            // +0x5578 +0x5578 CONFIRMED zeroed in ctor; role unresolved
    uint32_t width_557C;                            // +0x557C +0x557C CONFIRMED ctor writes 1; 0x004236F0 stores arg0 here
    uint32_t height_5580;                           // +0x5580 +0x5580 CONFIRMED ctor writes 1; 0x004236F0 stores arg1 here
    float bloom_param_5584;                         // +0x5584 +0x5584 CONFIRMED init from 0x0098BCBC (0.5f)
    uint32_t state_5588;                            // +0x5588 +0x5588 CONFIRMED zeroed in ctor
    float bloom_param_558C;                         // +0x558C +0x558C CONFIRMED init from 0x00948D5C (1.5f)
    float bloom_param_5590;                         // +0x5590 +0x5590 CONFIRMED init 1.0f
    float bloom_param_5594;                         // +0x5594 +0x5594 CONFIRMED init from 0x0098BCDC (0.3f)
    float bloom_param_5598;                         // +0x5598 +0x5598 CONFIRMED init 1.0f
    uint32_t bloom_count_559C;                      // +0x559C +0x559C CONFIRMED init 4
    uint32_t bloom_count_55A0;                      // +0x55A0 +0x55A0 CONFIRMED init 3
    float bloom_param_55A4;                         // +0x55A4 +0x55A4 CONFIRMED init from 0x00992688 (1.2f)
};

// mkdx_cl_effect_water_rendering - from the full-1141 corpus
// RenderManager__ctor 0x00406330 (site 0x004067AE) followed by operator new 0x00830CA0 and ctor call 0x004250F0.
struct clEffectWaterRendering : XelibClEffectBase {
    void *input_resources[6];                       // +0x10620 +0x10620 CONFIRMED 6 pointers zero-initialized in ctor; [0] null-checked in render 0x00425DBB
    void *param_objects_a[0xD];                     // +0x10638 +0x10638 CONFIRMED 13 param object pointers zero-initialized in ctor; [9]/[10] used in render 0x00425CF3/0x00425D06; pointee ID3D10EffectVectorVariable*
    void *indexed_params[7];                        // +0x1066C +0x1066C CONFIRMED 7 param objects indexed by pass index in vslot3 0x00425E90 (vtable+0x74/+0x64); pointee ID3D10EffectScalarVariable*
    void *technique_object;                         // +0x10688 +0x10688 CONFIRMED param object receiving the technique index via vtable+0x74 in 0x00425E90; pointee ID3D10EffectScalarVariable*
    void *param_objects_b[0x15];                    // +0x1068C +0x1068C CONFIRMED 21 param object pointers zero-initialized in ctor; elements 0x10690..0x106B0 used in render 0x00425FB0
    uint32_t current_technique_index;               // +0x106E0 +0x106E0 CONFIRMED returned by vtable slot 10 getter 0x00425FA0
    uint32_t field_106E4;                           // +0x106E4 +0x106E4 CONFIRMED zero-initialized in ctor; no other lifted access in this class
    uint32_t field_106E8;                           // +0x106E8 +0x106E8 CONFIRMED zero-initialized in ctor; no other lifted access in this class
    void *byte_param_object;                        // +0x106EC +0x106EC CONFIRMED param object receiving a byte flag via vtable+0x84 in render 0x00426326; pointee ID3D10EffectScalarVariable*
    void *param_objects_c[7];                       // +0x106F0 +0x106F0 CONFIRMED 7 param object pointers zero-initialized in ctor; [5] (0x10704) receives a byte param in render 0x00425B90
    void *param_handle;                             // +0x1070C +0x1070C CONFIRMED handle passed to a param object vtable+0x68 in set_param 0x00426350
    uint8_t byte_param_value;                       // +0x10710 +0x10710 CONFIRMED byte argument passed to the param object at +0x10704 via vtable+0x84 in render 0x00425B90
    uint8_t _reserved_10711[0x3];                   // +0x10711 +0x10711..0x10714
    uint32_t scalar_param_values[6];                // +0x10714 +0x10714 CONFIRMED 6 dwords zero-initialized in ctor; [0] passed to the param object at +0x106B0 via vtable+0x64 in render 0x00425FB0
};

// cl_effect_water_ripple_rendering - from the full-1141 corpus
// r__ctor 0x00406330 (push 0x106a8) and stored at render_manager+0x4480, freed by operator delete in 0x00407FF0.
struct clEffectWaterRippleRendering : XelibClEffectBase {
    void *param_matrix_30;                          // +0x10620 +0x10620 CONFIRMED zeroed in ctor; pointee ID3D10EffectVectorVariable*
    void *param_block_00;                           // +0x10624 +0x10624 CONFIRMED zeroed in ctor; pointee ID3D10EffectVectorVariable*
    void *param_matrix_10;                          // +0x10628 +0x10628 CONFIRMED zeroed in ctor; pointee ID3D10EffectVectorVariable*
    void *param_float_20;                           // +0x1062C +0x1062C CONFIRMED zeroed in ctor; pointee ID3D10EffectScalarVariable*
    void *param_float_40;                           // +0x10630 +0x10630 CONFIRMED zeroed in ctor; pointee ID3D10EffectScalarVariable*
    void *param_vector_58;                          // +0x10634 +0x10634 CONFIRMED zeroed in ctor; pointee ID3D10EffectVectorVariable*
    void *param_vector_04;                          // +0x10638 +0x10638 CONFIRMED zeroed in ctor; pointee ID3D10EffectVectorVariable*
    void *param_vector_zero;                        // +0x1063C +0x1063C CONFIRMED zeroed in ctor; pointee ID3D10EffectVectorVariable*
    void *param_slot_10640;                         // +0x10640 +0x10640 CONFIRMED dereferenced in vslot1 0x00426F20 (vtable+0x64 setter)
    void *param_world_matrix;                       // +0x10644 +0x10644 CONFIRMED matrix param object, vslot2 0x00426D50 calls vtable+0x64
    void *param_view_matrix;                        // +0x10648 +0x10648 CONFIRMED matrix param object, vslot2 0x00426D50 calls vtable+0x64
    void *param_proj_matrix;                        // +0x1064C +0x1064C CONFIRMED scalar param object, vslot2 0x00426D50 calls vtable+0x64
    void *param_matrix_4x4;                         // +0x10650 +0x10650 CONFIRMED 4x4 matrix param object (16 dwords copied), vslot2 0x00426D50
    void *param_value_0;                            // +0x10654 +0x10654 CONFIRMED bool param object, vslot3 0x00426E40 calls vtable+0x74 with 0/1; pointee ID3D10EffectScalarVariable*
    void *param_value_1;                            // +0x10658 +0x10658 CONFIRMED param object, vslot3 0x00426E40 calls vtable+0x64; pointee ID3D10EffectMatrixVariable*
    void *param_value_2;                            // +0x1065C +0x1065C CONFIRMED param object, vslot3 0x00426E40 calls vtable+0x64; pointee ID3D10EffectMatrixVariable*
    void *param_value_3;                            // +0x10660 +0x10660 CONFIRMED param object, vslot3 0x00426E40 calls vtable+0x64; pointee ID3D10EffectMatrixVariable*
    void *param_value_4;                            // +0x10664 +0x10664 CONFIRMED param object, vslot3 0x00426E40 calls vtable+0x64; pointee ID3D10EffectMatrixVariable*
    void *param_value_5;                            // +0x10668 +0x10668 CONFIRMED param object, vslot3 0x00426E40 calls vtable+0x64; pointee ID3D10EffectMatrixVariable*
    void *param_value_6;                            // +0x1066C +0x1066C CONFIRMED param object, vslot3 0x00426E40 calls vtable+0x64; pointee ID3D10EffectMatrixVariable*
    void *param_count_flag;                         // +0x10670 +0x10670 CONFIRMED param object, vslot3 0x00426E40 calls vtable+0x74; pointee ID3D10EffectScalarVariable*
    void *param_flag;                               // +0x10674 +0x10674 CONFIRMED zeroed in ctor; pointee ID3D10EffectScalarVariable*
    void *param_texture_id;                         // +0x10678 +0x10678 CONFIRMED zeroed in ctor
    uint32_t current_technique_index;               // +0x1067C +0x1067C CONFIRMED returned by vslot10 0x00426F60
    void *param_byte_target;                        // +0x10680 +0x10680 CONFIRMED object whose vtable+0x84 is called with byte from +0x1068C (vslot2 0x00426D50)
    void *param_float_b0;                           // +0x10684 +0x10684 CONFIRMED zeroed in ctor; pointee ID3D10EffectScalarVariable*
    void *param_state_object;                       // +0x10688 +0x10688 CONFIRMED state object, vslot15 0x004270D0 calls vtable+0x68
    uint8_t blend_state_index;                      // +0x1068C +0x1068C CONFIRMED byte written in ctor, read via movzx in vslot2 0x00426D50
    uint8_t _reserved_1068D[0x3];                   // +0x1068D +0x1068D..0x10690
    void *reserved_10690;                           // +0x10690 +0x10690 CONFIRMED zeroed in ctor
    void *reserved_10694;                           // +0x10694 +0x10694 CONFIRMED zeroed in ctor
    void *reserved_10698;                           // +0x10698 +0x10698 CONFIRMED zeroed in ctor
    void *reserved_1069C;                           // +0x1069C +0x1069C CONFIRMED zeroed in ctor
    void *reserved_106A0;                           // +0x106A0 +0x106A0 CONFIRMED zeroed in ctor
    void *reserved_106A4;                           // +0x106A4 +0x106A4 CONFIRMED zeroed in ctor; last own field, ends at 0x106A8
};

// mkdx_cube_row_54 - from the full-1141 corpus
// 68FF90 consumes f0..f3 at row+0x00..+0x0C * (object+0x0C..+0x18); f4..f20 are part of the fixed 0x54-byte row.
struct CubeRow54 {
    float row[0x15];                                // +0x0 +0x0000..0x0054 CONFIRMED 21-float row
};

// mkdx_cl_shadow_cube - from the full-1141 corpus
// lag and copies a 0x54-byte cube record to +0xC; vtable slots 0x0068FF90 (dtor) and 0x0068FF20 (deleting dtor).
struct clShadowCube : clEffects {
    uint8_t _reserved_0001[0x3];                    // +0x1 +0x0001..0x0004
    uint32_t id;                                    // +0x4 +0x0004 CONFIRMED effect id assigned from global counter 0xEAEE20
    uint8_t flag;                                   // +0x8 +0x0008 CONFIRMED 0 when the cube is newly created, 1 when reusing an existing slot
    uint8_t _reserved_0009[0x3];                    // +0x9 +0x0009..0x000C
    CubeRow54 corner_data;                          // +0xC +0x000C CONFIRMED 21-float cube row copied by rep movsd 0x15 dwords at 0x0068E633 (same row layout as clDirLightCube.corner_data); clShadowCube::apply 0x0068FF90 reads row+0x00..+0x0C at object+0x0C..+0x18
};

// mkdx_xelib_cl_task_base - from the full-1141 corpus
// by deleting dtor 0x00833740. No standalone `new clTaskBase` exists in the lift, so size 0x1c is a proven floor
struct XelibClTaskBase {
    void *vtable;                                   // +0x0 +0x0000 CONFIRMED RTTI vtable 0x00A101D0, 7 slots; re-stamped by each derived ctor and by dtor 0x00833740
    int32_t task_type;                              // +0x4 +0x0004 CONFIRMED task-type index; scaled by 12 (lea eax,[eax+eax*2]) to index clTaskManager list array at [0x00EC3740]+8; observed values 0x0,0x5,0xa,0xe
    int32_t task_state;                             // +0x8 +0x0008 CONFIRMED zero-initialized in every ctor; no reader observed in sampled functions
    void *task_prev;                                // +0xC +0x000C CONFIRMED doubly-linked list prev; dtor 0x00833740 writes [prev+0x10] and reads it as the tail link
    void *task_next;                                // +0x10 +0x0010 CONFIRMED doubly-linked list next; dtor 0x00833740 writes [next+0xc] and reads it as the head link
    int32_t task_flags;                             // +0x14 +0x0014 CONFIRMED zero-initialized 32-bit flag word; no reader observed in sampled functions
    uint16_t task_state_flags;                      // +0x18 +0x0018 CONFIRMED 16-bit state/flags word zero-initialized in every ctor; followed by 2 bytes tail padding to 0x1c
    uint8_t _reserved_001A[0x2];                    // +0x1A +0x001A..0x001C
};

// mkdx_cl_vfx_manager - from the full-1141 corpus
// ::clTaskBase * 0x40-byte manager; +0x38 owns a separately allocated 0x3D0 pool (not the 0x106D0 texture board)
struct clVfxManager : XelibClTaskBase {
    uint8_t active_flag;                            // +0x1C +0x001C CONFIRMED cleared in ctor 0x5E5080
    uint8_t _reserved_001D[0x7];                    // +0x1D +0x001D..0x0024
    uint32_t param_24;                              // +0x24 +0x0024 CONFIRMED read in clVfxManager__update_state_machine
    uint32_t state;                                 // +0x28 +0x0028 CONFIRMED state machine value (checked/set to 3 in 0x5E2560)
    uint32_t field_2C;                              // +0x2C +0x002C CONFIRMED zeroed in ctor 0x5E5080
    uint32_t limit_30;                              // +0x30 +0x0030 CONFIRMED initialized to 0xF in ctor 0x5E5080, read in 0x5E2560
    uint8_t _reserved_0034[0x4];                    // +0x34 +0x0034..0x0038
    void *pool;                                     // +0x38 +0x0038 CONFIRMED allocated 0x3D0 at 0x5E510F, ctor 0x5E44D0
    uint8_t flag_3C;                                // +0x3C +0x003C CONFIRMED
    uint8_t _reserved_003D[0x3];                    // +0x3D +0x003D..0x0040
};

} // namespace mkdx::fx
