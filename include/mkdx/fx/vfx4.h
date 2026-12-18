// vfx4.h - B14-fx continuation 4, group `vfx`.
//
// Fourth continuation slice: the 111 functions the previous slices did not
// reach plus the 12 that resisted. Struct shapes come from types.h (the
// full-1141 corpus) or from vfx_cont.h / vfx2.h / vfx3.h (LIKELY shapes
// proven by the earlier slices); this header adds only what this slice
// proves. Everything added here is LIKELY unless a comment says otherwise.
#pragma once

#include "common.h"
#include "types.h"
#include "vfx_cont.h"
#include "vfx2.h"
#include "vfx3.h"
#include "guest/vfx.h"

namespace mkdx::fx {

// ---------------------------------------------------------------------------
// Normalize kernels (004D9660/004D9D70/004DA310/004DAD70/004DB3F0)
// ---------------------------------------------------------------------------

// LIKELY: owner of the five normalize kernels. Each kernel reads three
// selector dwords before its loop; the offsets shift by 4 in 004DB3F0.
// Which selector drives which stage is documented per function.
struct VfxNormalizeOwner {
    uint8_t _reserved_00[0x5C];  // +0x00
    uint32_t field_5C;         // +0x5C row-3 selector in 004DB3F0
    uint32_t field_60;         // +0x60 row-3 selector (four instances) / matrix selector (004DB3F0)
    uint32_t field_64;         // +0x64 matrix selector (four) / tail selector (004DB3F0)
    uint32_t field_68;         // +0x68 tail selector (four instances)
};

// LIKELY: source record walked by the normalize kernels (stride differs per
// instance: 0x1D4/0x154/0xCC/0x134/0x160). It is the per-object record that
// receives the two output pointers.
struct VfxNormalizeSource {
    void *out0;                // +0x00 first output pointer
    void *out1;                // +0x04 second output pointer
    float *matrix_08;          // +0x08 per-type data block (4x4 matrix first)
    float *vec_0C;             // +0x0C per-type vector block
};

// LIKELY: 0x50-byte output block written by the normalize kernels: a 4x4
// float matrix and one tail vector.
struct VfxNormalizeDest {
    float matrix[16];          // +0x00
    float tail[4];             // +0x40
};

// LIKELY: per-type record the kernels read through the second index array.
struct VfxNormalizePair {
    uint8_t _reserved_00[0x8];  // +0x00
    float *block_08;           // +0x08 per-type data block (vec3 at +0x30)
    uint8_t _reserved_0C[0x84]; // +0x0C
    float matrix_90[16];       // +0x90 rotation/scale 4x4 (last row also used as vec3)
    float vec_D0[4];           // +0xD0
};

// Per-type data block reached through VfxNormalizeSource::matrix_08 /
// VfxNormalizePair::block_08 (both +0x08 pointers share the layout).
struct VfxTypeBlock {
    float matrix_00[12];       // +0x00 4x4 matrix (12 floats seen)
    float vec_30[4];           // +0x30
    float vec_34;              // +0x34 (same as vec_30[1], named for the lifts that read it alone)
    float vec_38;              // +0x38
};

// ---------------------------------------------------------------------------
// Instance-list builders (004CC990/004CD460/004CDF90/004CF740 and the
// 004CCAB0/004CD580/004CE0B0/004CF860 shape)
// ---------------------------------------------------------------------------

// LIKELY: owner of the eight instance-list builders. The offsets below are the
// union of the two shapes; each function's comment names the role it uses.
// The two shapes are offset-shifted copies of each other (-4).
struct VfxInstanceBuildOwner {
    uint32_t field_04;           // +0x04 pushed to 004DC850
    uint32_t field_08;           // +0x08 register argument (EAX) of 004DC850
    uint8_t _reserved_0C[0x1C];   // +0x0C
    uint32_t field_28;           // +0x28 list base (004CDF90/004CF740)
    uint32_t field_2C;           // +0x2C list base (004CC990/004CD460)
    uint32_t field_30;           // +0x30 ring limit (004CDF90/004CF740)
    uint32_t field_34;           // +0x34 ring limit (004CC990/004CD460)
    uint8_t _reserved_38[0x4];    // +0x38
    uint32_t field_3C;           // +0x3C list count (004CDF90/004CF740)
    uint32_t field_40;           // +0x40 list count (004CC990/004CD460)
    uint8_t _reserved_44[0xC];    // +0x44
    uint32_t field_50;           // +0x50 spawn fraction (004CDF90/004CF740)
    uint32_t field_54;           // +0x54 spawn fraction / address (shape-dependent)
    uint32_t field_58;           // +0x58 address passed to 004DC850
};

// LIKELY: one 0x60-stride list record. +0x3C/+0x40/+0x44 keep the same roles in
// every builder (lo, cursor, count); the 0x2C-0x38 slots are only used by the
// 004CCAB0 shape and +0x34/+0x38 only by the 004CC990 shape.
struct VfxInstanceList {
    uint8_t _reserved_00[0x14];   // +0x00
    uint32_t field_14;           // +0x14
    uint32_t field_18;           // +0x18
    uint32_t field_1C;           // +0x1C
    uint32_t field_20;           // +0x20
    uint8_t _reserved_24[0x2];    // +0x24
    uint8_t flag_26;             // +0x26
    uint8_t _reserved_27[0x5];    // +0x27
    uint32_t slot_2C;            // +0x2C
    uint32_t slot_30;            // +0x30
    uint32_t slot_34;            // +0x34
    uint32_t slot_38;            // +0x38
    uint32_t lo_3C;              // +0x3C
    uint32_t cursor_40;          // +0x40
    uint32_t count_44;           // +0x44
};

// LIKELY: emitter parameter block; only the spawn-count scale is proven.
struct VfxEmitterParam {
    uint8_t _reserved_00[0xE4];   // +0x00
    float scale_E4;              // +0xE4
};

// ---------------------------------------------------------------------------
// Render-list walk (005E4810)
// ---------------------------------------------------------------------------

// LIKELY: intrusive emitter-list node of clVfxPool::emitter_list (+0x3C0).
struct VfxEmitterNode {
    VfxEmitterNode *next;        // +0x00
    uint8_t _reserved_04[0x4];    // +0x04
    void *instance_08;           // +0x08 clVfx instance
};

// LIKELY: per-instance type descriptor reached through the instance's first
// dword; +0x48 is a bit array with +0x4C dwords, used to track which
// instances a draw/submit pass has already consumed.
struct VfxInstanceType {
    uint8_t _reserved_00[0x48];   // +0x00
    uint32_t *bits_48;           // +0x48
    uint32_t bit_count_4C;       // +0x4C
};

// LIKELY: render batch selected by g_EC2B5C; the current entry is at
// +0x0C + index*0x10.
struct VfxRenderBatchEntry {
    uint32_t field_00;           // +0x00
    uint32_t *object_04;         // +0x04
    uint32_t stride_08;          // +0x08
    uint32_t count_0C;           // +0x0C
};

struct VfxRenderBatch {
    uint32_t index;              // +0x00
    uint8_t _reserved_04[0x8];    // +0x04
    VfxRenderBatchEntry entries[1];  // +0x0C, index-selected, 0x10 bytes each
    uint8_t _reserved_1C[0x1C8];  // +0x1C
    uint32_t field_1E4;           // +0x1E4
    uint32_t field_1E8;           // +0x1E8
    uint32_t field_1EC;           // +0x1EC
};

} // namespace mkdx::fx
