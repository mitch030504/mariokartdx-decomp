// vfx11.h - B14-fx continuation 11, group `vfx`.
// Layouts and helpers reached by this slice's reconstructions (the clVfx
// instance lifecycle methods 004C0D30/004C0FA0/004C1230/004C1470/004C1CB0).
// Field offsets are the ones the lifted bodies prove; names are by role and
// marked LIKELY where no corpus class exists.
#pragma once

#include "common.h"
#include "globals.h"
#include "guest/vfx.h"
#include "types.h"
#include "vfx3.h"
#include "vfx6.h"
#include "vfx8.h"
#include "vfx9.h"
#include "vfx10.h"
#include "vfx_cont.h"

namespace mkdx::fx {

// ---------------------------------------------------------------------------
// The 0xDC instance-state block (types.h clVfxInstanceState) as the lifecycle
// methods read it. The corpus types +0x48 as a uint32_t flags word; every
// lifted site dereferences it as a pointer to the bit array, so it is a
// pointer here. +0x4C is the number of bits per word (the code does
// flags[index / divisor] & (1 << (index % divisor))). The fade fields at
// +0xC4..+0xD8 are reached by 004C1CB0 only.
// ---------------------------------------------------------------------------
struct VfxInstanceStateView {
    uint8_t _reserved_0000[0x48];  // +0x00
    uint32_t *flags;             // +0x48 pointer to the bit array
    uint32_t divisor;           // +0x4C bits per word
    uint8_t _reserved_0050[0x4];  // +0x50
    float world_matrix[0x10];    // +0x54
    float tint[4];              // +0x94
    float age;                  // +0xA4
    uint8_t _reserved_00A8[0x1C]; // +0xA8
    float life_C4;              // +0xC4 remaining life
    float life_period_C8;       // +0xC8 life period
    float scale_CC;             // +0xCC
    float scale_D0;             // +0xD0
    float scale_D4;             // +0xD4
    float scale_D8;             // +0xD8
};

// LIKELY: refcounted pointer pair {object, control block} used by
// clVfxState__set_field_4 (004C1E90). The control block has a vtable at +0,
// the strong count at +4 and the weak count at +8 (the release sequence in
// 004C0D30/004C0FA0/004C1230/004C1470 proves exactly those three slots).
struct VfxRefControl;

struct VfxRefPair {
    void *object;               // +0x00
    VfxRefControl *control;     // +0x04
};

struct VfxRefControl {
    void **vtable;              // +0x00
    int32_t strong;             // +0x04
    int32_t weak;               // +0x08
};

// The 0x1A8-byte camera parameter block clAppCameraBase__ctor builds on the
// stack (same shape as the corpus CameraParams1a8).
using VfxCameraParams = CameraParams1a8;

// LIKELY: the temporary UpdateInfo__vtable_init_004BF2E0 constructs at
// [ebp-0x104] in 004C0D30 and 004C1470 and 004C1F70 destroys. Its +0x18/+0x1C
// pair is (seconds, milliseconds); +0x04 is the list the destructor frees.
struct VfxUpdateInfo {
    void *vtable_00;            // +0x00
    VfxDrawList list_04;        // +0x04
    float seconds_18;          // +0x18
    int32_t milliseconds_1C;    // +0x1C
    uint8_t _reserved_20[0xCC];   // +0x20
};

// ---------------------------------------------------------------------------
// The 0xCC-stride instance array walked by 005D5EB0, seen from its case-6
// tail copy (+0x40..+0x4C are four dwords copied into the record tail, +0x28
// is the extent stored at record+0x50).
// ---------------------------------------------------------------------------
struct VfxUpdateSourceC {
    uint8_t _reserved_00[0x28];  // +0x00
    float extent_28;           // +0x28
    uint8_t _reserved_2C[0x14];  // +0x2C
    uint32_t tail_40;          // +0x40
    uint32_t tail_44;          // +0x44
    uint32_t tail_48;          // +0x48
    uint32_t tail_4C;          // +0x4C
};

// ---------------------------------------------------------------------------
// 005E3AE0: the matrix-list owner (ECX). +0x00/+0x04 are the begin/end
// pointers of an entry array, +0x10 a gate byte.
// ---------------------------------------------------------------------------
struct VfxWorldMatrixEntry;

struct VfxWorldUpdateList {
    VfxWorldMatrixEntry **begin_00;  // +0x00
    VfxWorldMatrixEntry **end_04;    // +0x04
    uint8_t _reserved_08[0x8];     // +0x08
    uint8_t byte_10;             // +0x10
};

// LIKELY: one entry of that list. +0x04/+0x08 are handed to mat4_mul_vec4,
// +0x00 is an object whose matrix at +0x0C receives the result and +0x5C a
// float written over its diagonal.
struct VfxWorldMatrixEntry {
    uint8_t *owner_00;           // +0x00
    void *transform_04;         // +0x04
    void *transform_08;         // +0x08
    uint8_t _reserved_0C[0x50];   // +0x0C
    float extent_5C;            // +0x5C
};

// LIKELY: the 12-byte state vfx_effect_state_update leaves at [esp+0x6C].
struct VfxMatrixState {
    float f0;                   // +0x00
    float f1;                   // +0x04
    float f2;                   // +0x08
};

inline float *entry_owner_matrix(VfxWorldMatrixEntry *entry)
{
    return reinterpret_cast<float *>(entry->owner_00 + 0x0C);
}

// ---------------------------------------------------------------------------
// 00612F60: [arg0+0x2CC] heads four 0x50-byte slots; each slot is a 0x40-byte
// matrix, a chain pointer at +0x40 and a state dword at +0x44. [arg0+0x38] is
// the chain object and [arg0+0x408] a gate byte.
// ---------------------------------------------------------------------------
struct VfxUpdateSlot {
    float matrix_00[0x10];      // +0x00
    void *chain_40;            // +0x40
    int32_t state_44;          // +0x44
};

struct VfxUpdateOwner {
    uint8_t _reserved_00[0x38];  // +0x00
    void *chain_38;            // +0x38
    uint8_t _reserved_3C[0x3CC];  // +0x3C
    uint8_t gate_408;           // +0x408
};

// LIKELY: the local block 008745D0 fills in 00612F60 ([esp+0x28]).
struct VfxHitLocal {
    uint8_t _reserved_00[0x04];  // +0x00
    float field_04;            // +0x04
    uint8_t _reserved_08[0x18];  // +0x08
    int32_t field_20;          // +0x20
};

// ---------------------------------------------------------------------------
// Reconstructed functions
// ---------------------------------------------------------------------------

// 004C0D30: clVfx::update - per-frame instance update.
void vfx_instance_update_004C0D30(clVfxInstance *self, float delta_time);

// 004C0FA0: clVfx::draw - per-frame instance draw.
uint8_t vfx_instance_draw_004C0FA0(clVfxInstance *self);

// 004C1230: clVfx::submit - per-frame instance submit.
void vfx_instance_submit_004C1230(clVfxInstance *self);

// 004C1470: clVfx::draw_all_instances - per-instance record walk.
void vfx_instance_draw_all_004C1470(clVfxInstance *self, VfxInstanceStateView *end);

// 004C1CB0: clVfx::step - advance one instance by delta_time.
void vfx_instance_step_004C1CB0(clVfxInstance *self, float delta_time);

// 005E3AE0: per-entry world-matrix update.
void vfx_world_matrices_update_005E3AE0(VfxWorldUpdateList *self);

// 00612F60: per-slot update of the four-slot array.
void vfx_slot_update_00612F60(VfxUpdateOwner *owner);

// 005E5900 / 005E5941: resource-cache create (and its alternate entry).
uint8_t *clVfxManager__create_resource_005E5900(clVfxManager *self, void *name,
                                                uint32_t arg10, uint8_t flag14,
                                                uint32_t arg18);
uint8_t *clVfxManager__create_from_005E5941(uint8_t *entry,
                                            clVfxManager *self, void *name,
                                            uint32_t arg10, uint8_t flag14,
                                            uint32_t arg18);

// Registry alias: notes/call_registry.tsv names 005E3AE0
// clVfxManager__update_world_matrices while this slice's reconstruction is
// vfx_world_matrices_update_005E3AE0.
inline void clVfxManager__update_world_matrices(VfxWorldUpdateList *self)
{
    vfx_world_matrices_update_005E3AE0(self);
}

} // namespace mkdx::fx
