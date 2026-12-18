// vfx9.h - B14-fx continuation 9, group `vfx`.
// Layouts reached by this slice's reconstructions. Field offsets are the ones
// the lifted bodies prove; names are by role and marked LIKELY where no corpus
// class exists.
#pragma once

#include "types.h"
#include "guest/vfx.h"
#include "vfx6.h"
#include "vfx7.h"

namespace mkdx::fx {

// ---------------------------------------------------------------------------
// 004C3650: owner of an instance-indexed draw list. The outer walk reads one
// index per instance from indices_C8, derives the output cursor from
// out_base_D0 + out_stride_14 * index, and appends one variable-size record
// per draw element of source_04.
// ---------------------------------------------------------------------------
struct VfxDrawListWalkOwner {
    uint8_t _reserved_00[0x04];     // +0x00
    VfxDrawListSource *source_04;  // +0x04 draw-list source
    uint8_t _reserved_08[0x0C];     // +0x08
    int32_t out_stride_14;         // +0x14 output bytes per instance index
    uint8_t _reserved_18[0xA0];     // +0x18
    int32_t instance_count_B8;     // +0xB8 outer walk count
    uint8_t _reserved_BC[0x08];     // +0xBC
    uint8_t *records_C4;           // +0xC4 0xE4-stride record array (pointer computed, never read)
    int32_t *indices_C8;           // +0xC8 one instance index per outer step
    uint8_t _reserved_CC[0x04];     // +0xCC
    uintptr_t out_base_D0;         // +0xD0 output buffer base
};

// ---------------------------------------------------------------------------
// 004CEFF0: the same walk over a different owner layout. Here the per-index
// record (0x80 stride) is read: its +0x18 float seeds the fade value
// `temp = 1.0f - record->fade_18`.
// ---------------------------------------------------------------------------
struct VfxDrawListWalkOwnerB {
    uint8_t _reserved_00[0x08];     // +0x00
    VfxDrawListSource *source_08;  // +0x08 draw-list source
    uint8_t _reserved_0C[0xA0];     // +0x0C
    int32_t out_stride_AC;         // +0xAC output bytes per instance index
    uint8_t _reserved_B0[0x04];     // +0xB0
    uint8_t *records_B4;           // +0xB4 0x80-stride record array
    int32_t *indices_B8;           // +0xB8 one instance index per outer step
    int32_t instance_count_BC;     // +0xBC outer walk count
    uint8_t _reserved_C0[0x24];     // +0xC0
    uintptr_t out_base_E4;         // +0xE4 output buffer base
};

// LIKELY: one 0x80-byte per-index record of the 004CEFF0 owner. Only the fade
// field the walk reads is named.
struct VfxIndexRecord80 {
    uint8_t _reserved_00[0x18];     // +0x00
    float fade_18;                 // +0x18 seeds temp = 1.0f - fade_18
    uint8_t _reserved_1C[0x64];     // +0x1C
};

// LIKELY: the draw element as seen by the type-6 branch of both walks. The
// base VfxDrawElement (vfx6.h) covers +0x00..+0x64; this view adds the
// flag and the transform block the branch reads.
struct VfxDrawElementView : VfxDrawElement {
    uint8_t _reserved_64[0x34];     // +0x64
    uint32_t flag_98;              // +0x98 1 = emit the transform block
    uint8_t _reserved_9C[0x10];     // +0x9C
    float transform_AC[4];         // +0xAC source vec4 of 004D4490
};

// LIKELY: one appended draw record of the type-6 branch: a vec4 written from
// 004D4490 followed by a vec4 offset that is added to it.
struct VfxTransformRecord {
    float x;                       // +0x00
    float y;                       // +0x04
    float z;                       // +0x08
    float w;                       // +0x0C
    float dx;                      // +0x10
    float dy;                      // +0x14
    float dz;                      // +0x18
    uint8_t _reserved_1C[0x04];     // +0x1C
};

// 004C3650: per-element draw-record builder (owner, writer context).
void vfx_draw_list_build_004C3650(VfxDrawListWalkOwner *owner,
                                  VfxElementContext *context);

// 004CEFF0: the same builder over VfxDrawListWalkOwnerB.
void vfx_draw_list_build_004CEFF0(VfxDrawListWalkOwnerB *owner,
                                  VfxElementContext *context);

// ---------------------------------------------------------------------------
// 004CE210: batch owner that walks its own 0x60-stride draw records and calls
// the particle-matrix updater twice per record (key match) or once.
// ---------------------------------------------------------------------------
struct VfxMatrixBatchOwner {
    uint8_t _reserved_00[0x08];     // +0x00
    void *context_08;              // +0x08 handed to the updater as its last argument
    uint8_t _reserved_0C[0x10];     // +0x0C
    uint32_t base_1C;              // +0x1C byte base of the two updater arrays
    uint32_t *array_20;            // +0x20 dword array indexed by the live count
    int32_t live_24;              // +0x24 running element count (written back by the updater)
    uint8_t *records_28;          // +0x28 0x60-stride record array
    uint8_t _reserved_2C[0x04];     // +0x2C
    uint32_t key_30;              // +0x30 record key selecting the two-call path
    uint8_t _reserved_34[0x08];     // +0x34
    int32_t record_count_3C;      // +0x3C record count
    int32_t nonzero_40;           // +0x40 records whose element count was nonzero
};

// LIKELY: one 0x60-byte record of VfxMatrixBatchOwner::records_28.
struct VfxMatrixDrawRecord {
    uint8_t _reserved_00[0x34];     // +0x00
    void *particle_34;             // +0x34 active byte at +0xE4 gates the record
    int32_t index_38;             // +0x38
    int32_t index_3C;             // +0x3C
    int32_t index_40;             // +0x40
    uint32_t key_44;              // +0x44
    int32_t elements_48;          // +0x48 updater result sum
};

// 004CE210: walk the 0x60-stride records and update the particle matrices.
void vfx_matrix_batch_004CE210(VfxMatrixBatchOwner *owner, void *arg);

// LIKELY: the particle record reached through VfxMatrixDrawRecord::particle_34.
struct VfxParticleE4 {
    uint8_t _reserved_00[0xE4];     // +0x00
    uint8_t active_E4;            // +0xE4 nonzero = record is live
};

// ---------------------------------------------------------------------------
// 004C24B0: descriptor of the per-element size accumulator. The +0xC field is
// a table of 16-bit offsets (movsx word ptr, walked +2 per element), unlike
// VfxElementSize which models a 32-bit field at the same place; the offsets
// index the size records at size_base_8C.
// ---------------------------------------------------------------------------
struct VfxElementList;

struct VfxElementDescriptor {
    uint8_t _reserved_00[0x0C];     // +0x00
    int16_t offset_0C;             // +0x0C first of the int16 offset table
    uint8_t _reserved_0E[0x7E];     // +0x0E
    uint32_t size_base_8C;        // +0x8C base of the per-type size records
    uint8_t _reserved_90[0x04];     // +0x90
    VfxElementList *list_94;       // +0x94 element list
    int32_t count_98;            // +0x98 element count
};

// LIKELY: the element list reached through VfxElementDescriptor::list_94.
struct VfxElementList {
    uint8_t _reserved_00[0x04];     // +0x00
    VfxDrawElement **array_04;    // +0x04
};

// 004C24B0 is declared in vfx7.h (VfxElementSize *); this slice's richer
// descriptor view is VfxElementDescriptor.

// ---------------------------------------------------------------------------
// 004D0280: spawn accounting over an array of 0x60-stride records.
// ---------------------------------------------------------------------------
struct VfxSpawnRecord;

struct VfxParticleSpawner {
    uint8_t _reserved_00[0x04];     // +0x00
    uint32_t field_04;            // +0x04 passed to 004DC940
    uint32_t field_08;            // +0x08 passed to 004DC940 in EAX
    uint8_t _reserved_0C[0x2C];     // +0x0C
    VfxSpawnRecord *records_38;   // +0x38 0x60-stride record array
    int32_t count_40;            // +0x40 record window size
    uint8_t _reserved_44[0x08];     // +0x44
    int32_t record_count_4C;      // +0x4C record count
    uint8_t _reserved_50[0x10];     // +0x50
    float accum_60;             // +0x60 fractional spawn accumulator
    uint32_t context_64;         // +0x64 address taken for 004DC940
};

// LIKELY: one 0x60-byte record of VfxParticleSpawner::records_38.
struct VfxSpawnRecord {
    int32_t value_00;            // +0x00
    uint8_t _reserved_04[0x30];     // +0x04
    int32_t field_34;            // +0x34
    int32_t field_38;            // +0x38
    int32_t limit_3C;            // +0x3C wrap limit
    int32_t value_40;            // +0x40 running value, wrapped by count_40
    int32_t field_44;            // +0x44 clamped to count_40
    uint8_t _reserved_48[0x18];     // +0x48
};

// LIKELY: the context argument of 004D0280. Only the spawn scale is proven.
struct VfxSpawnContext {
    uint8_t _reserved_00[0xE4];     // +0x00
    float scale_E4;              // +0xE4
};

// 004D0280: spawn accounting over the 0x60-stride records.
void vfx_instance_record_build_004D0280(VfxParticleSpawner *owner,
                                        VfxSpawnContext *arg);

// LIKELY: one 0x60-byte record of the 004D03B0 variant. Same owner, a wider
// record: the running value is at +0x40 with the wrap limit at +0x3C.
struct VfxSpawnRecordB {
    uint8_t _reserved_00[0x34];     // +0x00
    int32_t field_34;            // +0x34
    int32_t start_38;            // +0x38
    int32_t limit_3C;            // +0x3C wrap limit
    int32_t value_40;            // +0x40 running value, wrapped by count_40
    int32_t field_44;            // +0x44 clamped to count_40
    uint8_t _reserved_48[0x04];     // +0x48
    int32_t field_4C;            // +0x4C
    int32_t field_50;            // +0x50
    int32_t field_54;            // +0x54
    int32_t field_58;            // +0x58
    uint8_t _reserved_5C[0x02];     // +0x5C
    uint8_t flag_5E;             // +0x5E set on the spawn path
    uint8_t _reserved_5F[0x01];     // +0x5F
};

// 004D03B0: spawn accounting over the wider record variant.
void vfx_instance_record_build_004D03B0(VfxParticleSpawner *owner,
                                        VfxSpawnContext *arg);

// ---------------------------------------------------------------------------
// 004CEE70: owner of a 0x30-stride particle-record list. The walk accumulates
// one element count per record into live_BC and counts the nonzero ones in
// nonzero_D8; the 0x80-stride particle entries start at particle_base_B4.
// ---------------------------------------------------------------------------
struct VfxParticleListOwner {
    uint8_t _reserved_00[0x08];     // +0x00
    void *context_08;             // +0x08 handed to 004F5F70 in EAX
    uint8_t _reserved_0C[0xA8];     // +0x0C
    uint32_t particle_base_B4;    // +0xB4 nonzero = 0x80-stride particle table present
    uint32_t *array_B8;           // +0xB8 pointer array indexed by live_BC
    int32_t live_BC;             // +0xBC running element count
    uint8_t *record_begin_C0;     // +0xC0 0x30-stride record array
    uint32_t key_C8;             // +0xC8 record key selecting the two-call path
    uint8_t _reserved_CC[0x08];     // +0xCC
    int32_t record_count_D4;     // +0xD4 record count
    int32_t nonzero_D8;          // +0xD8 records whose element count was nonzero
};

// LIKELY: one 0x30-byte record of VfxParticleListOwner::record_begin_C0.
struct VfxParticleListRecord {
    uint8_t _reserved_00[0x04];     // +0x00
    void *particle_04;            // +0x04 active byte at +0xE4 gates the record
    uint32_t field_08;            // +0x08
    uint32_t field_0C;            // +0x0C
    uint32_t field_10;            // +0x10
    uint32_t key_14;             // +0x14
    int32_t elements_18;         // +0x18 accumulated element count
};

// The object 004F5F70 receives in ESI; its layout belongs to that function's
// slice, so only a forward declaration is needed here.
struct VfxParticleBatch;

// 004CEE70: flush the particle-record list through the position updater.
void vfx_particle_list_flush_004CEE70(VfxParticleListOwner *owner,
                                      VfxParticleBatch *batch);

} // namespace mkdx::fx
