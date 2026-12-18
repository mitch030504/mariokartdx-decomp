// vfx13.h - B14-fx continuation 13, group `vfx`.
// Layouts reached by this slice's reconstructions. Field offsets are the ones
// the lifted bodies prove; names are by role and marked LIKELY where the
// corpus has no class. Offsets are relative to each struct's own base.
#pragma once

#include "common.h"
#include "globals.h"
#include "types.h"
#include "vfx8.h"
#include "vfx10.h"

namespace mkdx::fx {

// ---------------------------------------------------------------------------
// 005E4A60: teardown of clVfxPool's two pointer arrays (tables_3A0[0..1] at
// +0x3A0/+0x3A4 and tables_3A0[4..5] at +0x3B0/+0x3B4).
// The arrays hold pointers to slot records. The first array's record owns one
// child allocation at +0x00; the second array's record owns a block pointer.
// ---------------------------------------------------------------------------
struct VfxPoolSlot {
    void *record_00;  // +0x00
};

struct VfxPoolRecord {
    void *child_00;  // +0x00 freed through [0x943480] after 005E1FD0
};

struct VfxPoolEntry {
    void *block_00;  // +0x00
};

// LIKELY: the block reached through VfxPoolEntry::block_00. +0x04 and +0x14
// each start a three-pointer range that is released by the teardown and then
// cleared (std::vector-style begin/end/capacity).
struct VfxPoolBlock {
    uint32_t field_00;  // +0x00
    void *buffer_04;    // +0x04
    void *buffer_08;    // +0x08
    void *buffer_0C;    // +0x0C
    uint32_t field_10;  // +0x10
    void *buffer_14;    // +0x14
    void *buffer_18;    // +0x18
    void *buffer_1C;    // +0x1C
};

// ---------------------------------------------------------------------------
// 004CF280: the particle ground owner. +0x00 is its vtable, +0x08 the object
// passed to the vtable slots, +0xB4 the 0x80-stride cell array, +0xB8/+0xBC
// counts, +0xC0 the 0x30-stride record array, +0xCC/+0xD4 counts and +0xDC the
// 0x50-stride slot block.
// ---------------------------------------------------------------------------
struct VfxGroundOwner {
    uintptr_t *vtable_00;       // +0x00
    uint8_t _reserved_04[0x4];  // +0x04
    void *field_08;            // +0x08
    uint8_t _reserved_0C[0xA8]; // +0x0C..0xB4
    void *cells_B4;            // +0xB4
    uint32_t count_B8;         // +0xB8
    int32_t limit_BC;          // +0xBC
    void *records_C0;          // +0xC0
    uint8_t _reserved_C4[0x8];  // +0xC4..0xCC
    uint32_t count_CC;         // +0xCC
    uint8_t _reserved_D0[0x4];  // +0xD0
    uint32_t count_D4;         // +0xD4
    uint8_t _reserved_D8[0x4];  // +0xD8
    void *block_DC;            // +0xDC
};

// ---------------------------------------------------------------------------
// 004C1470: the instance view (ESI = the incoming ECX, a clVfx instance).
// +0x74 is the embedded camera parameter block of the corpus clVfxInstance
// (subobj_074); +0x21C..+0x22C is part of its reserved tail.
// ---------------------------------------------------------------------------
struct VfxInstanceDrawView {
    uint8_t _reserved_00[0x8];   // +0x00
    uint8_t flag_08;           // +0x08
    uint8_t _reserved_09[0x67];  // +0x09..0x70
    uint8_t flag_70;           // +0x70
    CameraParams1a8 camera_74; // +0x74
    uint8_t byte_21C;          // +0x21C
    uint8_t _reserved_21D[0x3];  // +0x21D
    uint32_t field_220;        // +0x220
    uint32_t field_224;        // +0x224
    uint32_t field_228;        // +0x228
    uint32_t field_22C;        // +0x22C
};

// 004C1470: the instance state ([instance+0x00]).
struct VfxInstanceStateDraw {
    uint32_t field_00;         // +0x00
    uint32_t field_04;         // +0x04
    uint8_t byte_05;          // +0x05
    uint8_t _reserved_06[0x6];  // +0x06..0x0C
    uint32_t block_0C[12];     // +0x0C..0x3C
    void *field_40;           // +0x40
    void *field_44;           // +0x44
    uint32_t *table_48;       // +0x48
    uint32_t divisor_4C;      // +0x4C
    uint8_t _reserved_50[0x44]; // +0x50..0x94
    float floats_94[4];       // +0x94
    uint8_t _reserved_A4[0x1C]; // +0xA4..0xC0
    uint32_t field_C0;        // +0xC0
};

// 004C1470: the manager view ([0xEC2B5C] -> +0x04).
struct VfxDrawManagerView {
    uint8_t _reserved_00[0x100]; // +0x00
    uint8_t field_100;        // +0x100
    uint8_t _reserved_101[0x3B]; // +0x101..0x13C
    uint32_t field_13C;       // +0x13C
    uint8_t _reserved_140[0x174]; // +0x140..0x2B4
    uint32_t field_2B4;       // +0x2B4
    uint32_t field_2B8;       // +0x2B8
    uint32_t field_2BC;       // +0x2BC
    uint32_t field_2C0;       // +0x2C0
    uint32_t field_2C4;       // +0x2C4
    uint32_t field_2C8;       // +0x2C8
    uint8_t _reserved_2CC[0x40]; // +0x2CC..0x30C
    uint32_t matrix_30C[16];  // +0x30C
    uint32_t matrix_34C[16];  // +0x34C
};

// 004C1470: the global at [0xEC2B5C]. +0x00 is an index into 0x10-byte entries
// starting at +0x0C; +0x04 is the manager view; +0xE0/+0x120/+0x160 receive
// matrices and +0x1F8/+0x260 are blocks whose addresses are handed to the
// instance state.
struct VfxDrawGlobal {
    uint32_t index_00;             // +0x00
    VfxDrawManagerView *manager_04; // +0x04
    uint8_t _reserved_08[0x4];      // +0x08
    uint32_t entries_0C[1];        // +0x0C, 0x10-byte entries
    uint8_t _reserved_10[0xD0];     // +0x10..0xE0
    uint32_t matrix_E0[16];       // +0xE0
    uint32_t matrix_120[16];      // +0x120
    uint32_t matrix_160[16];      // +0x160
    uint8_t _reserved_1A0[0x58];    // +0x1A0..0x1F8
    uint32_t block_1F8[0x1A];     // +0x1F8
    uint32_t block_260[0x1A];     // +0x260
};


// ---------------------------------------------------------------------------
// 004C3C50: the font owner ([ebp+8]). ECX holds it at entry and again at
// 004C3C95; inside a case body ECX holds the current element instead, so
// +0xC4..+0xD0 double as the element view there (see VfxFontElement).
// ---------------------------------------------------------------------------
struct VfxFontOwner {
    uint8_t _reserved_00[0x4];   // +0x00
    void *sub_04;              // +0x04 -> VfxFontSub
    void *field_08;            // +0x08 handed to the builders
    uint32_t field_0C[2];       // +0x0C..0x14 (owner: unread; record view: +0xF4)
    int32_t count_14;          // +0x14 outer record count
    uint8_t _reserved_18[0xA0];  // +0x18..0xB8
    int32_t count_B8;          // +0xB8 outer loop limit
    uint8_t _reserved_BC[0x4];   // +0xBC..0xC0
    void *matrices_C0;         // +0xC0 0x164-stride matrix records
    uint8_t *records_C4;       // +0xC4 0xE4-stride records
    uint32_t *indices_C8;      // +0xC8 per-index array
    float field_CC;            // +0xCC (element view)
    uint8_t *payload_D0;       // +0xD0 payload base (element view)
};

// The sub-object at owner+0x04: a limit and an array of element pointers.
struct VfxFontSub {
    uint8_t _reserved_00[0x10];  // +0x00
    int32_t limit_10;          // +0x10
    void **array_14;           // +0x14
};

// One element of VfxFontSub::array_14. +0x00 is the dispatch type id.
struct VfxFontElement {
    uint32_t type_00;          // +0x00
    uint8_t _reserved_04[0xC0];  // +0x04..0xC4
    float field_C4;            // +0xC4
    float field_C8;            // +0xC8
    float field_CC;            // +0xCC
    float field_D0;            // +0xD0
};

// One 0x164-stride matrix record at owner+0xC0 + index*0x164.
struct VfxFontMatrixRecord {
    float matrix_00[16];       // +0x00
    uint8_t _reserved_40[0x80];  // +0x40..0xC0
    float accum_C0;            // +0xC0
    float accum_C4;            // +0xC4
    float accum_C8;            // +0xC8
    float field_CC;            // +0xCC
};

// One 0xE4-stride record at owner+0xC4 + index*0xE4.
struct VfxFontRecord {
    uint8_t _reserved_00[0x64];  // +0x00
    float field_64;            // +0x64
    float field_68;            // +0x68
    float field_6C;            // +0x6C
    uint8_t _reserved_70[0x64];  // +0x70..0xD4
    float field_D4;            // +0xD4
    float field_D8;            // +0xD8
    float field_DC;            // +0xDC
    float field_E0;            // +0xE0
};

// ---------------------------------------------------------------------------
// 004CC3A0: the 0xF8-stride record selected by the index. The matrix record
// shares the stride and is based at owner+0xC0; +0x78..+0x80, +0xD8..+0xE4 and
// +0xE8..+0xF4 are the fields the walk and the transform reach.
// ---------------------------------------------------------------------------
struct VfxComposeRecord {
    uint8_t _reserved_00[0x78];  // +0x00
    float field_78;            // +0x78
    float field_7C;            // +0x7C
    float field_80;            // +0x80
    uint8_t _reserved_84[0x54];  // +0x84..0xD8
    float field_D8;            // +0xD8
    float field_DC;            // +0xDC
    float field_E0;            // +0xE0
    float field_E4;            // +0xE4
    float field_E8;            // +0xE8
    float field_EC;            // +0xEC
    float field_F0;            // +0xF0
    float field_F4;            // +0xF4
};

struct VfxComposeMatrixRecord {
    float matrix_00[16];       // +0x00
    uint8_t _reserved_40[0x80];  // +0x40..0xC0
    float accum_C0;            // +0xC0
    float accum_C4;            // +0xC4
    float accum_C8;            // +0xC8
    float field_CC;            // +0xCC
};

// One element of VfxFontSub::array_14 for 004CC3A0: only the type id is read.
struct VfxComposeElement {
    uint32_t type_00;          // +0x00
};

// 005E2060: the manager view ([ebp+8]). +0x00 the object created for the
// file, +0x24 the argument stored at entry, +0x28 the load state.
struct VfxBmslnManager {
    void *field_00;              // +0x00
    uint8_t _reserved_04[0x20];   // +0x04..0x24
    uint32_t field_24;          // +0x24
    uint32_t state_28;         // +0x28
};

// ---------------------------------------------------------------------------
// 005E2790 / 005E2D40 / 005E31B0: the three table-source views. +0x98/+0x9C are
// the item-array base offsets reached by all three; the other offsets are the
// per-function table fields and (when ESI holds the manager) its vector.
// ---------------------------------------------------------------------------
struct VfxTableSourceA {
    uint8_t _reserved_00[0x4];   // +0x00
    void *begin_04;            // +0x04 (manager vector begin)
    void *end_08;              // +0x08
    void *cap_0C;              // +0x0C
    uint32_t count_10;         // +0x10
    uint8_t _reserved_14[0x4];   // +0x14
    uint32_t field_18;         // +0x18
    uint8_t _reserved_1C[0x7C];  // +0x1C..0x98
    uint32_t field_98;         // +0x98
    uint32_t offset_9C;        // +0x9C
};

struct VfxTableSourceB {
    uint8_t _reserved_00[0x14];  // +0x00
    void *begin_14;            // +0x14 (manager vector begin)
    void *end_18;              // +0x18
    void *cap_1C;              // +0x1C
    uint32_t count_20;         // +0x20
    uint8_t _reserved_24[0x4];   // +0x24
    uint32_t field_28;         // +0x28
    uint8_t _reserved_2C[0x6C];  // +0x2C..0x98
    uint32_t field_98;         // +0x98
    uint32_t offset_9C;        // +0x9C
};

struct VfxTableSourceC {
    uint8_t _reserved_00[0x4];   // +0x00
    void *begin_04;            // +0x04 (manager vector begin)
    void *end_08;              // +0x08
    void *cap_0C;              // +0x0C
    uint8_t _reserved_10[0x20];  // +0x10..0x30
    uint32_t count_30;         // +0x30
    uint8_t _reserved_34[0x4];   // +0x34
    uint32_t field_38;         // +0x38
    uint8_t _reserved_3C[0x5C];  // +0x3C..0x98
    uint32_t field_98;         // +0x98
    uint32_t offset_9C;        // +0x9C
};

// The manager vector view used by the three loaders.
struct VfxManagerVectorView {
    uint8_t _reserved_00[0x4];   // +0x00
    void *begin_04;            // +0x04
    void *end_08;              // +0x08
    void *cap_0C;              // +0x0C
    uint8_t _reserved_10[0x4];   // +0x10
    void *begin_14;            // +0x14
    void *end_18;              // +0x18
    void *cap_1C;              // +0x1C
};

// ---------------------------------------------------------------------------
// 00612C00: the world-update owner. +0x38 is the sub-object whose +0x04/+0xC
// lead to the type table at +0x894; +0x2C0 the flag word. The repeated
// {source, index, matrix[16], call slot} groups sit at +0x40, +0xE0, +0x130,
// +0x180, +0x1D0, +0x220 and +0x270.
// ---------------------------------------------------------------------------
struct VfxWorldUpdateOwner {
    uint8_t _reserved_0000[0x38];  // +0x0000..0x0038
    void * sub_38;  // +0x38
    uint8_t _reserved_003C[0x4];  // +0x003C..0x0040
    uint32_t source_40;  // +0x40
    uint32_t index_44;  // +0x44
    uint32_t matrix_48[16];  // +0x48
    uint32_t slot_88;  // +0x88
    uint8_t _reserved_008C[0x54];  // +0x008C..0x00E0
    uint32_t source_90;  // +0x90
    uint32_t index_94;  // +0x94
    uint32_t matrix_98[16];  // +0x98
    uint32_t slot_D8;  // +0xD8
    uint32_t source_E0;  // +0xE0
    uint32_t index_E4;  // +0xE4
    uint32_t matrix_E8[16];  // +0xE8
    uint32_t slot_128;  // +0x128
    uint8_t _reserved_012C[0x4];  // +0x012C..0x0130
    uint32_t source_130;  // +0x130
    uint32_t index_134;  // +0x134
    uint32_t matrix_138[16];  // +0x138
    uint32_t slot_178;  // +0x178
    uint8_t _reserved_017C[0x4];  // +0x017C..0x0180
    uint32_t source_180;  // +0x180
    uint32_t index_184;  // +0x184
    uint32_t matrix_188[16];  // +0x188
    uint32_t slot_1C8;  // +0x1C8
    uint8_t _reserved_01CC[0x4];  // +0x01CC..0x01D0
    uint32_t source_1D0;  // +0x1D0
    uint32_t index_1D4;  // +0x1D4
    uint32_t matrix_1D8[16];  // +0x1D8
    uint32_t slot_218;  // +0x218
    uint8_t _reserved_021C[0x4];  // +0x021C..0x0220
    uint32_t source_220;  // +0x220
    uint32_t index_224;  // +0x224
    uint32_t matrix_228[16];  // +0x228
    uint32_t slot_268;  // +0x268
    uint8_t _reserved_026C[0x4];  // +0x026C..0x0270
    uint32_t source_270;  // +0x270
    uint32_t index_274;  // +0x274
    uint32_t matrix_278[16];  // +0x278
    uint32_t slot_2B8;  // +0x2B8
    uint8_t _reserved_02BC[0x4];  // +0x02BC..0x02C0
    uint32_t flags_2C0;  // +0x2C0
};

// ---------------------------------------------------------------------------
// 005DAA70: the matrix source ([ebp+8]). +0x40 kind, +0x44 mode, +0x50
// selector, +0x6C/+0x88 states, and the vector groups at +0x54, +0x64, +0x70,
// +0x80, +0x8C and +0x9C. Some views overlap (the 004D4490 calls take the
// address of +0x64/+0x80/+0x9C while +0x6C is a state), hence the unions.
// ---------------------------------------------------------------------------
struct VfxMatrixSource {
    uint8_t _reserved_00[0x40];  // +0x00..0x40
    uint32_t kind_40;          // +0x40
    uint32_t mode_44;          // +0x44
    uint32_t vecA_48;          // +0x48
    uint8_t _reserved_4C[0x4];   // +0x4C..0x50
    uint32_t sel_50;           // +0x50
    uint32_t vecB_54[4];       // +0x54
    union {
        uint32_t vecC_64[2];   // +0x64
        uint32_t field_64;     // +0x64
    };
    uint32_t state_6C;         // +0x6C
    union {
        uint32_t vecD_70[4];   // +0x70
        uint32_t field_70;     // +0x70
    };
    uint32_t vecE_80[4];       // +0x80
    uint32_t state_88;         // +0x88
    uint32_t vecF_8C[4];       // +0x8C
    uint32_t vecG_9C[4];       // +0x9C
};

// 005DAA70: the output (ESI, live-in).
struct VfxRenderMatrixOut {
    uint8_t _reserved_00[0x10];  // +0x00..0x10
    float vec0_10[4];         // +0x10
    float vec1_20[4];         // +0x20
    float vec2_30[4];         // +0x30
    float vec3_40[4];         // +0x40
    uint8_t _reserved_50[0x14];  // +0x50..0x64
    float vec4_64[4];         // +0x64
    float field_74;           // +0x74
};

// ---------------------------------------------------------------------------
// 005D0750: the output buffer, owner and object views.
// ---------------------------------------------------------------------------
// The output buffer ([ebp+8]): a float at +0x00, a counter at +0x04 and the
// vertex stride at +0x0C.
struct VfxTrigOutput {
    float field_00;          // +0x00
    int32_t field_04;        // +0x04
    uint8_t _reserved_08[0x4]; // +0x08
    int32_t stride_0C;       // +0x0C
};

// The owner ([ebp+0x20]).
struct VfxTrigOwner {
    uint8_t _reserved_00[0x70]; // +0x00..0x70
    float field_70;           // +0x70
    float field_74;           // +0x74
    uint8_t _reserved_78[0x280]; // +0x78..0x2F8
    uint32_t field_2F8;        // +0x2F8 callback count
    uint8_t _reserved_2FC[0x24]; // +0x2FC..0x320
    uint32_t field_320;        // +0x320
    uint8_t _reserved_324[0x34]; // +0x324..0x358
    uint32_t field_358;        // +0x358
};

// The record reached through [ebp+0x1C] (only +0x38 is read) and the one at
// [ebp+0x18] (only +0x08..+0x10 are read).
struct VtableHolder {
    uint8_t _reserved_00[0x38]; // +0x00
    uint8_t *field_38;        // +0x38
};

// LIKELY: one emitted vertex; the writer calls take its address.
struct VfxTrigVertex {
    float position_00[3];     // +0x00
    uint8_t color_0C;         // +0x0C
    uint8_t color_0D;         // +0x0D
    uint8_t color_0E;         // +0x0E
    uint8_t color_0F;         // +0x0F
    float texU_10;            // +0x10
    uint8_t _reserved_14[0x4];  // +0x14
    float texV_18;            // +0x18
    uint8_t _reserved_1C[0x4];  // +0x1C
};


// ---------------------------------------------------------------------------
// 004D9CB0: the curve accumulator ([ebp+8] is the argument vector) and the
// source object. +0x3C is the selector, +0x40 a scale, +0x44 the curve object
// passed to 004C3FD0; the source's +0x18 is a scale.
// ---------------------------------------------------------------------------
struct VfxCurveAccumulator {
    uint8_t _reserved_00[0x3C];  // +0x00
    uint32_t field_3C;         // +0x3C
    float field_40;           // +0x40
    uint8_t field_44;         // +0x44 curve object
    uint8_t _reserved_45[0x3];   // +0x45
};

struct VfxCurveAccumSource {
    uint8_t _reserved_00[0x18];  // +0x00
    float field_18;           // +0x18
};


// ---------------------------------------------------------------------------
// 004CE8D0: the particle submit owner (ESI). +0x00 vtable, +0x04/+0x08
// sub-objects, +0xA8 a value, +0xB4 the 0x80-stride cell array, +0xB8 the cell
// index pointer, +0xBC a limit, +0xC0 the 0x30-stride record array, +0xD4 its
// count and +0x104/+0x108 the draw offset pair.
// ---------------------------------------------------------------------------
struct VfxParticleSubmitOwner {
    uintptr_t *vtable_00;         // +0x00
    VfxDrawSub04 *sub_04;        // +0x04
    VfxDrawSub08 *sub_08;        // +0x08
    uint8_t _reserved_0C[0x9C];    // +0x0C..0xA8
    uint32_t field_A8;          // +0xA8
    uint8_t _reserved_AC[0x8];    // +0xAC..0xB4
    void *cells_B4;             // +0xB4
    void *field_B8;             // +0xB8
    int32_t limit_BC;           // +0xBC
    uint8_t *records_C0;        // +0xC0
    uint8_t _reserved_C4[0x10];   // +0xC4..0xD4
    int32_t count_D4;           // +0xD4
    uint8_t _reserved_D8[0x2C];   // +0xD8..0x104
    uint32_t field_104;         // +0x104
    uint32_t field_108;         // +0x108
};


// ---------------------------------------------------------------------------
// Reconstructed functions
// ---------------------------------------------------------------------------
void vfx_particle_buffer_free_005E4A60(clVfxPool *pool);
bool clVfx__draw_all_instances_004C1470(VfxInstanceDrawView *self, void *arg08);
void Font__helper_004C3C50(VfxFontOwner *owner, void *argC);
void vfx_billboard_compose_004C38A0(VfxFontOwner *owner, float argC);
void vfx_billboard_quad_from_screen_004CC3A0(VfxFontOwner *owner, float argC);
bool mat3_interpolate_004BFAF0(float *out, int32_t offsetC, int32_t offset10,
                              float t, const float *a, const float *b);
bool clVfxManager__load_bmsln_005E2060(VfxBmslnManager *manager, void *argC,
                                      uint32_t arg10);
bool clVfxManager__load_texture_table_005E2790(VfxTableSourceA *src,
                                               VfxBmslnManager *manager);
bool clVfxManager__load_model_table_005E2D40(VfxTableSourceB *src,
                                             VfxBmslnManager *manager);
bool clVfxManager__load_model_texture_table_005E31B0(VfxTableSourceC *src,
                                                     VfxBmslnManager *manager);
void vfx_world_update_00612C00(VfxWorldUpdateOwner *owner);
float angle_delta_wrap_004C1FC0(float a, float b, float c);
void vfx_curve_accumulate_004D9CB0(VfxCurveAccumulator *self,
                                   VfxCurveAccumSource *source, float *acc,
                                   const float *arg, float incomingSt0);
void vfx_particle_submit_004CE8D0(VfxParticleSubmitOwner *owner, void *arg8,
                                  VfxDrawFrameState *argC);
bool vfx_segment_project_004BF680(float *a, float px, float py, float pz,
                                  const float *origin, const float *end,
                                  float *outPoint, float *outDelta);
void vfx_matrix_compose_005DAA70(VfxMatrixSource *source,
                                 VfxRenderMatrixOut *out);
uint32_t vfx_trig_vertex_build_005D0750(
    uint32_t ecx_in, VfxTrigOutput *output, uint8_t *base, int32_t count,
    uint32_t *indices, uint8_t *vector_18, VtableHolder *object_1C,
    VfxTrigOwner *owner, uint32_t value);
void vfx_draw_submit_004CF510(VfxDrawRecordList *list, uint32_t *index,
                             VfxDrawDispatchOwnerA *owner);
void vfx_particle_ground_build_004CF280(VfxGroundOwner *owner);

} // namespace mkdx::fx
