// vfx_cont.h - B14-fx continuation, group `vfx` (slice: remaining vfx functions).
//
// Layout of the guest classes: see types.h (generated from the full-1141
// corpus). This header only adds the LIKELY structs the continuation needs
// where the corpus has no class for the object a lift proves, and declares
// the reconstructed functions.
#pragma once

#include "types.h"

namespace mkdx::fx {


// ---------------------------------------------------------------------------
// LIKELY helper shapes (the corpus has no class for these objects)
// ---------------------------------------------------------------------------

// LIKELY: per-particle slot object driven by the 004C4xxx/004D0xxx helper
// family of this slice. Only the offsets the lifts prove are named; the
// meaning of each field comes from how the bodies use it, never from the
// corpus. Reserved spans keep the byte layout honest.
struct VfxParticleSlot {
    void **vtable_0;             // +0x00
    uint8_t _reserved_0004[0x4];   // +0x04
    void *field_08;              // +0x08 forwarded to the vtable tests in 004CF220
    uint8_t block_0C[0x10];        // +0x0C start of the sub-block forwarded to the type helpers (extent not proven)
    uint32_t field_1C;            // +0x1C
    uint32_t field_20;            // +0x20
    int32_t field_24;             // +0x24 count checked > 0 by 004C47C0
    int32_t field_28;             // +0x28 count checked > 0 by 004C4720/004C4840
    uint32_t field_2C;            // +0x2C
    uint32_t field_30;            // +0x30
    int32_t field_34;             // +0x34 count checked > 0 by 004C4890
    uint32_t field_38;            // +0x38
    uint8_t _reserved_003C[0x8];   // +0x3C
    uint32_t field_44;            // +0x44
    uint32_t field_48;            // +0x48
    uint32_t field_4C;            // +0x4C
    uint8_t _reserved_0050[0x4];   // +0x50
    uint32_t field_54;            // +0x54
    uint32_t field_58;            // +0x58
    uint8_t _reserved_005C[0x20];  // +0x5C
    uint8_t flag_7C;              // +0x7C
    uint8_t flag_80;              // +0x80
    float field_84;               // +0x84
    uint8_t _reserved_0088[0x4];   // +0x88
    uint8_t flag_8C;              // +0x8C
    float field_90;               // +0x90
    uint8_t _reserved_0094[0x4];   // +0x94
    uint8_t flag_98;              // +0x98
    uint8_t _reserved_0099[0x1B];  // +0x99
    uint32_t field_B4;            // +0xB4 loaded into EDI before 004DA700
    uint32_t field_B8;            // +0xB8 pushed to 004DA700
    int32_t count_BC;            // +0xBC
    uint8_t _reserved_00C0[0xC];   // +0xC0
    uint32_t field_CC;            // +0xCC
    uint8_t _reserved_00D0[0x9];   // +0xD0
    uint8_t flag_D9;              // +0xD9
    uint32_t field_DC;            // +0xDC
    uint8_t _reserved_00E0[0x30];  // +0xE0
    uint8_t flag_114;             // +0x114 byte flag; cleared after a flush
};

// LIKELY: argument shape of the four sibling submit kernels in this slice
// (004CDA90, 004CE5B0, 004CFCE0, 004D08D0). Each reads its own subset with
// the same push pattern; the offsets are grouped, not proven to be one
// concrete class.
struct VfxParticleSubmit {
    uint8_t _reserved_00[0x4];    // +0x00
    void *buffer_04;             // +0x04 first pushed argument
    void *buffer_08;             // +0x08 second pushed argument
    uint8_t _reserved_0C[0x8];    // +0x0C
    uint32_t count_14;           // +0x14 early-out count of 004CE5B0
    uint32_t count_18;           // +0x18 early-out count of 004CDA90/004CFCE0
    uint32_t field_1C;           // +0x1C
    uint32_t field_20;           // +0x20
    uint32_t field_24;           // +0x24
    uint32_t field_28;           // +0x28
    uint32_t field_2C;           // +0x2C
    uint32_t field_30;           // +0x30
    uint32_t field_34;           // +0x34
    uint32_t field_38;           // +0x38
    uint32_t field_3C;           // +0x3C
    uint32_t field_40;           // +0x40
    uint8_t _reserved_44[0x8];    // +0x44
    uint32_t field_4C;           // +0x4C
    uint32_t field_50;           // +0x50
    uint8_t _reserved_54[0x8];    // +0x54
    uint32_t field_5C;           // +0x5C
};

// LIKELY: the 0xA8+ state holder 004C0B10 and 004C1E90 operate on. The
// catalog calls it clVfxState; the corpus has no such class.
struct VfxStateHolder {
    void *field_00;             // +0x00 asset pointer, nulled by 004C0B10
    void *field_04;             // +0x04 object released by 004C1E90
    uint8_t field_008;          // +0x08
    uint8_t _reserved_09[0x97];   // +0x09
    uint32_t field_A0;           // +0xA0
    uint32_t field_A4;           // +0xA4
    uint32_t field_A8;           // +0xA8
};

// LIKELY: clVfxInstance extended with the +0x6C cache pointer proven by
// 004C1AE0 (the corpus layout stops at +0x23C but leaves +0x6C reserved).
struct VfxRefCounted {
    void **vtable;              // +0x00
    uint32_t field_04;          // +0x04
    uint32_t count_08;          // +0x08 atomic refcount
};

struct VfxInstanceExt {
    void *state;                // +0x00
    uint32_t field_004;         // +0x04 released by 004C0CC0
    uint8_t field_008;          // +0x08
    uint8_t alive;              // +0x09
    uint8_t _reserved_0A[0x62];   // +0x0A
    void *pool_6C;              // +0x6C
    uint8_t _reserved_70[0x1C4];  // +0x70
    VfxRefCounted *field_234;   // +0x234 refcounted object released by 004C0C30
    void *field_238;            // +0x238 released through its vtable by 004C0CC0
};

// LIKELY: source record attached by 004C1920; +0x0C holds a 4x4 float
// matrix and +0x5C one scalar written onto its diagonal when non-zero.
struct VfxSourceRecord {
    uint8_t _reserved_00[0xC];    // +0x00
    float matrix_0C[0x10];       // +0x0C
    uint8_t _reserved_4C[0x10];   // +0x4C
    float field_5C;             // +0x5C
};

// LIKELY: intrusive draw-node list walked by 004C1F70.
struct VfxDrawNode {
    VfxDrawNode *prev;          // +0x00
    VfxDrawNode *next;          // +0x04
};
struct VfxDrawList {
    uint32_t count_00;           // +0x00 decremented per freed node
    uint8_t _reserved_04[0x4];    // +0x04
    VfxDrawNode *begin_08;       // +0x08
    VfxDrawNode sentinel_0C;      // +0x0C
};

// LIKELY: render record written by 005CC6E0 / 005C5A80.
struct VfxRenderOut {
    uint8_t _reserved_00[0x4];    // +0x00
    uint32_t field_04;           // +0x04
    uint32_t field_08;           // +0x08
    uint32_t field_0C;           // +0x0C
    uint32_t field_10;           // +0x10
    uint32_t field_14;           // +0x14
    uint32_t field_18;           // +0x18
    uint32_t field_1C;           // +0x1C
    uint32_t field_20;           // +0x20
    uint32_t field_24;           // +0x24
};

// LIKELY: the two sub-objects 005CC6E0 / 005C5A80 read.
struct VfxRenderSrc {
    uint32_t field_00;           // +0x00
    uint32_t field_04;           // +0x04
    uint8_t _reserved_08[0x4];    // +0x08
    uint32_t field_0C;           // +0x0C
};

// LIKELY: owning object reached through [arg+0x148] in the record builders;
// +0x04 is a pointer to a pointer array, +0x08 its used count.
struct VfxRecordOwner {
    uint8_t _reserved_00[0x4];    // +0x00
    uint32_t *array_04;          // +0x04
    uint32_t count_08;           // +0x08
};

// LIKELY: 0x148-holder read by the record builders.
struct VfxOwnerHolder {
    uint8_t _reserved_00[0x148];  // +0x00
    VfxRecordOwner *owner_148;   // +0x148
};

// LEAST-CERTAIN: shared shape of the five 64-line per-type update functions
// (004C4D60, 004C4E00, 004C4EA0, 004C4FE0, 004C5080). Each reads its own
// subset; 0x28 is a dword count in the 004C4Dxx/4Fxx siblings and a byte flag
// in 004C5080 (read as a byte there, preserved through a reinterpret_cast).
struct VfxTypeUpdate {
    uint8_t _reserved_00[0x4];    // +0x00
    uint32_t field_04;           // +0x04
    uint32_t field_08;           // +0x08
    uint8_t _reserved_0C[0x8];    // +0x0C
    uint32_t field_14;           // +0x14
    uint32_t field_18;           // +0x18 (byte flag in 004C4EA0)
    uint32_t field_1C;           // +0x1C (byte flag in most instantiations)
    uint32_t field_20;           // +0x20
    uint32_t field_24;           // +0x24
    uint32_t field_28;           // +0x28 (byte flag in 004C5080)
    uint32_t field_2C;           // +0x2C
    uint32_t field_30;           // +0x30
    uint32_t field_34;           // +0x34
    uint32_t field_38;           // +0x38
    uint32_t field_3C;           // +0x3C
    uint32_t field_40;           // +0x40
    uint8_t _reserved_44[0x8];    // +0x44
    uint32_t field_4C;           // +0x4C
    uint32_t field_50;           // +0x50
    uint8_t _reserved_54[0x8];    // +0x54
    uint32_t field_5C;           // +0x5C
    uint8_t _reserved_60[0x18];   // +0x60
    uint32_t field_78;           // +0x78
    uint32_t field_7C;           // +0x7C
    uint32_t field_80;           // +0x80
    uint32_t field_84;           // +0x84
    uint32_t field_88;           // +0x88
    uint32_t field_8C;           // +0x8C
    uint32_t field_90;           // +0x90
};

// LIKELY: the per-frame context passed to the type update functions.
struct VfxTypeCtx {
    uint8_t _reserved_00[0x18];   // +0x00
    float dt_18;                // +0x18
    uint8_t _reserved_1C[0x4];    // +0x1C
    uint8_t flag_20;            // +0x20
};

// LIKELY: the 0xDC instance state as written by its constructor 004C0900.
// Same object as the corpus clVfxInstanceState; the corpus only names a few
// of these fields, this one names every offset the ctor writes.
struct VfxInstanceStateFull {
    uint32_t field_00;           // +0x00
    uint8_t _reserved_04[0x44];   // +0x04 transform block written by 004C0870
    uint32_t field_48;           // +0x48
    uint32_t field_4C;           // +0x4C
    uint32_t field_50;           // +0x50
    float field_54;              // +0x54
    float field_58;              // +0x58
    float field_5C;              // +0x5C
    float field_60;              // +0x60
    float field_64;              // +0x64
    float field_68;              // +0x68
    float field_6C;              // +0x6C
    float field_70;              // +0x70
    float field_74;              // +0x74
    float field_78;              // +0x78
    float field_7C;              // +0x7C
    float field_80;              // +0x80
    float field_84;              // +0x84
    float field_88;              // +0x88
    float field_8C;              // +0x8C
    float field_90;              // +0x90
    float field_94;              // +0x94
    float field_98;              // +0x98
    float field_9C;              // +0x9C
    float field_A0;              // +0xA0
    float field_A4;              // +0xA4
    uint16_t field_A8;           // +0xA8 word (the dtor later reads the dword here)
    uint8_t _reserved_AA[0xE];    // +0xAA
    uint32_t field_B8;           // +0xB8
    uint32_t field_BC;           // +0xBC
    uint8_t _reserved_C0[0x4];    // +0xC0
    uint32_t field_C4;           // +0xC4
    uint32_t field_C8;           // +0xC8
    uint32_t field_CC;           // +0xCC
    uint32_t field_D0;           // +0xD0
    uint32_t field_D4;           // +0xD4
    uint32_t field_D8;           // +0xD8
};

// LIKELY: caller state walked by 004C25C0.
struct VfxSubmitState {
    uint8_t _reserved_00[0x110];  // +0x00
    uint32_t field_110;         // +0x110 limit
    uint32_t field_114;         // +0x114 used bytes
    uint32_t field_118;         // +0x118 index into a 12-byte table
    uint8_t field_11C;          // +0x11C
};

// LIKELY: the source blob addressed by EAX in 004D95D0/004D9BB0. EAX is
// reloaded mid-function from +0xF8 of another object, so the offsets belong
// to that sub-object, not to the entry value.
struct VfxParamBlob {
    uint8_t _reserved_00[0x54];   // +0x00
    uint8_t field_54;           // +0x54
    uint8_t _reserved_55[0x37];   // +0x55
    uint32_t field_8C;           // +0x8C
    uint8_t _reserved_90[0xC];    // +0x90
    uint32_t field_9C;           // +0x9C
};

// LIKELY: registration table of the 004D68F0 family (stride 0x160).
struct VfxHashReg2 {
    uint8_t _reserved_00[0x8];    // +0x00
    uint32_t field_08;           // +0x08
    uint8_t _reserved_0C[0x18];   // +0x0C
    uint32_t field_24;           // +0x24
    uint8_t _reserved_28[0x4];    // +0x28
    uint32_t field_2C;           // +0x2C
    uint8_t _reserved_30[0x2C];   // +0x30
    uint32_t field_5C;           // +0x5C
    uint8_t _reserved_60[0x4];    // +0x60
    uint32_t field_64;           // +0x64
    uint32_t field_68;           // +0x68
    uint32_t field_6C;           // +0x6C
    uint32_t field_70;           // +0x70
    uint32_t field_74;           // +0x74
    uint32_t field_78;           // +0x78
};

// LIKELY: the two 389-dword handle arrays filled by 00690620 (same layout the
// definition table preload uses: cache A at +0x000, cache B at +0x614).
struct VfxHandleArray {
    uint32_t handles_000[389];   // +0x000
    uint32_t handles_614[389];   // +0x614
    uint8_t _reserved_C28[0x4];   // +0xC28
    uint32_t field_C2C;         // +0xC2C
};

// LIKELY: compact-list state of 008A3DF0.
struct VfxCompactList {
    uint8_t _reserved_00[0x4];    // +0x00
    uint32_t *begin_04;          // +0x04
    uint32_t count_08;           // +0x08
};

// LIKELY: one element of the list compacted by 008A3DF0; only the fields the
// merge reads are named.
struct VfxSortEntry {
    uint8_t _reserved_00[0x10];   // +0x00
    uint32_t field_10;          // +0x10
    uint32_t field_14;          // +0x14
    uint32_t field_1C;          // +0x1C
    uint32_t field_20;          // +0x20
};

// LIKELY: source object of 004C5460 (only the +0x2C gate is proven).
struct VfxQuadSrc {
    uint8_t _reserved_00[0x2C];   // +0x00
    uint8_t flag_2C;            // +0x2C
};

// LIKELY: three-float vector used by 004D38E0 (center argument).
struct Vec3Fields {
    float x; // +0x00
    float y; // +0x04
    float z; // +0x08
};

// LIKELY: scale target of 004C1970. The three floats at 0x14 stride are
// written from the +0x5C value when the scale argument is >= 0; their exact
// matrix role is not established.
struct VfxScaleTarget {
    float field_00;             // +0x00
    uint8_t _reserved_04[0x8];    // +0x04
    float field_0C;             // +0x0C
    uint8_t _reserved_10[0x10];   // +0x10
    float field_20;             // +0x20
    uint8_t _reserved_24[0x10];   // +0x24
    float field_34;             // +0x34
    uint8_t _reserved_38[0x24];   // +0x38
    float scale_5C;            // +0x5C
};

// LIKELY: per-element type table walked by 004D0CA0.
struct VfxTypeTable {
    uint8_t _reserved_00[0xC];    // +0x00
    uint16_t block_0C;          // +0x0C selector words, 2 bytes apart
    uint8_t _reserved_0E[0x7E];   // +0x0E
    uint32_t field_8C;          // +0x8C base added to each selector
    uint8_t _reserved_90[0x4];    // +0x90
    void *field_94;            // +0x94
    uint32_t field_98;         // +0x98 count
};

// LIKELY: curve input record of 004DA660 (fields selected by tests).
struct VfxCurveIn {
    uint8_t _reserved_00[0x40];   // +0x00
    uint32_t field_40;         // +0x40
    float field_44;            // +0x44
    uint8_t _reserved_48[0xC];    // +0x48
    uint32_t field_54;         // +0x54
    uint8_t _reserved_58[0x8];    // +0x58
    uint32_t field_64;         // +0x64
};

// LIKELY: vfx core block reached as [owner+0x38]; the emitter list and its
// count are the only members this slice proves.
struct VfxCore {
    uint8_t _reserved_00[0x3C0];  // +0x00
    void *emitter_list_3C0;     // +0x3C0
    uint32_t emitter_count_3C4; // +0x3C4
};

// LIKELY: vector-like container used by 005E3DB0.
struct VfxVector {
    uint32_t *begin_00;          // +0x00
    uint32_t *end_04;            // +0x04
    uint32_t *capacity_08;        // +0x08
};

// LIKELY: vector-like container used by 005E3A80 (only begin/end).
struct VfxList {
    uint32_t *begin_00;          // +0x00
    uint32_t *end_04;            // +0x04
};

// LIKELY: xorshift-style hash state advanced by 005D56D0.
struct VfxHashState {
    uint32_t w0;                // +0x00
    uint32_t w1;                // +0x04
    uint32_t w2;                // +0x08
    uint32_t w3;               // +0x0C
    uint8_t flag_10;           // +0x10
};

// LIKELY: table-side fields read by 005D56D0.
struct VfxHashTable {
    uint8_t _reserved_00[0x84];  // +0x00
    uint32_t field_84;         // +0x84
    uint32_t field_88;         // +0x88
};

// LIKELY: output object written by 004D9C40.
struct VfxCurveOut {
    uint8_t _reserved_00[0x8];    // +0x00
    float field_08;             // +0x08
    uint8_t _reserved_0C[0x10];   // +0x0C
    uint32_t field_1C;           // +0x1C
    uint32_t field_20;           // +0x20
    uint32_t field_24;           // +0x24
    uint32_t field_28;           // +0x28
    uint32_t field_2C;           // +0x2C
    uint32_t field_30;           // +0x30
    uint32_t field_34;           // +0x34
};

// LEAST-CERTAIN: 16-byte result block of the curve eval 004D4490 (four dwords
// copied out by 004D9C40).
struct VfxMatrixRes {
    uint32_t field_00;           // +0x00
    uint32_t field_04;           // +0x04
    uint32_t field_08;           // +0x08
    uint32_t field_0C;           // +0x0C
};

// LEAST-CERTAIN: stack record built by 005D5110 before the lower-bound call.
// Only the members actually written are named; the upper bytes of the first
// dword are never written by the original.
struct VfxMatrixStack {
    uint8_t byte_00;             // +0x00 written as 0, then read as a dword
    uint8_t uninit_01[0x3];       // +0x01 never written
    uint32_t one_04;             // +0x04
    float f_08;                 // +0x08
    float f_0C;                 // +0x0C
    uint32_t one_10;            // +0x10
    float f_14;                // +0x14
    float f_18;                // +0x18
    uint32_t one_1C;           // +0x1C
    float f_20;                // +0x20
    float f_24;                // +0x24
    float f_28;                // +0x28
    float f_2C;                // +0x2C
    float f_30;                // +0x30
    float f_34;                // +0x34
    float from_arg_38;         // +0x38 = [ebp+0xC]
};

// LIKELY: two-pointer argument of 005D5110.
struct VfxPair {
    uint32_t *field_00;          // +0x00
    uint32_t *field_04;          // +0x04
};

// LIKELY: registration table driven by 004D50B0 / 004D5AA0 / 004D6400 /
// 004D55A0. The 5-dword record at +0x54..0x68 is copied to the stack before
// each kernel call; 004D50B0 starts it at +0x58, the others at +0x54.
struct VfxHashReg {
    uint8_t _reserved_00[0x8];    // +0x00
    uint32_t field_08;           // +0x08
    uint8_t _reserved_0C[0x8];    // +0x0C
    uint32_t field_14;           // +0x14
    uint32_t field_18;           // +0x18
    uint32_t field_1C;           // +0x1C
    uint32_t field_20;           // +0x20
    uint8_t _reserved_24[0x28];   // +0x24
    uint32_t field_4C;           // +0x4C
    uint32_t field_50;           // +0x50
    uint32_t record_start_54[5];  // +0x54 .. +0x68
};



// LIKELY: owner object whose +0x11C byte gates the whole particle flush in
// every 004C47xx/004C48xx helper of this slice.
struct VfxLayer {
    uint8_t _reserved_0000[0x114];  // +0x00
    uint32_t field_114;            // +0x114 read as a dword by 004CE8D0
    uint8_t _reserved_0118[0x4];    // +0x118
    uint8_t enabled_11C;          // +0x11C
};

// LIKELY: emitter-side object read by 004C2470 (element offset arithmetic).
struct VfxEmitterDesc {
    uint8_t _reserved_0000[0x18];  // +0x00
    int32_t stride_18;            // +0x18
    uint8_t _reserved_001C[0x18];  // +0x1C
    int32_t index_34;             // +0x34
    uint8_t _reserved_0038[0x18];  // +0x38
    int32_t sub_50;               // +0x50
};

// ---------------------------------------------------------------------------
// Reconstructed functions
// ---------------------------------------------------------------------------

// 004C1A10
void clVfx__set_visible(clVfxInstance *self, int32_t sync);

// 004C2470
int32_t offset_from_fields_004C2470(VfxEmitterDesc *self);

// 004C4720 / 004C4770 / 004C47C0 / 004C4840 / 004C4800 / 004C4890
void vfx_helper_004C4720(VfxParticleSlot *slot, VfxLayer *layer);
void vfx_helper_004C4770(VfxParticleSlot *slot, VfxLayer *layer);
void vfx_helper_004C47C0(VfxParticleSlot *slot, VfxLayer *layer);
void vfx_helper_004C4840(VfxParticleSlot *slot, VfxLayer *layer);
void set_field_0x114_004C4800(VfxParticleSlot *slot, VfxLayer *layer);
void vfx_flush_90_004C4890(VfxParticleSlot *slot, VfxLayer *layer);

// 0089A200 / 0089A260: CRT string-length aliases (EAX value is returned
// unchanged, the string travels in EDX).
uint32_t alias_of_uses_crt_0089A060_0089A200(uint32_t eax_in, const char *text);
uint32_t alias_of_uses_crt_0089A130_0089A260(uint32_t eax_in, const uint16_t *text);

// 004CDA90 / 004CE5B0 / 004CFCE0 / 004D08D0: per-type submit kernels.
void vfx_particle_update_004CDA90(VfxParticleSubmit *self, float t);
void vfx_particle_update_004CE5B0(VfxParticleSubmit *self, float t);
void vfx_particle_update_004CFCE0(VfxParticleSubmit *self, float t);
void vfx_particle_update_004D08D0(VfxParticleSubmit *self, float t);

// 004C0B10 / 004C1E90: state-block asset helpers.
void clVfxState__get_asset(VfxStateHolder *self);
uint32_t *clVfxState__set_field_4(VfxStateHolder *self, uint32_t *out);

// 004C1AE0
void clVfx__destroy_instance(VfxInstanceExt *inst);

// 00899280
void vfx__helper_00899280(float scale_x, float scale_y, float scale_z);

// 004CF220
void vfx__helper_004CF220(VfxParticleSlot *self);

// 004C1920
void clVfx__attach_source(void *self, VfxSourceRecord *source);

// 004C1F70
void clVfx__free_draw_nodes(VfxDrawList *list);

// 004CCF80 / 004CDAD0 / 004CE5F0 / 004CFD20 / 004D0910: per-type geometry
// normalize+submit kernels (same shape, different offsets and callee).
void vfx_geometry_normalize_004CCF80(VfxParticleSlot *self);
void vfx_geometry_normalize_004CDAD0(VfxParticleSlot *self);
void vfx_geometry_normalize_004CE5F0(VfxParticleSlot *self);
void vfx_geometry_normalize_004CFD20(VfxParticleSlot *self);
void vfx_geometry_normalize_004D0910(VfxParticleSlot *self);

// 005CC6E0 / 005C5A80: render record builders.
void render_list_node_b_005CC6E0(VfxRenderOut *out, void *arg0, VfxRenderSrc *src1,
                                 VfxRenderSrc *src2, VfxOwnerHolder *arg3);
void render_list_node_005C5A80(VfxRenderOut *out, void *arg0, VfxRenderSrc *src1,
                               VfxRenderSrc *src2, VfxOwnerHolder *arg3);

// 005E3DB0
void vfx_cache_insert(VfxVector *vec, void *value);

// 006906F0
void vfx_dtor_helper_006906F0(void *self);

// 004C1A60
void clVfx__set_emitter_params(clVfxInstance *self, float speed, float life,
                               const uint32_t *vec3, int32_t sync);

// 004C2870
void vfx_render_object_004C2870(VfxParticleSlot *self, VfxLayer *layer);

// 004C0CC0
void clVfx__release_refs(VfxInstanceExt *inst);

// 004D9C40
void vfx_curve_object_004D9C40(VfxCurveOut *obj, void *curve_in, const float *value);

// 005D5110
void vfx__helper_005D5110(VfxPair *pair, float value);

// 005D56D0
uint32_t hash_table_bucket_index_005D56D0(VfxHashState *state, VfxHashTable *table);

// 005E3A80
uint8_t vfx_cache_remove(VfxList *list, void *value);

// 005E5C30
void clVfx__draw_context_create();

// 005E7190
void vfx_asset_map_find_release_005E7190(uint32_t *record, void *map, void *release);

// 004CDA10 / 004CE530 / 004D0850
uint8_t array60_check_all_004CDA10(VfxTypeUpdate *self);
uint8_t array60_check_all_004CE530(VfxTypeUpdate *self);
uint8_t array60_check_all_004D0850(VfxTypeUpdate *self);

// 004D68F0
void vfx_hash_table_register_004D68F0(VfxHashReg2 *self, int32_t index_a, int32_t index_b,
                                      uint32_t extra);

// 004C1ED0
VfxDrawList *clVfx__alloc_draw_node(VfxDrawList *list, const uint32_t *src);

// 004C5460
void vfx_billboard_quad_copy(void *eax_obj, float *out, const float *in);

// 00690620
uint8_t clInitialDataLoad__vfx_00690620(VfxHandleArray *handles);

// 008A3DF0
void vfx__helper_008A3DF0(VfxCompactList *self);

// 004BE390
void vec3_normalize_copy(float *v, float scale);

// 004C1970
void clVfx__set_scale(VfxScaleTarget *self, float scale);

// 004D0CA0
void Font__helper_004D0CA0(VfxTypeTable *table, void *arg);

// 004D38E0
bool vec3_pair_range_test_004D38E0(Vec3Fields *center, const float *a, const float *b);

// 005E4750
void clVfxManager__update_all(VfxCore *core, float delta_time);

// 005E5AB0
void *clVfx__ctor_a(void *pool, VfxCore *owner);

// 004DA660
void vfx_curve_object_004DA660(VfxCurveOut *out, VfxCurveIn *curve_in,
                               const float *curve_value, void *param);

// 008A75D0
int32_t vfx__helper_008A75D0(uint32_t eax_sel, uint32_t ecx_sel);

// 004C0870
void clVfxState__reset_transform(VfxPoolState54 *self);

// 004C0AA0
bool clVfxState__release_asset(VfxStateHolder *self, uint32_t arg1, uint32_t arg2);

// 004C0A00
void clVfxState__clVfxState(clVfxInstanceState *self);

// 004C0C30
void clVfx__dtor(VfxInstanceExt *self);

// 004C46A0 / 004C52A0
void vfx_billboard_from_screen_004C46A0(VfxParticleSlot *self, VfxLayer *layer);
void vfx_billboard_from_screen_004C52A0(VfxParticleSlot *self, VfxLayer *layer);

// 004C0900
VfxInstanceStateFull *clVfxState__ctor(VfxInstanceStateFull *self);

// 004C4D60 / 004C4E00 / 004C4EA0 / 004C4FE0 / 004C5080
void vfx_type_update_004C4D60(VfxTypeUpdate *self, VfxTypeCtx *ctx);
void vfx_type_update_004C4E00(VfxTypeUpdate *self, VfxTypeCtx *ctx);
void vfx_type_update_004C4EA0(VfxTypeUpdate *self, VfxTypeCtx *ctx);
void vfx_type_update_004C4FE0(VfxTypeUpdate *self, VfxTypeCtx *ctx);
void vfx_type_update_004C5080(VfxTypeUpdate *self, VfxTypeCtx *ctx);

// 004C1C00
uint8_t clVfxState__init_asset(VfxStateHolder *self);

// 004C25C0
void vfx_submit_record_004C25C0(VfxSubmitState *self, void *owner);

// 004D95D0 / 004D9BB0
void vfx__helper_004D95D0(void *eax_obj, uint32_t a8, uint32_t aC, uint32_t a10,
                          uint32_t a14, uint32_t a18, uint32_t a1C);
void vfx__helper_004D9BB0(void *eax_obj, uint32_t a8, uint32_t aC, uint32_t a10,
                          uint32_t a14, uint32_t a18, uint32_t a1C);

// 004D50B0 / 004D5AA0 / 004D6400 / 004D55A0
void vfx_hash_table_register_004D50B0(VfxHashReg *self, int32_t index_a, int32_t index_b);
void vfx_matrix_batch_004D5AA0(VfxHashReg *self, int32_t index_a, int32_t index_b);
void vfx_hash_table_register_004D6400(VfxHashReg *self, int32_t index_a, int32_t index_b);
void vfx_hash_table_register_004D55A0(VfxHashReg *self, int32_t index_a, int32_t index_b);

} // namespace mkdx::fx
